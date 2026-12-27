#include "nsf_wav.h"
#include "vs_arcade.h"
#include "../CipherNES_Core/vs_dual_machine.h"
#include "../CipherNES_Core/vs_dual_autodetect.h"
#include "nsf_export.h"
#include "NativeChooser.hpp"
#include "family_basic_keys.h"
#include "family_basic_wav.h"
#include "zapper_viewport.h"
#include "miracle_host.h"
#include "sdl2_minimal.h"
#include "ui/DesktopStyle.h"
#include "../assets/brand/ciphernes_logo_pixels.h"
#include "zip_rom_loader.h"
#include "../CipherNES_Core/ciphernes_core.h"
#include "../CipherNES_Core/rewind_history.h"
#include "../CipherNES_Core/host_audio_resampler.h"
#include "../CipherNES_Core/platform_compat.h"

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <dlfcn.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits.h>
#include <memory>
#include <sstream>
#include <stdint.h>
#include <string>
#include <thread>
#include <utility>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>

namespace {

const int NES_W = 256;
const int NES_H = 240;
int requestedTimingRegion = 0;
bool requestedCompositeVideo = false;
// Session-only override, applied before the first frame of every mapper-4 load.
int requestedMmc3IrqProfile = -1;
const uint32_t* presentationFrame(CIPHERNES_Handle* core) {
    return requestedCompositeVideo ? ciphernes_get_composite_framebuffer(core) : ciphernes_get_framebuffer(core);
}
const Uint32 AUDIO_PREROLL_SAMPLES = 1536u; // ~34.8 ms at 44.1 kHz
const uint8_t PAD_A = 0x80;
const uint8_t PAD_B = 0x40;
const uint8_t PAD_SELECT = 0x20;
const uint8_t PAD_START = 0x10;
const uint8_t PAD_UP = 0x08;
const uint8_t PAD_DOWN = 0x04;
const uint8_t PAD_LEFT = 0x02;
const uint8_t PAD_RIGHT = 0x01;
const int SPECIAL_ACTION_COUNT = 8;
const int REWIND_SPECIAL = 6;
const int FAST_FORWARD_SPECIAL = 7;
const int MENU_BAR_H = 28;
const int STATUS_BAR_H = 24;
const int MENU_ITEM_H = 28;

const char* PLATFORM_DISPLAY_NAME = "Ubuntu";
const char* PLATFORM_WINDOW_TITLE = "CipherNES";
const char* PLATFORM_SDL_MAPPING_TAG = "Linux";

enum CommandId {
    CMD_PREFERENCES = 1100, CMD_UI_STATUS, CMD_SHORTCUTS, CMD_UI_SYSTEM, CMD_UI_LIGHT, CMD_UI_DARK, CMD_UI_RGB, CMD_UI_COMPOSITE, CMD_UI_NTSC, CMD_UI_PAL, CMD_UI_DENDY, CMD_UI_MMC3_AUTO, CMD_UI_MMC3_NEC, CMD_UI_MMC3_SHARP, CMD_UI_PORT1, CMD_UI_PORT2, CMD_UI_COMPATIBILITY,
    CMD_EXTENDED_INPUTS=1300, CMD_ARCADE_COIN1=1200,CMD_ARCADE_COIN2,CMD_ARCADE_SERVICE,CMD_ARCADE_SETTINGS,CMD_OPEN_DUAL,
    CMD_NONE = 0, CMD_LOAD_ROM = 100, CMD_SOFT_RESET = 101, CMD_HARD_RESET = 102, CMD_QUIT = 103,
    CMD_PAUSE = 106, CMD_FDS_BIOS = 107, CMD_IMPORT_GG = 108, CMD_BOOT_GG = 109, CMD_DEFAULT_AVI = 703, CMD_PORT1_NONE = 422, CMD_PORT2_NONE = 423, CMD_FDS_EJECT = 104, CMD_FDS_NEXT_SIDE = 105,
    CMD_WINDOWED = 199, CMD_FULLSCREEN = 200, CMD_FULLSCREEN_STRETCHED = 201, CMD_INFO = 300,
    CMD_PORT1_CONTROLLER = 400, CMD_PORT2_CONTROLLER = 401, CMD_CONFIG_CONTROLLER_INPUT = 402, CMD_PORT1_ZAPPER = 420, CMD_PORT2_ZAPPER = 421,
    CMD_PORT1_MAT_A = 440, CMD_PORT1_MAT_B = 441, CMD_PORT2_MAT_A = 442, CMD_PORT2_MAT_B = 443, CMD_TRAINER_A = 444, CMD_TRAINER_B = 445,
    CMD_BASIC_AUTO=450,CMD_BASIC_ON,CMD_BASIC_OFF,CMD_BASIC_CAPTURE,CMD_BASIC_KEYS,CMD_BASIC_REMAP,CMD_BASIC_DEFAULTS,
    CMD_TAPE_NEW=470,CMD_TAPE_OPEN,CMD_TAPE_PLAY,CMD_TAPE_RECORD,CMD_TAPE_STOP,CMD_TAPE_REWIND,CMD_TAPE_END,CMD_TAPE_SAVE,CMD_TAPE_WAV,CMD_TAPE_EJECT,CMD_TAPE_PANEL,
    CMD_MUTE = 403, CMD_SAVE_STATE = 404, CMD_LOAD_STATE = 405,
    CMD_STATE_SLOT_1 = 410, CMD_STATE_SLOT_2 = 411, CMD_STATE_SLOT_3 = 412, CMD_STATE_SLOT_4 = 413, CMD_STATE_SLOT_5 = 414,
    CMD_APU_PULSE1 = 430, CMD_APU_PULSE2 = 431, CMD_APU_TRIANGLE = 432, CMD_APU_NOISE = 433, CMD_APU_DMC = 434,
    CMD_SPEED_100 = 500, CMD_SPEED_50 = 501, CMD_SPEED_25 = 502,
    CMD_CONFIG_CHEATS = 600, CMD_GAME_GENIE = 601, CMD_ENABLE_CHEATS = 602,
    CMD_RECORD_WITH_TOAST = 700, CMD_RECORD_WITH_TIMER = 701, CMD_CUSTOM_AVI = 702,
    CMD_SCREENSHOT = 710, CMD_RECORD = 711, CMD_STOP_RECORDING = 712,
    CMD_TAS_RECORD_INPUTS = 800, CMD_TAS_STOP_RECORDING_INPUTS = 801,
    CMD_TAS_VIEW_RECORDED_INPUTS = 802, CMD_TAS_STOP_VIEWING_INPUTS = 803,
    CMD_TAS_RESET_BEFORE_INPUT_RECORDING = 804,
    CMD_LOAD_NSF=900, CMD_NSF_PLAY, CMD_NSF_STOP, CMD_NSF_RESTART, CMD_NSF_PREV, CMD_NSF_NEXT, CMD_NSF_SELECT, CMD_NSF_DEFAULT, CMD_NSF_INFO,
    CMD_NSF_AUTOPLAY, CMD_NSF_DEFAULT_START, CMD_NSF_WRAP, CMD_NSF_AUTO_NEXT, CMD_NSF_DURATION, CMD_NSF_FADE, CMD_NSF_ACTIVITY,
    CMD_NSF_VOLUME_UP, CMD_NSF_VOLUME_DOWN, CMD_NSF_WAV, CMD_NSF_WAV_STOP, CMD_NSF_WAV_FOLDER, CMD_NSF_WAV_DEFAULT,
    

};

enum TasMode {
    TAS_IDLE = 0,
    TAS_COUNTDOWN = 1,
    TAS_RECORDING = 2,
    TAS_PLAYBACK = 3
};

struct TasInputFrame {
    uint8_t port1;
    uint8_t port2;
    TasInputFrame(uint8_t p1 = 0, uint8_t p2 = 0) : port1(p1), port2(p2) {}
};

enum ScreenMode { SCREEN_GAME, SCREEN_CONTROLLER, SCREEN_CHEATS, SCREEN_GAME_GENIE, SCREEN_INFO, SCREEN_PREFERENCES, SCREEN_SHORTCUTS, SCREEN_ARCADE, SCREEN_EXTENDED };


struct MenuItemDef {
    int command;
    std::string text;
    int submenu;
    bool separator;
    bool enabled;
    MenuItemDef(int c = 0, const char* t = "", int s = 0, bool sep = false) :
        command(c), text(t ? t : ""), submenu(s), separator(sep), enabled(true) {}
};

struct MenuRootDef {
    std::string text;
    std::vector<MenuItemDef> items;
    bool enabled;
    MenuRootDef() : enabled(true) {}
};


struct GameGenieCheat { std::string name, code; bool enabled; };

enum PadBindingKind {
    PAD_BIND_NONE = 0,
    PAD_BIND_STANDARD_DIRECTION = 1,
    PAD_BIND_GAMEPAD_BUTTON = 2,
    PAD_BIND_GAMEPAD_AXIS = 3,
    PAD_BIND_JOYSTICK_BUTTON = 4,
    PAD_BIND_JOYSTICK_AXIS = 5,
    PAD_BIND_JOYSTICK_HAT = 6
};

struct PadBinding {
    int kind;
    int control;
    int direction;
    PadBinding(int k = PAD_BIND_NONE, int c = -1, int d = 0) : kind(k), control(c), direction(d) {}
};

struct HostController {
    SDL_GameController* gamepad;
    SDL_Joystick* joystick;
    SDL_JoystickID instanceId;
    bool mapped;
    bool ownsJoystick;
    std::string name;
    std::string guid;
    std::string persistentId;
    int axes;
    int buttons;
    int hats;
    HostController() : gamepad(NULL), joystick(NULL), instanceId(-1), mapped(false), ownsJoystick(false),
        axes(0), buttons(0), hats(0) {}
};

std::vector<MenuItemDef> submenuItems(int submenu) {
    if (submenu == 1) return { MenuItemDef(CMD_SOFT_RESET, "Soft Reset"), MenuItemDef(CMD_HARD_RESET, "Hard Reset") };
    if (submenu == 2) return { MenuItemDef(CMD_PORT1_CONTROLLER, "Controller"), MenuItemDef(CMD_PORT1_ZAPPER, "Zapper"), MenuItemDef(CMD_PORT1_MAT_A,"Power Pad Side A"), MenuItemDef(CMD_PORT1_MAT_B,"Power Pad Side B"), MenuItemDef(CMD_PORT1_NONE, "Unplugged") };
    if (submenu == 3) return { MenuItemDef(CMD_PORT2_CONTROLLER, "Controller"), MenuItemDef(CMD_PORT2_ZAPPER, "Zapper"), MenuItemDef(CMD_PORT2_MAT_A,"Power Pad Side A"), MenuItemDef(CMD_PORT2_MAT_B,"Power Pad Side B"), MenuItemDef(CMD_TRAINER_A,"Family Trainer Side A"), MenuItemDef(CMD_TRAINER_B,"Family Trainer Side B"), MenuItemDef(CMD_PORT2_NONE, "Unplugged") };
    if(submenu==9)return {{CMD_BASIC_AUTO,"Auto (NES 2.0 header)"},{CMD_BASIC_ON,"Connect keyboard"},{CMD_BASIC_OFF,"Disconnect keyboard"},{CMD_BASIC_CAPTURE,"Capture PC keyboard (F12)"},{CMD_BASIC_KEYS,"Virtual keyboard"},{CMD_BASIC_REMAP,"Remap virtual key"},{CMD_BASIC_DEFAULTS,"Reset keyboard mappings"}};
    if(submenu==10)return {{CMD_TAPE_NEW,"New cassette"},{CMD_TAPE_OPEN,"Open CNT / WAV"},{CMD_TAPE_PLAY,"Play"},{CMD_TAPE_RECORD,"Record (append)"},{CMD_TAPE_STOP,"Stop"},{CMD_TAPE_REWIND,"Rewind"},{CMD_TAPE_END,"Fast forward to end"},{CMD_TAPE_SAVE,"Save cassette copy"},{CMD_TAPE_WAV,"Export WAV"},{CMD_TAPE_EJECT,"Eject"},{CMD_TAPE_PANEL,"Recorder panel"}};
    if (submenu == 4) return { MenuItemDef(CMD_WINDOWED, "Windowed"), MenuItemDef(CMD_FULLSCREEN, "Fullscreen"), MenuItemDef(CMD_FULLSCREEN_STRETCHED, "Fullscreen (Stretched)") };
    if (submenu == 8) return { MenuItemDef(CMD_SPEED_100, "100%"), MenuItemDef(CMD_SPEED_50, "50%"), MenuItemDef(CMD_SPEED_25, "25%") };
    if (submenu == 5) return { MenuItemDef(CMD_APU_PULSE1, "Pulse 1"), MenuItemDef(CMD_APU_PULSE2, "Pulse 2"),
        MenuItemDef(CMD_APU_TRIANGLE, "Triangle"), MenuItemDef(CMD_APU_NOISE, "Noise"), MenuItemDef(CMD_APU_DMC, "DMC") };
    if (submenu == 6) return { MenuItemDef(CMD_STATE_SLOT_1, "1"), MenuItemDef(CMD_STATE_SLOT_2, "2"), MenuItemDef(CMD_STATE_SLOT_3, "3"), MenuItemDef(CMD_STATE_SLOT_4, "4"), MenuItemDef(CMD_STATE_SLOT_5, "5") };
    if (submenu == 7) return { MenuItemDef(CMD_FDS_EJECT, "Eject Disk"), MenuItemDef(CMD_FDS_NEXT_SIDE, "Insert Next Side") };
    if(submenu==11)return {{CMD_RECORD,"Start recording (F10)"},{CMD_STOP_RECORDING,"Stop recording (F12)"},{CMD_RECORD_WITH_TOAST,"Include notification"},{CMD_RECORD_WITH_TIMER,"Include timer"},{CMD_CUSTOM_AVI,"Output folder..."},{CMD_DEFAULT_AVI,"Default output folder"}};
    if(submenu==12)return {{CMD_TAS_RECORD_INPUTS,"Record inputs"},{CMD_TAS_STOP_RECORDING_INPUTS,"Stop recording inputs"},{CMD_TAS_VIEW_RECORDED_INPUTS,"Replay inputs..."},{CMD_TAS_STOP_VIEWING_INPUTS,"Stop replay"},{CMD_TAS_RESET_BEFORE_INPUT_RECORDING,"Reset before recording"}};
    if(submenu==13)return {{CMD_CONFIG_CHEATS,"Manage cheats..."},{CMD_GAME_GENIE,"Encoder / decoder..."},{CMD_ENABLE_CHEATS,"Enable cheats"},{CMD_BOOT_GG,"Boot through Game Genie"}};
    return std::vector<MenuItemDef>();
}

struct SDLApi {
    void* library;
    int (*Init)(Uint32);
    void (*Quit)();
    const char* (*GetError)();
    int (*SetHint)(const char*, const char*);
    SDL_Window* (*CreateWindow)(const char*, int, int, int, int, Uint32);
    void (*DestroyWindow)(SDL_Window*);
    void (*SetWindowTitle)(SDL_Window*, const char*);
    void (*SetWindowIcon)(SDL_Window*, void*);
    void* (*CreateRGBSurfaceFrom)(void*, int, int, int, int, Uint32, Uint32, Uint32, Uint32);
    void (*FreeSurface)(void*);
    void (*SetWindowMinimumSize)(SDL_Window*, int, int);
    int (*SetWindowFullscreen)(SDL_Window*, Uint32);
    Uint32 (*GetWindowID)(SDL_Window*);
    void (*GetWindowSize)(SDL_Window*, int*, int*);
    Uint32 (*GetMouseState)(int*,int*);
    SDL_Renderer* (*CreateRenderer)(SDL_Window*, int, Uint32);
    void (*DestroyRenderer)(SDL_Renderer*);
    SDL_Texture* (*CreateTexture)(SDL_Renderer*, Uint32, int, int, int);
    void (*DestroyTexture)(SDL_Texture*);
    int (*UpdateTexture)(SDL_Texture*, const SDL_Rect*, const void*, int);
    int (*SetTextureBlendMode)(SDL_Texture*, int);
    int (*SetRenderDrawColor)(SDL_Renderer*, Uint8, Uint8, Uint8, Uint8);
    int (*SetRenderDrawBlendMode)(SDL_Renderer*, int);
    int (*RenderClear)(SDL_Renderer*);
    int (*RenderCopy)(SDL_Renderer*, SDL_Texture*, const SDL_Rect*, const SDL_Rect*);
    int (*RenderFillRect)(SDL_Renderer*, const SDL_Rect*);
    int (*RenderDrawRect)(SDL_Renderer*, const SDL_Rect*);
    int (*RenderDrawLine)(SDL_Renderer*, int, int, int, int);
    int (*RenderReadPixels)(SDL_Renderer*, const SDL_Rect*, Uint32, void*, int);
    void (*RenderPresent)(SDL_Renderer*);
    int (*GetRendererOutputSize)(SDL_Renderer*, int*, int*);
    int (*PollEvent)(SDL_Event*);
    const Uint8* (*GetKeyboardState)(int*);
    void (*Delay)(Uint32);
    Uint64 (*GetPerformanceCounter)();
    Uint64 (*GetPerformanceFrequency)();
    Uint32 (*GetTicks)();
    void (*Free)(void*);
    SDL_AudioDeviceID (*OpenAudioDevice)(const char*, int, const SDL_AudioSpec*, SDL_AudioSpec*, int);
    void (*CloseAudioDevice)(SDL_AudioDeviceID);
    void (*PauseAudioDevice)(SDL_AudioDeviceID, int);
    int (*QueueAudio)(SDL_AudioDeviceID, const void*, Uint32);
    Uint32 (*GetQueuedAudioSize)(SDL_AudioDeviceID);
    void (*ClearQueuedAudio)(SDL_AudioDeviceID);
    int (*NumJoysticks)();
    int (*IsGameController)(int);
    const char* (*JoystickNameForIndex)(int);
    SDL_Joystick* (*JoystickOpen)(int);
    void (*JoystickClose)(SDL_Joystick*);
    SDL_JoystickID (*JoystickInstanceID)(SDL_Joystick*);
    SDL_JoystickGUID (*JoystickGetGUID)(SDL_Joystick*);
    void (*JoystickGetGUIDString)(SDL_JoystickGUID, char*, int);
    int (*JoystickNumAxes)(SDL_Joystick*);
    int (*JoystickNumButtons)(SDL_Joystick*);
    int (*JoystickNumHats)(SDL_Joystick*);
    Sint16 (*JoystickGetAxis)(SDL_Joystick*, int);
    Uint8 (*JoystickGetButton)(SDL_Joystick*, int);
    Uint8 (*JoystickGetHat)(SDL_Joystick*, int);
    SDL_GameController* (*GameControllerOpen)(int);
    void (*GameControllerClose)(SDL_GameController*);
    const char* (*GameControllerName)(SDL_GameController*);
    SDL_Joystick* (*GameControllerGetJoystick)(SDL_GameController*);
    Uint8 (*GameControllerGetButton)(SDL_GameController*, int);
    Sint16 (*GameControllerGetAxis)(SDL_GameController*, int);
    int (*GameControllerAddMapping)(const char*);
    int (*SetThreadPriority)(int);

    SDLApi() : library(NULL) { clearPointers(); }
    ~SDLApi() { if (library) dlclose(library); }

    void clearPointers() {
        Init = NULL; Quit = NULL; GetError = NULL; SetHint = NULL;
        CreateWindow = NULL; DestroyWindow = NULL; SetWindowTitle = NULL;
        SetWindowIcon = NULL; CreateRGBSurfaceFrom = NULL; FreeSurface = NULL;
        SetWindowMinimumSize = NULL; SetWindowFullscreen = NULL;
        GetWindowID = NULL; GetWindowSize = NULL; GetMouseState = NULL;
        CreateRenderer = NULL; DestroyRenderer = NULL; CreateTexture = NULL;
        DestroyTexture = NULL; UpdateTexture = NULL; SetTextureBlendMode = NULL; SetRenderDrawColor = NULL;
        SetRenderDrawBlendMode = NULL; RenderClear = NULL; RenderCopy = NULL;
        RenderFillRect = NULL; RenderDrawRect = NULL; RenderDrawLine = NULL; RenderReadPixels = NULL;
        RenderPresent = NULL; GetRendererOutputSize = NULL; PollEvent = NULL;
        GetKeyboardState = NULL; Delay = NULL; GetPerformanceCounter = NULL;
        GetPerformanceFrequency = NULL; GetTicks = NULL; Free = NULL; SetThreadPriority = NULL;
        OpenAudioDevice = NULL; CloseAudioDevice = NULL; PauseAudioDevice = NULL;
        QueueAudio = NULL; GetQueuedAudioSize = NULL; ClearQueuedAudio = NULL;
        NumJoysticks = NULL; IsGameController = NULL; GameControllerOpen = NULL;
        JoystickNameForIndex = NULL; JoystickOpen = NULL; JoystickClose = NULL;
        JoystickInstanceID = NULL; JoystickGetGUID = NULL; JoystickGetGUIDString = NULL;
        JoystickNumAxes = NULL; JoystickNumButtons = NULL; JoystickNumHats = NULL;
        JoystickGetAxis = NULL; JoystickGetButton = NULL; JoystickGetHat = NULL;
        GameControllerClose = NULL; GameControllerName = NULL; GameControllerGetJoystick = NULL;
        GameControllerGetButton = NULL; GameControllerGetAxis = NULL;
        GameControllerAddMapping = NULL;
    }

    template<typename T> bool symbol(T& target, const char* name) {
        target = reinterpret_cast<T>(dlsym(library, name));
        if (!target) {
            std::cerr << "Missing SDL2 symbol: " << name << "\n";
            return false;
        }
        return true;
    }

    bool load() {
        const char* names[] = { "libSDL2-2.0.so.0", "libSDL2.so" };
        for (size_t i = 0; i < sizeof(names) / sizeof(names[0]) && !library; ++i)
            library = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
        if (!library) return false;
#define LOAD_SDL(name) if (!symbol(name, "SDL_" #name)) return false
        LOAD_SDL(Init); LOAD_SDL(Quit); LOAD_SDL(GetError); LOAD_SDL(SetHint);
        LOAD_SDL(CreateWindow); LOAD_SDL(DestroyWindow); LOAD_SDL(SetWindowTitle);
        SetWindowIcon = reinterpret_cast<void (*)(SDL_Window*, void*)>(dlsym(library, "SDL_SetWindowIcon"));
        CreateRGBSurfaceFrom = reinterpret_cast<void* (*)(void*, int, int, int, int, Uint32, Uint32, Uint32, Uint32)>(dlsym(library, "SDL_CreateRGBSurfaceFrom"));
        FreeSurface = reinterpret_cast<void (*)(void*)>(dlsym(library, "SDL_FreeSurface"));
        LOAD_SDL(SetWindowMinimumSize); LOAD_SDL(SetWindowFullscreen);
        LOAD_SDL(GetWindowID); LOAD_SDL(GetWindowSize); LOAD_SDL(GetMouseState);
        LOAD_SDL(CreateRenderer); LOAD_SDL(DestroyRenderer); LOAD_SDL(CreateTexture);
        LOAD_SDL(DestroyTexture); LOAD_SDL(UpdateTexture); LOAD_SDL(SetTextureBlendMode); LOAD_SDL(SetRenderDrawColor);
        LOAD_SDL(SetRenderDrawBlendMode); LOAD_SDL(RenderClear); LOAD_SDL(RenderCopy);
        LOAD_SDL(RenderFillRect); LOAD_SDL(RenderDrawRect); LOAD_SDL(RenderDrawLine);
        LOAD_SDL(RenderReadPixels);
        LOAD_SDL(RenderPresent); LOAD_SDL(GetRendererOutputSize); LOAD_SDL(PollEvent);
        LOAD_SDL(GetKeyboardState); LOAD_SDL(Delay); LOAD_SDL(GetPerformanceCounter);
        LOAD_SDL(GetPerformanceFrequency); LOAD_SDL(GetTicks);
        if (!symbol(Free, "SDL_free")) return false;
        LOAD_SDL(OpenAudioDevice); LOAD_SDL(CloseAudioDevice); LOAD_SDL(PauseAudioDevice);
        LOAD_SDL(QueueAudio); LOAD_SDL(GetQueuedAudioSize); LOAD_SDL(ClearQueuedAudio);
        LOAD_SDL(NumJoysticks); LOAD_SDL(IsGameController); LOAD_SDL(GameControllerOpen);
        LOAD_SDL(JoystickNameForIndex); LOAD_SDL(JoystickOpen); LOAD_SDL(JoystickClose);
        LOAD_SDL(JoystickInstanceID); LOAD_SDL(JoystickGetGUID); LOAD_SDL(JoystickGetGUIDString);
        LOAD_SDL(JoystickNumAxes); LOAD_SDL(JoystickNumButtons); LOAD_SDL(JoystickNumHats);
        LOAD_SDL(JoystickGetAxis); LOAD_SDL(JoystickGetButton); LOAD_SDL(JoystickGetHat);
        LOAD_SDL(GameControllerClose); LOAD_SDL(GameControllerName); LOAD_SDL(GameControllerGetJoystick);
        LOAD_SDL(GameControllerGetButton); LOAD_SDL(GameControllerGetAxis);
        GameControllerAddMapping = reinterpret_cast<int (*)(const char*)>(dlsym(library, "SDL_GameControllerAddMapping"));
        SetThreadPriority = reinterpret_cast<int (*)(int)>(dlsym(library, "SDL_SetThreadPriority"));
#undef LOAD_SDL
        return true;
    }
};

class App;


bool makeDir(const std::string& path) {
    if (::mkdir(path.c_str(), 0755) == 0) return true;
    return errno == EEXIST;
}

bool fileExists(const std::string& path) {
    struct stat st;
    return ::stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

bool dirExists(const std::string& path) {
    struct stat st;
    return ::stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::string baseName(const std::string& path) {
    size_t p = path.find_last_of("/\\");
    return p == std::string::npos ? path : path.substr(p + 1);
}

std::string stemName(const std::string& path) {
    std::string name = baseName(path);
    size_t dot = name.find_last_of('.');
    if (dot != std::string::npos) name.resize(dot);
    return name.empty() ? std::string("Unknown") : name;
}

std::string lowerText(std::string value) {
    for (size_t i = 0; i < value.size(); ++i)
        value[i] = char(std::tolower(static_cast<unsigned char>(value[i])));
    return value;
}

bool hasExtension(const std::string& path, const char* extension) {
    std::string a = lowerText(path);
    std::string b = lowerText(extension ? extension : "");
    return a.size() >= b.size() && a.compare(a.size() - b.size(), b.size(), b) == 0;
}

std::vector<unsigned char> readBinary(const std::string& path) {
    std::ifstream in(path.c_str(), std::ios::binary);
    if (!in) return std::vector<unsigned char>();
    in.seekg(0, std::ios::end);
    std::streamoff length = in.tellg();
    in.seekg(0, std::ios::beg);
    if (length <= 0) return std::vector<unsigned char>();
    std::vector<unsigned char> data(static_cast<size_t>(length));
    in.read(reinterpret_cast<char*>(&data[0]), length);
    if (!in) data.clear();
    return data;
}

bool writeBinary(const std::string& path, const std::vector<unsigned char>& data) {
    std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!out) return false;
    if (!data.empty()) out.write(reinterpret_cast<const char*>(&data[0]), data.size());
    return out.good();
}

struct PreparedRomPath {
    std::string corePath;
    std::string temporaryDirectory;
    std::string displayBase;
    std::string notice;
};

std::string safeTemporaryRomName(const std::string& entryName) {
    std::string name = baseName(entryName);
    std::string safe;
    for (size_t i = 0; i < name.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(name[i]);
        safe += (std::isalnum(c) || c == '.' || c == '_' || c == '-') ? char(c) : '_';
    }
    if (safe.empty() || !(hasExtension(safe, ".nes") || hasExtension(safe, ".unf") || hasExtension(safe, ".unif") || hasExtension(safe, ".fds") || hasExtension(safe, ".qd") || (hasExtension(safe, ".nsf") || hasExtension(safe,".nsfe") || hasExtension(safe,".nsf2"))))
        safe = "archive_rom.nes";
    return safe;
}

void cleanupPreparedRom(PreparedRomPath& prepared) {
    if (!prepared.temporaryDirectory.empty()) {
        if (!prepared.corePath.empty()) ::unlink(prepared.corePath.c_str());
        ::rmdir(prepared.temporaryDirectory.c_str());
    }
    prepared = PreparedRomPath();
}

bool prepareRomPath(const std::string& inputPath, PreparedRomPath& prepared, std::string& errorText, bool nsfOnly=false) {
    prepared = PreparedRomPath();
    errorText.clear();
    if (!hasExtension(inputPath, ".zip")) {
        if(nsfOnly && !(hasExtension(inputPath,".nsf") || hasExtension(inputPath,".nsfe") || hasExtension(inputPath,".nsf2"))){errorText="Select an NSF file or ZIP archive.";return false;}
        prepared.corePath = inputPath;
        prepared.displayBase = stemName(inputPath);
        return true;
    }

    ZipRomLoadResult zip;
    if (!loadNesRomFromZip(inputPath, zip, errorText,nsfOnly)) return false;
    const std::string cache = ciphernes_runtime_directory() + "/cache/roms";
    if (!ciphernes_ensure_directory_tree(cache)) {
        errorText = "Could not create the user-data ROM cache.";
        return false;
    }
    const std::string pattern = cache + "/ciphernes-rom-XXXXXX";
    std::vector<char> directoryTemplate(pattern.begin(), pattern.end());
    directoryTemplate.push_back('\0');
    char* directory = ::mkdtemp(directoryTemplate.data());
    if (!directory) {
        errorText = "Could not create a secure temporary ROM directory.";
        return false;
    }
    prepared.temporaryDirectory = directory;
    prepared.corePath = prepared.temporaryDirectory + "/" + safeTemporaryRomName(zip.entryName);
    prepared.displayBase = stemName(zip.entryName);
    prepared.notice = zip.notice;
    if (!writeBinary(prepared.corePath, zip.romData)) {
        errorText = "Could not materialize the ROM selected from the ZIP archive.";
        cleanupPreparedRom(prepared);
        return false;
    }
    return true;
}

bool writeTextFile(const std::string& path, const std::string& text) {
    std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    return out.good();
}

std::string xmlEscape(const std::string& value) {
    std::string out;
    for (size_t i = 0; i < value.size(); ++i) {
        switch (value[i]) {
            case '&': out += "&amp;"; break; case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break; case '"': out += "&quot;"; break;
            default: out += value[i]; break;
        }
    }
    return out;
}

std::string xmlTag(const std::string& text, const std::string& tag, size_t start = 0) {
    std::string open = "<" + tag + ">", close = "</" + tag + ">";
    size_t a = text.find(open, start); if (a == std::string::npos) return std::string();
    a += open.size(); size_t b = text.find(close, a); if (b == std::string::npos) return std::string();
    return text.substr(a, b - a);
}

void appendU32LE(std::vector<unsigned char>& out, uint32_t v) {
    out.push_back(static_cast<unsigned char>(v));
    out.push_back(static_cast<unsigned char>(v >> 8));
    out.push_back(static_cast<unsigned char>(v >> 16));
    out.push_back(static_cast<unsigned char>(v >> 24));
}

void appendU64LE(std::vector<unsigned char>& out, uint64_t v) {
    for (int shift = 0; shift < 64; shift += 8)
        out.push_back(static_cast<unsigned char>(v >> shift));
}

uint64_t readU64LE(const unsigned char* p) {
    uint64_t value = 0;
    for (int shift = 0; shift < 64; shift += 8)
        value |= uint64_t(p[shift / 8]) << shift;
    return value;
}

void appendU32BE(std::vector<unsigned char>& out, uint32_t v) {
    out.push_back(static_cast<unsigned char>(v >> 24));
    out.push_back(static_cast<unsigned char>(v >> 16));
    out.push_back(static_cast<unsigned char>(v >> 8));
    out.push_back(static_cast<unsigned char>(v));
}

uint32_t readU32LE(const unsigned char* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

uint32_t readU32BE(const unsigned char* p) {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

uint32_t crc32(const void* bytes, size_t size) {
    const unsigned char* p = static_cast<const unsigned char*>(bytes);
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < size; ++i) {
        crc ^= p[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

uint32_t adler32(const std::vector<unsigned char>& data) {
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < data.size(); ++i) {
        a = (a + data[i]) % 65521u;
        b = (b + a) % 65521u;
    }
    return (b << 16) | a;
}

void pngChunk(std::vector<unsigned char>& png, const char type[4], const std::vector<unsigned char>& payload) {
    appendU32BE(png, static_cast<uint32_t>(payload.size()));
    size_t crcStart = png.size();
    png.insert(png.end(), type, type + 4);
    png.insert(png.end(), payload.begin(), payload.end());
    uint32_t sum = crc32(&png[crcStart], 4 + payload.size());
    appendU32BE(png, sum);
}

bool writePng(const std::string& path, const uint32_t* argb, int width, int height) {
    if (!argb || width <= 0 || height <= 0) return false;
    std::vector<unsigned char> raw;
    raw.reserve(static_cast<size_t>(height) * (1u + static_cast<size_t>(width) * 3u));
    for (int y = 0; y < height; ++y) {
        raw.push_back(0);
        for (int x = 0; x < width; ++x) {
            uint32_t c = argb[y * width + x];
            raw.push_back(static_cast<unsigned char>(c >> 16));
            raw.push_back(static_cast<unsigned char>(c >> 8));
            raw.push_back(static_cast<unsigned char>(c));
        }
    }

    std::vector<unsigned char> z;
    z.push_back(0x78); z.push_back(0x01);
    size_t pos = 0;
    while (pos < raw.size()) {
        size_t amount = std::min<size_t>(65535, raw.size() - pos);
        bool finalBlock = pos + amount == raw.size();
        z.push_back(finalBlock ? 1 : 0);
        uint16_t len = static_cast<uint16_t>(amount);
        uint16_t nlen = static_cast<uint16_t>(~len);
        z.push_back(static_cast<unsigned char>(len)); z.push_back(static_cast<unsigned char>(len >> 8));
        z.push_back(static_cast<unsigned char>(nlen)); z.push_back(static_cast<unsigned char>(nlen >> 8));
        z.insert(z.end(), raw.begin() + pos, raw.begin() + pos + amount);
        pos += amount;
    }
    appendU32BE(z, adler32(raw));

    std::vector<unsigned char> png;
    const unsigned char signature[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
    png.insert(png.end(), signature, signature + 8);
    std::vector<unsigned char> ihdr;
    appendU32BE(ihdr, static_cast<uint32_t>(width));
    appendU32BE(ihdr, static_cast<uint32_t>(height));
    ihdr.push_back(8); ihdr.push_back(2); ihdr.push_back(0); ihdr.push_back(0); ihdr.push_back(0);
    pngChunk(png, "IHDR", ihdr);
    pngChunk(png, "IDAT", z);
    pngChunk(png, "IEND", std::vector<unsigned char>());
    return writeBinary(path, png);
}

struct AviIndexEntry { char id[4]; uint32_t flags, offset, size; };

class AviWriter {
public:
    AviWriter() : width(0), height(0), fps(60), sampleRate(44100), frameCount(0), audioSamples(0),
        riffSizePos(0), hdrlSizePos(0), moviListSizePos(0), moviStart(0), avihFramesPos(0),
        strhVidLenPos(0), strhAudLenPos(0), openFlag(false) {}
    ~AviWriter() { close(); }

    bool open(const std::string& path, int w, int h, int f, int rate) {
        close(); width = w; height = h; fps = f; sampleRate = rate;
        frameCount = audioSamples = 0; index.clear();
        out.open(path.c_str(), std::ios::binary | std::ios::trunc);
        if (!out) return false;
        writeHeaders(); openFlag = true; return true;
    }
    bool isOpen() const { return openFlag; }
    void addFrame(const uint32_t* pixels) {
        if (!openFlag || !pixels) return;
        std::vector<unsigned char> frame(static_cast<size_t>(width) * height * 4u);
        for (int y = 0; y < height; ++y)
            std::memcpy(&frame[static_cast<size_t>(y) * width * 4u], pixels + (height - 1 - y) * width, static_cast<size_t>(width) * 4u);
        long start = tell(); fourcc("00db"); u32(frame.size());
        out.write(reinterpret_cast<const char*>(&frame[0]), frame.size()); pad();
        addIndex("00db", 0x10, static_cast<uint32_t>(start - moviStart), frame.size()); ++frameCount;
    }
    void addAudio(const int16_t* pcm, int count) {
        if (!openFlag || !pcm || count <= 0) return;
        uint32_t bytes = static_cast<uint32_t>(count * 2);
        long start = tell(); fourcc("01wb"); u32(bytes);
        out.write(reinterpret_cast<const char*>(pcm), bytes); pad();
        addIndex("01wb", 0, static_cast<uint32_t>(start - moviStart), bytes); audioSamples += count;
    }
    void close() {
        if (!openFlag) { if (out.is_open()) out.close(); return; }
        long afterMovi = tell(); seek(moviListSizePos); u32(afterMovi - moviListSizePos - 4); seek(afterMovi);
        fourcc("idx1"); u32(index.size() * 16u);
        for (size_t i = 0; i < index.size(); ++i) {
            out.write(index[i].id, 4); u32(index[i].flags); u32(index[i].offset); u32(index[i].size);
        }
        long end = tell(); seek(avihFramesPos); u32(frameCount); seek(strhVidLenPos); u32(frameCount);
        seek(strhAudLenPos); u32(audioSamples); seek(riffSizePos); u32(end - 8); seek(end);
        out.close(); openFlag = false;
    }
private:
    int width, height, fps, sampleRate, frameCount, audioSamples;
    std::ofstream out; std::vector<AviIndexEntry> index;
    long riffSizePos, hdrlSizePos, moviListSizePos, moviStart, avihFramesPos, strhVidLenPos, strhAudLenPos;
    bool openFlag;
    long tell() { return static_cast<long>(out.tellp()); }
    void seek(long p) { out.seekp(p, std::ios::beg); }
    void fourcc(const char* s) { out.write(s, 4); }
    void u16(uint16_t v) { char b[2] = { char(v), char(v >> 8) }; out.write(b, 2); }
    void u32(uint32_t v) { char b[4] = { char(v), char(v >> 8), char(v >> 16), char(v >> 24) }; out.write(b, 4); }
    void s32(int32_t v) { u32(static_cast<uint32_t>(v)); }
    void pad() { if (tell() & 1) { char z = 0; out.write(&z, 1); } }
    void addIndex(const char* id, uint32_t flags, uint32_t offset, uint32_t size) {
        AviIndexEntry e; std::memcpy(e.id, id, 4); e.flags = flags; e.offset = offset; e.size = size; index.push_back(e);
    }
    void writeHeaders() {
        fourcc("RIFF"); riffSizePos = tell(); u32(0); fourcc("AVI ");
        fourcc("LIST"); hdrlSizePos = tell(); u32(0); fourcc("hdrl");
        fourcc("avih"); u32(56); u32(1000000 / fps); u32(width * height * 4 * fps); u32(0); u32(0x10);
        avihFramesPos = tell(); u32(0); u32(0); u32(2); u32(width * height * 4); u32(width); u32(height);
        u32(0); u32(0); u32(0); u32(0);
        fourcc("LIST"); long vidSize = tell(); u32(0); fourcc("strl"); fourcc("strh"); u32(56);
        fourcc("vids"); fourcc("DIB "); u32(0); u16(0); u16(0); u32(0); u32(1); u32(fps); u32(0);
        strhVidLenPos = tell(); u32(0); u32(width * height * 4); u32(0xFFFFFFFFu); u32(0);
        u16(0); u16(0); u16(width); u16(height); fourcc("strf"); u32(40); u32(40); s32(width); s32(height);
        u16(1); u16(32); u32(0); u32(width * height * 4); s32(0); s32(0); u32(0); u32(0);
        long afterVid = tell(); seek(vidSize); u32(afterVid - vidSize - 4); seek(afterVid);
        fourcc("LIST"); long audSize = tell(); u32(0); fourcc("strl"); fourcc("strh"); u32(56);
        fourcc("auds"); u32(0); u32(0); u16(0); u16(0); u32(0); u32(1); u32(sampleRate); u32(0);
        strhAudLenPos = tell(); u32(0); u32(2048); u32(0xFFFFFFFFu); u32(2);
        u16(0); u16(0); u16(0); u16(0); fourcc("strf"); u32(16); u16(1); u16(1); u32(sampleRate);
        u32(sampleRate * 2); u16(2); u16(16); long afterAud = tell(); seek(audSize); u32(afterAud - audSize - 4); seek(afterAud);
        long afterHdrl = tell(); seek(hdrlSizePos); u32(afterHdrl - hdrlSizePos - 4); seek(afterHdrl);
        fourcc("LIST"); moviListSizePos = tell(); u32(0); fourcc("movi"); moviStart = tell();
    }
};

const uint8_t FONT_DIGITS[10][7] = {
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
    {31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
const uint8_t FONT_LETTERS[26][7] = {
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
};

const uint8_t* glyph(char c) {
    static const uint8_t blank[7] = {0,0,0,0,0,0,0};
    static const uint8_t dash[7] = {0,0,0,31,0,0,0};
    static const uint8_t colon[7] = {0,4,4,0,4,4,0};
    static const uint8_t dot[7] = {0,0,0,0,0,4,4};
    static const uint8_t slash[7] = {1,2,2,4,8,8,16};
    static const uint8_t lt[7] = {2,4,8,16,8,4,2};
    static const uint8_t gt[7] = {8,4,2,1,2,4,8};
    static const uint8_t plus[7] = {0,4,4,31,4,4,0};
    static const uint8_t bang[7] = {4,4,4,4,4,0,4};
    static const uint8_t question[7] = {14,17,1,2,4,0,4};
    static const uint8_t lparen[7] = {2,4,8,8,8,4,2};
    static const uint8_t rparen[7] = {8,4,2,2,2,4,8};
    static const uint8_t equals[7] = {0,0,31,0,31,0,0};
    static const uint8_t percent[7] = {17,2,4,8,17,0,0};
    static const uint8_t underscore[7] = {0,0,0,0,0,0,31};
    static const uint8_t quote[7] = {4,4,0,0,0,0,0};
    static const uint8_t lbracket[7] = {14,8,8,8,8,8,14};
    static const uint8_t rbracket[7] = {14,2,2,2,2,2,14};
    static const uint8_t comma[7] = {0,0,0,0,0,4,8};
    static const uint8_t ampersand[7] = {12,18,20,8,21,18,13};
    c = char(std::toupper(static_cast<unsigned char>(c)));
    if (c >= 'A' && c <= 'Z') return FONT_LETTERS[c - 'A'];
    if (c >= '0' && c <= '9') return FONT_DIGITS[c - '0'];
    switch (c) { case '-': return dash; case ':': return colon; case '.': return dot; case '/': return slash;
        case '<': return lt; case '>': return gt; case '+': return plus; case '!': return bang; case '?': return question;
        case '(': return lparen; case ')': return rparen; case '=': return equals; case '%': return percent;
        case '_': return underscore; case '\'': return quote; case '[': return lbracket; case ']': return rbracket; case ',': return comma; case '&': return ampersand; }
    return blank;
}

int textWidth(const std::string& text, int scale = 2) { return static_cast<int>(text.size()) * 6 * scale; }

bool pointInRect(int x, int y, const SDL_Rect& r) {
    return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
}

std::string scancodeName(SDL_Scancode key) {
    if(key>=89&&key<=97)return "KP"+std::to_string(key-88);
    if(key==84)return "KP/";if(key==85)return "KP*";if(key==86)return "KP-";if(key==87)return "KP+";if(key==88)return "KP Enter";if(key==98)return "KP0";if(key==99)return "KP.";
    if (key >= SDL_SCANCODE_A && key <= SDL_SCANCODE_Z) return std::string(1, char('A' + key - SDL_SCANCODE_A));
    if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_9) return std::string(1, char('1' + key - SDL_SCANCODE_1));
    switch (key) {
        case SDL_SCANCODE_0: return "0"; case SDL_SCANCODE_UP: return "UpArrow"; case SDL_SCANCODE_DOWN: return "DownArrow";
        case SDL_SCANCODE_LEFT: return "LeftArrow"; case SDL_SCANCODE_RIGHT: return "RightArrow";
        case SDL_SCANCODE_RETURN: return "Enter"; case SDL_SCANCODE_BACKSPACE: return "Back";
        case SDL_SCANCODE_SPACE: return "Space"; case SDL_SCANCODE_MINUS: return "Minus"; case SDL_SCANCODE_EQUALS: return "Equals";
        case SDL_SCANCODE_F1: return "F1"; case SDL_SCANCODE_F2: return "F2"; case SDL_SCANCODE_F3: return "F3";
        case SDL_SCANCODE_F4: return "F4"; case SDL_SCANCODE_F5: return "F5"; case SDL_SCANCODE_F6: return "F6";
        case SDL_SCANCODE_F7: return "F7"; case SDL_SCANCODE_F8: return "F8"; case SDL_SCANCODE_F9: return "F9";
        case SDL_SCANCODE_F10: return "F10"; case SDL_SCANCODE_F11: return "F11"; case SDL_SCANCODE_F12: return "F12";
        default: return "Unassigned";
    }
}

std::string controllerButtonName(int button) {
    switch(button){case SDL_CONTROLLER_BUTTON_A:return"PAD A";case SDL_CONTROLLER_BUTTON_B:return"PAD B";case SDL_CONTROLLER_BUTTON_X:return"PAD X";case SDL_CONTROLLER_BUTTON_Y:return"PAD Y";
        case SDL_CONTROLLER_BUTTON_BACK:return"PAD BACK";case SDL_CONTROLLER_BUTTON_GUIDE:return"PAD GUIDE";case SDL_CONTROLLER_BUTTON_START:return"PAD START";
        case SDL_CONTROLLER_BUTTON_LEFTSTICK:return"PAD L3";case SDL_CONTROLLER_BUTTON_RIGHTSTICK:return"PAD R3";
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:return"PAD LB";case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:return"PAD RB";
        case SDL_CONTROLLER_BUTTON_DPAD_UP:return"PAD UP";case SDL_CONTROLLER_BUTTON_DPAD_DOWN:return"PAD DOWN";case SDL_CONTROLLER_BUTTON_DPAD_LEFT:return"PAD LEFT";case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:return"PAD RIGHT";
        case SDL_CONTROLLER_BUTTON_MISC1:return"PAD MISC";case SDL_CONTROLLER_BUTTON_PADDLE1:return"PAD P1";case SDL_CONTROLLER_BUTTON_PADDLE2:return"PAD P2";
        case SDL_CONTROLLER_BUTTON_PADDLE3:return"PAD P3";case SDL_CONTROLLER_BUTTON_PADDLE4:return"PAD P4";case SDL_CONTROLLER_BUTTON_TOUCHPAD:return"PAD TOUCH";
        default:return button<0?"NONE":"PAD BUTTON "+std::to_string(button);}
}

std::string controllerAxisName(int axis) {
    switch (axis) {
        case SDL_CONTROLLER_AXIS_LEFTX: return "LEFT X";
        case SDL_CONTROLLER_AXIS_LEFTY: return "LEFT Y";
        case SDL_CONTROLLER_AXIS_RIGHTX: return "RIGHT X";
        case SDL_CONTROLLER_AXIS_RIGHTY: return "RIGHT Y";
        case SDL_CONTROLLER_AXIS_TRIGGERLEFT: return "LEFT TRIGGER";
        case SDL_CONTROLLER_AXIS_TRIGGERRIGHT: return "RIGHT TRIGGER";
        default: return "AXIS " + std::to_string(axis);
    }
}

std::string padBindingName(const PadBinding& binding) {
    if (binding.kind == PAD_BIND_NONE) return "NONE";
    if (binding.kind == PAD_BIND_STANDARD_DIRECTION) {
        const char* names[4] = { "DPAD/LSTICK UP", "DPAD/LSTICK DOWN", "DPAD/LSTICK LEFT", "DPAD/LSTICK RIGHT" };
        return binding.control >= 0 && binding.control < 4 ? names[binding.control] : "DPAD/LSTICK";
    }
    if (binding.kind == PAD_BIND_GAMEPAD_BUTTON) return controllerButtonName(binding.control);
    if (binding.kind == PAD_BIND_GAMEPAD_AXIS) return "PAD " + controllerAxisName(binding.control) + (binding.direction < 0 ? " -" : " +");
    if (binding.kind == PAD_BIND_JOYSTICK_BUTTON) return "JOY BUTTON " + std::to_string(binding.control + 1);
    if (binding.kind == PAD_BIND_JOYSTICK_AXIS) return "JOY AXIS " + std::to_string(binding.control) + (binding.direction < 0 ? " -" : " +");
    if (binding.kind == PAD_BIND_JOYSTICK_HAT) {
        std::string dir = binding.direction == SDL_HAT_UP ? "UP" : binding.direction == SDL_HAT_DOWN ? "DOWN" :
            binding.direction == SDL_HAT_LEFT ? "LEFT" : binding.direction == SDL_HAT_RIGHT ? "RIGHT" : std::to_string(binding.direction);
        return "JOY HAT " + std::to_string(binding.control) + " " + dir;
    }
    return "NONE";
}

std::string padBindingToken(const PadBinding& binding) {
    if (binding.kind == PAD_BIND_STANDARD_DIRECTION) return "SDLDirection" + std::to_string(binding.control);
    if (binding.kind == PAD_BIND_GAMEPAD_BUTTON) return "SDLButton" + std::to_string(binding.control);
    if (binding.kind == PAD_BIND_GAMEPAD_AXIS) return "SDLAxis" + std::to_string(binding.control) + (binding.direction < 0 ? "-" : "+");
    if (binding.kind == PAD_BIND_JOYSTICK_BUTTON) return "JoyButton" + std::to_string(binding.control);
    if (binding.kind == PAD_BIND_JOYSTICK_AXIS) return "JoyAxis" + std::to_string(binding.control) + (binding.direction < 0 ? "-" : "+");
    if (binding.kind == PAD_BIND_JOYSTICK_HAT) return "JoyHat" + std::to_string(binding.control) + ":" + std::to_string(binding.direction);
    return "NONE";
}

PadBinding parsePadBinding(const std::string& token) {
    if (token.empty() || token == "NONE" || token == "Unassigned") return PadBinding();
    if (token.find("SDLDirection") == 0) return PadBinding(PAD_BIND_STANDARD_DIRECTION, std::atoi(token.c_str() + 12), 0);
    if (token.find("SDLButton") == 0) { int button = std::atoi(token.c_str() + 9); return button < 0 ? PadBinding() : PadBinding(PAD_BIND_GAMEPAD_BUTTON, button, 0); }
    if (token.find("SDLAxis") == 0) {
        const char* p = token.c_str() + 7; int axis = std::atoi(p); char last = token.empty() ? '+' : token[token.size() - 1];
        return PadBinding(PAD_BIND_GAMEPAD_AXIS, axis, last == '-' ? -1 : 1);
    }
    if (token.find("JoyButton") == 0) { int button = std::atoi(token.c_str() + 9); return button < 0 ? PadBinding() : PadBinding(PAD_BIND_JOYSTICK_BUTTON, button, 0); }
    if (token.find("JoyAxis") == 0) {
        const char* p = token.c_str() + 7; int axis = std::atoi(p); char last = token.empty() ? '+' : token[token.size() - 1];
        return PadBinding(PAD_BIND_JOYSTICK_AXIS, axis, last == '-' ? -1 : 1);
    }
    if (token.find("JoyHat") == 0) {
        size_t colon = token.find(':');
        if (colon != std::string::npos) return PadBinding(PAD_BIND_JOYSTICK_HAT, std::atoi(token.substr(6, colon - 6).c_str()), std::atoi(token.substr(colon + 1).c_str()));
    }
    return PadBinding();
}

SDL_Scancode parseScancode(const std::string& value) {
    if(value.size()==3&&value.substr(0,2)=="KP"&&value[2]>='1'&&value[2]<='9')return 88+value[2]-'0';
    if(value=="KP/")return 84;if(value=="KP*")return 85;if(value=="KP-")return 86;if(value=="KP+")return 87;if(value=="KP Enter")return 88;if(value=="KP0")return 98;if(value=="KP.")return 99;
    if (value.size() == 1 && value[0] >= 'A' && value[0] <= 'Z') return SDL_SCANCODE_A + value[0] - 'A';
    if(value.size()==1&&value[0]>='1'&&value[0]<='9')return SDL_SCANCODE_1+value[0]-'1';if(value=="0")return SDL_SCANCODE_0;
    if (value == "UpArrow") return SDL_SCANCODE_UP; if (value == "DownArrow") return SDL_SCANCODE_DOWN;
    if (value == "LeftArrow") return SDL_SCANCODE_LEFT; if (value == "RightArrow") return SDL_SCANCODE_RIGHT;
    if (value == "Enter") return SDL_SCANCODE_RETURN; if (value == "Back" || value == "Backspace") return SDL_SCANCODE_BACKSPACE;
    if (value == "Space") return SDL_SCANCODE_SPACE; if (value == "Minus") return SDL_SCANCODE_MINUS;
    if (value == "Equals") return SDL_SCANCODE_EQUALS;
    if(value.size()>=2&&value[0]=='F'){int n=std::atoi(value.c_str()+1);if(n>=1&&n<=12)return SDL_SCANCODE_F1+n-1;}
    return SDL_SCANCODE_UNKNOWN;
}

char scancodeCharacter(SDL_Scancode key, bool shift) {
    if (key >= SDL_SCANCODE_A && key <= SDL_SCANCODE_Z) return char((shift ? 'A' : 'a') + key - SDL_SCANCODE_A);
    if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_9) return char('1' + key - SDL_SCANCODE_1);
    if (key == SDL_SCANCODE_0) return '0'; if (key == SDL_SCANCODE_SPACE) return ' ';
    if (key == SDL_SCANCODE_MINUS) return shift ? '_' : '-'; if (key == SDL_SCANCODE_EQUALS) return shift ? '+' : '=';
    return 0;
}

void drawBitmapText(SDLApi& sdl, SDL_Renderer* renderer, int x, int y, const std::string& text, int scale,
              Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255) {
    sdl.SetRenderDrawColor(renderer, red, green, blue, alpha);
    int cursor = x;
    for (size_t i = 0; i < text.size(); ++i) {
        const uint8_t* rows = glyph(text[i]);
        for (int row = 0; row < 7; ++row) for (int col = 0; col < 5; ++col) {
            if (rows[row] & (1u << (4 - col))) {
                SDL_Rect r = { cursor + col * scale, y + row * scale, scale, scale };
                sdl.RenderFillRect(renderer, &r);
            }
        }
        cursor += 6 * scale;
    }
}

void drawText(SDLApi& sdl, SDL_Renderer* renderer, int x, int y, const std::string& text, int scale,
              Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255) {
    auto c=desktop::ink(red,green,blue);
    if(!desktop::textCache.draw(sdl,renderer,x,y,text,scale,c,alpha))
        drawBitmapText(sdl,renderer,x,y,text,scale,c.r,c.g,c.b,alpha);
}
void fillUi(SDLApi& sdl, SDL_Renderer* renderer,const SDL_Rect& rect,desktop::Color c){sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);sdl.RenderFillRect(renderer,&rect);}
void borderUi(SDLApi& sdl, SDL_Renderer* renderer,const SDL_Rect& rect,desktop::Color c){sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);sdl.RenderDrawRect(renderer,&rect);}
void drawCpuText(uint32_t* pixels, int x, int y, const std::string& text, int scale, uint32_t color) {
    if (!pixels) return; int cursor=x;
    for(size_t i=0;i<text.size();++i){const uint8_t* rows=glyph(text[i]);for(int row=0;row<7;++row)for(int col=0;col<5;++col)if(rows[row]&(1u<<(4-col)))for(int yy=0;yy<scale;++yy)for(int xx=0;xx<scale;++xx){int px=cursor+col*scale+xx,py=y+row*scale+yy;if(px>=0&&px<NES_W&&py>=0&&py<NES_H)pixels[py*NES_W+px]=color;}cursor+=6*scale;}
}

void drawCenteredText(SDLApi& sdl, SDL_Renderer* renderer, int centerX, int y, const std::string& text, int scale,
                      Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255) {
    auto c=desktop::ink(red,green,blue);
    if(!desktop::textCache.draw(sdl,renderer,centerX,y,text,scale,c,alpha,true))
        drawBitmapText(sdl,renderer,centerX-textWidth(text,scale)/2,y,text,scale,c.r,c.g,c.b,alpha);
}
void drawPanel(SDLApi& sdl, SDL_Renderer* renderer, const SDL_Rect& rect, Uint8 r = 12, Uint8 g = 20, Uint8 b = 32) {
    fillUi(sdl,renderer,rect,desktop::panelColor(r,g,b));
    if(r>10)borderUi(sdl,renderer,rect,desktop::theme().border);
}
void drawButton(SDLApi& sdl, SDL_Renderer* renderer, const SDL_Rect& rect, const std::string& label, bool hot = false) {
    const auto& t=desktop::theme();fillUi(sdl,renderer,rect,hot?t.selected:t.panel);borderUi(sdl,renderer,rect,hot?t.accent:t.border);
    auto text=label.rfind("TRACK ",0)==0||label.rfind("Track ",0)==0||label.rfind("DEVICE: ",0)==0||label.rfind("Device: ",0)==0||label.rfind("Pad ",0)==0?label:desktop::labelCase(label);int scale=rect.w>=textWidth(text,2)+12&&rect.h>=18?2:1;
    auto clipped=text.substr(0,size_t(std::max(0,(rect.w-8)/(6*scale))));
    auto c=t.text;if(!desktop::textCache.draw(sdl,renderer,rect.x+rect.w/2,rect.y+(rect.h-7*scale)/2,clipped,scale,c,255,true))drawBitmapText(sdl,renderer,rect.x+(rect.w-textWidth(clipped,scale))/2,rect.y+(rect.h-7*scale)/2,clipped,scale,c.r,c.g,c.b);
}
void drawChoiceChip(SDLApi& sdl, SDL_Renderer* renderer, const SDL_Rect& rect, const std::string& label, bool selected, bool hot) {
    drawButton(sdl,renderer,rect,label,selected||hot);
}
void drawSectionTitle(SDLApi& sdl, SDL_Renderer* renderer, int x, int y, const std::string& title, const std::string& subtitle) {
    drawText(sdl,renderer,x,y,desktop::labelCase(title),3,232,239,245);
    drawText(sdl,renderer,x,y+32,desktop::labelCase(subtitle),2,184,210,232);
}
void drawTextBox(SDLApi& sdl, SDL_Renderer* renderer, const SDL_Rect& rect, const std::string& label, const std::string& value, bool active) {
    const auto& t=desktop::theme();drawText(sdl,renderer,rect.x,rect.y-23,desktop::labelCase(label),2,184,210,232);
    fillUi(sdl,renderer,rect,t.field);borderUi(sdl,renderer,rect,active?t.accent:t.border);
    drawText(sdl,renderer,rect.x+10,rect.y+11,value.substr(0,size_t(std::max(0,(rect.w-20)/12)))+(active?"_":""),2,235,242,248);
}

// Display the native desktop file/folder chooser. No embedded file browser.
// Linux uses the desktop file chooser (zenity or KDE kdialog). Commands are fixed strings.
std::string readDialogCommand(const char* command) {
    FILE* pipe = popen(command, "r");
    if (!pipe) return std::string();
    std::string result;
    char buffer[4096];
    while (fgets(buffer, sizeof(buffer), pipe)) result += buffer;
    int status = pclose(pipe);
    if (status != 0) return std::string();
    while (!result.empty() && (result.back() == '\n' || result.back() == '\r')) result.pop_back();
    return result;
}
std::string nativeSelectPath(int kind, SDL_Window*) {
    const bool useZenity = std::system("command -v zenity >/dev/null 2>&1") == 0;
    if (kind == 4 || kind == 8)
        return readDialogCommand(useZenity ?
            "zenity --file-selection --directory --title='Choose AVI output folder' 2>/dev/null" :
            "kdialog --getexistingdirectory 2>/dev/null");
    if (kind == 9)
        return readDialogCommand(useZenity ? "zenity --file-selection --title='Import Game Genie ROM' 2>/dev/null" : "kdialog --getopenfilename . 2>/dev/null");
    if (kind == 6)
        return readDialogCommand(useZenity ? "zenity --file-selection --title='Import FDS BIOS' 2>/dev/null" : "kdialog --getopenfilename . 2>/dev/null");
    if (kind == 5)
        return readDialogCommand(useZenity ?
            "zenity --file-selection --title='Open CipherNES TAS recording' --file-filter='CipherNES recordings | *.ci' 2>/dev/null" :
            "kdialog --getopenfilename . '*.ci' 2>/dev/null");
    if(kind==7)return readDialogCommand(useZenity?"zenity --file-selection --title='Open NSF' --file-filter='NSF files | *.nsf *.NSF *.nsfe *.NSFE *.nsf2 *.NSF2 *.zip *.ZIP' 2>/dev/null":"kdialog --getopenfilename . '*.nsf *.NSF *.nsfe *.NSFE *.nsf2 *.NSF2 *.zip' 2>/dev/null");
    return readDialogCommand(useZenity ?
        "zenity --file-selection --title='Open NES ROM' --file-filter='NES ROMs | *.nes *.unf *.unif *.fds *.qd *.zip' 2>/dev/null" :
        "kdialog --getopenfilename . '*.nes *.unf *.unif *.fds *.qd *.zip' 2>/dev/null");
}

class App {
public:
    App();
    ~App();
    bool initialize();
    int run(const std::string& initialRom);
    bool savePreview(const std::string& path, const std::string& initialRom);
    int runControllerSelfTest();
    int runDualInputSelfTest();
    int runNsfUiSelfTest(const std::string& path);
    int runDesktopUiSelfTest();
    int runArcadeUiSelfTest();
    int runDualDesktop(const std::string& first,const std::string& second,int testFrames=0);
    void openDualDesktop();
    int runTasBranchSelfTest(const std::string& rom);
    int runPowerPadSelfTest(const std::string& rom);
    int runExtendedInputSelfTest(const std::string& rom);
    int runFamilyBasicSelfTest(const std::string& rom);
    int runGameGenieSelfTest(const std::string& rom);
    int runGameGenieStartupSelfTest();
private:
    SDLApi sdl;
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    SDL_Texture* logoTexture; // Embedded branding, shared across all platform About screens
    SDL_AudioDeviceID audioDevice;
    Uint32 mainWindowId;
    std::vector<HostController> controllers;
    CIPHERNES_Handle* core;
    bool running, romLoaded, paused, muted, fullscreen, stretched;
    bool cheatsEnabled, unpacedRunWasActive;
    bool ggBootEnabled=false, ggRomAvailable=false;
    std::string ggLoadNotice;
    bool ggMenuActive() const { return ciphernes_game_genie_boot_stage(core)==1; }
    bool ggSessionActive() const { return ciphernes_game_genie_boot_stage(core)!=0; }
    void refreshGameGenie();
    bool importGameGenie(const std::string& path);
    void startGameGenieForLoad(bool previouslyEnabled);

    std::string arcadeHash;
    vs_arcade::Settings arcadeSettings;
    vs_arcade::PulseBank arcadePulses;
    std::array<SDL_Scancode,3> arcadeKeys{{SDL_SCANCODE_F3,SDL_SCANCODE_F4,SDL_SCANCODE_F7}};
    std::array<PadBinding,3> arcadePads{};
    int arcadeCapture=-1; bool arcadeCapturePad=false;
    bool hasArcade() const {return core && ciphernes_get_vs_cabinet_sha256(core)!=nullptr;}
    void syncArcade(); void arcadeCancel(); void arcadePoll(); void arcadeFrame();
    bool arcadeSave(); bool arcadeKeyAllowed(int i,SDL_Scancode k) const;
    bool arcadePadAllowed(int i,const PadBinding& b) const;
    void drawArcade(int w,int h); void arcadeClick(int x,int y,int w,int h);
    void arcadeRequest(int i);
    bool portConnected[2], recordWithToast, recordWithTimer, customAviOutput;
    bool tasResetBeforeInputRecording;
    bool portZapper[2] = {false,false};
    bool zapperHeld = false, zapperClick = false, zapperInside = false;
    int portMat[2]={0,0}; // 1/2 NES side A/B; 3/4 Famicom side A/B on port 2
    int extChoice[4]{},extMouseSlot=0,extSelected=0,extCapture=-1,pianoOctave=4,extMotionX=0,extMotionY=0,extMousePulse=0;
    int extPaddle[4]{340,340,340,340},extKeys[4][10]{},extOptions[4]{};int extMouseScale=1;
    PadBinding extPads[4][10];
    std::array<bool,24> pianoDown{};std::array<bool,8> pianoPanel{}; MiracleHost pianoHost; std::deque<uint8_t> pendingPianoInput;
    bool extCapturePad=false,extMouseRelative=false,extMouseGrabbed=false,pianoSustain=false;
    bool hasExtended() const {return extChoice[0]||extChoice[1]||extChoice[2]||extChoice[3];}
    void resetExtendedBindings();void detachExtended(int);bool attachExtended(int,int);void chooseExtended(int,int);
    void releaseExtendedPiano();void flushPianoOutput();void syncExtended();void applyExtended();void updateExtended();bool extendedKeyDown(int,int)const;uint8_t readExtendedPad(int)const;void syncExtendedOptions(int);void mouseCapture(bool);
    void drawExtended(int,int);void extendedClick(int,int,int,int);void applyExtendedHint();
    int basicSelection=0;
    bool basicAutoDetected=false,basicCapture=true,basicOverlay=false,basicRemap=false,tapePanel=false;
    int basicRemapIndex=-1,basicMomentary=-1,basicPulse=-1;
    std::array<int,72> basicMap=familyKeys;
    std::array<uint8_t,9> basicVirtual{};
    std::vector<uint8_t> tapeLastSaved;
    bool hasBasic() const {return romLoaded&&!isNsf()&&ciphernes_get_family_keyboard_connected(core);}
    void configureBasic(); void updateBasic(); void drawTapePanel(int w,int h); bool tapePanelClick(int x,int y,int w,int h); void drawBasic(int w,int h); bool basicClick(int x,int y,int w,int h);
    void basicCommand(int cmd); bool saveTape(bool wav=false,bool automatic=false); bool openTape(const std::string& path);
    bool hasMat() const {return portMat[0]||portMat[1];}
    bool matFocus=true;
    void selectMat(int port,int mode);
    void updateMats();
    uint16_t readMat(int port) const;
    bool hasZapper() const { return portZapper[0] || portZapper[1]; }
    void selectPortDevice(int port, bool zapper);
    void updateZappers();
    NesViewport gameViewport(int w,int h) const;
    void mouseToOutput(int& x,int& y) const;
    int speedPercent, stateSlot;
    int tasMode, tasCountdownDigit;
    int mouseX, mouseY, activeMenu, activeSubmenu, screenMode;
    int controllerTab=0, preferencesTab=0, preferencesPort=0, compatibilityPage=0, preferenceFocus=-1, menuKeyboardRow=-1, submenuKeyboardRow=-1;
    bool capturePad=false; int capturePort, captureIndex, selectedCheat, cheatScroll, cheatEditMode, activeTextField;
    uint8_t apuMask;
    std::string romPath, romBase, toastText, currentVideoPath, customAviDirectory;
    std::string tasTitleMessage, tasPlaybackPath;
    std::string editCheatName, editCheatCode, ggCode, ggAddress, ggValue, ggCompare, ggStatus;
    Uint32 toastUntil, recordingStartedAt;
    Uint32 tasCountdownStartedAt, tasTitleMessageUntil;
    double nextFrameAt, nextRenderAt;
    double performanceSecondsPerTick;
    int audioSampleRate;
    int rendererOutputW, rendererOutputH;
    float menuSlide; // 0 hidden, 1 visible
    Uint32 lastMenuHover;
    bool menuHoverActivated;
    const Uint8* keyboardState;
    int keyboardStateCount;
    Uint32 audioQueueCheckCountdown;
    uint32_t stateBufferCapacity;
    bool frameTextureDirty;
    std::vector<MenuRootDef> menus;
    std::vector<GameGenieCheat> cheats;
    std::vector<int16_t> audioScratch;
    std::vector<uint32_t> videoFrameScratch;
    std::vector<TasInputFrame> tasFrames;
    ciphernes_rewind::History rewindHistory;
    std::vector<uint8_t> rewindRestoredState;
    std::vector<int16_t> rewindAudioScratch;
    std::vector<int16_t> resampledAudioScratch; // reused for audio resampling
    std::vector<uint8_t> rewindStateScratch; // reusable transient state serializer
    int16_t lastQueuedAudioSample;
    ciphernes_audio::SpeedResampler speedResampler;
    bool rewindHeld, fastForwardHeld, rewindShowingFrame;
    bool restoredDisplayVisible;
    std::vector<uint32_t> restoredDisplay;
    double fastForwardMultiplier, lastSpeedTick;
    double actualSpeedMultiplier, speedMeasureSince;
    int speedMeasureFrames;
    size_t tasPlaybackPosition;
    SDL_Scancode controllerKeys[2][8], specialKeys[2][SPECIAL_ACTION_COUNT];
    PadBinding controllerPadBindings[2][8], specialPadBindings[2][SPECIAL_ACTION_COUNT];
    SDL_Scancode matKeys[2][12];
    PadBinding matPadBindings[2][12];
    std::string portDeviceChoice[2];
    bool specialWasDown[2][SPECIAL_ACTION_COUNT];
    AviWriter avi;
    NsfWavWriter nsfWav;
    std::string nsfWavPath, nsfAudioFolder;
    bool nsfAutoplay=true,nsfDefaultStart=true,nsfWrap=true,nsfAutoNext=false,nsfActivity=true,nsfInfoDialog=false;
    bool nsfMuted=false,gameMutedBeforeNsf=false,nsfVolumeDragging=false;
    uint8_t nsfMask=0x1f,gameMaskBeforeNsf=0x1f;
    int nsfTab=0,nsfMixerPage=0,nsfScopeChannel=0,nsfSolo=-1,audioChannels=1;
    std::array<int,11> nsfGains{{100,100,100,100,100,100,100,100,100,100,100}},nsfPans{};
    bool nsfStereo=false,nsfSeekActive=false,nsfSeekPaused=false,nsfLogging=false,nsfExportStems=false;
    NsfExport nsfExport;
    void nsfApplyMix();
    void nsfSeek(double seconds);
    void nsfExportAnalysis(bool dmc);
    double nsfTrackEnd() const;
    double nsfTrackFade() const;
    bool nsfCustomTiming=false,nsfLinkedTiming=false;
    int nsfClockHz=1789773,nsfPlayCentiHz=0,nsfSampleRequest=0,gameSampleBeforeNsf=44100;
    int nsfTimingDrag=0,nsfTimingEdit=0;
    std::string nsfTimingText;
    void nsfApplyTiming();
    void nsfRestoreTiming();
    void nsfTimingAt(int x,int w,int h);
    void nsfEditTiming(const SDL_KeyboardEvent& event);
    void nsfSetOutputRate(int requested);
    void reopenAudioRate(int requested,bool nsfMode);
    void nsfVolumeAt(int x,int w,int h);
    void nsfModeChanged(bool wasNsf);
    int nsfAutoMode=0; uint32_t nsfShuffleState=0x4e534621;
    int nsfDuration=120,nsfFade=5,nsfVolume=100,nsfTrackOffset=0,gameSpeedBeforeNsf=100;
    bool isNsf()const{return ciphernes_is_nsf(core)!=0;}
    void nsfSelect(int n,bool start=true);
    void nsfAdvance(int delta,bool automatic=false);
    void nsfStopWav();
    void nsfStartWav();
    void drawNsf(int w,int h);
    bool nsfClick(int x,int y,int w,int h);


    double nowSeconds() const;
    void idleUntil(double deadlineSeconds);
    void resetAudioQueue(bool primePlayback);
    void toast(const std::string& message, Uint32 milliseconds = 1600);
    bool loadRom(const std::string& path,bool nsfOnly=false);
    bool loadRomImage(const uint8_t* data, uint32_t bytes, const std::string& virtualPath, const std::string& displayName);
    void unloadRom();
    void updateTitle();
    void updateTasTimers();
    void updateTasMenuState();
    void restartRomForTas();
    void startTasRecording();
    void stopTasRecording();
    bool saveTasRecording(std::string& savedPath);
    bool loadTasRecording(const std::string& path, std::vector<TasInputFrame>& frames, std::string& recordedRom, std::string& errorText) const;
    void startTasPlayback(const std::string& path);
    void stopTasPlayback(bool completed);
    void stopTasForRomChange();
    void handleEvents();
    void handleKey(const SDL_KeyboardEvent& event);
    void handleMouseDown(int x, int y);
    void handleMouseMotion(int x, int y);
    void dispatchCommand(int command);
    uint8_t readPad(int port) const;
    bool specialDown(int port, int index) const;
    void pollSpecialBindings();
    void runOneFrame(bool unpaced);
    void clearRewindHistory();
    void captureRewindFrame();
    bool rewindOneFrame();
    void commitRewindBranch();
    bool actionHeld(int index) const;
    void queueAudioForSpeed(const std::vector<int16_t>& input, double multiplier);
    void drainAudio(bool queuePlayback, bool collectForAvi);
    void render(bool present=true);
    void drawOverlay(int outW, int outH);
    void drawMenuBar(int outW, int outH);
    void setFullscreenMode(bool enable, bool useStretch);
    bool pointerOverMenu(int x, int y) const;
    std::vector<MenuItemDef> preferenceItems() const;
    void drawDesktopScreen(int w,int h);
    void desktopScreenClick(int x,int y,int w,int h);
    void drawCurrentScreen(int outW, int outH);
    void drawControllerScreen(int outW, int outH);
    void drawCheatsScreen(int outW, int outH);
    void drawGameGenieScreen(int outW, int outH);
    void drawInfoScreen(int outW, int outH);
    void openBrowser(int kind);
    void openControllers();
    void closeControllers();
    int controllerIndexForInstance(SDL_JoystickID instanceId) const;
    int assignedControllerIndex(int port) const;
    std::string assignedControllerName(int port) const;
    void cycleControllerForPort(int port);
    void assignCaptureController(int port, SDL_JoystickID instanceId);
    bool padBindingDown(int port, const PadBinding& binding) const;
    void setCapturedPadBinding(const PadBinding& binding, SDL_JoystickID instanceId);
    std::vector<unsigned char> captureState(bool persistBatterySave = false);
    bool restoreState(const std::vector<unsigned char>& state);
    void saveState();
    void loadState();
    void takeScreenshot();
    void toggleRecording();
    void stopRecording();
    void toggleCheats();
    void loadCheats();
    bool saveCheats();
    void applyCheats();
    bool decodeGameGenie(const std::string& code, uint16_t& address, uint8_t& value, bool& hasCompare, uint8_t& compare) const;
    bool encodeGameGenie(std::string& code) const;
    void buildMenus();
    std::vector<MenuItemDef> submenuItemsFor(int submenu) const;
    bool menuChecked(int command) const;
    bool itemChecked(const MenuItemDef& item) const;
    void resetInputBindings();
    bool loadInputBindings();
    bool saveInputBindings();
    void editActiveText(const SDL_KeyboardEvent& event);

};


App::App() : window(NULL), renderer(NULL), texture(NULL), logoTexture(NULL), audioDevice(0), mainWindowId(0), core(NULL), running(false),
    romLoaded(false), paused(false), muted(false), fullscreen(false), stretched(false),
    cheatsEnabled(false), unpacedRunWasActive(false),
    recordWithToast(false), recordWithTimer(false), customAviOutput(false), tasResetBeforeInputRecording(true),
    speedPercent(100), stateSlot(1),
    tasMode(TAS_IDLE), tasCountdownDigit(0),
    mouseX(0), mouseY(0), activeMenu(-1), activeSubmenu(-1), screenMode(SCREEN_GAME),
    capturePort(-1), captureIndex(-1), selectedCheat(-1), cheatScroll(0), cheatEditMode(0), activeTextField(0),
    apuMask(0x1F), toastUntil(0), recordingStartedAt(0), tasCountdownStartedAt(0), tasTitleMessageUntil(0),
    nextFrameAt(0), nextRenderAt(0), performanceSecondsPerTick(0.0), audioSampleRate(44100),
    rendererOutputW(0), rendererOutputH(0), menuSlide(1.0f), lastMenuHover(0), menuHoverActivated(false), keyboardState(NULL), keyboardStateCount(0), audioQueueCheckCountdown(0),
    stateBufferCapacity(0), frameTextureDirty(true), lastQueuedAudioSample(0),
    rewindHeld(false), fastForwardHeld(false), rewindShowingFrame(false), restoredDisplayVisible(false),
    fastForwardMultiplier(1.0), lastSpeedTick(0.0), actualSpeedMultiplier(1.0), speedMeasureSince(0.0),
    speedMeasureFrames(0), tasPlaybackPosition(0) {
    rewindHistory.configure(ciphernes_rewind::kRewindMemoryMiB, ciphernes_rewind::kRewindMaxFrames);
    portConnected[0] = portConnected[1] = true;
    portDeviceChoice[0] = portDeviceChoice[1] = "AUTO";
    std::memset(specialWasDown, 0, sizeof(specialWasDown));
    audioScratch.reserve(8192);
    resampledAudioScratch.reserve(8192);
    videoFrameScratch.reserve(NES_W * NES_H);
    resetInputBindings();
}

App::~App() {
    if(nsfExport.active())nsfExport.finish(true);
    if (tasMode == TAS_COUNTDOWN || tasMode == TAS_RECORDING) stopTasRecording();
    else if (tasMode == TAS_PLAYBACK) stopTasPlayback(false);
    nsfStopWav();
    stopRecording();
    unloadRom();
    if (core) ciphernes_destroy(core);
    closeControllers();
    if (audioDevice) sdl.CloseAudioDevice(audioDevice);
    if (texture) sdl.DestroyTexture(texture);
    if (logoTexture) sdl.DestroyTexture(logoTexture);
    if (renderer) { desktop::textCache.clear(sdl); sdl.DestroyRenderer(renderer); }
    if (window) sdl.DestroyWindow(window);
    if (sdl.Quit) sdl.Quit();
}

double App::nowSeconds() const {
    const double scale = performanceSecondsPerTick > 0.0
        ? performanceSecondsPerTick
        : 1.0 / double(sdl.GetPerformanceFrequency());
    return double(sdl.GetPerformanceCounter()) * scale;
}

void App::idleUntil(double deadlineSeconds) {
    // Sleep against the absolute deadline instead of returning after one coarse
    // delay. SDL_Delay may wake early or late; rechecking prevents both busy
    // polling and accumulated frontend pacing drift without changing emulation.
    for (;;) {
        const double remaining = deadlineSeconds - nowSeconds();
        if (remaining <= 0.0) return;

        if (remaining > 0.003) {
            const Uint32 delayMs = static_cast<Uint32>((remaining - 0.0015) * 1000.0);
            if (delayMs > 0) {
                sdl.Delay(delayMs);
                continue;
            }
        }
        if (remaining > 0.0005) {
            const long microseconds = static_cast<long>((remaining - 0.00025) * 1000000.0);
            if (microseconds > 0) {
                std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
                continue;
            }
        }
        std::this_thread::yield();
    }
}

void App::resetAudioQueue(bool primePlayback) {
    audioQueueCheckCountdown = 0;
    speedResampler.reset();
    lastQueuedAudioSample = 0;
    if (!audioDevice) return;
    sdl.ClearQueuedAudio(audioDevice);
    if (primePlayback && !muted) {
        static const int16_t silence[AUDIO_PREROLL_SAMPLES] = {};
        sdl.QueueAudio(audioDevice, silence, sizeof(silence));
    }
}

void App::toast(const std::string& message, Uint32 milliseconds) {
    toastText = message; toastUntil = sdl.GetTicks() + milliseconds;
}

bool App::initialize() {
    if (!sdl.load()) {
        std::cerr << "CipherNES needs the Ubuntu SDL2 runtime (package libsdl2-2.0-0).\n";
        return false;
    }
    if (sdl.Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL2 initialization failed: " << sdl.GetError() << "\n";
        return false;
    }
    const Uint64 performanceFrequency = sdl.GetPerformanceFrequency();
    performanceSecondsPerTick = performanceFrequency ? 1.0 / double(performanceFrequency) : 0.0;
    sdl.SetHint("SDL_RENDER_SCALE_QUALITY", "nearest");
    sdl.SetHint("SDL_RENDER_BATCHING", "1");
    sdl.SetHint("SDL_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR", "1");
    sdl.SetHint("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "0");
    window = sdl.CreateWindow(PLATFORM_WINDOW_TITLE, SDL_WINDOWPOS_CENTERED_MASK, SDL_WINDOWPOS_CENTERED_MASK,
        1280, 820, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window) { std::cerr << "Window creation failed: " << sdl.GetError() << "\n"; return false; }
    mainWindowId = sdl.GetWindowID(window);
    // Use the same project artwork as the About screen for the OS window icon.
    std::vector<uint32_t> brandPixels(ciphernes_brand::kWidth * ciphernes_brand::kHeight);
    for (size_t i = 0; i < brandPixels.size(); ++i)
        brandPixels[i] = ciphernes_brand::kPalette[ciphernes_brand::kIndices[i]];
    if (sdl.SetWindowIcon && sdl.CreateRGBSurfaceFrom && sdl.FreeSurface) {
        void* icon = sdl.CreateRGBSurfaceFrom(&brandPixels[0],
            ciphernes_brand::kWidth, ciphernes_brand::kHeight, 32,
            ciphernes_brand::kWidth * 4, 0x00FF0000u, 0x0000FF00u, 0x000000FFu, 0xFF000000u);
        if (icon) { sdl.SetWindowIcon(window, icon); sdl.FreeSurface(icon); }
    }

    sdl.SetWindowMinimumSize(window, 900, 650);
    // The frontend has its own monotonic 60 Hz presentation clock. Blocking on
    // SDL's vsync in RenderPresent causes the emulation thread to miss its 3-4x
    // deadlines (and causes stalls when releasing the fast-forward button).
    // Hosts preferring vsync can opt in; never make it the default limiter.
    const bool requestVsync = std::getenv("CIPHERNES_ENABLE_VSYNC") != NULL &&
        std::getenv("CIPHERNES_DISABLE_VSYNC") == NULL;
    if (requestVsync)
        renderer = sdl.CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) renderer = sdl.CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) renderer = sdl.CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) { std::cerr << "Renderer creation failed: " << sdl.GetError() << "\n"; return false; }
    sdl.SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    sdl.GetRendererOutputSize(renderer, &rendererOutputW, &rendererOutputH);
    if (sdl.SetThreadPriority) sdl.SetThreadPriority(SDL_THREAD_PRIORITY_HIGH);
    texture = sdl.CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, NES_W, NES_H);
    if (!texture) { std::cerr << "Texture creation failed: " << sdl.GetError() << "\n"; return false; }
    // A separate static texture avoids decoding images during emulation frames.
    logoTexture = sdl.CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING, ciphernes_brand::kWidth, ciphernes_brand::kHeight);
    if (logoTexture && sdl.UpdateTexture(logoTexture, NULL, &brandPixels[0], ciphernes_brand::kWidth * 4) != 0) {
        sdl.DestroyTexture(logoTexture); logoTexture = NULL;
    }


    SDL_AudioSpec wanted; std::memset(&wanted, 0, sizeof(wanted));
    wanted.freq = 44100; wanted.format = SDL_AUDIO_S16SYS; wanted.channels = 1; wanted.samples = 1024;
    SDL_AudioSpec obtained; std::memset(&obtained, 0, sizeof(obtained));
    audioDevice = sdl.OpenAudioDevice(NULL, 0, &wanted, &obtained, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE | SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
    core = ciphernes_create();
    if (!core) { std::cerr << "Could not create CipherNES core.\n"; return false; }
    ciphernes_set_timing_region(core, requestedTimingRegion);
    ciphernes_enable_composite_video(core, requestedCompositeVideo);
    audioSampleRate = audioDevice && obtained.freq > 0 ? obtained.freq : 44100;
    ciphernes_set_audio_sample_rate(core, double(audioSampleRate));
    if (audioDevice) sdl.PauseAudioDevice(audioDevice, 0);
    else std::cerr << "Audio output unavailable: " << sdl.GetError() << "\n";
    if (sdl.GameControllerAddMapping && fileExists("gamecontrollerdb.txt")) {
        std::ifstream mappings("gamecontrollerdb.txt");
        std::string mapping;
        while (std::getline(mappings, mapping)) {
            if (!mapping.empty() && mapping[mapping.size() - 1] == '\r') mapping.resize(mapping.size() - 1);
            if (!mapping.empty() && mapping[0] != '#') sdl.GameControllerAddMapping(mapping.c_str());
        }
    }
    if (!std::getenv("CIPHERNES_SKIP_INITIAL_CONTROLLER_SCAN")) openControllers();
    // Directories were created under the per-user data root before startup.
    resetExtendedBindings();loadInputBindings(); applyExtended(); refreshGameGenie(); buildMenus();
    updateTitle();
    return true;
}

void App::openControllers() {
    closeControllers();
    int count = sdl.NumJoysticks();
    std::vector<std::string> seenGuids;
    for (int i = 0; i < count && int(controllers.size()) < 16; ++i) {
        HostController device;
        device.mapped = sdl.IsGameController(i) != 0;
        if (device.mapped) {
            device.gamepad = sdl.GameControllerOpen(i);
            if (device.gamepad) device.joystick = sdl.GameControllerGetJoystick(device.gamepad);
        }
        if (!device.joystick) {
            if (device.gamepad) sdl.GameControllerClose(device.gamepad);
            device.mapped = false;
            device.gamepad = NULL;
            device.joystick = sdl.JoystickOpen(i);
            device.ownsJoystick = device.joystick != NULL;
        }
        if (!device.joystick) continue;
        device.instanceId = sdl.JoystickInstanceID(device.joystick);
        const char* name = device.mapped && device.gamepad ? sdl.GameControllerName(device.gamepad) : sdl.JoystickNameForIndex(i);
        device.name = name && *name ? name : "Unknown Controller";
        char guid[64]; std::memset(guid, 0, sizeof(guid));
        sdl.JoystickGetGUIDString(sdl.JoystickGetGUID(device.joystick), guid, sizeof(guid));
        device.guid = *guid ? guid : device.name;
        int duplicate = 0;
        for (size_t j = 0; j < seenGuids.size(); ++j) if (seenGuids[j] == device.guid) ++duplicate;
        seenGuids.push_back(device.guid);
        device.persistentId = device.guid + "#" + std::to_string(duplicate);
        device.axes = std::max(0, sdl.JoystickNumAxes(device.joystick));
        device.buttons = std::max(0, sdl.JoystickNumButtons(device.joystick));
        device.hats = std::max(0, sdl.JoystickNumHats(device.joystick));
        controllers.push_back(device);
    }
}

void App::closeControllers() {
    for (size_t i = 0; i < controllers.size(); ++i) {
        if (controllers[i].gamepad) sdl.GameControllerClose(controllers[i].gamepad);
        else if (controllers[i].ownsJoystick && controllers[i].joystick) sdl.JoystickClose(controllers[i].joystick);
    }
    controllers.clear();
}

int App::controllerIndexForInstance(SDL_JoystickID instanceId) const {
    for (size_t i = 0; i < controllers.size(); ++i) if (controllers[i].instanceId == instanceId) return int(i);
    return -1;
}

int App::assignedControllerIndex(int port) const {
    if (port < 0 || port > 1 || portDeviceChoice[port] == "NONE") return -1;
    int assigned[2] = { -1, -1 };
    for (int p = 0; p < 2; ++p) {
        if (portDeviceChoice[p] == "AUTO" || portDeviceChoice[p] == "NONE") continue;
        for (size_t i = 0; i < controllers.size(); ++i)
            if (controllers[i].persistentId == portDeviceChoice[p]) { assigned[p] = int(i); break; }
    }
    for (int p = 0; p < 2; ++p) {
        if (portDeviceChoice[p] != "AUTO") continue;
        for (size_t i = 0; i < controllers.size(); ++i) {
            bool used = false;
            for (int q = 0; q < 2; ++q) if (q != p && assigned[q] == int(i)) used = true;
            if (!used) { assigned[p] = int(i); break; }
        }
    }
    return assigned[port];
}

std::string App::assignedControllerName(int port) const {
    if (portDeviceChoice[port] == "NONE") return "KEYBOARD ONLY";
    int index = assignedControllerIndex(port);
    if (index >= 0 && index < int(controllers.size())) {
        std::string prefix = portDeviceChoice[port] == "AUTO" ? "AUTO: " : "";
        return prefix + controllers[index].name + (controllers[index].mapped ? " [GAMEPAD]" : " [JOYSTICK]");
    }
    return portDeviceChoice[port] == "AUTO" ? "AUTO: NO CONTROLLER" : "ASSIGNED CONTROLLER MISSING";
}

void App::cycleControllerForPort(int port) {
    if (port < 0 || port > 1) return;
    int current = 0;
    if (portDeviceChoice[port] == "NONE") current = 1;
    else if (portDeviceChoice[port] != "AUTO") {
        for (size_t i = 0; i < controllers.size(); ++i)
            if (controllers[i].persistentId == portDeviceChoice[port]) { current = int(i) + 2; break; }
    }
    int next = (current + 1) % (int(controllers.size()) + 2);
    if (next == 0) portDeviceChoice[port] = "AUTO";
    else if (next == 1) portDeviceChoice[port] = "NONE";
    else portDeviceChoice[port] = controllers[next - 2].persistentId;
    toast("PORT " + std::to_string(port + 1) + " DEVICE: " + assignedControllerName(port), 2200);
}

void App::assignCaptureController(int port, SDL_JoystickID instanceId) {
    int index = controllerIndexForInstance(instanceId);
    if (port >= 0 && port < 2 && index >= 0) portDeviceChoice[port] = controllers[index].persistentId;
}

bool App::padBindingDown(int port, const PadBinding& binding) const {
    int index = assignedControllerIndex(port);
    if (index < 0 || index >= int(controllers.size())) return false;
    const HostController& device = controllers[index];
    const int deadzone = 12000;
    if (binding.kind == PAD_BIND_STANDARD_DIRECTION) {
        if (device.mapped && device.gamepad) {
            int button = binding.control == 0 ? SDL_CONTROLLER_BUTTON_DPAD_UP : binding.control == 1 ? SDL_CONTROLLER_BUTTON_DPAD_DOWN :
                binding.control == 2 ? SDL_CONTROLLER_BUTTON_DPAD_LEFT : SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
            if (sdl.GameControllerGetButton(device.gamepad, button)) return true;
            Sint16 axis = sdl.GameControllerGetAxis(device.gamepad, binding.control < 2 ? SDL_CONTROLLER_AXIS_LEFTY : SDL_CONTROLLER_AXIS_LEFTX);
            return (binding.control == 0 || binding.control == 2) ? axis < -deadzone : axis > deadzone;
        }
        if (device.joystick) {
            if (device.hats > 0) {
                Uint8 mask = binding.control == 0 ? SDL_HAT_UP : binding.control == 1 ? SDL_HAT_DOWN : binding.control == 2 ? SDL_HAT_LEFT : SDL_HAT_RIGHT;
                if (sdl.JoystickGetHat(device.joystick, 0) & mask) return true;
            }
            int axisIndex = binding.control < 2 ? 1 : 0;
            if (axisIndex < device.axes) {
                Sint16 axis = sdl.JoystickGetAxis(device.joystick, axisIndex);
                return (binding.control == 0 || binding.control == 2) ? axis < -deadzone : axis > deadzone;
            }
        }
        return false;
    }
    if (binding.kind == PAD_BIND_GAMEPAD_BUTTON) {
        if (device.mapped && device.gamepad) return sdl.GameControllerGetButton(device.gamepad, binding.control) != 0;
        return device.joystick && binding.control >= 0 && binding.control < device.buttons && sdl.JoystickGetButton(device.joystick, binding.control) != 0;
    }
    if (binding.kind == PAD_BIND_GAMEPAD_AXIS) {
        if (!device.mapped || !device.gamepad) return false;
        Sint16 value = sdl.GameControllerGetAxis(device.gamepad, binding.control);
        return binding.direction < 0 ? value < -deadzone : value > deadzone;
    }
    if (binding.kind == PAD_BIND_JOYSTICK_BUTTON)
        return device.joystick && binding.control >= 0 && binding.control < device.buttons && sdl.JoystickGetButton(device.joystick, binding.control) != 0;
    if (binding.kind == PAD_BIND_JOYSTICK_AXIS) {
        if (!device.joystick || binding.control < 0 || binding.control >= device.axes) return false;
        Sint16 value = sdl.JoystickGetAxis(device.joystick, binding.control);
        return binding.direction < 0 ? value < -deadzone : value > deadzone;
    }
    if (binding.kind == PAD_BIND_JOYSTICK_HAT)
        return device.joystick && binding.control >= 0 && binding.control < device.hats && (sdl.JoystickGetHat(device.joystick, binding.control) & binding.direction) != 0;
    return false;
}

void App::setCapturedPadBinding(const PadBinding& binding, SDL_JoystickID instanceId) {
    if(screenMode==SCREEN_EXTENDED&&extCapture>=0&&extCapturePad){assignCaptureController(extSelected%2,instanceId);extPads[extSelected][extCapture]=binding;extCapture=-1;saveInputBindings();return;}
    if(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad){if(arcadePadAllowed(arcadeCapture,binding)){arcadePads[arcadeCapture]=binding;arcadeCapture=-1;toast(saveInputBindings()?"ARCADE BINDING SAVED":"SAVE FAILED");}else toast("BUTTON ALREADY BOUND OR UNSUPPORTED");return;}
    if (capturePort < 0 || captureIndex < 0 || !capturePad || screenMode != SCREEN_CONTROLLER) return;
    assignCaptureController(capturePort, instanceId);
    if (captureIndex>=16 && captureIndex<28) matPadBindings[capturePort][captureIndex-16]=binding;
    else if (captureIndex < 8) controllerPadBindings[capturePort][captureIndex] = binding;
    else specialPadBindings[capturePort][captureIndex - 8] = binding;
    toast("BOUND TO " + padBindingName(binding));
    capturePort = captureIndex = -1;
}

void App::resetInputBindings() {
    constexpr int grid[]={95,96,97,84,92,93,94,85,89,90,91,86};
    for(int p=0;p<2;++p)for(int i=0;i<12;++i){matKeys[p][i]=grid[i];matPadBindings[p][i]=PadBinding(PAD_BIND_JOYSTICK_BUTTON,i,0); }
    SDL_Scancode p1[8] = { SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
        SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_RETURN, SDL_SCANCODE_BACKSPACE };
    SDL_Scancode special[SPECIAL_ACTION_COUNT] = { SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E,
        SDL_SCANCODE_P, SDL_SCANCODE_K, SDL_SCANCODE_J, SDL_SCANCODE_R, SDL_SCANCODE_T };
    for (int i = 0; i < 8; ++i) {
        controllerKeys[0][i] = p1[i]; controllerKeys[1][i] = p1[i];
        PadBinding pad = i < 4 ? PadBinding(PAD_BIND_STANDARD_DIRECTION, i, 0) :
            PadBinding(PAD_BIND_GAMEPAD_BUTTON, i == 4 ? SDL_CONTROLLER_BUTTON_A : i == 5 ? SDL_CONTROLLER_BUTTON_X :
                i == 6 ? SDL_CONTROLLER_BUTTON_START : SDL_CONTROLLER_BUTTON_BACK, 0);
        controllerPadBindings[0][i] = controllerPadBindings[1][i] = pad;
    }
    for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) {
        specialKeys[0][i] = special[i]; specialKeys[1][i] = special[i];
        specialPadBindings[0][i] = specialPadBindings[1][i] = PadBinding();
    }
    portDeviceChoice[0] = portDeviceChoice[1] = "AUTO";
    std::memset(specialWasDown, 0, sizeof(specialWasDown));
}

bool App::loadInputBindings() {
    std::vector<unsigned char> bytes = readBinary("CipherNES.cfg");
    if (bytes.empty()) return saveInputBindings();
    std::string xml(bytes.begin(), bytes.end());
    for(int i=0;i<3;++i){auto k=xmlTag(xml,"ArcadeKey"+std::to_string(i));if(!k.empty()){try{int v=std::stoi(k);arcadeKeys[i]=(v>=0&&v<512)?v:SDL_SCANCODE_UNKNOWN;}catch(...){arcadeKeys[i]=SDL_SCANCODE_UNKNOWN;}}auto b=xmlTag(xml,"ArcadePad"+std::to_string(i));if(!b.empty())arcadePads[i]=parsePadBinding(b);}
    ciphernes_set_compatibility_mode(core,xmlTag(xml,"CompatibilityMode")=="1");
    desktop::appearance=std::clamp(std::atoi(xmlTag(xml,"UiAppearance").c_str()),0,2); desktop::statusBar=xmlTag(xml,"UiStatusBar")!="0";
    for(int i=0;i<4;++i){extChoice[i]=std::clamp(std::atoi(xmlTag(xml,"ExtChoice"+std::to_string(i)).c_str()),0,16);extOptions[i]=std::clamp(std::atoi(xmlTag(xml,"ExtOptions"+std::to_string(i)).c_str()),0,3);for(int j=0;j<10;++j){auto tag="Ext"+std::to_string(i)+"Key"+std::to_string(j);auto v=xmlTag(xml,tag);if(!v.empty())extKeys[i][j]=std::clamp(std::atoi(v.c_str()),0,511);v=xmlTag(xml,tag+"Pad");if(!v.empty())extPads[i][j]=parsePadBinding(v);}}
    extMouseSlot=std::clamp(std::atoi(xmlTag(xml,"ExtMouseSlot").c_str()),0,3);extMouseRelative=xmlTag(xml,"ExtRelative")=="1";auto sp=xmlTag(xml,"ExtMouseScale");if(!sp.empty())extMouseScale=std::clamp(std::atoi(sp.c_str()),1,4);auto oct=xmlTag(xml,"PianoOctave");if(!oct.empty())pianoOctave=std::clamp(std::atoi(oct.c_str()),2,7);
    basicSelection=std::clamp(std::atoi(xmlTag(xml,"BasicSelection").c_str()),0,2);
    for(unsigned i=0;i<basicMap.size();++i){auto token=xmlTag(xml,"BasicKey"+std::to_string(i));if(!token.empty())basicMap[i]=std::clamp(std::atoi(token.c_str()),0,511);}
    nsfAutoplay=xmlTag(xml,"NsfAutoplay")!="0";nsfDefaultStart=xmlTag(xml,"NsfDefaultStart")!="0";nsfWrap=xmlTag(xml,"NsfWrap")!="0";nsfAutoNext=xmlTag(xml,"NsfAutoNext")=="1";nsfActivity=xmlTag(xml,"NsfActivity")!="0";
    auto readInt=[&](const char* tag,int def,int min,int max){auto v=xmlTag(xml,tag);return v.empty()?def:std::max(min,std::min(max,std::atoi(v.c_str())));};
    nsfAutoMode=readInt("NsfAutoMode",0,0,2);nsfDuration=readInt("NsfDuration",120,60,180);nsfFade=readInt("NsfFade",5,0,10);nsfVolume=readInt("NsfVolume",100,0,100);nsfAudioFolder=xmlTag(xml,"NsfAudioFolder");nsfMuted=xmlTag(xml,"NsfMuted")=="1";nsfMask=uint8_t(readInt("NsfMask",31,0,31));nsfStereo=xmlTag(xml,"NsfStereo")=="1";for(int i=0;i<11;++i){nsfGains[i]=readInt(("NsfGain"+std::to_string(i)).c_str(),100,0,200);nsfPans[i]=readInt(("NsfPan"+std::to_string(i)).c_str(),0,-100,100);}
    nsfCustomTiming=xmlTag(xml,"NsfCustomTiming")=="1";nsfLinkedTiming=xmlTag(xml,"NsfLinkedTiming")=="1";
    nsfClockHz=readInt("NsfClockHz",1789773,500000,4000000);nsfPlayCentiHz=readInt("NsfPlayCentiHz",0,0,24000);if(nsfPlayCentiHz<1000)nsfPlayCentiHz=0;
    nsfSampleRequest=readInt("NsfSampleRequest",0,0,96000);if(nsfSampleRequest!=22050&&nsfSampleRequest!=32000&&nsfSampleRequest!=44100&&nsfSampleRequest!=48000&&nsfSampleRequest!=96000)nsfSampleRequest=0;
    customAviDirectory=xmlTag(xml,"AviDirectory");
    for(const auto& entity:std::vector<std::pair<std::string,std::string>>{{"&lt;","<"},{"&gt;",">"},{"&quot;","\""},{"&apos;","'"},{"&amp;","&"}}){size_t at=0;while((at=customAviDirectory.find(entity.first,at))!=std::string::npos){customAviDirectory.replace(at,entity.first.size(),entity.second);at+=entity.second.size();}size_t at2=0;while((at2=nsfAudioFolder.find(entity.first,at2))!=std::string::npos){nsfAudioFolder.replace(at2,entity.first.size(),entity.second);at2+=entity.second.size();}} customAviOutput=!customAviDirectory.empty();
    const int storedSlot=std::atoi(xmlTag(xml,"StateSlot").c_str()); if(storedSlot>=1&&storedSlot<=5)stateSlot=storedSlot;
    recordWithToast=xmlTag(xml,"RecordToast")=="1"; recordWithTimer=xmlTag(xml,"RecordTimer")=="1";
    const char* controllerTags[8] = { "Up", "Down", "Left", "Right", "A", "B", "Start", "Select" };
    const char* specialTags[SPECIAL_ACTION_COUNT] = { "SaveState", "LoadState", "ChangeSlot", "Screenshot", "StartRecord", "StopRecord", "Rewind", "FastForward" };
    for (int port = 0; port < 2; ++port) {
        std::string section = xmlTag(xml, port == 0 ? "Port1" : "Port2");
        const std::string kind = xmlTag(section, "Peripheral");
        portZapper[port] = kind == "ZAPPER";
        portMat[port] = kind=="POWERPAD_A"?1:kind=="POWERPAD_B"?2:port==1&&kind=="TRAINER_A"?3:port==1&&kind=="TRAINER_B"?4:0;
        portConnected[port] = kind != "NONE";
        for(int i=0;i<12;++i){std::string tag="Mat"+std::to_string(i+1);auto token=xmlTag(section,tag);if(!token.empty())matKeys[port][i]=parseScancode(token);token=xmlTag(section,tag+"Pad");if(!token.empty())matPadBindings[port][i]=parsePadBinding(token);}
        std::string device = xmlTag(section, "Device");
        if (!device.empty()) portDeviceChoice[port] = device;
        for (int i = 0; i < 8; ++i) {
            std::string token = xmlTag(section, controllerTags[i]); SDL_Scancode key = parseScancode(token);
            if (!token.empty()) controllerKeys[port][i] = key;
            token=xmlTag(section,std::string(controllerTags[i])+"Pad");if(!token.empty()){
                controllerPadBindings[port][i]=parsePadBinding(token);
                const int oldDpad[4]={SDL_CONTROLLER_BUTTON_DPAD_UP,SDL_CONTROLLER_BUTTON_DPAD_DOWN,SDL_CONTROLLER_BUTTON_DPAD_LEFT,SDL_CONTROLLER_BUTTON_DPAD_RIGHT};
                if(i<4&&controllerPadBindings[port][i].kind==PAD_BIND_GAMEPAD_BUTTON&&controllerPadBindings[port][i].control==oldDpad[i])
                    controllerPadBindings[port][i]=PadBinding(PAD_BIND_STANDARD_DIRECTION,i,0);
            }
        }
        for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) {
            std::string token = xmlTag(section, specialTags[i]); SDL_Scancode key = parseScancode(token);
            if (!token.empty()) specialKeys[port][i] = key;
            token=xmlTag(section,std::string(specialTags[i])+"Pad");if(!token.empty())specialPadBindings[port][i]=parsePadBinding(token);
        }
    }
    // Escape is reserved for the display-mode cycle, including imported config files.
    for (int port = 0; port < 2; ++port) {
        for (int i = 0; i < 8; ++i)
            if (controllerKeys[port][i] == SDL_SCANCODE_ESCAPE) controllerKeys[port][i] = SDL_SCANCODE_UNKNOWN;
        for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i)
            if (specialKeys[port][i] == SDL_SCANCODE_ESCAPE) specialKeys[port][i] = SDL_SCANCODE_UNKNOWN;
    }
    return true;
}

bool App::saveInputBindings() {
    const char* controllerTags[8] = { "Up", "Down", "Left", "Right", "A", "B", "Start", "Select" };
    const char* specialTags[SPECIAL_ACTION_COUNT] = { "SaveState", "LoadState", "ChangeSlot", "Screenshot", "StartRecord", "StopRecord", "Rewind", "FastForward" };
    std::ostringstream xml; xml << "<CipherNES>\r\n"; xml<<"<UiAppearance>"<<desktop::appearance<<"</UiAppearance>\n<UiStatusBar>"<<desktop::statusBar<<"</UiStatusBar>\n";
    for(int i=0;i<3;++i)xml<<"<ArcadeKey"<<i<<">"<<arcadeKeys[i]<<"</ArcadeKey"<<i<<">\n<ArcadePad"<<i<<">"<<padBindingToken(arcadePads[i])<<"</ArcadePad"<<i<<">\n";
    xml<<"<CompatibilityMode>"<<ciphernes_get_compatibility_mode(core)<<"</CompatibilityMode>\n";
    xml<<"<ExtRelative>"<<extMouseRelative<<"</ExtRelative>\n<ExtMouseScale>"<<extMouseScale<<"</ExtMouseScale>\n";xml<<"<ExtMouseSlot>"<<extMouseSlot<<"</ExtMouseSlot>\n<PianoOctave>"<<pianoOctave<<"</PianoOctave>\n";for(int i=0;i<4;++i){xml<<"<ExtChoice"<<i<<">"<<extChoice[i]<<"</ExtChoice"<<i<<">\n<ExtOptions"<<i<<">"<<extOptions[i]<<"</ExtOptions"<<i<<">\n";for(int j=0;j<10;++j){auto tag="Ext"+std::to_string(i)+"Key"+std::to_string(j);xml<<"<"<<tag<<">"<<extKeys[i][j]<<"</"<<tag<<">\n<"<<tag<<"Pad>"<<padBindingToken(extPads[i][j])<<"</"<<tag<<"Pad>\n";}}
    xml<<"<BasicSelection>"<<basicSelection<<"</BasicSelection>\n";for(unsigned i=0;i<basicMap.size();++i)xml<<"<BasicKey"<<i<<">"<<basicMap[i]<<"</BasicKey"<<i<<">\n";
    for (int port = 0; port < 2; ++port) {
        xml << "\t<Port" << port + 1 << ">\r\n\t  <Controller>\r\n";
        xml << "\t\t<Peripheral>" << (portMat[port]==1?"POWERPAD_A":portMat[port]==2?"POWERPAD_B":portMat[port]==3?"TRAINER_A":portMat[port]==4?"TRAINER_B":portZapper[port] ? "ZAPPER" : portConnected[port] ? "CONTROLLER" : "NONE") << "</Peripheral>\r\n";
        xml << "\t\t<Device>" << xmlEscape(portDeviceChoice[port]) << "</Device>\r\n";
        for (int i = 0; i < 8; ++i) xml << "\t\t<" << controllerTags[i] << ">" << scancodeName(controllerKeys[port][i]) << "</" << controllerTags[i] << ">\r\n";
        for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) xml << "\t\t<" << specialTags[i] << ">" << scancodeName(specialKeys[port][i]) << "</" << specialTags[i] << ">\r\n";
        for (int i = 0; i < 8; ++i) xml << "\t\t<" << controllerTags[i] << "Pad>" << padBindingToken(controllerPadBindings[port][i]) << "</" << controllerTags[i] << "Pad>\r\n";
        for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) xml << "\t\t<" << specialTags[i] << "Pad>" << padBindingToken(specialPadBindings[port][i]) << "</" << specialTags[i] << "Pad>\r\n";
        for(int i=0;i<12;++i){const auto tag="Mat"+std::to_string(i+1);xml<<"\t\t<"<<tag<<">"<<scancodeName(matKeys[port][i])<<"</"<<tag<<">\r\n";xml<<"\t\t<"<<tag<<"Pad>"<<padBindingToken(matPadBindings[port][i])<<"</"<<tag<<"Pad>\r\n";}
        xml << "\t  </Controller>\r\n\t</Port" << port + 1 << ">\r\n";
    }
    xml << "<NsfCustomTiming>"<<nsfCustomTiming<<"</NsfCustomTiming>\n<NsfLinkedTiming>"<<nsfLinkedTiming<<"</NsfLinkedTiming>\n<NsfClockHz>"<<nsfClockHz<<"</NsfClockHz>\n<NsfPlayCentiHz>"<<nsfPlayCentiHz<<"</NsfPlayCentiHz>\n<NsfSampleRequest>"<<nsfSampleRequest<<"</NsfSampleRequest>\n";
    xml << "<NsfStereo>"<<nsfStereo<<"</NsfStereo>\n";for(int i=0;i<11;++i)xml<<"<NsfGain"<<i<<">"<<nsfGains[i]<<"</NsfGain"<<i<<">\n<NsfPan"<<i<<">"<<nsfPans[i]<<"</NsfPan"<<i<<">\n";
    xml << "<NsfAutoMode>"<<nsfAutoMode<<"</NsfAutoMode>\n";
    xml << "<NsfAutoplay>"<<nsfAutoplay<<"</NsfAutoplay>\n<NsfDefaultStart>"<<nsfDefaultStart<<"</NsfDefaultStart>\n<NsfWrap>"<<nsfWrap<<"</NsfWrap>\n<NsfAutoNext>"<<nsfAutoNext<<"</NsfAutoNext>\n<NsfActivity>"<<nsfActivity<<"</NsfActivity>\n<NsfDuration>"<<nsfDuration<<"</NsfDuration>\n<NsfFade>"<<nsfFade<<"</NsfFade>\n<NsfVolume>"<<nsfVolume<<"</NsfVolume>\n<NsfMuted>"<<nsfMuted<<"</NsfMuted>\n<NsfMask>"<<int(nsfMask)<<"</NsfMask>\n<NsfAudioFolder>"<<xmlEscape(nsfAudioFolder)<<"</NsfAudioFolder>\n";
    xml << "<AviDirectory>" << xmlEscape(customAviOutput?customAviDirectory:std::string()) << "</AviDirectory>\n<RecordToast>" << recordWithToast << "</RecordToast>\n<RecordTimer>" << recordWithTimer << "</RecordTimer>\n<StateSlot>" << stateSlot << "</StateSlot>\n</CipherNES>\r\n"; return writeTextFile("CipherNES.cfg", xml.str());
}

void App::buildMenus() {
    menus.clear(); MenuRootDef root;
    auto add=[&](const char* title,std::initializer_list<MenuItemDef> items){root.text=title;root.items=items;menus.push_back(root);};
    add("File",{{CMD_LOAD_ROM,"Open ROM..."},{CMD_OPEN_DUAL,"Open Vs. DualSystem..."},{CMD_LOAD_NSF,"Open NSF..."},{CMD_FDS_BIOS,"Import FDS BIOS..."},{CMD_IMPORT_GG,"Import Game Genie ROM..."},{CMD_QUIT,"Quit"}});
    add("Emulation",{{CMD_PAUSE,"Pause / resume"},{0,"Reset",1},{CMD_SAVE_STATE,"Save state (F5)"},{CMD_LOAD_STATE,"Load state (F8)"},{0,"State slot",6},{0,"Speed",8},{0,"FDS disk",7}});
    add("View",{{CMD_WINDOWED,"Windowed"},{CMD_FULLSCREEN,"Fullscreen"},{CMD_FULLSCREEN_STRETCHED,"Fullscreen (stretched)"},{CMD_UI_STATUS,"Show status bar"},{CMD_SCREENSHOT,"Screenshot (F9)"}});
    add("Settings",{{CMD_PREFERENCES,"Preferences..."},{CMD_CONFIG_CONTROLLER_INPUT,"Controller configuration..."},{0,"Port 1",2},{0,"Port 2",3},{0,"Family BASIC keyboard",9},{CMD_MUTE,"Mute"},{0,"APU channels",5},{CMD_EXTENDED_INPUTS,"Extended input devices..."}});
    add("Tools",{{0,"Video recording",11},{0,"TAS recording / playback",12},{0,"Game Genie",13},{0,"Data Recorder",10}});
    if(hasArcade())add("Arcade",{{CMD_ARCADE_COIN1,"Insert Coin 1"},{CMD_ARCADE_COIN2,"Insert Coin 2"},{CMD_ARCADE_SERVICE,"Service pulse"},{CMD_ARCADE_SETTINGS,"Cabinet settings..."}});
    add("Help",{{CMD_SHORTCUTS,"Keyboard shortcuts"},{CMD_INFO,"About CipherNES"}});
    updateTasMenuState();
}

std::vector<MenuItemDef> App::submenuItemsFor(int submenu) const {
    auto v=submenuItems(submenu);if(submenu==10&&!hasBasic())for(auto& i:v)i.enabled=false;if(submenu==9&&(!romLoaded||isNsf()||tasMode!=TAS_IDLE))for(auto& i:v)i.enabled=false;if(isNsf() && (submenu==1||submenu==2||submenu==3||submenu==6||submenu==7||submenu==8||submenu==5||submenu==11))for(auto& i:v)i.enabled=false;
    if(submenu==12){const bool idle=romLoaded&&!isNsf()&&tasMode==TAS_IDLE&&!ggSessionActive()&&!hasArcade()&&!hasZapper()&&!hasMat()&&!hasBasic()&&!hasExtended()&&!ciphernes_has_karaoke_input(core);for(auto& i:v){if(i.command==CMD_TAS_STOP_RECORDING_INPUTS)i.enabled=tasMode==TAS_COUNTDOWN||tasMode==TAS_RECORDING;else if(i.command==CMD_TAS_STOP_VIEWING_INPUTS)i.enabled=tasMode==TAS_PLAYBACK;else i.enabled=idle;}}
    if(submenu==13)for(auto& i:v)i.enabled=i.command==CMD_BOOT_GG?ggRomAvailable:!isNsf();
    return v;
}

void App::updateTitle() {
    if (!window) return;
    std::ostringstream title; if(romLoaded)title<<romBase<<" — "; title << PLATFORM_WINDOW_TITLE;
    if (romLoaded) {
        if(speedPercent!=100)title << " — " << speedPercent << "%";
        if (ciphernes_is_fds(core)) {
            const int sideCount = ciphernes_fds_get_side_count(core);
            const int currentSide = ciphernes_fds_get_current_side(core);
            if (currentSide >= 0) title << " [FDS SIDE " << (currentSide + 1) << "/" << sideCount << "]";
            else title << " [FDS DISK EJECTED]";
        }
    }
    if (!tasTitleMessage.empty() && tasTitleMessageUntil && Sint32(tasTitleMessageUntil - sdl.GetTicks()) > 0)
        title << " - " << tasTitleMessage;
    else if (tasMode == TAS_COUNTDOWN)
        title << " - " << tasCountdownDigit;
    else if (tasMode == TAS_RECORDING)
        title << " [RECORDING INPUTS]";
    else if (tasMode == TAS_PLAYBACK)
        title << " [VIEWING INPUTS]";
    if(hasArcade())title<<" [VS]";
    if(isNsf())title<<" [NSF "<<ciphernes_nsf_get_track(core)<<"/"<<ciphernes_nsf_get_track_count(core)<<"]";
    if (paused) title << " [PAUSED]";
    if (avi.isOpen()) title << " [RECORDING]";
    sdl.SetWindowTitle(window, title.str().c_str());
}

void App::updateTasMenuState() {
    const bool idleWithRom = romLoaded && !isNsf() && tasMode == TAS_IDLE && !ggSessionActive() && !hasArcade() && !hasZapper() && !hasMat() && !hasBasic() && !hasExtended() && !ciphernes_has_karaoke_input(core);
    for (size_t r = 0; r < menus.size(); ++r) {
        for (size_t i = 0; i < menus[r].items.size(); ++i) {
            MenuItemDef& item = menus[r].items[i];
            if(item.command==CMD_BOOT_GG){item.enabled=ggRomAvailable;continue;}
            if(item.command==CMD_EXTENDED_INPUTS){item.enabled=!isNsf()&&!hasArcade()&&!ggMenuActive()&&tasMode==TAS_IDLE;continue;}
            if(item.command==CMD_SAVE_STATE||item.command==CMD_LOAD_STATE){item.enabled=!isNsf()&&!ggMenuActive();continue;}
            if(item.submenu==1||item.submenu==5||item.command==CMD_MUTE||item.submenu==2||item.submenu==3||item.submenu==6||item.submenu==7||item.command==CMD_CONFIG_CONTROLLER_INPUT||item.command==CMD_SAVE_STATE||item.command==CMD_LOAD_STATE||item.command==CMD_RECORD||item.command==CMD_STOP_RECORDING||item.command==CMD_RECORD_WITH_TOAST||item.command==CMD_RECORD_WITH_TIMER||item.command==CMD_CUSTOM_AVI||item.command==CMD_DEFAULT_AVI||item.command==CMD_CONFIG_CHEATS||item.command==CMD_GAME_GENIE||item.command==CMD_ENABLE_CHEATS||item.command==CMD_FDS_BIOS){item.enabled=!isNsf();continue;}
            switch (item.command) {
                case CMD_TAS_RECORD_INPUTS:
                case CMD_TAS_VIEW_RECORDED_INPUTS:
                case CMD_TAS_RESET_BEFORE_INPUT_RECORDING:
                    item.enabled = idleWithRom;
                    break;
                case CMD_TAS_STOP_RECORDING_INPUTS:
                    item.enabled = tasMode == TAS_COUNTDOWN || tasMode == TAS_RECORDING;
                    break;
                case CMD_TAS_STOP_VIEWING_INPUTS:
                    item.enabled = tasMode == TAS_PLAYBACK;
                    break;
                default: break;
            }
        }
    }
}

void App::restartRomForTas() {
    if (!romLoaded) return;
    clearRewindHistory();
    ciphernes_reset_hard(core);

    frameTextureDirty = true;
    resetAudioQueue(false);
    nextFrameAt = nowSeconds();
}

void App::updateTasTimers() {
    const Uint32 now = sdl.GetTicks();
    if (!tasTitleMessage.empty() && tasTitleMessageUntil && Sint32(tasTitleMessageUntil - now) <= 0) {
        tasTitleMessage.clear();
        tasTitleMessageUntil = 0;
        updateTitle();
    }
    if (tasMode != TAS_COUNTDOWN) return;
    const Uint32 elapsed = now - tasCountdownStartedAt;
    const int digit = elapsed < 1000u ? 3 : elapsed < 2000u ? 2 : elapsed < 3000u ? 1 : 0;
    if (digit > 0 && digit != tasCountdownDigit) {
        tasCountdownDigit = digit;
        updateTitle();
    }
    if (elapsed >= 3000u) {
        tasMode = TAS_RECORDING;
        tasCountdownDigit = 0;
        audioScratch.clear();
        captureRewindFrame();
        paused = false;
        resetAudioQueue(true);
        nextFrameAt = nowSeconds();
        updateTasMenuState();
        updateTitle();
    }
}

void App::startTasRecording() {
    if(hasArcade()){toast("ARCADE INPUTS NOT SUPPORTED BY TAS");return;}
    if (ggSessionActive()) { toast("TAS UNAVAILABLE DURING GAME GENIE BOOT SESSION"); return; }
    if (hasZapper() || hasMat() || hasBasic() || hasExtended() || ciphernes_has_karaoke_input(core)) { toast("TAS REQUIRES STANDARD CONTROLLERS"); return; }
    if (!romLoaded || tasMode != TAS_IDLE) return;
    clearRewindHistory();
    tasFrames.clear();
    tasPlaybackPosition = 0;
    tasPlaybackPath.clear();
    tasTitleMessage.clear();
    tasTitleMessageUntil = 0;
    paused = true;
    if (tasResetBeforeInputRecording) restartRomForTas();
    resetAudioQueue(false);
    tasMode = TAS_COUNTDOWN;
    tasCountdownStartedAt = sdl.GetTicks();
    tasCountdownDigit = 3;
    updateTasMenuState();
    updateTitle();
}

bool App::saveTasRecording(std::string& savedPath) {
    makeDir("TAS");
    std::string safeBase;
    for (size_t i = 0; i < romBase.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(romBase[i]);
        safeBase += (c == '/' || c == '\\' || c < 32) ? '_' : char(c);
    }
    if (safeBase.empty()) safeBase = "recording";
    savedPath = "TAS/" + safeBase + ".ci";
    for (int suffix = 1; fileExists(savedPath); ++suffix)
        savedPath = "TAS/" + safeBase + std::to_string(suffix) + ".ci";

    std::vector<unsigned char> bytes;
    const char magic[8] = { 'P', 'I', 'X', 'E', 'L', 'C', 'I', '1' };
    bytes.insert(bytes.end(), magic, magic + 8);
    appendU32LE(bytes, 1u);
    appendU32LE(bytes, static_cast<uint32_t>(32u + romBase.size()));
    appendU64LE(bytes, static_cast<uint64_t>(tasFrames.size()));
    appendU32LE(bytes, static_cast<uint32_t>(romBase.size()));
    appendU32LE(bytes, 2u);
    bytes.insert(bytes.end(), romBase.begin(), romBase.end());
    for (size_t i = 0; i < tasFrames.size(); ++i) {
        bytes.push_back(tasFrames[i].port1);
        bytes.push_back(tasFrames[i].port2);
    }
    return writeBinary(savedPath, bytes);
}

bool App::loadTasRecording(const std::string& path, std::vector<TasInputFrame>& frames,
                           std::string& recordedRom, std::string& errorText) const {
    frames.clear(); recordedRom.clear(); errorText.clear();
    const std::vector<unsigned char> bytes = readBinary(path);
    const char magic[8] = { 'P', 'I', 'X', 'E', 'L', 'C', 'I', '1' };
    if (bytes.size() < 32u || std::memcmp(&bytes[0], magic, 8) != 0) {
        errorText = "INVALID .CI FILE"; return false;
    }
    const uint32_t version = readU32LE(&bytes[8]);
    const uint32_t headerSize = readU32LE(&bytes[12]);
    const uint64_t frameCount = readU64LE(&bytes[16]);
    const uint32_t romNameSize = readU32LE(&bytes[24]);
    const uint32_t recordSize = readU32LE(&bytes[28]);
    const uint64_t expectedHeaderSize = 32u + uint64_t(romNameSize);
    if (version != 1u || recordSize != 2u || expectedHeaderSize != headerSize || headerSize > bytes.size()) {
        errorText = "UNSUPPORTED .CI FILE"; return false;
    }
    if (frameCount > uint64_t((bytes.size() - headerSize) / recordSize) ||
        uint64_t(headerSize) + frameCount * recordSize != bytes.size() ||
        frameCount > uint64_t(std::numeric_limits<size_t>::max())) {
        errorText = "DAMAGED .CI FILE"; return false;
    }
    recordedRom.assign(reinterpret_cast<const char*>(&bytes[32]), romNameSize);
    frames.reserve(static_cast<size_t>(frameCount));
    size_t offset = headerSize;
    for (uint64_t i = 0; i < frameCount; ++i, offset += 2)
        frames.push_back(TasInputFrame(bytes[offset], bytes[offset + 1]));
    return true;
}

void App::stopTasRecording() {
    if (tasMode != TAS_COUNTDOWN && tasMode != TAS_RECORDING) return;
    if (rewindShowingFrame) commitRewindBranch();
    paused = true;
    resetAudioQueue(false);
    std::string savedPath;
    const bool saved = saveTasRecording(savedPath);
    tasMode = TAS_IDLE;
    tasCountdownDigit = 0;
    tasPlaybackPosition = 0;
    tasFrames.clear();
    paused = false;
    resetAudioQueue(true);
    nextFrameAt = nowSeconds();
    updateTasMenuState();
    if (saved) {
        tasTitleMessage = "SAVED INPUTS TO ./" + savedPath;
        tasTitleMessageUntil = sdl.GetTicks() + 1000u;
        toast("SAVED " + savedPath, 2200);
    } else {
        tasTitleMessage.clear();
        tasTitleMessageUntil = 0;
        toast("COULD NOT SAVE INPUT RECORDING");
    }
    updateTitle();
}

void App::startTasPlayback(const std::string& path) {
    if(hasArcade()){toast("ARCADE INPUTS NOT SUPPORTED BY TAS");return;}
    if (ggSessionActive()) { toast("TAS UNAVAILABLE DURING GAME GENIE BOOT SESSION"); return; }
    if (hasZapper() || hasMat() || hasBasic() || hasExtended() || ciphernes_has_karaoke_input(core)) { toast("TAS REQUIRES STANDARD CONTROLLERS"); return; }
    if (!romLoaded || tasMode != TAS_IDLE) return;
    clearRewindHistory();
    std::vector<TasInputFrame> frames;
    std::string recordedRom, errorText;
    if (!loadTasRecording(path, frames, recordedRom, errorText)) {
        toast(errorText.empty() ? "COULD NOT LOAD .CI FILE" : errorText); return;
    }
    if (frames.empty()) { toast(".CI FILE CONTAINS NO INPUT FRAMES"); return; }
    tasFrames.swap(frames);
    tasPlaybackPosition = 0;
    tasPlaybackPath = path;
    tasTitleMessage.clear();
    tasTitleMessageUntil = 0;
    if (tasResetBeforeInputRecording) restartRomForTas();
    tasMode = TAS_PLAYBACK;
    paused = false;
    resetAudioQueue(true);
    nextFrameAt = nowSeconds();
    updateTasMenuState();
    updateTitle();
    if (!recordedRom.empty() && recordedRom != romBase)
        toast("PLAYING INPUTS RECORDED FOR " + recordedRom, 2600);
    else toast("VIEWING " + baseName(path), 1800);
}

void App::stopTasPlayback(bool completed) {
    if (tasMode != TAS_PLAYBACK) return;
    tasMode = TAS_IDLE;
    tasPlaybackPosition = 0;
    tasPlaybackPath.clear();
    tasFrames.clear();
    nextFrameAt = nowSeconds();
    updateTasMenuState();
    updateTitle();
    toast(completed ? "INPUT PLAYBACK COMPLETE" : "INPUT PLAYBACK STOPPED", 1800);
}

void App::stopTasForRomChange() {
    if (tasMode == TAS_COUNTDOWN || tasMode == TAS_RECORDING) stopTasRecording();
    else if (tasMode == TAS_PLAYBACK) stopTasPlayback(false);
    tasTitleMessage.clear();
    tasTitleMessageUntil = 0;
    updateTitle();
}

bool App::loadRom(const std::string& path,bool nsfOnly) {
    // A verified split image is a cabinet component, not a standalone game.
    // Resolve the original counterpart by SHA-256, independent of its name.
    if(!nsfOnly){
        auto match=vs_dual_autodetect::find(path);
        if(match.pair){
            if(tasMode!=TAS_IDLE||avi.isOpen()||nsfWav.active()||nsfExport.active()||nsfSeekActive){toast("STOP RECORDING / SEEK BEFORE OPENING DUALSYSTEM");return false;}
            if(match.partner.empty()){
                nesui::NativeChooser chooser;resetAudioQueue(false);
                auto b=chooser.choose("Open matching Vs. DualSystem ROM",std::filesystem::path(path).parent_path(),false,{"*.nes","*.NES"});
                if(b.result==nesui::NativeChoice::Selected)match.partner=b.path;
                if(match.partner.empty()){resetAudioQueue(!paused);toast("MATCHING VS. ROM REQUIRED");return false;}
            }
            int rc=runDualDesktop(path,match.partner.string());
            nextFrameAt=nowSeconds();resetAudioQueue(!paused);
            toast(rc==0?"DUALSYSTEM CLOSED":"DUALSYSTEM FAILED - CHECK VERIFIED PAIR / DATA");return rc==0;
        }
    }
    if(!saveTape(false,true))return false;
    basicVirtual={};basicMomentary=-1;basicPulse=-1;
    nsfStopWav();
    stopTasForRomChange();
    stopRecording();
    clearRewindHistory();
    PreparedRomPath prepared;
    std::string loadError;
    if (!prepareRomPath(path, prepared, loadError,nsfOnly)) {
        std::cerr << "ROM preparation failed for " << path << ": " << loadError << "\n";
        toast(hasExtension(path, ".zip") ? "ZIP ROM LOAD FAILED" : "ROM LOAD FAILED");
        return false;
    }

    const bool wasNsf=isNsf();
    const bool previousCheats=cheatsEnabled;
    const bool loaded = ciphernes_load_rom(core, prepared.corePath.c_str()) != 0;
    const std::string displayBase = prepared.displayBase;
    const std::string archiveNotice = prepared.notice;
    cleanupPreparedRom(prepared);
    if (!loaded) {
        std::cerr << "Core rejected ROM: " << path << "\n";
        CIPHERNES_RomLoadDiagnostic d{};
        ciphernes_get_last_rom_load_diagnostic(core,&d);
        toast(ciphernes_rom_load_code_text(d.code));
        return false;
    }

    if (requestedMmc3IrqProfile >= 0 &&
        ciphernes_set_mmc3_alternate_irq_revision(core, requestedMmc3IrqProfile))
        std::cout << "MMC3 IRQ revision override: " << (requestedMmc3IrqProfile ? "NEC/alternate" : "Sharp/default") << "\n";
    tapeLastSaved.clear();
    romLoaded = true; romPath = path; romBase = displayBase; paused = false; cheatsEnabled = false;
    nsfSeekActive=false;nsfLogging=false;nsfSolo=-1;nsfTab=0;nsfInfoDialog=false;nsfVolumeDragging=false;nsfTimingEdit=nsfTimingDrag=0;screenMode=SCREEN_GAME;
    nsfModeChanged(wasNsf);
    if(!isNsf()){basicAutoDetected=ciphernes_get_family_keyboard_connected(core);configureBasic();updateMats();applyExtended();}
    startGameGenieForLoad(previousCheats);
    syncArcade();
    const uint32_t stateBytes = ciphernes_get_state_size(core);
    stateBufferCapacity = stateBytes > UINT32_MAX - 4096u ? stateBytes : stateBytes + 4096u;

    ciphernes_set_apu_channel_mask(core, apuMask); ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0);
    resetAudioQueue(true);
    frameTextureDirty = true;
    audioScratch.clear(); captureRewindFrame();
    nextFrameAt = nowSeconds(); updateTasMenuState(); updateTitle();

    if(!ggLoadNotice.empty())toast(ggLoadNotice,3000);
    else if(ggMenuActive()) toast("GAME GENIE - ENTER CODES THEN START",3000);
    else toast(archiveNotice.empty() ? "LOADED " + romBase : archiveNotice, archiveNotice.empty() ? 1800 : 2600);
    return true;
}

bool App::loadRomImage(const uint8_t* data, uint32_t bytes, const std::string& virtualPath, const std::string& displayName) {
    if(!saveTape(false,true))return false;
    basicVirtual={};basicMomentary=-1;basicPulse=-1;
    if (!data || bytes < 16u) { toast("IN-MEMORY ROM LOAD FAILED"); return false; }
    nsfStopWav();
    stopTasForRomChange();
    stopRecording();
    clearRewindHistory();
    const bool wasNsf=isNsf();
    const bool previousCheats=cheatsEnabled;
    if (!ciphernes_load_rom_image(core, data, bytes, virtualPath.c_str())) {
        std::cerr << "Core rejected in-memory ROM image for " << virtualPath << "\n";
        CIPHERNES_RomLoadDiagnostic d{};
        ciphernes_get_last_rom_load_diagnostic(core,&d);
        toast(ciphernes_rom_load_code_text(d.code));
        return false;
    }

    if (requestedMmc3IrqProfile >= 0 &&
        ciphernes_set_mmc3_alternate_irq_revision(core, requestedMmc3IrqProfile))
        std::cout << "MMC3 IRQ revision override: " << (requestedMmc3IrqProfile ? "NEC/alternate" : "Sharp/default") << "\n";
    tapeLastSaved.clear();
    romLoaded = true;
    romPath = virtualPath;
    romBase = displayName.empty() ? stemName(virtualPath) : displayName;
    paused = false; cheatsEnabled = false;
    nsfSeekActive=false;nsfLogging=false;nsfSolo=-1;nsfTab=0;nsfInfoDialog=false;nsfVolumeDragging=false;nsfTimingEdit=nsfTimingDrag=0;screenMode=SCREEN_GAME;
    nsfModeChanged(wasNsf);
    if(!isNsf()){basicAutoDetected=ciphernes_get_family_keyboard_connected(core);configureBasic();updateMats();applyExtended();}
    startGameGenieForLoad(previousCheats);
    syncArcade();
    const uint32_t stateBytes = ciphernes_get_state_size(core);
    stateBufferCapacity = stateBytes > UINT32_MAX - 4096u ? stateBytes : stateBytes + 4096u;

    ciphernes_set_apu_channel_mask(core, apuMask);
    ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0);
    resetAudioQueue(true);

    frameTextureDirty = true; audioScratch.clear(); captureRewindFrame();
    nextFrameAt = nowSeconds(); updateTasMenuState(); updateTitle();

    toast(!ggLoadNotice.empty()?ggLoadNotice:ggMenuActive()?"GAME GENIE - ENTER CODES THEN START":"PLAYING " + romBase, ggLoadNotice.empty()?1800:3000);
    return true;
}

void App::unloadRom() {
    saveTape(false,true);
    nsfStopWav();const bool wasNsf=isNsf();
    if (core && romLoaded) {

        ciphernes_unload_rom(core);
    }
    if(wasNsf)nsfModeChanged(true);
    romLoaded = false;
    syncArcade();
    clearRewindHistory();
    tasMode = TAS_IDLE; tasFrames.clear(); tasPlaybackPosition = 0; tasPlaybackPath.clear();
    stateBufferCapacity = 0; frameTextureDirty = true; updateTasMenuState(); updateTitle();
}

uint8_t App::readPad(int port) const {
    const bool gg=ggMenuActive();
    if ((!gg&&(portZapper[port] || portMat[port]==1 || portMat[port]==2 || !portConnected[port])) || screenMode != SCREEN_GAME || activeMenu >= 0) return 0;
    int keyCount = keyboardStateCount;
    const Uint8* keys = keyboardState;
    if (!keys) keys = sdl.GetKeyboardState(&keyCount);
    uint8_t pad = 0;
    const uint8_t bits[8] = { PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_A, PAD_B, PAD_START, PAD_SELECT };
    for (int i = 0; i < 8; ++i) {
        SDL_Scancode key = controllerKeys[port][i];
        if ((gg||!hasBasic()||!basicCapture ? (key != SDL_SCANCODE_UNKNOWN && key >= 0 && key < keyCount && keys[key]) : false) || ((gg||!portMat[port]) && padBindingDown(port, controllerPadBindings[port][i]))) pad |= bits[i];
    }
    if ((pad & PAD_LEFT) && (pad & PAD_RIGHT)) pad &= ~(PAD_LEFT | PAD_RIGHT);
    if ((pad & PAD_UP) && (pad & PAD_DOWN)) pad &= ~(PAD_UP | PAD_DOWN);
    return pad;
}

bool App::specialDown(int port, int index) const {
    int count = keyboardStateCount;
    const Uint8* keys = keyboardState;
    if (!keys) keys = sdl.GetKeyboardState(&count);
    SDL_Scancode key = specialKeys[port][index]; bool down=key != SDL_SCANCODE_UNKNOWN && key < count && keys[key];
    if(hasBasic()&&basicCapture)down=false;
    if(extChoice[0]==10)return false;
    if(hasMat()){for(int p=0;p<2;++p)if(portMat[p])for(auto k:matKeys[p])if(k==key)down=false;}
    return down || (!portMat[port] && padBindingDown(port, specialPadBindings[port][index]));
}

void App::pollSpecialBindings() {
    if (isNsf() || screenMode != SCREEN_GAME || activeMenu >= 0 || (hasBasic()&&basicCapture)) return;
    for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) {
        bool down0 = specialDown(0, i), down1 = specialDown(1, i);
        bool down = down0 || down1;
        bool wasDown = specialWasDown[0][i] || specialWasDown[1][i];
        if (down && !wasDown) {
            if (i == 0) saveState(); else if (i == 1) loadState(); else if (i == 2) { stateSlot = stateSlot % 5 + 1; saveInputBindings(); toast("STATE SLOT " + std::to_string(stateSlot)); }
            else if (i == 3) takeScreenshot(); else if (i == 4) toggleRecording(); else if (i == 5) stopRecording();
        }
        specialWasDown[0][i] = down0;
        specialWasDown[1][i] = down1;
    }
}

void App::drainAudio(bool queuePlayback, bool collectForAvi) {
    audioScratch.clear();
    int16_t buffer[4096];
    // The device buffer should not become a quarter-second delayed echo when
    // fast-forward begins. Poll every few emulated frames rather than issuing a
    // synchronized device query on every frame in the emulation hot path.
    if (queuePlayback && audioDevice && ++audioQueueCheckCountdown >= 4) {
        audioQueueCheckCountdown = 0;
        const Uint32 maxQueueBytes = static_cast<Uint32>(audioSampleRate * audioChannels * sizeof(int16_t) * 0.14);
        if (sdl.GetQueuedAudioSize(audioDevice) > maxQueueBytes)
            resetAudioQueue(false); // last-resort recovery after a host stall
    }
    while (true) {
        const int count = ciphernes_take_audio_samples_i16(core, buffer, 4096);
        if (count <= 0) break;
        audioScratch.insert(audioScratch.end(), buffer, buffer + count);
        if (count < 4096) break;
    }
    if(isNsf()){
        double gain=nsfVolume/100.0;
        if(nsfStereo){audioScratch.clear();int n;while((n=ciphernes_nsf_take_stereo(core,buffer,4096))>0)audioScratch.insert(audioScratch.end(),buffer,buffer+n);}
        if(nsfAutoNext&&nsfTrackFade()>0)gain*=std::max(0.0,std::min(1.0,(nsfTrackEnd()-ciphernes_nsf_elapsed(core))/nsfTrackFade()));
        for(auto& sample:audioScratch)sample=int16_t(sample*gain);
        if(nsfWav.active()&&!nsfWav.append(audioScratch))nsfStopWav();
    }
    if(extChoice[0]==10)pianoHost.mix(audioScratch,audioSampleRate,audioChannels);
    if (queuePlayback && audioDevice && !muted && !audioScratch.empty()) {
        if (fastForwardMultiplier > 1.001 && !isNsf()) {
            // At the attainable 150% target, follow the request directly for
            // sample-accurate 90-fps/44.1-kHz output. Only limit to measured
            // throughput on underpowered hosts; the allowance covers noise in
            // a 160ms measurement window without a low-speed initial hiccup.
            const double audibleSpeed = std::max(1.0, std::min(fastForwardMultiplier,
                                                        actualSpeedMultiplier + 0.45));
            queueAudioForSpeed(audioScratch, audibleSpeed);
        } else {
            sdl.QueueAudio(audioDevice, audioScratch.data(), static_cast<Uint32>(audioScratch.size() * sizeof(int16_t)));
            lastQueuedAudioSample = audioScratch.back();
            speedResampler.reset(lastQueuedAudioSample);
        }
    }
}

bool App::actionHeld(int index) const {
    if (isNsf() || !romLoaded || screenMode != SCREEN_GAME || activeMenu >= 0 || extChoice[0]==10 || (hasBasic()&&basicCapture) || (index==REWIND_SPECIAL&&hasArcade())) return false;
    return specialDown(0, index) || specialDown(1, index);
}

void App::clearRewindHistory() {
    rewindHistory.clear();
    restoredDisplay.clear(); restoredDisplayVisible = false;
    rewindRestoredState.clear(); rewindAudioScratch.clear();
    rewindHeld = rewindShowingFrame = false;
    fastForwardHeld = false; fastForwardMultiplier = 1.0;
    nextFrameAt = nowSeconds();
}

void App::captureRewindFrame() {
    if (isNsf() || !romLoaded || ggMenuActive() || hasArcade()) return;
    // Rewind serializes every emulated frame, including fast-forward frames.
    // Reuse the staging buffer instead of allocating a fresh vector at 240 Hz.
    if (stateBufferCapacity < 4096u) {
        const uint32_t needed = ciphernes_get_state_size(core);
        stateBufferCapacity = needed <= UINT32_MAX - 4096u ? needed + 4096u : needed;
    }
    rewindStateScratch.resize(stateBufferCapacity);
    uint32_t written = ciphernes_save_state_transient(core, rewindStateScratch.data(),
                                                       static_cast<uint32_t>(rewindStateScratch.size()));
    if (!written) {
        const uint32_t needed = ciphernes_get_state_size(core);
        stateBufferCapacity = needed <= UINT32_MAX - 4096u ? needed + 4096u : needed;
        rewindStateScratch.resize(stateBufferCapacity);
        written = ciphernes_save_state_transient(core, rewindStateScratch.data(),
                                                  static_cast<uint32_t>(rewindStateScratch.size()));
    }
    if (written) {
        rewindHistory.append(rewindStateScratch.data(), written, presentationFrame(core), audioScratch,
            static_cast<uint64_t>(tasMode == TAS_PLAYBACK ? tasPlaybackPosition : tasFrames.size()));
    }
}

void App::commitRewindBranch() {
    if (rewindHistory.size() && tasMode == TAS_RECORDING) {
        const uint64_t cursor = rewindHistory.tasCursor();
        if (cursor <= tasFrames.size()) tasFrames.resize(static_cast<size_t>(cursor));
    }
    if (rewindHistory.size() && tasMode == TAS_PLAYBACK) {
        const uint64_t cursor = rewindHistory.tasCursor();
        tasPlaybackPosition = static_cast<size_t>(std::min<uint64_t>(cursor, tasFrames.size()));
    }
    if (rewindShowingFrame && rewindHistory.image()) {
        restoredDisplay.assign(rewindHistory.image(), rewindHistory.image() + NES_W * NES_H);
        restoredDisplayVisible = true;
    }
    rewindHistory.commit();
    rewindShowingFrame = false;
    frameTextureDirty = true;
    resetAudioQueue(!muted && !paused);
    nextFrameAt = nowSeconds();
}

bool App::rewindOneFrame() {
    if (!rewindHistory.stepBack(rewindRestoredState, rewindAudioScratch)) return false;
    if (!restoreState(rewindRestoredState)) { clearRewindHistory(); return false; }
    rewindShowingFrame = true;
    frameTextureDirty = true;
    if (tasMode == TAS_RECORDING) {
        const uint64_t cursor = rewindHistory.tasCursor();
        if (cursor <= tasFrames.size()) tasFrames.resize(static_cast<size_t>(cursor));
    } else if (tasMode == TAS_PLAYBACK) {
        tasPlaybackPosition = static_cast<size_t>(std::min<uint64_t>(rewindHistory.tasCursor(), tasFrames.size()));
    }
    if (!muted && audioDevice && !rewindAudioScratch.empty()) {
        // Maintain a low-latency queue while moving backward at one frame per tick.
        if (sdl.GetQueuedAudioSize(audioDevice) > static_cast<Uint32>(audioSampleRate / 8 * sizeof(int16_t)))
            sdl.ClearQueuedAudio(audioDevice);
        sdl.QueueAudio(audioDevice, rewindAudioScratch.data(),
            static_cast<Uint32>(rewindAudioScratch.size() * sizeof(int16_t)));
    }
    return true;
}

void App::queueAudioForSpeed(const std::vector<int16_t>& input, double multiplier) {
    if (muted || !audioDevice || input.empty()) return;
    speedResampler.append(input, multiplier, resampledAudioScratch);
    if (!resampledAudioScratch.empty()) {
        sdl.QueueAudio(audioDevice, resampledAudioScratch.data(),
                       static_cast<Uint32>(resampledAudioScratch.size() * sizeof(int16_t)));
        lastQueuedAudioSample = resampledAudioScratch.back();
    }
}

NesViewport App::gameViewport(int w,int h) const {
    return nesViewport(w,h,fullscreen ? 0 : MENU_BAR_H,fullscreen || !desktop::statusBar ? 0 : STATUS_BAR_H,stretched);
}
void App::mouseToOutput(int& x,int& y) const {
    int ww=0,wh=0,ow=0,oh=0;
    sdl.GetWindowSize(window,&ww,&wh); sdl.GetRendererOutputSize(renderer,&ow,&oh);
    if(ww>0 && wh>0) { x=int(double(x)*ow/ww); y=int(double(y)*oh/wh); }
}
void App::selectPortDevice(int port,bool zapper) {
    if(port==1&&zapper&&hasBasic()){toast("DISCONNECT BASIC KEYBOARD FIRST");return;}
    if (tasMode != TAS_IDLE) { toast("STOP TAS BEFORE CHANGING INPUT"); return; }
    if(extChoice[port]){detachExtended(port);extChoice[port]=0;}
    const bool changed = portZapper[port] != zapper || !portConnected[port] || portMat[port];
    portMat[port]=0;
    ciphernes_set_power_pad_connected(core,port,0);
    if(port==1)ciphernes_set_power_pad_connected(core,2,0);
    if (zapper) { portConnected[port]=true; portZapper[port]=true; }
    else { portConnected[port]=true; portZapper[port]=false; }
    zapperHeld=zapperClick=false;
    ciphernes_set_zapper_connected(core,port,portZapper[port]);
    if (changed) clearRewindHistory();
    saveInputBindings(); updateTasMenuState();
    toast("PORT " + std::to_string(port+1) + (portZapper[port] ? " ZAPPER" : portConnected[port] ? " CONTROLLER" : " UNPLUGGED"));
}
// The 12 keypad positions are physical cells, left to right, top to bottom.
// Raw joystick buttons 1..12 provide an alternative for USB dance mats.
uint16_t App::readMat(int port) const {
    if(!matFocus || screenMode!=SCREEN_GAME || activeMenu>=0) return 0;
    int count=keyboardStateCount;const Uint8* keys=keyboardState;
    if(!keys) keys=sdl.GetKeyboardState(&count);
    uint16_t mask=0;
    for(int i=0;i<12;++i) {
        const auto key=matKeys[port][i];
        if((keys && key>0 && key<count && keys[key]) || padBindingDown(port,matPadBindings[port][i])) {
            const int physical=(portMat[port]&1)?(i/4)*4+3-i%4:i;
            mask|=uint16_t(1u<<physical);
        }
    }
    return mask;
}
void App::selectMat(int port,int mode) {
    if(port==1&&hasBasic()){toast("DISCONNECT BASIC KEYBOARD FIRST");return;}
    if(tasMode!=TAS_IDLE) {toast("STOP TAS BEFORE CHANGING INPUT");return;}
    if(extChoice[port]){toast("DISCONNECT EXTENDED DEVICE FIRST");return;}
    const int old=portMat[port];const bool oldGun=portZapper[port];
    ciphernes_set_power_pad_connected(core,port,0);
    if(port==1)ciphernes_set_power_pad_connected(core,2,0);
    ciphernes_set_zapper_connected(core,port,0);
    if(!ciphernes_set_power_pad_connected(core,mode>=3?2:port,1)) {
        if(old)ciphernes_set_power_pad_connected(core,old>=3?2:port,1);
        if(oldGun)ciphernes_set_zapper_connected(core,port,1);
        toast("MAT CONFLICTS WITH CONNECTED PERIPHERAL");return;
    }
    portMat[port]=mode;portConnected[port]=true;portZapper[port]=false;
    clearRewindHistory();saveInputBindings();updateTasMenuState();
    toast(std::string(mode>=3?"FAMILY TRAINER":"POWER PAD")+(mode&1?" SIDE A":" SIDE B")+" - NUMPAD / USB MAT",3000);
}
void App::configureBasic(){
    const bool want=basicSelection==1||(basicSelection==0&&basicAutoDetected);
    if(want){
        if(portMat[1]||portZapper[1]){portMat[1]=0;portZapper[1]=false;ciphernes_set_power_pad_connected(core,1,0);ciphernes_set_power_pad_connected(core,2,0);ciphernes_set_zapper_connected(core,1,0);}
        if(!ciphernes_set_family_keyboard_connected(core,1))toast("KEYBOARD CONFLICTS WITH EXPANSION DEVICE");
    }else ciphernes_set_family_keyboard_connected(core,0);
    basicCapture=true;basicVirtual={};basicMomentary=-1;basicPulse=-1;basicRemapIndex=-1;basicRemap=false;
}
void App::updateBasic(){
    if(!hasBasic())return;
    std::array<uint8_t,9> rows{};
    if(matFocus&&screenMode==SCREEN_GAME&&activeMenu<0){
        auto v=basicVirtual;if(basicMomentary>=0)v[basicMomentary/8]|=uint8_t(1u<<(basicMomentary%8));if(basicPulse>=0)v[basicPulse/8]|=uint8_t(1u<<(basicPulse%8));basicPulse=-1;
        int n=keyboardStateCount;auto keys=keyboardState;if(!keys)keys=sdl.GetKeyboardState(&n);
        rows=familyMatrix(basicCapture?keys:nullptr,n,basicMap,v);
    }
    for(int r=0;r<9;++r)ciphernes_set_family_keyboard_row(core,r,rows[r]);
}
static SDL_Rect basicKeyRect(int i,int w,int h){int cw=std::min(95,(w-40)/8),rh=26;return {(w-cw*8)/2+(i%8)*cw,h-STATUS_BAR_H-9*rh-18+(i/8)*rh,cw-3,rh-3};}
void App::drawBasic(int w,int h){
    const auto r=basicKeyRect(0,w,h);drawPanel(sdl,renderer,{r.x-8,r.y-32,8*(r.w+3)+16,9*(r.h+3)+40},13,24,37);
    std::string status=basicRemapIndex>=0?"PRESS HOST KEY FOR "+std::string(familyLabels[basicRemapIndex]):basicRemap?"CLICK KEY TO REMAP":"FAMILY BASIC - CLICK KEYS / SHIFT TO LATCH";
    drawText(sdl,renderer,r.x,r.y-24,status,2,230,235,240);
    auto rows=familyMatrix(basicCapture&&matFocus?keyboardState:nullptr,keyboardStateCount,basicMap,basicVirtual);
    for(int i=0;i<72;++i){auto box=basicKeyRect(i,w,h);bool on=(rows[i/8]&(1u<<(i%8)))||basicMomentary==i;drawButton(sdl,renderer,box,familyLabels[i],on||pointInRect(mouseX,mouseY,box));}
}
bool App::basicClick(int x,int y,int w,int h){
    for(int i=0;i<72;++i)if(pointInRect(x,y,basicKeyRect(i,w,h))){if(basicRemap){basicRemapIndex=i;toast("PRESS HOST KEY TO MAP");}else if(i==5||i==59||i==60||i==61)basicVirtual[i/8]^=uint8_t(1u<<(i%8));else {basicMomentary=i;basicPulse=i;}return true;}return false;
}
static SDL_Rect tapeButtonRect(int i,int w){int cw=std::min(86,(w-40)/10);return {(w-cw*10)/2+i*cw,MENU_BAR_H+30,cw-3,26};}
static SDL_Rect tapeSeekRect(int w){auto a=tapeButtonRect(0,w);return {a.x,a.y+33,10*(a.w+3)-3,12};}
void App::drawTapePanel(int w,int h){
    (void)h;auto r=tapeButtonRect(0,w);auto seek=tapeSeekRect(w);drawPanel(sdl,renderer,{r.x-8,r.y-26,seek.w+16,80},13,24,37);
    int mode=ciphernes_tape_mode(core);uint64_t len=ciphernes_tape_length(core),pos=ciphernes_tape_position(core);auto rate=ciphernes_tape_rate(core);auto secs=[&](uint64_t t){return std::to_string(rate?t/rate:0)+"s";};
    std::string label=mode<0?"DATA RECORDER - NO TAPE":std::string("DATA RECORDER - ")+(mode==1?"PLAY":mode==2?"REC":"STOP")+"  "+secs(pos)+" / "+secs(len);
    drawText(sdl,renderer,r.x,r.y-20,label,2,230,235,240);const char* labels[]={"NEW","OPEN","PLAY","REC","STOP","REW","END","SAVE","WAV","EJECT"};for(int i=0;i<10;++i){auto b=tapeButtonRect(i,w);drawButton(sdl,renderer,b,labels[i],pointInRect(mouseX,mouseY,b)||(i==2&&mode==1)||(i==3&&mode==2));}
    drawPanel(sdl,renderer,seek,40,53,64);if(len){seek.w=int(std::min<uint64_t>(pos,len)*uint64_t(seek.w)/len);if(seek.w>0)fillUi(sdl,renderer,seek,desktop::theme().accent);}
}
bool App::tapePanelClick(int x,int y,int w,int h){(void)h;for(int i=0;i<10;++i)if(pointInRect(x,y,tapeButtonRect(i,w))){basicCommand(CMD_TAPE_NEW+i);return true;}auto r=tapeSeekRect(w);if(pointInRect(x,y,r)){if(saveTape(false,true)){uint64_t len=ciphernes_tape_length(core);ciphernes_tape_seek(core,len*uint64_t(x-r.x)/uint64_t(r.w));clearRewindHistory();}return true;}return false;}
bool App::saveTape(bool wav,bool automatic){
    if(!core||ciphernes_tape_mode(core)<0)return true;
    uint32_t n=ciphernes_tape_export(core,nullptr,0);if(n<16)return false;
    std::vector<uint8_t> data(n);if(ciphernes_tape_export(core,data.data(),n)!=n)return false;
    if(automatic&&(data==tapeLastSaved||n==16))return true;
    if(wav){FamilyBasicTape t;if(!t.decode(data.data(),data.size())||!family_wav::exportPcm(t,data)){toast("WAV EXPORT FAILED / SIZE LIMIT");return false;}}
    std::error_code ec;std::filesystem::create_directories("Cassettes",ec);if(ec){toast("CANNOT CREATE CASSETTE FOLDER");return false;}
    std::string path,ext=wav?".wav":".cnt";for(unsigned i=1;;++i){path="Cassettes/tape_"+std::to_string(i)+ext;if(!fileExists(path))break;}
    if(!writeBinary(path+".tmp",data)||std::rename((path+".tmp").c_str(),path.c_str())!=0){std::remove((path+".tmp").c_str());toast("CASSETTE SAVE FAILED");return false;}
    if(!wav)tapeLastSaved=std::move(data);toast("SAVED "+path,3500);return true;
}
bool App::openTape(const std::string& path){
    if(!hasBasic()||tasMode!=TAS_IDLE)return false;
    std::error_code ec;auto size=std::filesystem::file_size(path,ec);if(ec||size>64000044u){toast("INVALID OR OVERSIZED CASSETTE");return false;}
    auto bytes=readBinary(path);if(hasExtension(path,".wav")){FamilyBasicTape t;if(!family_wav::import(bytes,ciphernes_get_timing_region(core),t)){toast("UNSUPPORTED WAV");return false;}bytes=t.encode();}
    FamilyBasicTape t;if(!t.decode(bytes.data(),bytes.size())){toast("INVALID CASSETTE");return false;}
    if(!saveTape(false,true))return false;
    if(!ciphernes_tape_import(core,bytes.data(),uint32_t(bytes.size()))){toast("CASSETTE OPEN FAILED");return false;}
    tapeLastSaved=std::move(bytes);clearRewindHistory();toast("CASSETTE INSERTED");return true;
}
void App::basicCommand(int cmd){
    if(!romLoaded||isNsf()||tasMode!=TAS_IDLE){toast("LOAD GAME / STOP TAS FIRST");return;}
    if(cmd>=CMD_BASIC_AUTO&&cmd<=CMD_BASIC_OFF){if(!saveTape(false,true))return;basicSelection=cmd-CMD_BASIC_AUTO;configureBasic();clearRewindHistory();saveInputBindings();updateTasMenuState();toast(hasBasic()?"FAMILY BASIC KEYBOARD CONNECTED":"FAMILY BASIC KEYBOARD DISCONNECTED");return;}
    if(!hasBasic()){toast("CONNECT FAMILY BASIC KEYBOARD FIRST");return;}
    if(cmd==CMD_BASIC_CAPTURE){basicCapture=!basicCapture;basicVirtual={};basicMomentary=-1;basicPulse=-1;toast(basicCapture?"BASIC KEYBOARD CAPTURED":"HOST SHORTCUTS ENABLED");return;}
    if(cmd==CMD_BASIC_KEYS){basicOverlay=!basicOverlay;basicVirtual={};basicMomentary=-1;basicPulse=-1;basicRemapIndex=-1;basicRemap=false;return;}
    if(cmd==CMD_BASIC_REMAP){basicOverlay=true;basicRemap=!basicRemap;basicRemapIndex=-1;basicVirtual={};return;}
    if(cmd==CMD_BASIC_DEFAULTS){basicMap=familyKeys;saveInputBindings();toast("DEFAULT BASIC KEYBOARD MAPPING");return;}
    if(cmd==CMD_TAPE_PANEL){tapePanel=!tapePanel;return;}
    if(cmd==CMD_TAPE_OPEN){nesui::NativeChooser chooser;resetAudioQueue(false);auto c=chooser.choose("Open cassette",std::filesystem::absolute("Cassettes"),false,{"*.cnt","*.CNT","*.wav","*.WAV"});if(c.result==nesui::NativeChoice::Selected)openTape(c.path.string());nextFrameAt=nowSeconds();resetAudioQueue(!paused);return;}
    if(cmd==CMD_TAPE_SAVE||cmd==CMD_TAPE_WAV){saveTape(cmd==CMD_TAPE_WAV);return;}
    int action=-1;switch(cmd){case CMD_TAPE_NEW:action=5;break;case CMD_TAPE_PLAY:action=1;break;case CMD_TAPE_RECORD:action=2;break;case CMD_TAPE_STOP:action=0;break;case CMD_TAPE_REWIND:action=3;break;case CMD_TAPE_END:action=4;break;case CMD_TAPE_EJECT:action=6;break;}
    if(action<0)return;if((action==5||action==6||action==3||action==4||action==0)&&!saveTape(false,true))return;
    if(!ciphernes_tape_command(core,action)){toast(action==2?"RECORD REQUIRES END OF SAME-REGION TAPE":"CASSETTE TRANSPORT UNAVAILABLE");return;}
    if(action==5||action==6)tapeLastSaved.clear();clearRewindHistory();
    toast(action==0?"TAPE STOPPED":action==1?"TAPE PLAYING":action==2?"TAPE RECORDING":action==3?"TAPE REWOUND":action==4?"END OF TAPE":action==5?"NEW CASSETTE":"CASSETTE EJECTED");
}
void App::updateMats() {
    // Detach devices no longer selected before attaching the desired ones.
    for(int p=0;p<2;++p) if(portMat[p]==0||portMat[p]>=3) ciphernes_set_power_pad_connected(core,p,0);
    if(portMat[1]<3)ciphernes_set_power_pad_connected(core,2,0);
    for(int p=0;p<2;++p) if(portMat[p]) {
        const int slot=portMat[p]>=3?2:p;
        ciphernes_set_zapper_connected(core,p,0);
        if(ciphernes_set_power_pad_connected(core,slot,1)) ciphernes_set_power_pad_input(core,slot,readMat(p));
        else {portMat[p]=0;toast("MAT DISCONNECTED: PERIPHERAL CONFLICT");updateTasMenuState();}
    }
}
void App::updateZappers() {
    int x=-1,y=-1;
    if (hasZapper() && zapperInside && screenMode==SCREEN_GAME && activeMenu<0) {
        int w=0,h=0,mx=0,my=0; sdl.GetRendererOutputSize(renderer,&w,&h);
        sdl.GetMouseState(&mx,&my); mouseToOutput(mx,my);
        nesAim(gameViewport(w,h),mx,my,x,y);
        if (my < MENU_BAR_H && (!fullscreen || menuSlide>0)) x=y=-1;
    }
    for (int port=0;port<2;++port) {
        ciphernes_set_zapper_connected(core,port,portZapper[port]);
        if (portZapper[port]) ciphernes_set_zapper_input(core,port,x,y,zapperHeld || zapperClick);
    }
    zapperClick=false;
}
void App::runOneFrame(bool unpaced) {
    if(isNsf()){
        if(!ciphernes_nsf_is_stopped(core)){ciphernes_run_frame(core);drainAudio(!muted&&!unpaced,false);if(nsfAutoNext&&ciphernes_nsf_elapsed(core)>=nsfTrackEnd())nsfAdvance(1,true);}
        return;
    }
    const bool wasGenieMenu=ggMenuActive();
    if(!wasGenieMenu){updateMats();updateBasic();updateZappers();updateExtended();}
    // The microphone is cartridge-mounted, independent of controller ports.
    // These keys expose its two switches and a virtual ADC test level; no
    // host audio capture is requested or implied.
    if(ciphernes_has_karaoke_input(core)) {
        const bool active=matFocus&&screenMode==SCREEN_GAME&&activeMenu<0;
        auto down=[&](int k){return active&&keyboardState&&k<keyboardStateCount&&keyboardState[k];};
        ciphernes_set_karaoke_input(core,uint8_t((down(SDL_SCANCODE_7)?1:0)|(down(SDL_SCANCODE_8)?2:0)),down(SDL_SCANCODE_9)?1:0);
    }
    uint8_t p1 = readPad(0), p2 = readPad(1);

    const bool playingTasFrame = tasMode == TAS_PLAYBACK && tasPlaybackPosition < tasFrames.size();
    if (playingTasFrame) {
        p1 = tasFrames[tasPlaybackPosition].port1;
        p2 = tasFrames[tasPlaybackPosition].port2;
    } else if (tasMode == TAS_RECORDING) {
        tasFrames.push_back(TasInputFrame(p1, p2));
    }

    arcadeFrame();
    ciphernes_run_frame_with_input(core, p1, p2);
    if(wasGenieMenu&&!ggMenuActive()){ syncArcade(); clearRewindHistory(); updateTasMenuState(); toast("GAME GENIE: "+std::to_string(ciphernes_game_genie_boot_code_count(core))+" TEMPORARY CODES"); }
    restoredDisplayVisible = false; restoredDisplay.clear();
    frameTextureDirty = true;

    const bool recordingVideo = avi.isOpen();
    if(extChoice[0]==10)flushPianoOutput();
    drainAudio(!muted && !unpaced, recordingVideo);
    if (recordingVideo) {
        const uint32_t* frame = presentationFrame(core);
        if (recordWithTimer || recordWithToast) {
            videoFrameScratch.assign(frame, frame + NES_W * NES_H);
            if (recordWithTimer) {
                Uint32 elapsed = (sdl.GetTicks() - recordingStartedAt) / 1000; char timer[24];
                std::snprintf(timer, sizeof(timer), "REC %02u:%02u", elapsed / 60, elapsed % 60);
                drawCpuText(&videoFrameScratch[0], 5, 5, timer, 1, 0xFFFFFF55u);
            }
            if (recordWithToast && toastUntil && Sint32(toastUntil - sdl.GetTicks()) > 0) {
                int x = std::max(2, (NES_W - textWidth(toastText, 1)) / 2);
                drawCpuText(&videoFrameScratch[0], x, NES_H - 12, toastText, 1, 0xFFFFFF80u);
            }
            frame = &videoFrameScratch[0];
        }
        avi.addFrame(frame);
        if (!audioScratch.empty()) avi.addAudio(&audioScratch[0], static_cast<int>(audioScratch.size()));
    }
    if (playingTasFrame) {
        ++tasPlaybackPosition;
        if (tasPlaybackPosition >= tasFrames.size()) stopTasPlayback(true);
    }
    captureRewindFrame();
}

std::vector<unsigned char> App::captureState(bool persistBatterySave) {
    std::vector<unsigned char> state;
    if (!romLoaded) return state;
    if (stateBufferCapacity < 4096u) {
        const uint32_t needed = ciphernes_get_state_size(core);
        stateBufferCapacity = needed > UINT32_MAX - 4096u ? needed : needed + 4096u;
    }
    state.resize(stateBufferCapacity);
    uint32_t written = persistBatterySave ? ciphernes_save_state(core, &state[0], static_cast<uint32_t>(state.size())) :
            ciphernes_save_state_transient(core, &state[0], static_cast<uint32_t>(state.size()));
    if (!written) {
        const uint32_t needed = ciphernes_get_state_size(core);
        stateBufferCapacity = needed > UINT32_MAX - 4096u ? needed : needed + 4096u;
        state.resize(stateBufferCapacity);
        written = persistBatterySave ? ciphernes_save_state(core, &state[0], static_cast<uint32_t>(state.size())) :
            ciphernes_save_state_transient(core, &state[0], static_cast<uint32_t>(state.size()));
    }
    if (!written) { state.clear(); return state; }
    state.resize(written);
    if (written <= UINT32_MAX - 4096u && stateBufferCapacity < written + 4096u) stateBufferCapacity = written + 4096u;
    return state;
}

bool App::restoreState(const std::vector<unsigned char>& state) {
    if (!romLoaded || state.empty()) return false;
    const bool restored = ciphernes_load_state(core, &state[0], state.size()) != 0;
    if (restored) {frameTextureDirty = true; arcadeCancel();syncExtended();}
    return restored;
}

void App::saveState() {
    if(ggMenuActive()){toast("FINISH GAME GENIE ENTRY FIRST");return;}
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    if (rewindShowingFrame) commitRewindBranch();
    std::vector<unsigned char> state = captureState(true); if (state.empty()) { toast("SAVE STATE FAILED"); return; }
    // Versioned frontend metadata: preserve the exact rendered frame AND the
    // full TAS input prefix. The framebuffer is not part of the core save blob.
    std::vector<unsigned char> tasMetadata;
    const char frontendMarker[8] = { 'C', 'N', 'S', 'S', 'M', '0', '2', '!' };
    tasMetadata.insert(tasMetadata.end(), frontendMarker, frontendMarker + 8);
    const uint32_t* image = restoredDisplayVisible && restoredDisplay.size() == NES_W * NES_H ? restoredDisplay.data() : presentationFrame(core);
    const std::vector<uint8_t> compressedImage = ciphernes_rewind::pack(reinterpret_cast<const uint8_t*>(image), NES_W * NES_H * 4u);
    appendU32LE(tasMetadata, static_cast<uint32_t>(romBase.size()));
    appendU32LE(tasMetadata, static_cast<uint32_t>(compressedImage.size()));
    const bool recordingInputs = tasMode == TAS_RECORDING;
    appendU64LE(tasMetadata, recordingInputs ? static_cast<uint64_t>(tasFrames.size()) : UINT64_MAX);
    tasMetadata.insert(tasMetadata.end(), romBase.begin(), romBase.end());
    tasMetadata.insert(tasMetadata.end(), compressedImage.begin(), compressedImage.end());
    if (recordingInputs) {
        for (size_t i = 0; i < tasFrames.size(); ++i) {
            tasMetadata.push_back(tasFrames[i].port1);
            tasMetadata.push_back(tasFrames[i].port2);
        }
    }
    std::vector<unsigned char> nss;
    nss.push_back(0); nss.push_back(1); appendU32BE(nss, state.size()); appendU32BE(nss, static_cast<uint32_t>(tasMetadata.size()));
    const char marker[] = "SAVE_STATE_NSS_CIPHERNES_JACOB_HODGKINS";
    nss.insert(nss.end(), marker, marker + sizeof(marker) - 1); nss.insert(nss.end(), state.begin(), state.end());
    nss.insert(nss.end(), tasMetadata.begin(), tasMetadata.end());
    std::ostringstream path; path << "SaveState/" << romBase << stateSlot << ".nss";
    toast(writeBinary(path.str(), nss) ? "SAVED STATE SLOT " + std::to_string(stateSlot) : "COULD NOT WRITE STATE");
}

void App::loadState() {
    if(ggMenuActive()){toast("FINISH GAME GENIE ENTRY FIRST");return;}
    if(!saveTape(false,true))return;
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::ostringstream path; path << "SaveState/" << romBase << stateSlot << ".nss";
    std::vector<unsigned char> bytes = readBinary(path.str()); if (bytes.empty()) { toast("NO STATE IN THIS SLOT"); return; }
    std::vector<unsigned char> state;
    bool hasTasPrefix = false;
    bool oldTasMarker = false;
    bool hasRestoredFrame = false;
    std::vector<uint32_t> savedFrame;
    std::vector<TasInputFrame> restoredInputs;
    if (bytes.size() >= 10) {
        const uint32_t ss = readU32BE(&bytes[2]), rs = readU32BE(&bytes[6]);
        if (uint64_t(ss) + rs <= bytes.size() && bytes.size() >= 10u + uint64_t(ss) + rs) {
            const size_t start = bytes.size() - size_t(ss) - size_t(rs);
            state.assign(bytes.begin() + start, bytes.begin() + start + ss);
            const size_t meta = start + ss;
            const char marker[8] = { 'C', 'N', 'S', 'S', 'M', '0', '2', '!' };
            const char oldMarker[8] = { 'P', 'N', 'T', 'A', 'S', 'P', 'O', 'S' };
            if (rs >= 24 && std::memcmp(&bytes[meta], marker, 8) == 0) {
                const uint32_t nameLen = readU32LE(&bytes[meta + 8]);
                const uint32_t imageLen = readU32LE(&bytes[meta + 12]);
                const uint64_t count = readU64LE(&bytes[meta + 16]);
                const uint64_t prefix = 24ull + nameLen + imageLen;
                if (prefix <= rs && count <= 20000000ull &&
                    (count == UINT64_MAX ? uint64_t(rs) == prefix : count * 2ull == uint64_t(rs) - prefix) &&
                    std::string(bytes.begin() + meta + 24, bytes.begin() + meta + 24 + nameLen) == romBase) {
                    const size_t imageStart = meta + 24 + nameLen;
                    const std::vector<uint8_t> encoded(bytes.begin() + imageStart, bytes.begin() + imageStart + imageLen);
                    std::vector<uint8_t> decoded;
                    if (ciphernes_rewind::unpack(encoded, decoded, NES_W * NES_H * 4u)) {
                        savedFrame.resize(NES_W * NES_H);
                        std::memcpy(savedFrame.data(), decoded.data(), decoded.size());
                        hasRestoredFrame = true;
                        if (count != UINT64_MAX) {
                            hasTasPrefix = true;
                            restoredInputs.reserve(static_cast<size_t>(count));
                            for (size_t i = 0, at = meta + static_cast<size_t>(prefix); i < count; ++i, at += 2)
                                restoredInputs.push_back(TasInputFrame(bytes[at], bytes[at + 1]));
                        }
                    }
                }
            } else if (rs >= 16 && std::memcmp(&bytes[meta], oldMarker, 8) == 0) oldTasMarker = true;
        }
    }
    if (state.empty() && bytes.size() >= 16 && std::memcmp(&bytes[0], "PNSS", 4) == 0) {
        uint32_t size = readU32LE(&bytes[12]); if (size && size + 16u <= bytes.size()) state.assign(bytes.begin() + 16, bytes.begin() + 16 + size);
    }
    if (state.empty()) state = bytes;
    if (state.size() >= 8 && readU32LE(&state[4]) + 8u == state.size()) state.erase(state.begin(), state.begin() + 8);
    if (tasMode == TAS_RECORDING && !hasTasPrefix) {
        toast(oldTasMarker ? "OLD TAS STATE HAS NO INPUT PREFIX" : "STATE IS NOT TAS-BRANCH COMPATIBLE", 3000);
        return;
    }
    if (tasMode == TAS_PLAYBACK) { toast("STOP TAS PLAYBACK BEFORE LOADING A STATE", 2800); return; }
    if (restoreState(state)) {
        if (tasMode == TAS_RECORDING) tasFrames.swap(restoredInputs);
        clearRewindHistory();
        if (hasRestoredFrame) {
            restoredDisplay.swap(savedFrame);
            restoredDisplayVisible = true;
            audioScratch.clear();
            const std::vector<unsigned char> baseline = captureState();
            if (!baseline.empty()) rewindHistory.append(baseline, restoredDisplay.data(), audioScratch, tasFrames.size());
        }
        resetAudioQueue(!paused); toast("LOADED STATE SLOT " + std::to_string(stateSlot));
    } else toast("LOAD STATE FAILED");
}

void App::takeScreenshot() {
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::string prefix = "Screenshots/" + romBase; std::string path = prefix + ".png";
    for (int i = 1; fileExists(path); ++i) path = prefix + "_" + std::to_string(i) + ".png";
    if(isNsf()){int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);std::vector<uint32_t> pixels(size_t(w)*h);bool ok=w>0&&h>0&&sdl.RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,pixels.data(),w*4)==0&&writePng(path,pixels.data(),w,h);toast(ok?"SAVED "+baseName(path):"SCREENSHOT FAILED");return;}
    toast(writePng(path, presentationFrame(core), NES_W, NES_H) ? "SAVED " + baseName(path) : "SCREENSHOT FAILED");
}

void App::toggleRecording() {
    if(isNsf()){nsfStartWav();return;}
    if (avi.isOpen()) { stopRecording(); return; }
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::string directory = customAviOutput && !customAviDirectory.empty() ? customAviDirectory : "Videos";
    makeDir(directory); std::string prefix = directory + "/" + romBase; std::string path = prefix + ".avi";
    for (int i = 1; fileExists(path); ++i) path = prefix + "_" + std::to_string(i) + ".avi";
    if (avi.open(path, NES_W, NES_H, ciphernes_get_timing_region(core) != 0 ? 50 : 60, 44100)) { currentVideoPath = path; recordingStartedAt = sdl.GetTicks(); toast("RECORDING STARTED"); updateTitle(); }
    else toast("RECORDING FAILED");
}

void App::stopRecording() {
    if (!avi.isOpen()) return;
    avi.close(); toast("SAVED " + baseName(currentVideoPath), 2200); currentVideoPath.clear(); updateTitle();
}

void App::toggleCheats() {
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    cheatsEnabled = !cheatsEnabled; clearRewindHistory(); loadCheats(); applyCheats(); toast(cheatsEnabled ? "CHEATS ENABLED" : "CHEATS DISABLED");
}

void App::loadCheats() {
    cheats.clear(); if (!romLoaded) return;
    std::vector<unsigned char> bytes = readBinary("Cheats/" + romBase + ".ggc");
    if (bytes.empty()) { saveCheats(); return; }
    std::string text(bytes.begin(), bytes.end()); size_t pos = 0;
    while (true) {
        size_t a = text.find("<Cheat>", pos), b = a == std::string::npos ? std::string::npos : text.find("</Cheat>", a);
        if (a == std::string::npos || b == std::string::npos) break;
        std::string block = text.substr(a, b - a); GameGenieCheat c; c.name = xmlTag(block, "Name"); c.code = xmlTag(block, "Code");
        c.enabled = lowerText(xmlTag(block, "Enabled")).find('y') != std::string::npos;
        c.code.erase(std::remove_if(c.code.begin(), c.code.end(), [](char ch){ return std::isspace(static_cast<unsigned char>(ch)); }), c.code.end());
        if (!c.name.empty() || !c.code.empty()) cheats.push_back(c); pos = b + 8;
    }
}

bool App::saveCheats() {
    if (!romLoaded) return false; std::ostringstream out; out << "<GameGeine Cheats>\r\n";
    for (size_t i = 0; i < cheats.size(); ++i) out << "<Cheat>\r\n<Name>" << xmlEscape(cheats[i].name) << "</Name>\r\n<Code>" << xmlEscape(cheats[i].code)
        << "</Code>\r\n<Enabled>" << (cheats[i].enabled ? "Y" : "N") << "</Enabled>\r\n</Cheat>\r\n";
    out << "</GameGeine Cheats>\r\n"; return writeTextFile("Cheats/" + romBase + ".ggc", out.str());
}

void App::applyCheats() {
    if (!romLoaded || !cheatsEnabled) { ciphernes_clear_game_genie(core); return; }
    std::vector<const char*> active; for (size_t i = 0; i < cheats.size(); ++i) if (cheats[i].enabled && !cheats[i].code.empty()) active.push_back(cheats[i].code.c_str());
    if (active.empty()) ciphernes_clear_game_genie(core); else ciphernes_set_game_genie_codes(core, &active[0], active.size());
}

bool App::decodeGameGenie(const std::string& raw, uint16_t& address, uint8_t& value, bool& hasCompare, uint8_t& compare) const {
    const std::string alphabet = "APZLGITYEOXUKSVN"; std::string code;
    for (size_t i = 0; i < raw.size(); ++i) { char c = char(std::toupper(static_cast<unsigned char>(raw[i]))); if (c != '-' && !std::isspace(static_cast<unsigned char>(c))) code += c; }
    if (code.size() != 6 && code.size() != 8) return false; int n[8] = {0};
    for (size_t i = 0; i < code.size(); ++i) { size_t p = alphabet.find(code[i]); if (p == std::string::npos) return false; n[i] = int(p); }
    address = uint16_t(0x8000 | ((n[3]&7)<<12) | ((n[5]&7)<<8) | ((n[4]&8)<<8) | ((n[2]&7)<<4) | ((n[1]&8)<<4) | (n[4]&7) | (n[3]&8));
    hasCompare = code.size() == 8; compare = 0;
    if (!hasCompare) value = uint8_t(((n[1]&7)<<4)|((n[0]&8)<<4)|(n[0]&7)|(n[5]&8));
    else { value=uint8_t(((n[1]&7)<<4)|((n[0]&8)<<4)|(n[0]&7)|(n[7]&8)); compare=uint8_t(((n[7]&7)<<4)|((n[6]&8)<<4)|(n[6]&7)|(n[5]&8)); }
    return true;
}

bool App::encodeGameGenie(std::string& code) const {
    unsigned int address = 0, value = 0, compare = 0; char tail = 0;
    if (std::sscanf(ggAddress.c_str(), "%x%c", &address, &tail) < 1 || address < 0x8000 || address > 0xFFFF) return false;
    if (std::sscanf(ggValue.c_str(), "%x%c", &value, &tail) < 1 || value > 0xFF) return false;
    bool hc = !ggCompare.empty(); if (hc && (std::sscanf(ggCompare.c_str(), "%x%c", &compare, &tail) < 1 || compare > 0xFF)) return false;
    const char* a="APZLGITYEOXUKSVN"; int n4=(address&7)|(((address>>11)&1)<<3), n3=((address>>12)&7)|(((address>>3)&1)<<3);
    int n2=(address>>4)&7, n1=((value>>4)&7)|(((address>>7)&1)<<3), n0=(value&7)|(((value>>7)&1)<<3); char out[9];
    out[0]=a[n0];out[1]=a[n1];out[2]=a[n2];out[3]=a[n3];out[4]=a[n4];
    if(!hc){out[5]=a[((address>>8)&7)|(((value>>3)&1)<<3)];out[6]=0;}
    else{out[5]=a[((address>>8)&7)|(((compare>>3)&1)<<3)];out[6]=a[(compare&7)|(((compare>>7)&1)<<3)];out[7]=a[((compare>>4)&7)|(((value>>3)&1)<<3)];out[8]=0;}
    code=out; return true;
}

namespace {
constexpr const char* ggInstalledPath="GG/GameGenie.nes";
std::vector<unsigned char> readValidatedGenie(const std::string& path){
    std::error_code ec;
    const auto size=std::filesystem::file_size(path,ec);
    if(ec||(size!=24592&&size!=286736&&size!=286880))return {};
    std::ifstream in(path,std::ios::binary);
    std::vector<unsigned char> data(static_cast<size_t>(size));
    if(!in.read(reinterpret_cast<char*>(data.data()),data.size())||in.peek()!=EOF||!ciphernes_validate_game_genie_boot_rom(data.data(),uint32_t(data.size())))return {};
    return data;
}
}
void App::refreshGameGenie(){
    ggRomAvailable=!readValidatedGenie(ggInstalledPath).empty();
    if(!ggRomAvailable)ggBootEnabled=false;
    updateTasMenuState();
}
bool App::importGameGenie(const std::string& path){
    auto data=readValidatedGenie(path);
    if(data.empty()){toast("UNRECOGNIZED GAME GENIE ROM - SHA-256 REJECTED");return false;}
    std::error_code ec;std::filesystem::create_directories("GG",ec);
    if(ec){toast("GAME GENIE FOLDER CREATION FAILED");return false;}
    char tmp[]="GG/.import-XXXXXX";
    const int fd=mkstemp(tmp);
    if(fd<0){toast("GAME GENIE IMPORT FAILED");return false;}
    size_t done=0;
    while(done<data.size()){
        auto n=::write(fd,data.data()+done,data.size()-done);
        if(n<0&&errno==EINTR)continue;
        if(n<=0)break;
        done+=size_t(n);
    }
    const int closed=::close(fd);
    if(done!=data.size()||closed||readValidatedGenie(tmp)!=data||std::rename(tmp,ggInstalledPath)!=0){std::remove(tmp);toast("GAME GENIE IMPORT FAILED");return false;}
    refreshGameGenie();toast("GAME GENIE ROM IMPORTED");return true;
}
void App::startGameGenieForLoad(bool previouslyEnabled){
    ggLoadNotice.clear();
    const bool requested=ggBootEnabled&&!isNsf()&&!ciphernes_is_fds(core);
    cheatsEnabled=requested&&previouslyEnabled;
    if(cheatsEnabled)loadCheats();else cheats.clear();
    applyCheats();
    if(!requested)return;
    auto image=readValidatedGenie(ggInstalledPath);
    if(image.empty()){refreshGameGenie();ggLoadNotice="GAME GENIE MISSING OR INVALID - NORMAL BOOT";return;}
    if(!ciphernes_begin_game_genie_boot(core,image.data(),uint32_t(image.size())))ggLoadNotice="GAME GENIE UNSUPPORTED FOR THIS CARTRIDGE";
}

#include "vs_dual_desktop.inl"

void App::openBrowser(int kind) {
    // Release SDL UI menus before displaying the operating system's dialog.
    activeMenu = activeSubmenu = -1;
    resetAudioQueue(false);
    nesui::NativeChooser chooser;
    auto choice=chooser.choose(kind==9?"Import Game Genie ROM":kind==8?"Choose audio output folder":kind==7?"Open NSF":kind==4?"Choose AVI output folder":kind==5?"Open CipherNES TAS recording":kind==6?"Import FDS BIOS":"Open NES ROM",kind==4?std::filesystem::absolute("Videos"):std::filesystem::path(),(kind==4||kind==8),kind==7?std::vector<const char*>{"*.nsf","*.NSF","*.nsfe","*.NSFE","*.nsf2","*.NSF2","*.zip","*.ZIP"}:kind==5?std::vector<const char*>{"*.ci"}:(kind==6||kind==9)?std::vector<const char*>{"*.rom","*.bin","*.ROM","*.BIN","*.nes","*.NES"}:std::vector<const char*>{"*.nes","*.NES","*.unf","*.unif","*.fds","*.qd","*.zip","*.ZIP"});
    std::string path;
    if(choice.result==nesui::NativeChoice::Selected) path=choice.path.string();
    else if(choice.result==nesui::NativeChoice::Unavailable){if(std::system("command -v zenity >/dev/null 2>&1")==0||std::system("command -v kdialog >/dev/null 2>&1")==0)path=nativeSelectPath(kind,window);else toast("INSTALL LIBGTK-3-0 OR ZENITY",3500);}
    nextFrameAt=nowSeconds(); resetAudioQueue(!paused);
    if (path.empty()) return;
    if (kind == 9) {importGameGenie(path);}
    else if (kind == 6) {
        auto bytes=readBinary(path);
        if(bytes.size()!=8192){toast("FDS BIOS MUST BE 8192 BYTES");return;}
        if(!writeBinary("bios/disksys.rom.tmp",bytes)||std::rename("bios/disksys.rom.tmp","bios/disksys.rom")!=0){std::remove("bios/disksys.rom.tmp");toast("BIOS IMPORT FAILED");return;}
        toast("FDS BIOS IMPORTED - LOAD OR REOPEN DISK");
    } else if (kind == 0 || kind==7) loadRom(path,kind==7);
    else if(kind==8){nsfAudioFolder=path;saveInputBindings();toast("AUDIO FOLDER SET");}
    else if (kind == 4) { customAviDirectory = path; customAviOutput = true; saveInputBindings(); toast("AVI FOLDER SET"); }
    else if (kind == 5) startTasPlayback(path);
}

bool App::menuChecked(int command) const {
    if(command==CMD_BASIC_AUTO)return basicSelection==0;if(command==CMD_BASIC_ON)return basicSelection==1;if(command==CMD_BASIC_OFF)return basicSelection==2;if(command==CMD_BASIC_CAPTURE)return basicCapture;if(command==CMD_BASIC_KEYS)return basicOverlay;if(command==CMD_BASIC_REMAP)return basicRemap;
    if(command==CMD_TAPE_PANEL)return tapePanel;if(command==CMD_TAPE_PLAY)return ciphernes_tape_mode(core)==1;if(command==CMD_TAPE_RECORD)return ciphernes_tape_mode(core)==2;
    if(command==CMD_UI_COMPATIBILITY)return ciphernes_get_compatibility_mode(core)!=0;
    if(command==CMD_UI_STATUS)return desktop::statusBar;
    if(command>=CMD_UI_SYSTEM&&command<=CMD_UI_DARK)return desktop::appearance==command-CMD_UI_SYSTEM;
    if(command==CMD_UI_RGB||command==CMD_UI_COMPOSITE)return requestedCompositeVideo==(command==CMD_UI_COMPOSITE);
    if(command>=CMD_UI_NTSC&&command<=CMD_UI_DENDY)return requestedTimingRegion==command-CMD_UI_NTSC;
    if(command>=CMD_UI_MMC3_AUTO&&command<=CMD_UI_MMC3_SHARP)return requestedMmc3IrqProfile==(command==CMD_UI_MMC3_AUTO?-1:command==CMD_UI_MMC3_NEC?1:0);
    if(command==CMD_UI_PORT1||command==CMD_UI_PORT2)return preferencesPort==command-CMD_UI_PORT1;
    if (command == CMD_PAUSE) return paused;
    if (command == CMD_DEFAULT_AVI) return !customAviOutput;
    if (command == CMD_PORT1_NONE || command == CMD_PORT2_NONE) return !portConnected[command-CMD_PORT1_NONE];
    if (command == CMD_WINDOWED) return !fullscreen;
    if (command == CMD_FULLSCREEN) return fullscreen && !stretched;
    if (command == CMD_FULLSCREEN_STRETCHED) return fullscreen && stretched;
    if (command == CMD_PORT1_CONTROLLER) return portConnected[0] && !portZapper[0] && !portMat[0] && !extChoice[0]; if (command == CMD_PORT2_CONTROLLER) return portConnected[1] && !portZapper[1] && !portMat[1] && !extChoice[1];
    if(command>=CMD_PORT1_MAT_A && command<=CMD_PORT2_MAT_B) return portMat[(command-CMD_PORT1_MAT_A)/2]==1+(command-CMD_PORT1_MAT_A)%2;
    if(command==CMD_TRAINER_A || command==CMD_TRAINER_B)return portMat[1]==3+command-CMD_TRAINER_A;
    if (command == CMD_PORT1_ZAPPER) return portZapper[0]; if (command == CMD_PORT2_ZAPPER) return portZapper[1];
    if (command == CMD_RECORD_WITH_TOAST) return recordWithToast; if (command == CMD_RECORD_WITH_TIMER) return recordWithTimer;
     if (command == CMD_MUTE) return muted;
    if (command >= CMD_APU_PULSE1 && command <= CMD_APU_DMC) return (apuMask & (1u << (command - CMD_APU_PULSE1))) != 0;
    if (command == CMD_SPEED_100) return speedPercent == 100; if (command == CMD_SPEED_50) return speedPercent == 50; if (command == CMD_SPEED_25) return speedPercent == 25;
    if (command >= CMD_STATE_SLOT_1 && command <= CMD_STATE_SLOT_5) return stateSlot == command - CMD_STATE_SLOT_1 + 1;
    if (command == CMD_BOOT_GG) return ggBootEnabled;
    if (command == CMD_ENABLE_CHEATS) return cheatsEnabled;
    if (command == CMD_TAS_RESET_BEFORE_INPUT_RECORDING) return tasResetBeforeInputRecording;
    return false;
}

bool App::itemChecked(const MenuItemDef& item) const {
    return menuChecked(item.command);
}

void App::dispatchCommand(int command) {
    activeTextField=0; cheatEditMode=0;
    if(screenMode==SCREEN_CONTROLLER){resetInputBindings();loadInputBindings();screenMode=SCREEN_GAME;capturePort=captureIndex=-1;}
    activeMenu = activeSubmenu = menuKeyboardRow = submenuKeyboardRow = -1;
    if((command>=CMD_BASIC_AUTO&&command<=CMD_BASIC_DEFAULTS)||(command>=CMD_TAPE_NEW&&command<=CMD_TAPE_PANEL)){basicCommand(command);return;}
    if(screenMode==SCREEN_ARCADE){screenMode=SCREEN_GAME;arcadeCapture=-1;}
    switch (command) {
        case CMD_ARCADE_COIN1: case CMD_ARCADE_COIN2: case CMD_ARCADE_SERVICE: arcadeRequest(command-CMD_ARCADE_COIN1);break;
        case CMD_ARCADE_SETTINGS: if(hasArcade()){arcadeCancel();screenMode=SCREEN_ARCADE;arcadeCapture=-1;}break;
        case CMD_PREFERENCES: screenMode=SCREEN_PREFERENCES; preferenceFocus=-1; break;
        case CMD_SHORTCUTS: screenMode=SCREEN_SHORTCUTS; break;
        case CMD_UI_COMPATIBILITY: {
            if(tasMode!=TAS_IDLE){toast("STOP TAS FIRST");break;}
            auto old=ciphernes_active_compatibility_profile(core);
            ciphernes_set_compatibility_mode(core,!ciphernes_get_compatibility_mode(core));
            if(old!=ciphernes_active_compatibility_profile(core)){
                clearRewindHistory();resetAudioQueue(!paused);syncArcade();updateTasMenuState();
                toast("COMPATIBILITY CHANGED: GAME RESTARTED");
            }
            if(!saveInputBindings())toast("COULD NOT SAVE COMPATIBILITY SETTING");
            break;
        }
        case CMD_UI_STATUS: desktop::statusBar=!desktop::statusBar;saveInputBindings();break;
        case CMD_UI_SYSTEM: case CMD_UI_LIGHT: case CMD_UI_DARK: desktop::appearance=command-CMD_UI_SYSTEM;saveInputBindings();break;
        case CMD_UI_RGB: case CMD_UI_COMPOSITE: if(!romLoaded){requestedCompositeVideo=command==CMD_UI_COMPOSITE;ciphernes_enable_composite_video(core,requestedCompositeVideo);}break;
        case CMD_UI_NTSC: case CMD_UI_PAL: case CMD_UI_DENDY: if(!romLoaded&&ciphernes_set_timing_region(core,command-CMD_UI_NTSC)){requestedTimingRegion=command-CMD_UI_NTSC;updateTitle();}break;
        case CMD_UI_MMC3_AUTO: case CMD_UI_MMC3_NEC: case CMD_UI_MMC3_SHARP: if(!romLoaded)requestedMmc3IrqProfile=command==CMD_UI_MMC3_AUTO?-1:command==CMD_UI_MMC3_NEC?1:0;break;
        case CMD_UI_PORT1: case CMD_UI_PORT2: preferencesPort=command-CMD_UI_PORT1;break;
        case CMD_LOAD_ROM: openBrowser(0); break;
        case CMD_OPEN_DUAL: openDualDesktop(); break;
        case CMD_IMPORT_GG: openBrowser(9);break;
        case CMD_BOOT_GG: refreshGameGenie();if(ggRomAvailable){ggBootEnabled=!ggBootEnabled;toast(ggBootEnabled?"GAME GENIE BOOT ENABLED":"GAME GENIE BOOT DISABLED");}break;
        case CMD_LOAD_NSF: openBrowser(7);break;
        case CMD_NSF_PLAY: if(isNsf()){if(ciphernes_nsf_is_stopped(core))nsfSelect(ciphernes_nsf_get_track(core));else{paused=!paused;resetAudioQueue(!paused);nextFrameAt=nowSeconds();updateTitle();}}break;
        case CMD_NSF_STOP: if(isNsf()){ciphernes_nsf_stop(core);paused=true;resetAudioQueue(false);updateTitle();}break;
        case CMD_NSF_RESTART: if(isNsf())nsfSelect(ciphernes_nsf_get_track(core));break;
        case CMD_NSF_PREV: if(isNsf())nsfAdvance(-1);break;
        case CMD_NSF_NEXT: if(isNsf())nsfAdvance(1);break;
        case CMD_NSF_DEFAULT: if(isNsf())nsfSelect(ciphernes_nsf_get_default_track(core));break;
        case CMD_NSF_SELECT: if(isNsf()){nsfTab=1;nsfInfoDialog=false;nsfTrackOffset=std::max(0,ciphernes_nsf_get_track(core)-1-4);}break;
        case CMD_NSF_INFO: if(isNsf()){nsfInfoDialog=!nsfInfoDialog;nsfTab=0;}break;
        case CMD_NSF_AUTOPLAY: nsfAutoplay=!nsfAutoplay;saveInputBindings();break;
        case CMD_NSF_DEFAULT_START: nsfDefaultStart=!nsfDefaultStart;saveInputBindings();break;
        case CMD_NSF_WRAP: nsfWrap=!nsfWrap;saveInputBindings();break;
        case CMD_NSF_AUTO_NEXT: nsfAutoNext=!nsfAutoNext;saveInputBindings();break;
        case CMD_NSF_DURATION: nsfDuration=nsfDuration>=180?60:nsfDuration+60;saveInputBindings();toast("TRACK DURATION "+std::to_string(nsfDuration)+" SEC");break;
        case CMD_NSF_FADE: nsfFade=nsfFade>=10?0:nsfFade+5;saveInputBindings();toast("FADE "+std::to_string(nsfFade)+" SEC");break;
        case CMD_NSF_ACTIVITY: nsfActivity=!nsfActivity;saveInputBindings();break;
        case CMD_NSF_VOLUME_UP: case CMD_NSF_VOLUME_DOWN: nsfVolume=std::max(0,std::min(100,nsfVolume+(command==CMD_NSF_VOLUME_UP?5:-5)));saveInputBindings();toast("VOLUME "+std::to_string(nsfVolume)+"%");break;
        case CMD_NSF_WAV: if(isNsf())nsfStartWav();break;
        case CMD_NSF_WAV_STOP: nsfStopWav();break;
        case CMD_NSF_WAV_FOLDER: openBrowser(8);break;
        case CMD_NSF_WAV_DEFAULT: nsfAudioFolder.clear();saveInputBindings();toast("DEFAULT AUDIO FOLDER");break;
        case CMD_FDS_BIOS: openBrowser(6); break;
        case CMD_SOFT_RESET: if(isNsf()){nsfSelect(ciphernes_nsf_get_track(core));break;} if (romLoaded) { ciphernes_reset_soft(core); arcadeCancel(); syncArcade(); clearRewindHistory(); resetAudioQueue(!paused); toast("SOFT RESET"); } break;
        case CMD_HARD_RESET: if(isNsf()){nsfSelect(ciphernes_nsf_get_track(core));break;} if (romLoaded) { ciphernes_reset_hard(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); resetAudioQueue(!paused); toast("HARD RESET"); } break;
        case CMD_FDS_EJECT:
            if (!romLoaded || !ciphernes_is_fds(core)) toast("LOAD AN FDS DISK FIRST");
            else { ciphernes_fds_eject(core); clearRewindHistory(); resetAudioQueue(!paused); updateTitle(); toast("FDS DISK EJECTED"); }
            break;
        case CMD_FDS_NEXT_SIDE:
            if (!romLoaded || !ciphernes_is_fds(core)) toast("LOAD AN FDS DISK FIRST");
            else if (ciphernes_fds_insert_next_side(core)) { clearRewindHistory(); resetAudioQueue(!paused); updateTitle();
                const int side = ciphernes_fds_get_current_side(core), count = ciphernes_fds_get_side_count(core);
                toast("FDS SIDE " + std::to_string(side + 1) + "/" + std::to_string(count) + " INSERTED");
            } else toast("FDS SIDE INSERT FAILED");
            break;
        case CMD_QUIT: if(saveTape(false,true))running = false; break;
        case CMD_PORT1_NONE: case CMD_PORT2_NONE: { if(tasMode!=TAS_IDLE){toast("STOP TAS FIRST");break;} int p=command-CMD_PORT1_NONE; detachExtended(p);extChoice[p]=0;portConnected[p]=portZapper[p]=false; portMat[p]=0;ciphernes_set_power_pad_connected(core,p,0);if(p==1)ciphernes_set_power_pad_connected(core,2,0); zapperHeld=zapperClick=false; ciphernes_set_zapper_connected(core,p,0); clearRewindHistory(); saveInputBindings(); updateTasMenuState(); break; }
        case CMD_PORT1_MAT_A: case CMD_PORT1_MAT_B: case CMD_PORT2_MAT_A: case CMD_PORT2_MAT_B: selectMat((command-CMD_PORT1_MAT_A)/2,1+(command-CMD_PORT1_MAT_A)%2);break;
        case CMD_TRAINER_A: case CMD_TRAINER_B: selectMat(1,3+command-CMD_TRAINER_A);break;
        case CMD_PORT1_CONTROLLER: selectPortDevice(0,false); break;
        case CMD_PORT1_ZAPPER: selectPortDevice(0,true); break;
        case CMD_PORT2_CONTROLLER: selectPortDevice(1,false); break;
        case CMD_PORT2_ZAPPER: selectPortDevice(1,true); break;
        case CMD_PAUSE: if(isNsf()){dispatchCommand(CMD_NSF_PLAY);break;} if(tasMode!=TAS_COUNTDOWN){paused=!paused; resetAudioQueue(!paused); nextFrameAt=nowSeconds(); updateTitle();} break;
        case CMD_EXTENDED_INPUTS: mouseCapture(false);if(!hasArcade()&&!isNsf()&&!ggMenuActive()&&tasMode==TAS_IDLE){releaseExtendedPiano();screenMode=SCREEN_EXTENDED;extCapture=-1;}else toast("EXTENDED INPUT UNAVAILABLE");break;
        case CMD_CONFIG_CONTROLLER_INPUT: screenMode = SCREEN_CONTROLLER; capturePort = captureIndex = -1; break;
        case CMD_RECORD_WITH_TOAST: recordWithToast = !recordWithToast; saveInputBindings(); break;
        case CMD_RECORD_WITH_TIMER: recordWithTimer = !recordWithTimer; saveInputBindings(); break;
        case CMD_CUSTOM_AVI: openBrowser(4); break;
        case CMD_DEFAULT_AVI: customAviDirectory.clear(); customAviOutput=false; saveInputBindings(); toast("DEFAULT AVI FOLDER"); break;
        case CMD_SPEED_100: speedPercent = 100; updateTitle(); break; case CMD_SPEED_50: speedPercent = 50; updateTitle(); break; case CMD_SPEED_25: speedPercent = 25; updateTitle(); break;
        case CMD_WINDOWED: setFullscreenMode(false, false); break;
        case CMD_FULLSCREEN: setFullscreenMode(true, false); break;
        case CMD_FULLSCREEN_STRETCHED: setFullscreenMode(true, true); break;
        case CMD_MUTE: muted = !muted; if(isNsf()){nsfMuted=muted;saveInputBindings();} ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0); resetAudioQueue(!muted && !paused); break;
        case CMD_APU_PULSE1: case CMD_APU_PULSE2: case CMD_APU_TRIANGLE: case CMD_APU_NOISE: case CMD_APU_DMC:
            apuMask ^= uint8_t(1u << (command - CMD_APU_PULSE1)); if(isNsf()){nsfMask=apuMask;saveInputBindings();} ciphernes_set_apu_channel_mask(core, apuMask); break;
        case CMD_SAVE_STATE: saveState(); break; case CMD_LOAD_STATE: loadState(); break;
        case CMD_STATE_SLOT_1: case CMD_STATE_SLOT_2: case CMD_STATE_SLOT_3: case CMD_STATE_SLOT_4: case CMD_STATE_SLOT_5:
            stateSlot = command - CMD_STATE_SLOT_1 + 1; saveInputBindings(); toast("STATE SLOT " + std::to_string(stateSlot)); break;
        case CMD_SCREENSHOT: takeScreenshot(); break; case CMD_RECORD: if (!avi.isOpen()) toggleRecording(); break; case CMD_STOP_RECORDING: stopRecording(); break;
        case CMD_TAS_RECORD_INPUTS: startTasRecording(); break;
        case CMD_TAS_STOP_RECORDING_INPUTS: stopTasRecording(); break;
        case CMD_TAS_VIEW_RECORDED_INPUTS: if (romLoaded && tasMode == TAS_IDLE) openBrowser(5); break;
        case CMD_TAS_STOP_VIEWING_INPUTS: stopTasPlayback(false); break;
        case CMD_TAS_RESET_BEFORE_INPUT_RECORDING:
            if (romLoaded && tasMode == TAS_IDLE) tasResetBeforeInputRecording = !tasResetBeforeInputRecording;
            break;
        case CMD_CONFIG_CHEATS: if (!romLoaded) toast("LOAD A ROM FIRST"); else { loadCheats(); screenMode = SCREEN_CHEATS; selectedCheat = cheats.empty() ? -1 : 0; } break;
        case CMD_GAME_GENIE: screenMode = SCREEN_GAME_GENIE; activeTextField = 3; ggStatus.clear(); break;
        case CMD_ENABLE_CHEATS: toggleCheats(); break;
        case CMD_INFO: screenMode = SCREEN_INFO; break;
    }
}

static int menuRootWidth(const MenuRootDef& m){return int(m.text.size())*8+24;}
static int menuRootX(const std::vector<MenuRootDef>& menus,int i){int x=8;for(int j=0;j<i;++j)x+=menuRootWidth(menus[j]);return x;}
static SDL_Rect menuDrop(const std::vector<MenuRootDef>& menus,int i,int w){int ww=260;for(const auto& item:menus[i].items)ww=std::max(ww,int(item.text.size())*8+48);ww=std::min(w,ww);return {std::max(0,std::min(menuRootX(menus,i),w-ww)),MENU_BAR_H,ww,int(menus[i].items.size())*MENU_ITEM_H};}
static SDL_Rect menuSub(SDL_Rect drop,int row,const std::vector<MenuItemDef>& items,int w,int h){int sw=220;for(const auto& item:items)sw=std::max(sw,int(item.text.size())*8+48);sw=std::min(w,sw);int sx=drop.x+drop.w;if(sx+sw>w)sx=std::max(0,drop.x-sw);return {sx,std::max(MENU_BAR_H,std::min(drop.y+row*MENU_ITEM_H,h-int(items.size())*MENU_ITEM_H)),sw,int(items.size())*MENU_ITEM_H};}
static int inputRowH(int h){return std::max(22,std::min(30,(h-STATUS_BAR_H-218)/(8+SPECIAL_ACTION_COUNT)));}
static SDL_Rect inputArea(int w,int h){int cw=std::min(w-48,760);return {(w-cw)/2,102,cw,h-STATUS_BAR_H-172};}
static SDL_Rect inputTab(int w,int h,int p){auto r=inputArea(w,h);return {r.x+p*114, r.y,108,30};}
static SDL_Rect inputDevice(int w,int h){auto r=inputArea(w,h);return {r.x+236,r.y,r.w-236,30};}
static SDL_Rect inputCell(int w,int h,int p,int i,bool pad){(void)p;auto r=inputArea(w,h);int kx=r.x+r.w*36/100,kw=r.w*29/100;return {pad?kx+kw+8:kx,160+i*inputRowH(h),pad?r.x+r.w-kx-kw-8:kw,inputRowH(h)-3};}
static SDL_Rect inputBottom(int w,int h,int i){auto r=inputArea(w,h);int bw=(r.w-24)/4;return {r.x+i*(bw+8),h-STATUS_BAR_H-50,bw,34};}
bool App::pointerOverMenu(int x,int y) const {
    if(y>=0&&y<MENU_BAR_H)return true;
    if(activeMenu<0)return false;
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);
    auto d=menuDrop(menus,activeMenu,w);if(pointInRect(x,y,d))return true;
    return activeSubmenu>=0&&pointInRect(x,y,menuSub(d,activeSubmenu,submenuItemsFor(menus[activeMenu].items[activeSubmenu].submenu),w,h));
}

void App::setFullscreenMode(bool enable, bool useStretch) {
    // Stretch/aspect-correct are two viewports of the SAME desktop-fullscreen
    // window. SDL_SetWindowFullscreen forces a blocking window-manager round
    // trip on some systems even when fullscreen is already enabled. Never call
    // it just to switch the destination rectangle.
    const bool needsOsTransition = enable != fullscreen;
    const bool needsLayoutTransition = useStretch != stretched;
    if (!needsOsTransition && !needsLayoutTransition) return;
    const double osTransitionStarted = needsOsTransition ? nowSeconds() : 0.0;
    if (needsOsTransition && sdl.SetWindowFullscreen(window, enable ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0) {
        toast("FULLSCREEN MODE UNAVAILABLE");
        return;
    }
    if (std::getenv("CIPHERNES_TIMING_DIAGNOSTICS")) {
        std::cerr << "[Display] " << (enable ? (useStretch ? "stretched" : "aspect") : "windowed")
                  << " WM transition=" << (needsOsTransition ? (nowSeconds() - osTransitionStarted) * 1000.0 : 0.0)
                  << " ms (0 means renderer-only)\n";
    }
    fullscreen = enable;
    stretched = useStretch;
    activeMenu = activeSubmenu = -1;
    menuSlide = enable ? 0.0f : 1.0f;
    menuHoverActivated = false;
    lastMenuHover = 0;
    if (needsOsTransition) {
        // A physical WM transition may block for several host frames. Resume
        // from the new wall-clock deadline instead of running a burst of old
        // frames, which previously looked like a stutter and hurt audio.
        rendererOutputW = rendererOutputH = 0;
        const double now = nowSeconds();
        nextFrameAt = now;
        nextRenderAt = now;
        lastSpeedTick = now;
    }
    frameTextureDirty = true;
}

void App::handleMouseMotion(int x,int y){menuKeyboardRow=submenuKeyboardRow=-1;mouseX=x;mouseY=y;if(fullscreen&&pointerOverMenu(x,y)){lastMenuHover=sdl.GetTicks();menuHoverActivated=true;}if(activeMenu<0)return;int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto d=menuDrop(menus,activeMenu,w);if(activeSubmenu>=0&&pointInRect(x,y,menuSub(d,activeSubmenu,submenuItemsFor(menus[activeMenu].items[activeSubmenu].submenu),w,h)))return;if(pointInRect(x,y,d)){int row=(y-d.y)/MENU_ITEM_H;activeSubmenu=menus[activeMenu].items[row].enabled&&menus[activeMenu].items[row].submenu?row:-1;}}

void App::handleMouseDown(int x, int y) {
    mouseX=x;mouseY=y;menuKeyboardRow=submenuKeyboardRow=-1;int outW=0,outH=0;sdl.GetRendererOutputSize(renderer,&outW,&outH);
    if(y<MENU_BAR_H){nsfTimingEdit=nsfTimingDrag=0;menuHoverActivated=true;lastMenuHover=sdl.GetTicks();for(size_t i=0;i<menus.size();++i){int rx=menuRootX(menus,i);if(x>=rx&&x<rx+menuRootWidth(menus[i])){if(!menus[i].enabled){activeMenu=activeSubmenu=-1;return;}activeMenu=activeMenu==int(i)?-1:int(i);activeSubmenu=-1;return;}}activeMenu=activeSubmenu=-1;return;}
    if(activeMenu>=0){auto d=menuDrop(menus,activeMenu,outW);if(activeSubmenu>=0){auto items=submenuItemsFor(menus[activeMenu].items[activeSubmenu].submenu);auto r=menuSub(d,activeSubmenu,items,outW,outH);if(pointInRect(x,y,r)){auto item=items[(y-r.y)/MENU_ITEM_H];if(item.enabled)dispatchCommand(item.command);return;}}if(pointInRect(x,y,d)){int row=(y-d.y)/MENU_ITEM_H;auto item=menus[activeMenu].items[row];if(item.enabled&&!item.separator){if(item.submenu)activeSubmenu=row;else dispatchCommand(item.command);}return;}activeMenu=activeSubmenu=-1;return;}
    if(!romLoaded&&screenMode==SCREEN_GAME&&pointInRect(x,y,{outW/2-90,outH/2+12,180,36})){dispatchCommand(CMD_LOAD_ROM);return;}
    if(screenMode==SCREEN_EXTENDED){extendedClick(x,y,outW,outH);return;}
    if(screenMode==SCREEN_ARCADE){arcadeClick(x,y,outW,outH);return;}
    if(screenMode==SCREEN_PREFERENCES||screenMode==SCREEN_SHORTCUTS){desktopScreenClick(x,y,outW,outH);return;}
    if(hasBasic()&&tapePanel&&screenMode==SCREEN_GAME&&tapePanelClick(x,y,outW,outH))return;
    if(hasBasic()&&basicOverlay&&screenMode==SCREEN_GAME&&basicClick(x,y,outW,outH))return;
    if(isNsf()&&screenMode==SCREEN_GAME&&nsfClick(x,y,outW,outH))return;
    if(screenMode==SCREEN_CONTROLLER){int p=controllerTab;for(int tab=0;tab<2;++tab)if(pointInRect(x,y,inputTab(outW,outH,tab))){controllerTab=tab;capturePort=captureIndex=-1;return;}if(pointInRect(x,y,inputDevice(outW,outH))){cycleControllerForPort(p);return;}for(int i=0;i<(portMat[p]?12:8+SPECIAL_ACTION_COUNT);++i)for(int k=0;k<2;++k)if(pointInRect(x,y,inputCell(outW,outH,p,i,k!=0))){capturePort=p;captureIndex=portMat[p]?16+i:i;capturePad=k!=0;return;}
        for(int i=0;i<4;++i)if(pointInRect(x,y,inputBottom(outW,outH,i))){if(i==0){resetInputBindings();capturePort=captureIndex=-1;}else if(i==1&&capturePort>=0){if(capturePad){if(captureIndex>=16)matPadBindings[capturePort][captureIndex-16]=PadBinding();else if(captureIndex<8)controllerPadBindings[capturePort][captureIndex]=PadBinding();else specialPadBindings[capturePort][captureIndex-8]=PadBinding();}else{if(captureIndex>=16)matKeys[capturePort][captureIndex-16]=SDL_SCANCODE_UNKNOWN;else if(captureIndex<8)controllerKeys[capturePort][captureIndex]=SDL_SCANCODE_UNKNOWN;else specialKeys[capturePort][captureIndex-8]=SDL_SCANCODE_UNKNOWN;}capturePort=captureIndex=-1;}else if(i==2){toast(saveInputBindings()?"BINDINGS SAVED":"SAVE FAILED");}else if(i==3){resetInputBindings();loadInputBindings();screenMode=SCREEN_GAME;capturePort=captureIndex=-1;}return;}return;
    }
    if (screenMode == SCREEN_CHEATS) {
        if (cheatEditMode) {
            SDL_Rect nameBox = { outW / 2 - 280, outH / 2 - 60, 560, 38 }, codeBox = { outW / 2 - 280, outH / 2 + 10, 560, 38 };
            if (pointInRect(x, y, nameBox)) activeTextField = 1; else if (pointInRect(x, y, codeBox)) activeTextField = 2;
            else if (y >= outH / 2 + 70 && y < outH / 2 + 108) {
                if (x < outW / 2) {
                    uint16_t a; uint8_t v, c; bool hc;
                    if (!decodeGameGenie(editCheatCode, a, v, hc, c)) { toast("INVALID GAME GENIE CODE"); return; }
                    GameGenieCheat cheat; cheat.name = editCheatName.empty() ? "Game Genie Code" : editCheatName; cheat.code = editCheatCode; cheat.enabled = true;
                    if (cheatEditMode == 1) { cheats.push_back(cheat); selectedCheat = int(cheats.size()) - 1; } else cheats[selectedCheat] = cheat;
                    saveCheats(); applyCheats(); cheatEditMode = activeTextField = 0;
                } else { cheatEditMode = activeTextField = 0; }
            }
            return;
        }
        int row = y>=123?(y-123)/34:-1; int visible = std::max(1, (outH - 250) / 34);
        if (x>=22&&x<outW-22&&row >= 0 && row < visible && cheatScroll + row < int(cheats.size())) { selectedCheat = cheatScroll + row; if (x < 95) { cheats[selectedCheat].enabled = !cheats[selectedCheat].enabled; saveCheats(); applyCheats(); } return; }
        int by = outH - STATUS_BAR_H - 54; int bw = std::max(94, (outW - 80) / 6); if (y >= by && y < by + 38 && x>=15 && (x-15)/(bw+8)<6 && (x-15)%(bw+8)<bw) {
            int b = (x - 15) / (bw + 8);
            if (b == 0) { cheatEditMode = 1; editCheatName.clear(); editCheatCode.clear(); activeTextField = 1; }
            else if (b == 1 && selectedCheat >= 0) { cheats.erase(cheats.begin() + selectedCheat); selectedCheat = cheats.empty() ? -1 : std::min(selectedCheat, int(cheats.size()) - 1); saveCheats(); applyCheats(); }
            else if (b == 2 && selectedCheat >= 0) { cheatEditMode = 2; editCheatName = cheats[selectedCheat].name; editCheatCode = cheats[selectedCheat].code; activeTextField = 1; }
            else if (b == 3) { if (selectedCheat >= 0) ggCode = cheats[selectedCheat].code; screenMode = SCREEN_GAME_GENIE; activeTextField = 3; }
            else if (b == 4) { if(romLoaded){ciphernes_reset_hard(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); }screenMode=SCREEN_GAME;toast("HARD RESET"); }
            else {screenMode = SCREEN_GAME; activeTextField=0;}
        }
        return;
    }
    if (screenMode == SCREEN_GAME_GENIE) {
        SDL_Rect fields[4] = { { 60, 150, outW - 120, 38 }, { 60, 240, outW - 120, 38 }, { 60, 320, outW - 120, 38 }, { 60, 400, outW - 120, 38 } };
        for (int i = 0; i < 4; ++i) if (pointInRect(x, y, fields[i])) { activeTextField = i + 3; return; }
        int by = outH - STATUS_BAR_H - 58; int bw = std::max(110, (outW - 70) / 5); if (y >= by && y < by + 40 && x>=15 && (x-15)/(bw+8)<5 && (x-15)%(bw+8)<bw) {
            int b = (x - 15) / (bw + 8);
            if (b == 0) { uint16_t a; uint8_t v, c; bool hc; if (decodeGameGenie(ggCode, a, v, hc, c)) { char t[16]; std::snprintf(t, sizeof(t), "%04X", a); ggAddress=t; std::snprintf(t,sizeof(t),"%02X",v);ggValue=t; if(hc){std::snprintf(t,sizeof(t),"%02X",c);ggCompare=t;}else ggCompare="";ggStatus="CODE DECODED";} else ggStatus="INVALID CODE"; }
            else if (b == 1) { std::string code; if (encodeGameGenie(code)) { ggCode=code; ggStatus="CODE ENCODED"; } else ggStatus="INVALID ADDRESS OR VALUE"; }
            else if (b == 2) { ggCode.clear();ggAddress.clear();ggValue.clear();ggCompare.clear();ggStatus.clear(); }
            else if (b == 3) { if (!romLoaded) toast("LOAD A ROM FIRST"); else { loadCheats(); GameGenieCheat c; c.name="Game Genie Code";c.code=ggCode;c.enabled=true;cheats.push_back(c);saveCheats();applyCheats();toast("ADDED TO CHEATS"); } }
            else {screenMode = SCREEN_GAME; activeTextField=0;}
        }
        return;
    }
    if (screenMode == SCREEN_INFO && pointInRect(x,y,{20,outH-STATUS_BAR_H-50,outW-40,34})) { screenMode = SCREEN_GAME; }
}

void App::editActiveText(const SDL_KeyboardEvent& event) {
    std::string* target = NULL;
    if (activeTextField == 1) target = &editCheatName; else if (activeTextField == 2) target = &editCheatCode;
    else if (activeTextField == 3) target = &ggCode; else if (activeTextField == 4) target = &ggAddress;
    else if (activeTextField == 5) target = &ggValue; else if (activeTextField == 6) target = &ggCompare;
    if (!target) { activeTextField = 0; return; }
    SDL_Scancode key = event.keysym.scancode;
    if (key == SDL_SCANCODE_ESCAPE) { activeTextField = 0; if (cheatEditMode) cheatEditMode = 0; return; }
    if (key == SDL_SCANCODE_TAB || key == SDL_SCANCODE_RETURN) {
        if (activeTextField == 1) activeTextField = 2;
        else if (activeTextField >= 3 && activeTextField <= 6) activeTextField = activeTextField == 6 ? 3 : activeTextField + 1;
        else activeTextField = 0;
        return;
    }
    if (key == SDL_SCANCODE_BACKSPACE) { if (!target->empty()) target->erase(target->size() - 1); return; }
    char c = scancodeCharacter(key, (event.keysym.mod & (KMOD_LSHIFT | KMOD_RSHIFT)) != 0);
    if (!c) return;
    if (activeTextField >= 2) {
        c = char(std::toupper(static_cast<unsigned char>(c)));
        bool codeField = activeTextField == 2 || activeTextField == 3;
        if (codeField) { if (!(std::isalpha(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c)) || c == '-')) return; }
        else if (!std::isxdigit(static_cast<unsigned char>(c))) return;
    }
    size_t limit = activeTextField == 1 ? 42u : (activeTextField == 2 || activeTextField == 3 ? 9u : (activeTextField == 4 ? 4u : 2u));
    if (target->size() < limit) target->push_back(c);
}

static int compatibilityPageSize(int,int,int);
#include "ui/ExtendedInputScreen.inc"

void App::handleKey(const SDL_KeyboardEvent& event) {
    SDL_Scancode key = event.keysym.scancode; bool ctrl = (event.keysym.mod & KMOD_CTRL) != 0;
    if (event.repeat) return;
    if(screenMode==SCREEN_EXTENDED&&activeMenu<0){if(key==SDL_SCANCODE_ESCAPE){if(extCapture>=0)extCapture=-1;else screenMode=SCREEN_GAME;}else if(extCapture>=0&&!extCapturePad){if(key>=SDL_SCANCODE_F1&&key<=SDL_SCANCODE_F12){toast("FUNCTION KEY RESERVED");return;}extKeys[extSelected][extCapture]=key==SDL_SCANCODE_BACKSPACE?0:key;extCapture=-1;saveInputBindings();}return;}
    if(screenMode==SCREEN_ARCADE && activeMenu<0){
        if(key==SDL_SCANCODE_ESCAPE){if(arcadeCapture>=0)arcadeCapture=-1;else screenMode=SCREEN_GAME;return;}
        if(arcadeCapture>=0&&!arcadeCapturePad){if(key==SDL_SCANCODE_BACKSPACE)key=SDL_SCANCODE_UNKNOWN;if(arcadeKeyAllowed(arcadeCapture,key)){arcadeKeys[arcadeCapture]=key;arcadeCapture=-1;toast(saveInputBindings()?"ARCADE BINDING SAVED":"SAVE FAILED");}else toast("KEY RESERVED OR ALREADY BOUND");}
        return;
    }
    if (capturePort >= 0 && captureIndex >= 0) {
        if (key == SDL_SCANCODE_ESCAPE) { capturePort = captureIndex = -1; toast("ESC RESERVED FOR DISPLAY MODES"); return; }
        if(capturePad)return;
        if (captureIndex>=16){if(scancodeName(key)=="Unassigned"){toast("UNSUPPORTED KEY");return;}matKeys[capturePort][captureIndex-16]=key;}
        else if (captureIndex < 8) controllerKeys[capturePort][captureIndex] = key; else specialKeys[capturePort][captureIndex - 8] = key;
        toast("BOUND TO " + scancodeName(key)); capturePort = captureIndex = -1; return;
    }
    if(isNsf()&&nsfTimingEdit){nsfEditTiming(event);return;}
    if (activeTextField) { editActiveText(event); return; }
    if (activeMenu >= 0) {
        if(key==SDL_SCANCODE_ESCAPE){activeMenu=activeSubmenu=menuKeyboardRow=submenuKeyboardRow=-1;return;}
        lastMenuHover=sdl.GetTicks();
        auto cycle=[&](const std::vector<MenuItemDef>& items,int& row,int delta){if(items.empty())return;if(row<0&&delta<0)row=0;for(size_t n=0;n<items.size();++n){row=(row+delta+int(items.size()))%int(items.size());if(items[row].enabled&&!items[row].separator)return;}row=-1;};
        if(activeSubmenu>=0){auto sub=submenuItemsFor(menus[activeMenu].items[activeSubmenu].submenu);if(key==SDL_SCANCODE_LEFT){activeSubmenu=submenuKeyboardRow=-1;}else if(key==SDL_SCANCODE_UP||key==SDL_SCANCODE_DOWN)cycle(sub,submenuKeyboardRow,key==SDL_SCANCODE_DOWN?1:-1);else if(key==SDL_SCANCODE_RETURN&&submenuKeyboardRow>=0&&sub[submenuKeyboardRow].enabled)dispatchCommand(sub[submenuKeyboardRow].command);return;}
        auto& items=menus[activeMenu].items;if(key==SDL_SCANCODE_UP||key==SDL_SCANCODE_DOWN)cycle(items,menuKeyboardRow,key==SDL_SCANCODE_DOWN?1:-1);
        else if((key==SDL_SCANCODE_RETURN||key==SDL_SCANCODE_RIGHT)&&menuKeyboardRow>=0&&items[menuKeyboardRow].enabled&&items[menuKeyboardRow].submenu){activeSubmenu=menuKeyboardRow;submenuKeyboardRow=-1;cycle(submenuItemsFor(items[menuKeyboardRow].submenu),submenuKeyboardRow,1);}
        else if(key==SDL_SCANCODE_RETURN&&menuKeyboardRow>=0&&items[menuKeyboardRow].enabled)dispatchCommand(items[menuKeyboardRow].command);
        else if(key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT){activeMenu=(activeMenu+(key==SDL_SCANCODE_RIGHT?1:-1)+int(menus.size()))%int(menus.size());menuKeyboardRow=-1;}
        return;
    }
    if(screenMode==SCREEN_PREFERENCES&&key!=SDL_SCANCODE_ESCAPE){
        if(preferencesTab==6&&(key==SDL_SCANCODE_N||key==SDL_SCANCODE_P)){
            int outW=0,outH=0;sdl.GetRendererOutputSize(renderer,&outW,&outH);
            const int n=ciphernes_compatibility_entry_count(),per=compatibilityPageSize(outW,outH,n),pages=(n+per-1)/per;
            compatibilityPage=(compatibilityPage+(key==SDL_SCANCODE_N?1:-1)+pages)%pages;return;
        }
        if(key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT){preferencesTab=(preferencesTab+(key==SDL_SCANCODE_RIGHT?1:6))%7;preferenceFocus=-1;}
        else if(key==SDL_SCANCODE_DOWN||key==SDL_SCANCODE_UP||key==SDL_SCANCODE_TAB){auto items=preferenceItems();const int n=int(items.size());if(n){int direction=(key==SDL_SCANCODE_UP||(key==SDL_SCANCODE_TAB&&(event.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))))?-1:1;if(preferenceFocus<0&&direction<0)preferenceFocus=0;for(int i=0;i<n;++i){preferenceFocus=(preferenceFocus+direction+n)%n;if(items[preferenceFocus].enabled)break;}}}
        else if(key==SDL_SCANCODE_RETURN){auto items=preferenceItems();if(preferenceFocus>=0&&preferenceFocus<int(items.size())&&items[preferenceFocus].enabled)dispatchCommand(items[preferenceFocus].command);}return;
    }
    if (screenMode != SCREEN_GAME) { if (key == SDL_SCANCODE_ESCAPE) {if(screenMode==SCREEN_CONTROLLER){resetInputBindings();loadInputBindings();}screenMode = SCREEN_GAME;} return; }
    if(hasBasic()){
        if(basicRemapIndex>=0){if(key!=SDL_SCANCODE_F11&&key!=SDL_SCANCODE_F12){basicMap[basicRemapIndex]=key;saveInputBindings();toast("KEY MAPPING SAVED");}basicRemapIndex=-1;return;}
        if(key==SDL_SCANCODE_F12){basicCapture=!basicCapture;basicVirtual={};basicMomentary=-1;basicPulse=-1;toast(basicCapture?"BASIC KEYBOARD CAPTURED":"HOST SHORTCUTS ENABLED");return;}
        if(basicCapture&&key!=SDL_SCANCODE_F11)return;
    }
    if(ctrl&&key==SDL_SCANCODE_F7&&hasExtended()){extMouseRelative=!extMouseRelative;mouseCapture(extMouseRelative);saveInputBindings();toast(extMouseRelative?"MOUSE CAPTURE ENABLED":"MOUSE CAPTURE RELEASED");return;}
    if(!ctrl&&hasExtended()){if(extChoice[0]==10&&(key==SDL_SCANCODE_SPACE||(key>=SDL_SCANCODE_1&&key<=SDL_SCANCODE_8)))return;if(extChoice[0]==10&&std::find(std::begin(pianoKeys),std::end(pianoKeys),key)!=std::end(pianoKeys))return;for(int i=0;i<4;++i)if(extChoice[i])for(int j=0;j<10;++j)if(extKeys[i][j]==key)return;}
    if(!ctrl && !isNsf() && hasMat()){for(int p=0;p<2;++p)if(portMat[p])for(auto k:matKeys[p])if(k==key)return;}
    if (ctrl && key == SDL_SCANCODE_F1) {mouseCapture(false);activeMenu=0;menuKeyboardRow=0;menuHoverActivated=true;lastMenuHover=sdl.GetTicks();return;}
    if (ctrl && key == SDL_SCANCODE_O) { openBrowser(0); return; }
    if(isNsf()){
        if(key==SDL_SCANCODE_ESCAPE&&nsfInfoDialog){nsfInfoDialog=false;return;}
        int cmd=0;
        if(key==SDL_SCANCODE_LEFT)cmd=CMD_NSF_PREV;else if(key==SDL_SCANCODE_RIGHT)cmd=CMD_NSF_NEXT;else if(key==SDL_SCANCODE_SPACE)cmd=CMD_NSF_PLAY;else if(key==SDL_SCANCODE_F2)cmd=CMD_NSF_RESTART;else if(key==SDL_SCANCODE_S)cmd=CMD_NSF_STOP;else if(key==SDL_SCANCODE_M)cmd=CMD_MUTE;else if(key==SDL_SCANCODE_EQUALS)cmd=CMD_NSF_VOLUME_UP;else if(key==SDL_SCANCODE_MINUS)cmd=CMD_NSF_VOLUME_DOWN;else if(key==SDL_SCANCODE_F10)cmd=CMD_NSF_WAV;else if(key==SDL_SCANCODE_F12)cmd=CMD_NSF_WAV_STOP;else if(key==SDL_SCANCODE_F9)cmd=CMD_SCREENSHOT;
        if(cmd){dispatchCommand(cmd);return;}if(key!=SDL_SCANCODE_ESCAPE&&key!=SDL_SCANCODE_F11)return;
    }
    if (ctrl && key == SDL_SCANCODE_C) { toggleCheats(); return; }
    if (key == SDL_SCANCODE_F2) { if (romLoaded) { bool hard = (event.keysym.mod & (KMOD_LSHIFT | KMOD_RSHIFT)) != 0; if (hard) ciphernes_reset_hard(core); else ciphernes_reset_soft(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); resetAudioQueue(!paused); toast("RESET"); } return; }
    if (key == SDL_SCANCODE_F5) { saveState(); return; }
    if (key == SDL_SCANCODE_F6) { stateSlot = stateSlot % 5 + 1; saveInputBindings(); toast("STATE SLOT " + std::to_string(stateSlot)); return; }
    if (key == SDL_SCANCODE_F8) { loadState(); return; }
    if (key == SDL_SCANCODE_F9) { takeScreenshot(); return; }
    // Escape cycles: windowed -> fullscreen (aspect correct) -> fullscreen
    // stretched -> windowed. Escape cannot be assigned to a game action.
    if (key == SDL_SCANCODE_ESCAPE) {
        if (!fullscreen) setFullscreenMode(true, false);
        else if (!stretched) setFullscreenMode(true, true);
        else setFullscreenMode(false, false);
        return;
    }
    if (key == SDL_SCANCODE_F11) { setFullscreenMode(!fullscreen, stretched); return; }
    if (key == SDL_SCANCODE_F10) { if(!avi.isOpen())toggleRecording(); return; }
    if (key == SDL_SCANCODE_F12) { stopRecording(); return; }
    if (key == SDL_SCANCODE_SPACE) { if (tasMode == TAS_COUNTDOWN) { toast("INPUT RECORDING COUNTDOWN ACTIVE"); return; } paused = !paused; resetAudioQueue(!paused); nextFrameAt = nowSeconds(); updateTitle(); toast(paused ? "PAUSED" : "RESUMED"); return; }
    if (key == SDL_SCANCODE_M) { muted = !muted; ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0); resetAudioQueue(!muted && !paused); toast(muted ? "MUTED" : "AUDIO ON"); return; }
    if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_5) { int channel = key - SDL_SCANCODE_1; apuMask ^= uint8_t(1u << channel); ciphernes_set_apu_channel_mask(core, apuMask); toast("APU MASK " + std::to_string(apuMask)); return; }
    if (key == SDL_SCANCODE_MINUS) { speedPercent = speedPercent == 100 ? 50 : 25; updateTitle(); toast("SPEED " + std::to_string(speedPercent) + "%"); return; }
    if (key == SDL_SCANCODE_EQUALS) { speedPercent = speedPercent == 25 ? 50 : 100; updateTitle(); toast("SPEED " + std::to_string(speedPercent) + "%"); return; }
}

void App::handleEvents() {
    SDL_Event event;
    bool refreshControllers = false;
    while (sdl.PollEvent(&event)) {
        if (event.type == SDL_QUIT) {if(saveTape(false,true))running=false;}
        else if (event.type == SDL_KEYDOWN) handleKey(event.key);
        else if (event.type == SDL_MOUSEMOTION) {
            if(hasExtended()&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0){extMotionX=std::clamp(extMotionX+event.motion.xrel,-32767,32767);extMotionY=std::clamp(extMotionY+event.motion.yrel,-32767,32767);}
            int x=event.motion.x,y=event.motion.y; mouseToOutput(x,y); zapperInside=true; handleMouseMotion(x,y); if((nsfVolumeDragging||nsfTimingDrag)&&isNsf()){int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);if(nsfVolumeDragging)nsfVolumeAt(x,w,h);if(nsfTimingDrag)nsfTimingAt(x,w,h);}
        } else if(event.type==SDL_MOUSEBUTTONDOWN&&(event.button.button==3||event.button.button==2)){if(hasExtended()&&screenMode==SCREEN_GAME&&activeMenu<0)extMousePulse|=event.button.button==3?2:4;}
        else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            int x=event.button.x,y=event.button.y; mouseToOutput(x,y); zapperInside=true;
            if(hasExtended()&&screenMode==SCREEN_GAME&&activeMenu<0&&y>=MENU_BAR_H)extMousePulse|=1;
            if(hasBasic()&&screenMode==SCREEN_GAME&&activeMenu<0&&(tapePanel||basicOverlay)){handleMouseDown(x,y);continue;}
            if (!isNsf() && hasZapper() && romLoaded && !paused && screenMode==SCREEN_GAME && activeMenu<0 && (y>=MENU_BAR_H || (fullscreen && menuSlide==0.0f && y>0))) {
                zapperHeld=zapperClick=true; mouseX=x; mouseY=y;
            } else { zapperHeld=zapperClick=false; handleMouseDown(x,y); }
        } else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) { zapperHeld=false; basicMomentary=-1; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();} }
        else if (event.type == SDL_CONTROLLERBUTTONDOWN && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)||(screenMode==SCREEN_EXTENDED&&extCapture>=0&&extCapturePad)))
            setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_BUTTON, event.cbutton.button, 0), event.cbutton.which);
        else if (event.type == SDL_CONTROLLERAXISMOTION && capturePort >= 0 && captureIndex >= 0 && std::abs(int(event.caxis.value)) > 16000)
            setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_AXIS, event.caxis.axis, event.caxis.value < 0 ? -1 : 1), event.caxis.which);
        else if (event.type == SDL_JOYBUTTONDOWN && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)||(screenMode==SCREEN_EXTENDED&&extCapture>=0&&extCapturePad))) {
            int device = controllerIndexForInstance(event.jbutton.which);
            if (device >= 0 && !controllers[device].mapped)
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_BUTTON, event.jbutton.button, 0), event.jbutton.which);
        }
        else if (event.type == SDL_JOYAXISMOTION && capturePort >= 0 && captureIndex >= 0 && std::abs(int(event.jaxis.value)) > 16000) {
            int device = controllerIndexForInstance(event.jaxis.which);
            if (device >= 0 && !controllers[device].mapped)
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_AXIS, event.jaxis.axis, event.jaxis.value < 0 ? -1 : 1), event.jaxis.which);
        }
        else if (event.type == SDL_JOYHATMOTION && capturePort >= 0 && captureIndex >= 0 && event.jhat.value != SDL_HAT_CENTERED) {
            int device = controllerIndexForInstance(event.jhat.which);
            if (device >= 0 && !controllers[device].mapped) {
                int direction = (event.jhat.value & SDL_HAT_UP) ? SDL_HAT_UP : (event.jhat.value & SDL_HAT_DOWN) ? SDL_HAT_DOWN :
                    (event.jhat.value & SDL_HAT_LEFT) ? SDL_HAT_LEFT : SDL_HAT_RIGHT;
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_HAT, event.jhat.hat, direction), event.jhat.which);
            }
        }
        else if (event.type == SDL_DROPFILE) {
            if (event.drop.file) { std::string path = event.drop.file; if (hasExtension(path, ".nes") || hasExtension(path, ".unf") || hasExtension(path, ".unif") || hasExtension(path, ".fds") || hasExtension(path, ".qd") || (hasExtension(path, ".nsf") || hasExtension(path,".nsfe") || hasExtension(path,".nsf2")) || hasExtension(path, ".zip")) loadRom(path); else if ((hasExtension(path,".cnt")||hasExtension(path,".wav"))&&hasBasic())openTape(path); else if (hasExtension(path, ".ci") && !isNsf() && romLoaded && tasMode == TAS_IDLE) startTasPlayback(path); sdl.Free(event.drop.file); }
        } else if (event.type == SDL_CONTROLLERDEVICEADDED || event.type == SDL_CONTROLLERDEVICEREMOVED ||
                   event.type == SDL_CONTROLLERDEVICEREMAPPED || event.type == SDL_JOYDEVICEADDED || event.type == SDL_JOYDEVICEREMOVED) {
            refreshControllers = true;
        }
        else if (event.type == SDL_WINDOWEVENT && event.window.windowID == mainWindowId &&
                 (event.window.event == SDL_WINDOWEVENT_RESIZED || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)) {
            rendererOutputW = rendererOutputH = 0;
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_LEAVE) {
            zapperInside=false; zapperHeld=zapperClick=false; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();}
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {matFocus=true;
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            arcadeCancel();matFocus=false;mouseCapture(false);releaseExtendedPiano();extMotionX=extMotionY=extMousePulse=0;basicVirtual={};basicMomentary=-1;basicPulse=-1;for(int r=0;r<9;++r)ciphernes_set_family_keyboard_row(core,r,0);for(int p=0;p<3;++p)ciphernes_set_power_pad_input(core,p,0);
            zapperInside=false; zapperHeld=zapperClick=false; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();}
            ciphernes_set_controller(core, 0, 0); ciphernes_set_controller(core, 1, 0);
        } else if(event.type==SDL_MOUSEWHEEL&&isNsf()&&nsfTab==1&&activeMenu<0){nsfTrackOffset=std::max(0,std::min(nsfTrackOffset-event.wheel.y*3,std::max(0,ciphernes_nsf_get_track_count(core)-9)));
        } else if(event.type==SDL_MOUSEWHEEL&&screenMode==SCREEN_CHEATS){cheatScroll=std::max(0,std::min(cheatScroll-event.wheel.y*3,std::max(0,int(cheats.size())-1)));
        }
    }
    if (refreshControllers) {
        openControllers();
        arcadeCancel();
        toast(controllers.empty() ? "NO CONTROLLERS CONNECTED" : std::to_string(controllers.size()) + " CONTROLLER(S) CONNECTED", 1800);
    }
}

void App::drawMenuBar(int outW,int outH){
    int sy=fullscreen&&screenMode==SCREEN_GAME?int((menuSlide-1.0f)*MENU_BAR_H):0;
    fillUi(sdl,renderer,{0,sy,outW,MENU_BAR_H},desktop::theme().surface);borderUi(sdl,renderer,{0,sy+MENU_BAR_H-1,outW,1},desktop::theme().border);
    auto label=[&](int x,int y,std::string t,int maxW,int r=232,int g=239,int b=245){t.resize(std::min(t.size(),size_t(std::max(0,maxW/8))));drawText(sdl,renderer,x,y,t,2,r,g,b);};
    for(size_t i=0;i<menus.size();++i){int x=menuRootX(menus,i),ww=menuRootWidth(menus[i]);SDL_Rect r={x,sy+3,ww,MENU_BAR_H-6};if(menus[i].enabled&&(activeMenu==int(i)||pointInRect(mouseX,mouseY,r))){fillUi(sdl,renderer,r,desktop::theme().selected);}label(x+12,sy+8,menus[i].text,ww-8,menus[i].enabled?232:118,menus[i].enabled?239:128,menus[i].enabled?245:138);}
    if(activeMenu<0||(fullscreen&&screenMode==SCREEN_GAME&&menuSlide<0.99f))return;
    auto d=menuDrop(menus,activeMenu,outW);auto drawItems=[&](SDL_Rect box,const std::vector<MenuItemDef>& items){drawPanel(sdl,renderer,box,18,30,45);for(size_t i=0;i<items.size();++i){auto item=items[i];SDL_Rect r={box.x,box.y+int(i)*MENU_ITEM_H,box.w,MENU_ITEM_H};if(item.enabled&&(pointInRect(mouseX,mouseY,r)||(box.x==d.x&&int(i)==menuKeyboardRow)||(box.x!=d.x&&int(i)==submenuKeyboardRow))){fillUi(sdl,renderer,r,desktop::theme().selected);}label(r.x+10,r.y+7,item.text,r.w-60,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);if(item.submenu)label(r.x+r.w-20,r.y+7,">",20);else if(item.command==CMD_BOOT_GG)label(r.x+r.w-46,r.y+7,itemChecked(item)?"[X]":"[ ]",46,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);else if(itemChecked(item))label(r.x+r.w-46,r.y+7,"[X]",46);}};
    drawItems(d,menus[activeMenu].items);if(activeSubmenu>=0){auto items=submenuItemsFor(menus[activeMenu].items[activeSubmenu].submenu);if(!items.empty())drawItems(menuSub(d,activeSubmenu,items,outW,outH),items);}
}

static std::string desktopKeyName(SDL_Scancode key){switch(key){case SDL_SCANCODE_UP:return "Up arrow";case SDL_SCANCODE_DOWN:return "Down arrow";case SDL_SCANCODE_LEFT:return "Left arrow";case SDL_SCANCODE_RIGHT:return "Right arrow";case SDL_SCANCODE_BACKSPACE:return "Backspace";default:return scancodeName(key);}}
static std::string desktopPadName(const PadBinding& binding){if(binding.kind==PAD_BIND_STANDARD_DIRECTION){const char* names[]={"D-pad / stick up","D-pad / stick down","D-pad / stick left","D-pad / stick right"};return binding.control>=0&&binding.control<4?names[binding.control]:"D-pad / stick";}auto v=padBindingName(binding);if(v.rfind("PAD ",0)==0)return "Pad "+v.substr(4);return desktop::labelCase(v);}
void App::drawControllerScreen(int w,int h){
    auto area=inputArea(w,h);int p=controllerTab;const auto& t=desktop::theme();
    fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);
    drawText(sdl,renderer,area.x,42,"Controller configuration",3,232,239,245);
    drawText(sdl,renderer,area.x,76,"Select a binding, then press a key or gamepad control.",2,184,210,232);
    for(int tab=0;tab<2;++tab){auto r=inputTab(w,h,tab);drawButton(sdl,renderer,r,"Port "+std::to_string(tab+1),p==tab||pointInRect(mouseX,mouseY,r));}
    auto dev=inputDevice(w,h);drawButton(sdl,renderer,dev,"Device: "+desktop::labelCase(assignedControllerName(p)),pointInRect(mouseX,mouseY,dev));
    const char* names[]={"Up","Down","Left","Right","A","B","Start","Select","Save state","Load state","Change slot","Screenshot","Start AVI","Stop AVI","Rewind","Fast-forward"};
    auto first=inputCell(w,h,p,0,false),padFirst=inputCell(w,h,p,0,true);
    drawText(sdl,renderer,area.x,139,portMat[p]>=3?"Family Trainer":portMat[p]?"Power Pad":portZapper[p]?"Zapper":portConnected[p]?"NES controller":"Unplugged",2,184,210,232);
    drawText(sdl,renderer,first.x,139,"Keyboard",2,184,210,232);drawText(sdl,renderer,padFirst.x,139,"Gamepad",2,184,210,232);
    for(int i=0;i<(portMat[p]?12:8+SPECIAL_ACTION_COUNT);++i){auto kr=inputCell(w,h,p,i,false),pr=inputCell(w,h,p,i,true);std::string label=portMat[p]?"Sensor "+std::to_string(i+1):names[i];SDL_Rect line{area.x,kr.y,area.w,kr.h};if(i%2==0)fillUi(sdl,renderer,line,t.panel);drawText(sdl,renderer,area.x+8,kr.y+(kr.h-14)/2,label,2,232,239,245);auto key=portMat[p]?matKeys[p][i]:i<8?controllerKeys[p][i]:specialKeys[p][i-8];auto pad=portMat[p]?matPadBindings[p][i]:i<8?controllerPadBindings[p][i]:specialPadBindings[p][i-8];bool selected=capturePort==p&&captureIndex==(portMat[p]?16+i:i);drawButton(sdl,renderer,kr,selected&&!capturePad?"Press key":desktopKeyName(key),(selected&&!capturePad)||pointInRect(mouseX,mouseY,kr));drawButton(sdl,renderer,pr,selected&&capturePad?"Press gamepad":desktopPadName(pad),(selected&&capturePad)||pointInRect(mouseX,mouseY,pr));}
    const char* buttons[]={"Reset defaults","Unassign","Save","Return"};for(int i=0;i<4;++i){auto r=inputBottom(w,h,i);drawButton(sdl,renderer,r,buttons[i],pointInRect(mouseX,mouseY,r));}
}

void App::drawCheatsScreen(int outW, int outH) {
    SDL_Rect bg={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};drawPanel(sdl,renderer,bg,9,15,24);
    drawText(sdl,renderer,24,MENU_BAR_H+18,"Game Genie cheats",3,102,196,255);
    drawText(sdl,renderer,24,MENU_BAR_H+55,"Select a checkbox to enable or disable a code",2,180,207,228);
    int visible=std::max(1,(outH-250)/34);cheatScroll=std::max(0,std::min(cheatScroll,int(cheats.size())-visible));
    for(int row=0;row<visible;++row){int index=cheatScroll+row;if(index>=int(cheats.size()))break;int y=130+row*34;SDL_Rect rr={22,y-7,outW-44,30};if(index==selectedCheat){fillUi(sdl,renderer,rr,desktop::theme().selected);}drawText(sdl,renderer,34,y,cheats[index].enabled?"[X]":"[ ]",2,cheats[index].enabled?255:160,cheats[index].enabled?216:180,90);drawText(sdl,renderer,90,y,cheats[index].name,2,232,239,245);drawText(sdl,renderer,std::max(400,outW-180),y,cheats[index].code,2,145,205,245);}
    if(cheats.empty())drawText(sdl,renderer,30,150,"No codes yet. Choose Add.",2,180,198,216);
    int by=outH-STATUS_BAR_H-54,bw=std::max(94,(outW-80)/6);const char* buttons[6]={"ADD","REMOVE","EDIT","ENCODER","RESET","RETURN"};for(int i=0;i<6;++i){SDL_Rect b={15+i*(bw+8),by,bw,38};drawButton(sdl,renderer,b,buttons[i],pointInRect(mouseX,mouseY,b));}
    if(cheatEditMode){SDL_Rect shade={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};sdl.SetRenderDrawColor(renderer,0,0,0,180);sdl.RenderFillRect(renderer,&shade);SDL_Rect dialog={outW/2-320,outH/2-140,640,285};drawPanel(sdl,renderer,dialog,15,27,41);drawText(sdl,renderer,dialog.x+22,dialog.y+18,cheatEditMode==1?"ADD CHEAT":"EDIT CHEAT",3,255,215,90);SDL_Rect n={outW/2-280,outH/2-60,560,38},c={outW/2-280,outH/2+10,560,38};drawTextBox(sdl,renderer,n,"NAME",editCheatName,activeTextField==1);drawTextBox(sdl,renderer,c,"GAME GENIE CODE",editCheatCode,activeTextField==2);SDL_Rect ok={outW/2-280,outH/2+70,260,38},cancel={outW/2+20,outH/2+70,260,38};drawButton(sdl,renderer,ok,"OK",pointInRect(mouseX,mouseY,ok));drawButton(sdl,renderer,cancel,"CANCEL",pointInRect(mouseX,mouseY,cancel));}
}

void App::drawGameGenieScreen(int outW, int outH) {
    SDL_Rect bg={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};drawPanel(sdl,renderer,bg,9,15,24);
    drawText(sdl,renderer,28,MENU_BAR_H+18,"Game Genie encoder / decoder",3,102,196,255);
    drawText(sdl,renderer,28,MENU_BAR_H+55,"NES 6 or 8 letter code. Compare byte optional.",2,180,207,228);
    SDL_Rect fields[4]={{60,150,outW-120,38},{60,240,outW-120,38},{60,320,outW-120,38},{60,400,outW-120,38}};drawTextBox(sdl,renderer,fields[0],"GAME GENIE CODE",ggCode,activeTextField==3);drawTextBox(sdl,renderer,fields[1],"CPU ADDRESS (8000-FFFF)",ggAddress,activeTextField==4);drawTextBox(sdl,renderer,fields[2],"REPLACE BYTE (00-FF)",ggValue,activeTextField==5);drawTextBox(sdl,renderer,fields[3],"OPTIONAL COMPARE BYTE (00-FF)",ggCompare,activeTextField==6);
    drawText(sdl,renderer,60,465,ggStatus,2,255,215,90);
    int by=outH-STATUS_BAR_H-58,bw=std::max(110,(outW-70)/5);const char* buttons[5]={"DECODE","ENCODE","CLEAR","USE IN CHEATS","RETURN"};for(int i=0;i<5;++i){SDL_Rect b={15+i*(bw+8),by,bw,40};drawButton(sdl,renderer,b,buttons[i],pointInRect(mouseX,mouseY,b));}
}

void App::drawInfoScreen(int outW,int outH){drawPanel(sdl,renderer,{0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H},9,15,24);drawText(sdl,renderer,24,MENU_BAR_H+18,"About CipherNES",3,102,196,255);int pw=std::min(820,outW-40),ph=std::min(360,outH-MENU_BAR_H-STATUS_BAR_H-60);SDL_Rect p={(outW-pw)/2,(outH-ph)/2,pw,ph};drawPanel(sdl,renderer,p,12,22,34);int size=std::min(ph-32,pw/2-20);if(logoTexture){SDL_Rect im={p.x+18,p.y+(ph-size)/2,size,size};sdl.RenderCopy(renderer,logoTexture,NULL,&im);}int x=p.x+size+36;drawText(sdl,renderer,x,p.y+55,"CipherNES",3,220,188,255);drawText(sdl,renderer,x,p.y+115,"HodgkinsStudios",2,232,239,245);drawText(sdl,renderer,x,p.y+164,"NES / FAMICOM",2,190,213,229);drawText(sdl,renderer,x,p.y+202,"Version 0.3.8",2,255,204,120);drawText(sdl,renderer,x,p.y+242,"Ubuntu / Linux - MIT",2,174,194,214);SDL_Rect r={20,outH-STATUS_BAR_H-50,outW-40,34};drawButton(sdl,renderer,r,"RETURN",pointInRect(mouseX,mouseY,r));}

void App::nsfSelect(int n,bool start){nsfSeekActive=false;if(!isNsf()||!ciphernes_nsf_select_track(core,n))return;paused=!start;nsfInfoDialog=false;resetAudioQueue(!paused&&!muted);nextFrameAt=nowSeconds();updateTitle();}
void App::nsfAdvance(int delta,bool automatic){int n=ciphernes_nsf_get_track(core)+delta,count=ciphernes_nsf_get_track_count(core);if(automatic&&nsfAutoMode==1)n=ciphernes_nsf_get_track(core);else if(automatic&&nsfAutoMode==2){nsfShuffleState=1664525u*nsfShuffleState+1013904223u;n=count>1?1+int((ciphernes_nsf_get_track(core)-1+1+nsfShuffleState%uint32_t(count-1))%count):1;}if(n<1||n>count){if(!nsfWrap){if(automatic)dispatchCommand(CMD_NSF_STOP);return;}n=n<1?count:1;}nsfSelect(n);}
void App::nsfStopWav(){if(!nsfWav.active())return;bool ok=nsfWav.close();toast(ok?"SAVED "+baseName(nsfWavPath):"WAV WRITE FAILED");nsfWavPath.clear();}
void App::nsfStartWav(){if(!isNsf()||nsfWav.active()||nsfSeekActive)return;std::string dir=nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder;std::error_code ec;std::filesystem::create_directories(dir,ec);if(ec){toast("AUDIO FOLDER FAILED");return;}std::string prefix=dir+"/"+romBase+"_track_"+std::to_string(ciphernes_nsf_get_track(core));nsfWavPath=prefix+".wav";for(int i=1;fileExists(nsfWavPath);++i)nsfWavPath=prefix+"_"+std::to_string(i)+".wav";toast(nsfWav.open(nsfWavPath,audioSampleRate,audioChannels)?"WAV RECORDING STARTED":"WAV RECORDING FAILED");}
// All NSF controls use the same reference coordinates for rendering and input.
// Reserve the menu reveal area even in fullscreen so it cannot intercept tabs.
struct NsfLayout {
    SDL_Rect p;
    NsfLayout(int w,int h,bool full,bool stretch) {
        int avail=std::max(1,h-MENU_BAR_H-(full?0:STATUS_BAR_H));
        int ph=std::max(1,std::min(avail-16,760));
        int pw=std::max(1,std::min(w-24,full&&stretch?w-24:ph*800/560));
        p={(w-pw)/2,MENU_BAR_H+(avail-ph)/2,pw,ph};
    }
    SDL_Rect rect(int x,int y,int w,int h) const {return {p.x+x*p.w/800,p.y+y*p.h/560,std::max(1,w*p.w/800),std::max(1,h*p.h/560)};}
    SDL_Rect tab(int i)const{return rect(24+i*126,65,122,35);}
    SDL_Rect clockSlider()const{return rect(40,191,512,25);}
    SDL_Rect playSlider()const{return rect(40,286,512,25);}
    SDL_Rect clockField()const{return rect(568,185,192,36);}
    SDL_Rect playField()const{return rect(568,280,192,36);}
    SDL_Rect transport(int i)const{return rect(24+i*152,420,144,40);}
    SDL_Rect volume()const{return rect(136,474,534,28);}
    SDL_Rect track(int i)const{return rect(24,158+i*39,752,34);}
    SDL_Rect setting(int i)const{return rect(24,150+i*43,752,36);}
};
void App::nsfModeChanged(bool wasNsf){
    if(isNsf()){
        if(!wasNsf){gameSpeedBeforeNsf=speedPercent;gameMutedBeforeNsf=muted;gameMaskBeforeNsf=apuMask;gameSampleBeforeNsf=audioSampleRate;}
        muted=nsfMuted;apuMask=nsfMask;speedPercent=100;
        if(!nsfDefaultStart)ciphernes_nsf_select_track(core,1);paused=!nsfAutoplay;
        nsfApplyTiming();nsfApplyMix();reopenAudioRate(nsfSampleRequest?nsfSampleRequest:gameSampleBeforeNsf,true);
    }else if(wasNsf){speedPercent=gameSpeedBeforeNsf;muted=gameMutedBeforeNsf;apuMask=gameMaskBeforeNsf;reopenAudioRate(gameSampleBeforeNsf,false);nsfTimingDrag=nsfTimingEdit=0;}
}
// Reopen only the host output device. The NSF sample generator is separate
// from the game APU, and an active WAV must retain a single sample rate.
void App::reopenAudioRate(int requested,bool nsfMode){
    const int wantedChannels=nsfMode&&nsfStereo?2:1;
    if(requested!=audioSampleRate||!audioDevice||audioChannels!=wantedChannels){
        int old=audioSampleRate;
        if(audioDevice){sdl.CloseAudioDevice(audioDevice);audioDevice=0;}
        auto open=[&](int rate){SDL_AudioSpec want{},got{};want.freq=rate;want.format=SDL_AUDIO_S16SYS;want.channels=uint8_t(wantedChannels);want.samples=1024;
            auto device=sdl.OpenAudioDevice(nullptr,0,&want,&got,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE|SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
            if(device){audioSampleRate=got.freq;sdl.PauseAudioDevice(device,0);}return device;};
        audioDevice=open(requested);if(!audioDevice)audioDevice=open(old);
        if(!audioDevice)audioSampleRate=requested; // still allow offline WAV capture
        audioChannels=wantedChannels;
        if(!audioDevice||audioSampleRate!=requested)toast("AUDIO RATE NEGOTIATED / CHECK ACTUAL HZ");
    }
    if(nsfMode){int16_t discard[4096];while(ciphernes_take_audio_samples_i16(core,discard,4096)>0){}ciphernes_nsf_set_sample_rate(core,audioSampleRate);}
    else ciphernes_set_audio_sample_rate(core,audioSampleRate);
    resetAudioQueue(!paused&&!muted);nextFrameAt=nowSeconds();
}
void App::nsfSetOutputRate(int requested){if(!isNsf()||nsfWav.active())return;nsfSampleRequest=requested;reopenAudioRate(requested?requested:gameSampleBeforeNsf,true);saveInputBindings();}
void App::nsfApplyTiming(){
    if(!isNsf())return;
    const double original=ciphernes_nsf_get_original_play_rate(core);
    double rate=nsfPlayCentiHz/100.0;
    if(nsfLinkedTiming)rate=std::clamp(original*nsfClockHz/1789773.0,10.0,240.0);
    ciphernes_nsf_set_timing(core,nsfCustomTiming?nsfClockHz:1789773,nsfCustomTiming?rate:0);
}
void App::nsfRestoreTiming(){nsfCustomTiming=nsfLinkedTiming=false;nsfClockHz=1789773;nsfPlayCentiHz=0;nsfTimingDrag=nsfTimingEdit=0;nsfApplyTiming();if(!nsfWav.active())nsfSetOutputRate(0);else toast("ORIGINAL CLOCK / WAV RATE LOCKED");saveInputBindings();}
void App::nsfTimingAt(int x,int w,int h){
    if(!nsfCustomTiming||!nsfTimingDrag)return;NsfLayout l(w,h,fullscreen,stretched);auto r=nsfTimingDrag==1?l.clockSlider():l.playSlider();double f=std::clamp(double(x-r.x)/std::max(1,r.w-1),0.0,1.0);
    if(nsfTimingDrag==1)nsfClockHz=500000+int(std::round(f*3500))*1000;else if(!nsfLinkedTiming)nsfPlayCentiHz=1000+int(std::round(f*2300))*10;nsfApplyTiming();
}
void App::nsfEditTiming(const SDL_KeyboardEvent& event){
    auto key=event.keysym.scancode;
    if(key==SDL_SCANCODE_ESCAPE){nsfTimingEdit=0;return;}
    if(key==SDL_SCANCODE_RETURN||key==88){try{size_t used=0;double v=std::stod(nsfTimingText,&used);if(used!=nsfTimingText.size()||!std::isfinite(v))throw std::invalid_argument("value");
        if(nsfTimingEdit==1&&v>=500000&&v<=4000000)nsfClockHz=int(std::lround(v));else if(nsfTimingEdit==2&&v>=10&&v<=240)nsfPlayCentiHz=int(std::lround(v*100));else throw std::invalid_argument("range");nsfApplyTiming();saveInputBindings();nsfTimingEdit=0;}
        catch(...){toast("INVALID HZ / ENTER A VALUE IN RANGE");}return;}
    if(key==SDL_SCANCODE_BACKSPACE){if(!nsfTimingText.empty())nsfTimingText.pop_back();return;}
    char c=scancodeCharacter(key,false);if(key==55)c='.'; // SDL_SCANCODE_PERIOD
    if(key>=89&&key<=97)c=char('1'+key-89);if(key==98)c='0';if(key==99)c='.'; // keypad
    if(nsfTimingText.size()<12&&((c>='0'&&c<='9')||(c=='.'&&nsfTimingEdit==2&&nsfTimingText.find('.')==std::string::npos)))nsfTimingText+=c;
}
void App::nsfVolumeAt(int x,int w,int h){auto r=NsfLayout(w,h,fullscreen,stretched).volume();nsfVolume=std::max(0,std::min(100,(x-r.x)*100/std::max(1,r.w-1)));}
static bool nsfOpenFolder(const std::string& dir){
    std::error_code ec;std::filesystem::create_directories(dir,ec);if(ec)return false;
    auto path=std::filesystem::absolute(dir,ec).string();if(ec)return false;
    // Detached helper: no shell interpolation, no blocked emulator or zombie child.
    pid_t pid=fork();if(pid<0)return false;
    if(pid==0){pid_t child=fork();if(child<0)_exit(1);if(child>0)_exit(0);execlp("xdg-open","xdg-open",path.c_str(),(char*)nullptr);_exit(127);}
    int status=0;while(waitpid(pid,&status,0)<0){if(errno!=EINTR)return false;}return WIFEXITED(status)&&WEXITSTATUS(status)==0;
}
double App::nsfTrackEnd()const{int tr=ciphernes_nsf_get_track(core),t=ciphernes_nsf_track_duration(core,tr,0);return t>=0?t/1000.0+nsfTrackFade():nsfDuration;}
double App::nsfTrackFade()const{int f=ciphernes_nsf_track_duration(core,ciphernes_nsf_get_track(core),1);return f>=0?f/1000.0:nsfFade;}
void App::nsfApplyMix(){if(!isNsf())return;for(int i=0;i<11;++i)ciphernes_nsf_mix_channel(core,i,nsfGains[i]/100.f,nsfPans[i]/100.f);ciphernes_nsf_mix_solo(core,nsfSolo);ciphernes_nsf_mix_stereo(core,nsfStereo);}
void App::nsfSeek(double t){if(!isNsf()||nsfWav.active())return;bool old=nsfSeekActive?nsfSeekPaused:paused;if(!ciphernes_nsf_seek_begin(core,t))return;nsfSeekActive=true;nsfSeekPaused=old;paused=true;resetAudioQueue(false);}
void App::nsfExportAnalysis(bool dmc){
    auto dir=std::filesystem::path(nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder);std::error_code ec;std::filesystem::create_directories(dir,ec);if(ec){toast("OUTPUT FOLDER FAILED");return;}
    auto path=dir/(dmc?"DMC_sample.dmc":"NSF_registers.tsv");for(int i=1;std::filesystem::exists(path);++i)path=dir/((dmc?"DMC_sample_":"NSF_registers_")+std::to_string(i)+(dmc?".dmc":".tsv"));
    std::ofstream out(path,std::ios::binary);if(!out){toast("EXPORT FAILED");return;}
    if(dmc){uint16_t a=uint16_t(0xc000|(ciphernes_nsf_apu_register(core,0x4012)<<6));int n=ciphernes_nsf_apu_register(core,0x4013)*16+1;while(n--){out.put(char(ciphernes_nsf_peek(core,a)));a=a==0xffff?0x8000:uint16_t(a+1);}}
    else{out<<"master_tick\taddress_hex\tdata_hex\n";int n=ciphernes_nsf_write_count(core);for(int i=0;i<n;++i){uint64_t t;uint16_t a;uint8_t v;if(ciphernes_nsf_write_event(core,i,&t,&a,&v))out<<std::dec<<t<<"\t"<<std::hex<<a<<"\t"<<int(v)<<"\n";}out<<"# Current APU write latches\n";for(int a=0x4000;a<=0x4017;++a)out<<std::hex<<a<<"\t"<<ciphernes_nsf_apu_register(core,a)<<"\n";}
    out.close();toast(out?"SAVED "+path.filename().string():"EXPORT FAILED");
}
void App::drawNsf(int w,int h){
    NsfLayout l(w,h,fullscreen,stretched);drawPanel(sdl,renderer,l.p,13,24,37);
    auto label=[&](int x,int y,int width,const std::string& t,int scale=2,int r=195,int g=218,int b=234){auto q=l.rect(x,y,width,18);if(scale>1&&l.p.w<620)scale=1;auto str=t.substr(0,size_t(std::max(0,q.w/(6*scale))));drawText(sdl,renderer,q.x,q.y,str,scale,r,g,b);};
    auto panel=[&](int x,int y,int width,int height){drawPanel(sdl,renderer,l.rect(x,y,width,height),19,35,52);};
    auto button=[&](SDL_Rect b,const std::string& t,bool selected=false,bool enabled=true){if(!enabled){drawPanel(sdl,renderer,b,22,30,40);int scale=b.w>=textWidth(t,2)+16&&b.h>=16?2:1;drawCenteredText(sdl,renderer,b.x+b.w/2,b.y+(b.h-7*scale)/2,t,scale,125,141,157);}else drawButton(sdl,renderer,b,t,selected||pointInRect(mouseX,mouseY,b));};
    const int tr=ciphernes_nsf_get_track(core),count=ciphernes_nsf_get_track_count(core),def=ciphernes_nsf_get_default_track(core);
    const int elapsed=int(ciphernes_nsf_elapsed(core));char time[32];std::snprintf(time,sizeof(time),"%02d:%02d",elapsed/60,elapsed%60);
    std::string title=ciphernes_nsf_get_metadata(core,0);if(title.empty())title=romBase;
    label(24,14,540,"Music player",3,232,239,245);label(24,40,540,"NSF / NSFe",2);
    label(558,18,218,nsfWav.active()?(nsfCustomTiming?"REC / CUSTOM":"WAV REC"):nsfCustomTiming?"CUSTOM TIMING":ciphernes_nsf_format(core)==3?"NTSC / NSFE":ciphernes_nsf_format(core)==2?"NTSC / NSF2":"NTSC / NSF V1",2,nsfWav.active()||nsfCustomTiming?255:160,nsfWav.active()?105:190,nsfWav.active()?105:215);
    const char* tabs[]={"PLAYER","TRACKS","RECORDING","SETTINGS","TIMING & AUDIO","MIX / ANALYSIS"};for(int i=0;i<6;i++)button(l.tab(i),tabs[i],nsfTab==i);
    if(nsfTab==0){
        panel(24,111,752,126);label(40,119,560,title,3,238,244,250);button(l.rect(657,116,103,30),"INFO");
        label(40,147,720,std::string("Artist: ")+ciphernes_nsf_get_metadata(core,1));
        label(40,166,720,std::string("Copyright: ")+ciphernes_nsf_get_metadata(core,2));
        label(40,188,720,"Track "+std::to_string(tr)+" / "+std::to_string(count)+"     TIME "+time,2,240,244,250);
        label(40,211,350,nsfSeekActive?"SEEKING":ciphernes_nsf_is_stopped(core)?"STOPPED":paused?"PAUSED":"PLAYING",2,118,239,146);
        button(l.rect(440,205,100,27),"-10 SEC",false,!nsfWav.active());button(l.rect(550,205,100,27),"+10 SEC",false,!nsfWav.active());button(l.rect(660,205,100,27),nsfSeekActive?"CANCEL":"+60 SEC",false,!nsfWav.active());
        label(24,249,740,nsfActivity?"APU channel activity":"APU channels (meters hidden)");
        const char* names[]={"PULSE 1","PULSE 2","TRIANGLE","NOISE","DMC"};for(int i=0;i<5;i++){
            int y=274+i*27;bool on=(apuMask&(1<<i))!=0;label(24,y+4,122,names[i]);auto bg=l.rect(154,y+4,495,15);
            if(nsfActivity){fillUi(sdl,renderer,bg,desktop::theme().field);int val=paused||!on?0:ciphernes_nsf_channel_level(core,i);auto bar=bg;bar.w=std::max(0,std::min(bg.w,int(bg.w*double(val)/(i==4?127:15))));fillUi(sdl,renderer,bar,desktop::theme().accent);}
            button(l.rect(670,y,106,24),on?"ON":"OFF",on);
        }
        const char* b[]={"PREV","RESTART",paused?"PLAY":"PAUSE","STOP","NEXT"};for(int i=0;i<5;i++)button(l.transport(i),b[i],i==2);
        button(l.rect(24,474,104,28),muted?"UNMUTE":"MUTE",muted);auto vol=l.volume();drawPanel(sdl,renderer,vol,22,37,54);auto fill=vol;fill.w=vol.w*nsfVolume/100;fillUi(sdl,renderer,fill,desktop::theme().accent);auto knob=vol;knob.x=std::min(vol.x+vol.w-5,vol.x+fill.w);knob.w=5;fillUi(sdl,renderer,knob,desktop::theme().text);label(684,480,92,std::to_string(nsfVolume)+"%",2);
        button(l.rect(24,514,370,32),"SELECT TRACK");button(l.rect(406,514,370,32),nsfWav.active()?"STOP RECORDING":"RECORD AUDIO",nsfWav.active());
    }else if(nsfTab==1){
        label(24,119,510,std::to_string(count)+" TRACKS / DEFAULT "+std::to_string(def),2);button(l.rect(570,112,206,34),"DEFAULT TRACK");
        const int rows=9;nsfTrackOffset=std::max(0,std::min(nsfTrackOffset,std::max(0,count-rows)));
        for(int i=0;i<rows&&nsfTrackOffset+i<count;i++){int n=nsfTrackOffset+i+1;std::string nm=ciphernes_nsf_track_label(core,n);if(nm.size()>38)nm.resize(38);button(l.track(i),"Track "+std::to_string(n)+(nm.empty()?"":" - "+nm)+(n==tr?" [CURRENT]":"")+(n==def?" [DEFAULT]":""),n==tr);}
        button(l.rect(24,514,240,32),"PAGE UP",false,nsfTrackOffset>0);button(l.rect(280,514,240,32),"PAGE DOWN",false,nsfTrackOffset+rows<count);button(l.rect(536,514,240,32),"RETURN TO PLAYER");
    }else if(nsfTab==2){
        panel(24,116,752,113);label(40,130,720,nsfWav.active()?"RECORDING WAV":"READY TO RECORD",3,nsfWav.active()?255:118,nsfWav.active()?110:239,146);
        label(40,164,720,"Track "+std::to_string(tr)+" / PCM WAV / "+std::to_string(audioSampleRate)+" HZ / "+(nsfStereo?"STEREO":"MONO"));
        label(40,192,720,nsfWav.active()?baseName(nsfWavPath):"CAPTURES THE PLAYER AUDIO STREAM");
        button(l.rect(24,245,752,45),nsfWav.active()?"STOP AUDIO RECORDING":"START AUDIO RECORDING",nsfWav.active());
        label(24,315,752,"Output folder");panel(24,340,752,62);auto folder=nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder;label(40,355,720,folder);
        button(l.rect(24,417,240,44),"CHOOSE FOLDER");button(l.rect(280,417,240,44),"RESTORE DEFAULT");button(l.rect(536,417,240,44),"OPEN FOLDER");
        label(24,473,752,nsfExport.active()?"EXPORT TRACK "+std::to_string(nsfExport.track)+" / "+std::to_string(nsfExport.last)+"  "+std::to_string(int(nsfExport.written*100/std::max<uint64_t>(1,nsfExport.goal)))+"%":nsfExport.status.empty()?"OFFLINE EXPORT: HEADER TIME OR SETTINGS DURATION / ORIGINAL MIX":nsfExport.status,1);
        button(l.rect(24,491,240,54),nsfExport.active()?"CANCEL EXPORT":"EXPORT CURRENT",nsfExport.active());button(l.rect(280,491,240,54),"EXPORT ALL",false,!nsfExport.active());button(l.rect(536,491,240,54),nsfExportStems?"STEMS: ON":"STEMS: OFF",nsfExportStems,!nsfExport.active());
    }else if(nsfTab==3){
        label(24,119,752,"Playback settings",2);
        const std::string t[]={std::string("AUTOPLAY LOADED FILES: ")+(nsfAutoplay?"ON":"OFF"),std::string("START AT DEFAULT TRACK: ")+(nsfDefaultStart?"ON":"OFF"),std::string("WRAP TRACK SELECTION: ")+(nsfWrap?"ON":"OFF"),std::string("AUTOMATIC NEXT TRACK: ")+(nsfAutoNext?"ON":"OFF"),"TRACK DURATION: "+std::to_string(nsfDuration)+" SEC", "TRACK FADE: "+std::to_string(nsfFade)+" SEC",std::string("SHOW APU ACTIVITY: ")+(nsfActivity?"ON":"OFF")};
        for(int i=0;i<7;i++)button(l.setting(i),t[i],false,(i!=4&&i!=5)||nsfAutoNext);
        button(l.setting(7),std::string("AUTO ADVANCE MODE: ")+(nsfAutoMode==1?"REPEAT TRACK":nsfAutoMode==2?"SHUFFLE FILE":"SEQUENTIAL"),false,nsfAutoNext);
        label(24,495,752,"Click to toggle or cycle values; changes save automatically",1);
        button(l.rect(24,514,370,32),"RESTORE DEFAULT SETTINGS");button(l.rect(406,514,370,32),"RETURN TO PLAYER");
    }else if(nsfTab==4){
        auto decimal=[](double v,int digits){char b[48];std::snprintf(b,sizeof(b),"%.*f",digits,v);return std::string(b);};
        auto slider=[&](SDL_Rect r,double f,bool enabled){drawPanel(sdl,renderer,r,22,37,54);auto b=r;b.w=int(r.w*std::clamp(f,0.0,1.0));fillUi(sdl,renderer,b,enabled?desktop::theme().accent:desktop::theme().disabled);b.x=std::min(r.x+r.w-5,r.x+b.w);b.w=5;fillUi(sdl,renderer,b,desktop::theme().text);};
        const double clock=ciphernes_nsf_get_clock(core),rate=ciphernes_nsf_get_play_rate(core),original=ciphernes_nsf_get_original_play_rate(core);
        label(24,120,300,"Timing mode");button(l.rect(338,110,211,35),"ORIGINAL",!nsfCustomTiming);button(l.rect(557,110,219,35),"CUSTOM",nsfCustomTiming);
        panel(24,151,752,94);label(40,161,720,"CPU / APU CLOCK: "+decimal(clock/1000000,6)+" MHZ  ("+decimal(clock/1789773*100,1)+"%)");
        slider(l.clockSlider(),(clock-500000)/3500000,nsfCustomTiming);button(l.clockField(),nsfTimingEdit==1?nsfTimingText+"_":std::to_string(int(clock))+" HZ",nsfTimingEdit==1,nsfCustomTiming);label(40,226,720,"500 KHZ - 4 MHZ / PITCH AND HARDWARE TIMING",1);
        panel(24,252,752,112);label(40,262,720,"PLAY RATE: "+decimal(rate,2)+" HZ / HEADER: "+decimal(original,2)+" HZ");
        slider(l.playSlider(),(rate-10)/230,nsfCustomTiming&&!nsfLinkedTiming);button(l.playField(),nsfTimingEdit==2?nsfTimingText+"_":decimal(rate,2)+" HZ",nsfTimingEdit==2,nsfCustomTiming&&!nsfLinkedTiming);
        button(l.rect(40,324,720,30),std::string("LINK PLAY RATE TO CLOCK: ")+(nsfLinkedTiming?"ON":"OFF"),false,nsfCustomTiming);
        label(24,379,752,"Clock presets / 100% = original / custom PLAY rate 10-240 Hz",1);const int pct[]={50,75,100,125,150,200};for(int i=0;i<6;i++)button(l.rect(24+i*126,395,122,31),std::to_string(pct[i])+"%");
        label(24,438,752,"PCM SAMPLE RATE / "+std::string(audioDevice?"DEVICE: ":"OFFLINE: ")+std::to_string(audioSampleRate)+" HZ",2);
        const int rates[]={0,22050,32000,44100,48000,96000};const char* names[]={"AUTO","22050","32000","44100","48000","96000"};for(int i=0;i<6;i++)button(l.rect(24+i*126,459,122,30),names[i],nsfSampleRequest==rates[i],!nsfWav.active());
        label(24,497,752,nsfWav.active()?"SAMPLE RATE LOCKED DURING WAV RECORDING":"Select Hz field, enter value, press Enter to apply",1);
        button(l.rect(24,514,370,32),"RESTORE ORIGINAL TIMING");button(l.rect(406,514,370,32),"RETURN TO PLAYER");
    }else if(nsfTab==5){
        label(24,112,420,"Digital mix / channel scope",2);button(l.rect(465,104,145,30),nsfMixerPage?"BASE APU":"EXPANSIONS");button(l.rect(618,104,158,30),nsfStereo?"STEREO":"MONO",nsfStereo,!nsfWav.active());
        label(24,145,145,"Channel",1);label(175,145,240,"Gain 0-200%",1);label(435,145,220,"Pan L / R",1);
        const char* channelLabels[]={"Pulse 1","Pulse 2","Triangle","Noise","DMC","VRC6","VRC7","FDS","MMC5","N163","5B"};
        const int start=nsfMixerPage?5:0,rows=nsfMixerPage?6:5;int flags=ciphernes_nsf_expansion_mask(core);
        for(int i=0;i<rows;++i){int ch=start+i,y=160+i*34;bool available=ch<5||(flags&(1<<(ch-5)));button(l.rect(24,y,140,30),channelLabels[ch],nsfScopeChannel==ch,available);
            auto bar=[&](SDL_Rect r,int val,int lo,int hi){drawPanel(sdl,renderer,r,24,39,55);auto k=r;k.x+=std::clamp((val-lo)*(r.w-5)/(hi-lo),0,r.w-5);k.w=5;fillUi(sdl,renderer,k,desktop::theme().accent);};
            bar(l.rect(175,y+3,170,24),nsfGains[ch],0,200);label(350,y+7,62,std::to_string(nsfGains[ch])+"%",1);bar(l.rect(435,y+3,150,24),nsfPans[ch],-100,100);label(590,y+7,62,std::to_string(nsfPans[ch]),1);button(l.rect(660,y,116,30),"SOLO",nsfSolo==ch,available);
        }
        panel(24,370,752,104);label(34,376,720,std::string("Scope: ")+channelLabels[nsfScopeChannel],1);float wave[256];int n=ciphernes_nsf_scope(core,nsfScopeChannel,wave,256);auto r=l.rect(34,393,732,69);{auto c=desktop::theme().accent;sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);}for(int i=1;i<n;++i){int a=r.x+(i-1)*r.w/255,b=r.x+i*r.w/255;int ya=r.y+r.h/2-int(std::clamp(wave[i-1],-1.f,1.f)*(r.h/2-2)),yb=r.y+r.h/2-int(std::clamp(wave[i],-1.f,1.f)*(r.h/2-2));sdl.RenderDrawLine(renderer,a,ya,b,yb);}
        int ch=nsfScopeChannel;if(ch<3){int base=0x4000+4*ch;int timer=ciphernes_nsf_apu_register(core,base+2)|(ciphernes_nsf_apu_register(core,base+3)&7)<<8;double hz=ciphernes_nsf_get_clock(core)/((ch==2?32:16)*(timer+1));int midi=int(std::lround(69+12*std::log2(hz/440.)));const char* notes[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};std::string note=midi>=0&&midi<=127?std::string(notes[midi%12])+std::to_string(midi/12-1):"--";char regs[32];std::snprintf(regs,sizeof(regs),"%02X %02X %02X %02X",ciphernes_nsf_apu_register(core,base),ciphernes_nsf_apu_register(core,base+1),ciphernes_nsf_apu_register(core,base+2),ciphernes_nsf_apu_register(core,base+3));label(34,463,710,"Programmed "+std::to_string(int(hz))+" HZ / "+note+" / REGS "+regs,1);}
        button(l.rect(24,486,180,28),"RESTORE MIX",false,!nsfWav.active());button(l.rect(214,486,180,28),nsfLogging?"STOP LOG":"START LOG",nsfLogging);button(l.rect(404,486,180,28),"SAVE LOG");button(l.rect(594,486,182,28),"EXTRACT DMC");
        label(24,526,752,"Creative mixer • expansion buses grouped by chip • 65,536 log limit",1);
    }
    if(nsfInfoDialog){panel(45,112,710,430);label(63,130,670,"NSF information",3,102,196,255);const std::string fields[]={"TITLE: "+title,std::string("Artist: ")+ciphernes_nsf_get_metadata(core,1),std::string("Copyright: ")+ciphernes_nsf_get_metadata(core,2),"FILE: "+baseName(romPath),"TRACKS: "+std::to_string(count)+" / DEFAULT: "+std::to_string(def),"FORMAT: "+std::string(ciphernes_nsf_format(core)==3?"NSFE":ciphernes_nsf_format(core)==2?"NSF2":"NSF V1")+" / NTSC / CHIP MASK "+std::to_string(ciphernes_nsf_expansion_mask(core)),"PLAY CALLS: "+std::to_string(ciphernes_nsf_play_calls(core)),"RETURNED CALLS: "+std::to_string(ciphernes_nsf_completed_calls(core))};for(int i=0;i<8;i++)label(63,172+i*33,670,fields[i]);button(l.rect(63,485,674,40),"CLOSE");}
}
bool App::nsfClick(int x,int y,int w,int h){
    NsfLayout l(w,h,fullscreen,stretched);auto hit=[&](SDL_Rect r){return pointInRect(x,y,r);};
    if(nsfInfoDialog){if(hit(l.rect(63,485,674,40)))nsfInfoDialog=false;return true;}
    nsfTimingEdit=nsfTimingDrag=0;
    for(int i=0;i<6;i++)if(hit(l.tab(i))){if(i==1&&nsfTab!=1)nsfTrackOffset=std::max(0,ciphernes_nsf_get_track(core)-5);nsfTab=i;return true;}
    auto rec=[&](){dispatchCommand(nsfWav.active()?CMD_NSF_WAV_STOP:CMD_NSF_WAV);};
    if(nsfTab==0){
        if(hit(l.rect(657,116,103,30)))dispatchCommand(CMD_NSF_INFO);
        if(!nsfWav.active()){double t=ciphernes_nsf_elapsed(core);if(hit(l.rect(440,205,100,27)))nsfSeek(std::max(0.,t-10));if(hit(l.rect(550,205,100,27)))nsfSeek(std::min(3600.,t+10));if(hit(l.rect(660,205,100,27))){if(nsfSeekActive){ciphernes_nsf_seek_cancel(core);nsfSeekActive=false;paused=nsfSeekPaused;}else nsfSeek(std::min(3600.,t+60));}}
        for(int i=0;i<5;i++)if(hit(l.rect(670,274+i*27,106,24)))dispatchCommand(CMD_APU_PULSE1+i);
        const int cmds[]={CMD_NSF_PREV,CMD_NSF_RESTART,CMD_NSF_PLAY,CMD_NSF_STOP,CMD_NSF_NEXT};for(int i=0;i<5;i++)if(hit(l.transport(i)))dispatchCommand(cmds[i]);
        if(hit(l.rect(24,474,104,28)))dispatchCommand(CMD_MUTE);
        if(hit(l.volume())){nsfVolumeDragging=true;nsfVolumeAt(x,w,h);saveInputBindings();}
        if(hit(l.rect(24,514,370,32)))dispatchCommand(CMD_NSF_SELECT);
        if(hit(l.rect(406,514,370,32)))rec();
    }else if(nsfTab==1){
        const int count=ciphernes_nsf_get_track_count(core);nsfTrackOffset=std::max(0,std::min(nsfTrackOffset,std::max(0,count-9)));
        if(hit(l.rect(570,112,206,34))){dispatchCommand(CMD_NSF_DEFAULT);nsfTrackOffset=std::max(0,ciphernes_nsf_get_track(core)-5);}
        for(int i=0;i<9&&nsfTrackOffset+i<count;i++)if(hit(l.track(i)))nsfSelect(nsfTrackOffset+i+1);
        if(hit(l.rect(24,514,240,32)))nsfTrackOffset=std::max(0,nsfTrackOffset-9);
        if(hit(l.rect(280,514,240,32)))nsfTrackOffset=std::min(std::max(0,count-9),nsfTrackOffset+9);
        if(hit(l.rect(536,514,240,32)))nsfTab=0;
    }else if(nsfTab==2){
        if(hit(l.rect(24,245,752,45)))rec();
        if(hit(l.rect(24,417,240,44)))dispatchCommand(CMD_NSF_WAV_FOLDER);
        if(hit(l.rect(280,417,240,44)))dispatchCommand(CMD_NSF_WAV_DEFAULT);
        if(hit(l.rect(536,417,240,44)))toast(nsfOpenFolder(nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder)?"OPEN FOLDER REQUESTED":"FOLDER OPEN FAILED");
        if(hit(l.rect(24,491,240,54))){if(nsfExport.active())nsfExport.finish(true);else if(!nsfExport.begin(core,nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder,audioSampleRate,nsfDuration,nsfFade,false,nsfExportStems))toast("EXPORT START FAILED");}
        if(hit(l.rect(280,491,240,54))&&!nsfExport.active()&&!nsfExport.begin(core,nsfAudioFolder.empty()?"Recordings/Audio":nsfAudioFolder,audioSampleRate,nsfDuration,nsfFade,true,nsfExportStems))toast("EXPORT START FAILED");
        if(hit(l.rect(536,491,240,54))&&!nsfExport.active())nsfExportStems=!nsfExportStems;
    }else if(nsfTab==3){
        const int cmds[]={CMD_NSF_AUTOPLAY,CMD_NSF_DEFAULT_START,CMD_NSF_WRAP,CMD_NSF_AUTO_NEXT,CMD_NSF_DURATION,CMD_NSF_FADE,CMD_NSF_ACTIVITY};for(int i=0;i<7;i++)if(hit(l.setting(i))&&((i!=4&&i!=5)||nsfAutoNext))dispatchCommand(cmds[i]);
        if(hit(l.setting(7))&&nsfAutoNext){nsfAutoMode=(nsfAutoMode+1)%3;saveInputBindings();}
        if(hit(l.rect(24,514,370,32))){nsfAutoMode=0;nsfAutoplay=nsfDefaultStart=nsfWrap=nsfActivity=true;nsfAutoNext=false;nsfDuration=120;nsfFade=5;nsfVolume=100;nsfMuted=muted=false;nsfMask=apuMask=31;ciphernes_set_apu_channel_mask(core,apuMask);resetAudioQueue(!paused);nsfRestoreTiming();saveInputBindings();}
        if(hit(l.rect(406,514,370,32)))nsfTab=0;
    }else if(nsfTab==4){
        if(hit(l.rect(338,110,211,35))){nsfCustomTiming=false;nsfApplyTiming();saveInputBindings();}
        if(hit(l.rect(557,110,219,35))){nsfCustomTiming=true;nsfApplyTiming();saveInputBindings();}
        if(nsfCustomTiming&&hit(l.clockSlider())){nsfTimingDrag=1;nsfTimingAt(x,w,h);saveInputBindings();}
        if(nsfCustomTiming&&!nsfLinkedTiming&&hit(l.playSlider())){nsfTimingDrag=2;nsfTimingAt(x,w,h);saveInputBindings();}
        if(nsfCustomTiming&&hit(l.clockField())){nsfTimingEdit=1;nsfTimingText.clear();}
        if(nsfCustomTiming&&!nsfLinkedTiming&&hit(l.playField())){nsfTimingEdit=2;nsfTimingText.clear();}
        if(nsfCustomTiming&&hit(l.rect(40,324,720,30))){nsfLinkedTiming=!nsfLinkedTiming;nsfApplyTiming();saveInputBindings();}
        const int pct[]={50,75,100,125,150,200};for(int i=0;i<6;i++)if(hit(l.rect(24+i*126,395,122,31))){nsfCustomTiming=true;nsfClockHz=int(std::lround(1789773.0*pct[i]/100));nsfApplyTiming();saveInputBindings();}
        const int rates[]={0,22050,32000,44100,48000,96000};for(int i=0;i<6;i++)if(hit(l.rect(24+i*126,459,122,30)))nsfSetOutputRate(rates[i]);
        if(hit(l.rect(24,514,370,32)))nsfRestoreTiming();if(hit(l.rect(406,514,370,32)))nsfTab=0;
    }else if(nsfTab==5){
        if(hit(l.rect(465,104,145,30)))nsfMixerPage=1-nsfMixerPage;
        if(hit(l.rect(618,104,158,30))&&!nsfWav.active()){nsfStereo=!nsfStereo;nsfApplyMix();reopenAudioRate(audioSampleRate,true);saveInputBindings();}
        int start=nsfMixerPage?5:0,rows=nsfMixerPage?6:5,flags=ciphernes_nsf_expansion_mask(core);
        for(int i=0;i<rows;++i){int ch=start+i,y=160+i*34;if(ch>=5&&!(flags&(1<<(ch-5))))continue;
            if(hit(l.rect(24,y,140,30)))nsfScopeChannel=ch;
            auto gain=l.rect(175,y+3,170,24),pan=l.rect(435,y+3,150,24);
            if(hit(gain)){nsfGains[ch]=std::clamp((x-gain.x)*200/std::max(1,gain.w-1),0,200);nsfScopeChannel=ch;}
            if(hit(pan)){nsfPans[ch]=std::clamp((x-pan.x)*200/std::max(1,pan.w-1)-100,-100,100);nsfScopeChannel=ch;}
            if(hit(l.rect(660,y,116,30)))nsfSolo=nsfSolo==ch?-1:ch;
        }
        if(hit(l.rect(24,486,180,28))&&!nsfWav.active()){nsfGains.fill(100);nsfPans.fill(0);nsfSolo=-1;nsfStereo=false;nsfApplyMix();reopenAudioRate(audioSampleRate,true);}
        if(hit(l.rect(214,486,180,28))){if(nsfLogging){nsfExportAnalysis(false);nsfLogging=false;ciphernes_nsf_log_writes(core,0);}else{nsfLogging=true;ciphernes_nsf_log_writes(core,1);}}
        if(hit(l.rect(404,486,180,28)))nsfExportAnalysis(false);
        if(hit(l.rect(594,486,182,28)))nsfExportAnalysis(true);
        nsfApplyMix();saveInputBindings();
    }return true;
}

#include "ui/DesktopScreens.inc"

#include "ui/ArcadeScreen.inc"

void App::drawCurrentScreen(int outW, int outH) {
    if(screenMode==SCREEN_EXTENDED)drawExtended(outW,outH);else if(screenMode==SCREEN_ARCADE)drawArcade(outW,outH);else if(screenMode==SCREEN_CONTROLLER)drawControllerScreen(outW,outH);else if(screenMode==SCREEN_CHEATS)drawCheatsScreen(outW,outH);else if(screenMode==SCREEN_GAME_GENIE)drawGameGenieScreen(outW,outH);else if(screenMode==SCREEN_INFO)drawInfoScreen(outW,outH);else if(screenMode==SCREEN_PREFERENCES||screenMode==SCREEN_SHORTCUTS)drawDesktopScreen(outW,outH);
}

void App::drawOverlay(int outW, int outH) {
    SDL_Rect bar = { 0, outH - STATUS_BAR_H, outW, STATUS_BAR_H };
    if ((!fullscreen && desktop::statusBar) || screenMode!=SCREEN_GAME) {
        drawPanel(sdl,renderer,bar,7,13,21);
        std::ostringstream status; status << (romLoaded ? romBase : "Ready") << (isNsf()?"  NSF track ":"  Slot ") << (isNsf()?ciphernes_nsf_get_track(core):stateSlot) << (ciphernes_get_timing_region(core)==2 ? "  DENDY  " : ciphernes_get_pal_timing(core) ? "  PAL  " : "  NTSC  ") << speedPercent << "%";
        if(hasBasic()){status<<"  BASIC";int m=ciphernes_tape_mode(core);if(m>=0)status<<" TAPE "<<(m==1?"PLAY":m==2?"REC":"STOP");} if (muted) status << "  MUTED"; if (cheatsEnabled) status << "  CHEATS"; if(ggMenuActive()) status<<"  GAME GENIE ENTRY";else if(ggSessionActive())status<<"  GG "<<ciphernes_game_genie_boot_code_count(core); if (avi.isOpen()) status << "  REC";
        if (rewindHeld) status << "  REWIND";
        else if (fastForwardMultiplier > 1.01) status << "  FF " << int(fastForwardMultiplier * 100) << "% target / "
            << int(actualSpeedMultiplier * 100) << "% actual";
        if (tasMode == TAS_RECORDING) status << "  TAS REC " << tasFrames.size();
        else if (tasMode == TAS_PLAYBACK) status << "  TAS PLAY " << tasPlaybackPosition << "/" << tasFrames.size();
        std::string st=status.str()+(paused?"  PAUSED":"");st.resize(std::min(st.size(),size_t(std::max(0,(outW-20)/12))));drawText(sdl,renderer,10,bar.y+6,st,2,225,235,245);
    }
    if (avi.isOpen() && (recordWithToast||recordWithTimer) && screenMode==SCREEN_GAME) {SDL_Rect r{8,(fullscreen?0:MENU_BAR_H)+5,150,28};fillUi(sdl,renderer,r,desktop::theme().panel);drawText(sdl,renderer,r.x+7,r.y+6,recordWithTimer?"REC "+std::to_string((sdl.GetTicks()-recordingStartedAt)/1000)+" sec":"REC",2,255,110,100);}
    if (toastUntil && Sint32(toastUntil - sdl.GetTicks()) > 0 && isNsf() && screenMode==SCREEN_GAME) {
        SDL_Rect notice={0,fullscreen?0:outH-STATUS_BAR_H,outW,fullscreen?MENU_BAR_H:STATUS_BAR_H};
        drawPanel(sdl,renderer,notice,7,13,21);auto msg=toastText.substr(0,size_t(std::max(0,(outW-20)/12)));
        drawText(sdl,renderer,10,notice.y+(notice.h-14)/2,msg,2,255,215,120);
    } else if (toastUntil && Sint32(toastUntil - sdl.GetTicks()) > 0) {
        int width = textWidth(toastText, 2) + 30; SDL_Rect box = { std::max(8, (outW - width) / 2), outH - (fullscreen ? 58 : STATUS_BAR_H + 58), std::min(width, outW - 16), 42 };
        fillUi(sdl,renderer,box,desktop::theme().panel); borderUi(sdl,renderer,box,desktop::theme().border);
        drawText(sdl, renderer, box.x + 15, box.y + 13, desktop::labelCase(toastText), 2, 232, 239, 245);
    }
    if(hasBasic()&&tapePanel&&screenMode==SCREEN_GAME)drawTapePanel(outW,outH);
    if(hasBasic()&&basicOverlay&&screenMode==SCREEN_GAME)drawBasic(outW,outH);
    if (screenMode != SCREEN_GAME) drawCurrentScreen(outW, outH);
    if (!fullscreen || screenMode!=SCREEN_GAME || menuSlide > 0.0f) drawMenuBar(outW, outH);
}

void App::render(bool present) {
    if(extMouseGrabbed&&(screenMode!=SCREEN_GAME||activeMenu>=0||paused||!matFocus))mouseCapture(false);
    if (rendererOutputW <= 0 || rendererOutputH <= 0)
        sdl.GetRendererOutputSize(renderer, &rendererOutputW, &rendererOutputH);
    const int outW = rendererOutputW;
    const int outH = rendererOutputH;
    if (fullscreen && screenMode==SCREEN_GAME) {
        const Uint32 now = sdl.GetTicks();
        // Keep the menu open while the pointer is on the bar or its dropdown.
        if (menuHoverActivated && (pointerOverMenu(mouseX, mouseY)||menuKeyboardRow>=0)) lastMenuHover = now;
        bool revealed = menuHoverActivated && Uint32(now - lastMenuHover) < 1000u;
        if (!revealed && activeMenu >= 0) activeMenu = activeSubmenu = -1;
        if (!revealed) menuHoverActivated = false;
        menuSlide += revealed ? 0.18f : -0.18f;
        menuSlide = std::max(0.0f, std::min(1.0f, menuSlide));
    } else menuSlide = 1.0f;
    sdl.SetRenderDrawColor(renderer, 16, 16, 16, 255); sdl.RenderClear(renderer);
    if(isNsf())drawNsf(outW,outH);
    else if (romLoaded) {
        if (frameTextureDirty) {
            const uint32_t* pixels = rewindShowingFrame && rewindHistory.image() ? rewindHistory.image() :
                (restoredDisplayVisible && restoredDisplay.size() == NES_W * NES_H ? restoredDisplay.data() : presentationFrame(core));
            sdl.UpdateTexture(texture, NULL, pixels, NES_W * 4);
            frameTextureDirty = false;
        }
        const NesViewport viewport = gameViewport(outW,outH);
        SDL_Rect dst = {viewport.x,viewport.y,viewport.w,viewport.h};
        sdl.RenderCopy(renderer, texture, NULL, &dst);
    } else {
        const SDL_Rect area{0,MENU_BAR_H,outW,outH-MENU_BAR_H-(desktop::statusBar?STATUS_BAR_H:0)};fillUi(sdl,renderer,area,desktop::theme().surface);
        drawCenteredText(sdl,renderer,outW/2,outH/2-64,"CipherNES",4,232,239,245);
        drawCenteredText(sdl,renderer,outW/2,outH/2-25,"NES / Famicom emulator",2,184,210,232);
        const SDL_Rect open{outW/2-90,outH/2+12,180,36};drawButton(sdl,renderer,open,"Open ROM...",pointInRect(mouseX,mouseY,open));
        drawCenteredText(sdl,renderer,outW/2,outH/2+62,"Ctrl+O to open a file",2,184,210,232);
    }
    drawOverlay(outW, outH); if(present)sdl.RenderPresent(renderer);
}

int App::run(const std::string& initialRom) {
    running = true; if (!initialRom.empty()) loadRom(initialRom);
    nextFrameAt = nextRenderAt = nowSeconds();
    const bool timingDiagnostics = std::getenv("CIPHERNES_TIMING_DIAGNOSTICS") != NULL;
    double diagnosticSince = nowSeconds();
    uint64_t diagnosticFrames = 0;
    while (running) {
        handleEvents();
        if(nsfExport.active())nsfExport.pump();
        if(nsfSeekActive&&isNsf()){if(ciphernes_nsf_seek_step(core,8)==1){nsfSeekActive=false;paused=nsfSeekPaused;resetAudioQueue(!paused&&!muted);nextFrameAt=nowSeconds();}}
        const double nominalFps=ciphernes_get_nominal_frame_rate(core);
        keyboardState = sdl.GetKeyboardState(&keyboardStateCount);
        updateTasTimers();
        pollSpecialBindings();
        arcadePoll();
        const bool uiClear = screenMode == SCREEN_GAME && activeMenu < 0;
        const bool tasFrameBlocked = tasMode == TAS_COUNTDOWN;
        const bool normalPacedGameplay = romLoaded && !paused && !nsfSeekActive && (uiClear || (isNsf()&&screenMode==SCREEN_GAME)) && !tasFrameBlocked;
        const bool wantsRewind = romLoaded && !ggMenuActive() && uiClear && !tasFrameBlocked && !avi.isOpen() && actionHeld(REWIND_SPECIAL);
        const bool wantsFast = normalPacedGameplay && !wantsRewind && tasMode != TAS_RECORDING && !avi.isOpen() && actionHeld(FAST_FORWARD_SPECIAL);
        const double speedNow = nowSeconds();
        const double dt = lastSpeedTick > 0 ? std::min(0.050, std::max(0.0, speedNow - lastSpeedTick)) : 0.0;
        lastSpeedTick = speedNow;
        const double target = wantsFast ? 1.5 : 1.0;
        const double step = dt * 4.0; // ~125 ms 1x -> 1.5x, smoothed in both directions
        if (fastForwardMultiplier < target) fastForwardMultiplier = std::min(target, fastForwardMultiplier + step);
        else fastForwardMultiplier = std::max(target, fastForwardMultiplier - step);
        // Keep the small queued-audio tail across a speed transition. Flushing
        // it on every key press adds audible gaps at precisely the wrong time.
        if (wantsFast != fastForwardHeld) {
            speedMeasureSince = speedNow;
            speedMeasureFrames = 0;
            actualSpeedMultiplier = wantsFast ? 1.0 : actualSpeedMultiplier;
            nextFrameAt = speedNow;
        }
        fastForwardHeld = wantsFast;
        bool emulatedFrame = false;
        int emulatedFrameCount = 0;
        if (wantsRewind && !rewindHeld) {
            rewindHeld = true;
            resetAudioQueue(false);
            nextFrameAt = speedNow;
        } else if (!wantsRewind && rewindHeld) {
            rewindHeld = false;
            commitRewindBranch();
        }
        if (rewindHeld) {
            const double interval = 1.0 / nominalFps;
            if (speedNow >= nextFrameAt) {
                emulatedFrame = rewindOneFrame();
                nextFrameAt += interval;
                if (nextFrameAt < nowSeconds() - interval) nextFrameAt = nowSeconds() + interval;
            }
        } else if (normalPacedGameplay) {
            const double interval = (1.0 / nominalFps) * (100.0 / speedPercent) / fastForwardMultiplier;
            double now = speedNow;
            int framesThisPresentation = 0;
            const int maxFrames = fastForwardMultiplier > 1.01 ? 4 : 2;
            while (now >= nextFrameAt && framesThisPresentation < maxFrames && romLoaded && !paused) {
                const bool wasTasPlayback = tasMode == TAS_PLAYBACK;
                runOneFrame(false);
                emulatedFrame = true;
                ++framesThisPresentation;
                ++emulatedFrameCount;
                nextFrameAt += interval;
                now = nowSeconds();
                if (wasTasPlayback && tasMode != TAS_PLAYBACK) {
                    nextFrameAt = now + interval;
                    break;
                }
            }
            if (now >= nextFrameAt + interval) nextFrameAt = now + interval;
            if (speedMeasureSince <= 0.0) speedMeasureSince = speedNow;
            speedMeasureFrames += framesThisPresentation;
            const double measureAt = nowSeconds();
            const double elapsed = measureAt - speedMeasureSince;
            if (elapsed >= 0.16) {
                const double observed = double(speedMeasureFrames) / (elapsed * nominalFps);
                const double bounded = std::max(0.1, std::min(8.0, observed));
                actualSpeedMultiplier = actualSpeedMultiplier * 0.45 + bounded * 0.55;
                speedMeasureSince = measureAt;
                speedMeasureFrames = 0;
            }
        } else {
            nextFrameAt = speedNow;
            speedMeasureSince = speedNow;
            speedMeasureFrames = 0;
        }

        const double renderNow = nowSeconds();
        const bool periodicUiRender = renderNow >= nextRenderAt;
        // Keep the presentation clock advancing even if no emulated frame was
        // finished. Otherwise the old stale deadline made idleUntil() spin
        // indefinitely at 100% CPU after an expensive frame.
        if (periodicUiRender || (emulatedFrame && fastForwardMultiplier <= 1.01)) {
            if (emulatedFrame || !normalPacedGameplay || rewindHeld) render();
            const double renderedAt = nowSeconds();
            nextRenderAt += 1.0 / nominalFps;
            if (nextRenderAt < renderedAt) nextRenderAt = renderedAt + 1.0 / nominalFps;
        }

        if (timingDiagnostics) {
            diagnosticFrames += static_cast<uint64_t>(emulatedFrameCount);
            const double sampleAt = nowSeconds();
            if (sampleAt - diagnosticSince >= 1.0) {
                const double achieved = double(diagnosticFrames) / ((sampleAt - diagnosticSince) * nominalFps);
                std::cerr << "[Pacing] target=" << fastForwardMultiplier * 100.0 << "% achieved="
                          << achieved * 100.0 << "% rewind=" << (rewindHeld ? 1 : 0)
                          << " queue_ms=" << (audioDevice ? (1000.0 * sdl.GetQueuedAudioSize(audioDevice)
                               / (double(audioSampleRate) * sizeof(int16_t))) : 0.0) << "\n";
                diagnosticFrames = 0;
                diagnosticSince = sampleAt;
            }
        }

        // The display timer and emulation timer are independent. Sleeping only
        // to the next emulated frame also keeps input polling responsive.
        if (rewindHeld || normalPacedGameplay) idleUntil(std::min(nextFrameAt, nextRenderAt));
        else idleUntil(nextRenderAt);
    }
    return 0;
}

bool App::savePreview(const std::string& path, const std::string& initialRom) {
    if(const char* sz=std::getenv("CIPHERNES_UI_PREVIEW_SIZE")){int w=0,h=0;auto resize=reinterpret_cast<void(*)(SDL_Window*,int,int)>(dlsym(sdl.library,"SDL_SetWindowSize"));if(resize&&std::sscanf(sz,"%dx%d",&w,&h)==2&&w>=900&&h>=650&&w<=3840&&h<=2160){resize(window,w,h);sdl.GetRendererOutputSize(renderer,&rendererOutputW,&rendererOutputH);}}

    if(!initialRom.empty()){if(!loadRom(initialRom))return false;int frames=3;if(const char* count=std::getenv("CIPHERNES_UI_PREVIEW_FRAMES"))frames=std::clamp(std::atoi(count),0,6000);for(int i=0;i<frames;++i)runOneFrame(false);}if(std::getenv("CIPHERNES_UI_PREVIEW_NO_TOAST"))toastUntil=0;const char* requested=std::getenv("CIPHERNES_UI_PREVIEW_SCREEN");std::string which=requested?lowerText(requested):"menu";
    if(which=="nsf-player"){activeMenu=-1;}else if(which=="nsf-tracks"){activeMenu=-1;nsfTab=1;nsfTrackOffset=std::max(0,ciphernes_nsf_get_track(core)-5);}else if(which=="nsf-recording"){activeMenu=-1;nsfTab=2;}else if(which=="nsf-settings"){activeMenu=-1;nsfTab=3;}else if(which=="nsf-timing"){activeMenu=-1;nsfTab=4;}else if(which=="nsf-mixer"){activeMenu=-1;nsfTab=5;}else if(which.rfind("preferences",0)==0){screenMode=SCREEN_PREFERENCES;preferencesTab=which=="preferences-video"?1:which=="preferences-audio"?2:which=="preferences-input"?3:which=="preferences-emulation"?4:which=="preferences-recording"?5:which=="preferences-advanced"?6:0;}else if(which=="arcade-settings"&&hasArcade())screenMode=SCREEN_ARCADE;else if(which=="shortcuts")screenMode=SCREEN_SHORTCUTS;else if(which=="idle")activeMenu=-1;else if(which=="controller")screenMode=SCREEN_CONTROLLER;else if(which=="cheats")screenMode=SCREEN_CHEATS;else if(which=="genie")screenMode=SCREEN_GAME_GENIE;else if(which=="info")screenMode=SCREEN_INFO;else if(which=="tools"){activeMenu=-1;for(size_t i=0;i<menus.size();++i)if(lowerText(menus[i].text)=="tools"){activeMenu=int(i);break;}}else if(which=="tas"){activeMenu=-1;for(size_t i=0;i<menus.size();++i)if(lowerText(menus[i].text)=="tools"){activeMenu=int(i);activeSubmenu=1;break;}}else {activeMenu=0;for(size_t i=0;i<menus.size();++i)if(lowerText(menus[i].text)==which)activeMenu=int(i);}
    // Optional static framebuffer preview of fullscreen behavior for packaging audits.
    const char* previewFullscreen = std::getenv("CIPHERNES_UI_PREVIEW_FULLSCREEN");
    if (previewFullscreen) {
        const bool wantStretch = lowerText(previewFullscreen) == "stretch";
        setFullscreenMode(true, wantStretch);
        activeMenu = activeSubmenu = -1;
        mouseX = 600;
        mouseY = 300;
        if (std::getenv("CIPHERNES_UI_PREVIEW_HOVER")) {
            handleMouseMotion(18, 1);
            for (int i = 0; i < 8; ++i) render();
        }
    }
    render(false);int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);if(w<=0||h<=0)return false;
    std::vector<uint32_t> pixels(static_cast<size_t>(w)*h);if(sdl.RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,&pixels[0],w*4)!=0)return false;return writePng(path,&pixels[0],w,h);
}

// End-to-end frontend regression using the actual TAS save/load/rewind/export logic.
// It is intentionally only invoked by --tas-branch-test (never during gameplay).
// Explicit test-only command. Always run with a fresh CIPHERNES_RUNTIME_DIR.
int App::runGameGenieSelfTest(const std::string& rom){
    if(fileExists(ggInstalledPath)){std::cerr<<"Game Genie test requires an empty runtime directory\n";return 2;}
    int count=0,total=0;auto check=[&](bool ok,const char* msg){++total;if(ok)++count;std::cout<<(ok?"PASS ":"FAIL ")<<msg<<"\n";return ok;};
    bool ok=true;auto enabled=[&](int cmd){for(const auto& m:menus)for(const auto& i:m.items){if(i.command==cmd)return i.enabled;for(const auto& sub:submenuItemsFor(i.submenu))if(sub.command==cmd)return sub.enabled;}return false;};
    ok&=check(!enabled(CMD_BOOT_GG)&&!menuChecked(CMD_BOOT_GG),"missing firmware: disabled and unchecked");
    dispatchCommand(CMD_BOOT_GG);ok&=check(!ggBootEnabled,"missing firmware cannot be toggled");
    auto image=readValidatedGenie(rom);if(image.empty())return 2;auto damaged=image;damaged.back()^=1;
    if(!writeBinary("invalid-gg.nes",damaged))return 2;
    ok&=check(!importGameGenie("invalid-gg.nes")&&!fileExists(ggInstalledPath),"reject bad hash without installing");
    ok&=check(importGameGenie(rom)&&readBinary(ggInstalledPath)==image&&enabled(CMD_BOOT_GG)&&!menuChecked(CMD_BOOT_GG),"valid import exact copy; available, default unchecked");
    ok&=check(!importGameGenie("invalid-gg.nes")&&readBinary(ggInstalledPath)==image,"invalid replacement preserves installed ROM");
    std::vector<uint8_t> target(16+32768+8192,0);target[0]='N';target[1]='E';target[2]='S';target[3]=26;target[4]=2;target[5]=1;
    target[16]=0x55;const uint8_t loop[]={0x4c,0,0xc1};std::copy(std::begin(loop),std::end(loop),target.begin()+16+0x4100);for(int i=0;i<3;++i)target[16+0x7ffb+i*2]=0xc1;
    if(!writeBinary("gg-test-target.nes",target))return 2;
    ok&=check(loadRom("gg-test-target.nes")&&!ggSessionActive(),"default normal boot with installed firmware");
    const std::string cheatPath="Cheats/gg-test-target.ggc";cheats={{"Persistent test","AAAAAA",true}};if(!saveCheats())return 2;const auto existingCheats=readBinary(cheatPath);toggleCheats();
    dispatchCommand(CMD_BOOT_GG);ok&=check(ggBootEnabled&&menuChecked(CMD_BOOT_GG),"checked boot menu");
    ok&=check(loadRom("gg-test-target.nes")&&ggMenuActive()&&cheatsEnabled,"actual load enters firmware with target saved cheats enabled");
    ok&=check(!enabled(CMD_SAVE_STATE)&&!enabled(CMD_LOAD_STATE)&&!enabled(CMD_TAS_RECORD_INPUTS)&&captureState().empty(),"menu state/TAS/rewind guards");
    startTasRecording();ok&=check(tasMode==TAS_IDLE,"legacy TAS command refuses Genie boot");
    Uint8 keys[512]={};keyboardState=keys;keyboardStateCount=512;activeMenu=-1;screenMode=SCREEN_GAME;
    auto frames=[&](int n){while(n--)runOneFrame(true);};auto press=[&](int i){keys[controllerKeys[0][i]]=1;frames(3);keys[controllerKeys[0][i]]=0;frames(25);};
    frames(120);for(int i:{3,4,2,4,3,4,2,4,4,4,4,4})press(i); // EAEAAAAA
    keys[controllerKeys[0][6]]=1;frames(5);keys[controllerKeys[0][6]]=0;frames(30);
    ok&=check(!ggMenuActive()&&ggSessionActive()&&ciphernes_game_genie_boot_code_count(core)==1,"keyboard-driven menu handoff and one temporary code");
    ok&=check(enabled(CMD_SAVE_STATE)&&enabled(CMD_LOAD_STATE)&&!enabled(CMD_TAS_RECORD_INPUTS)&&rewindHistory.size()>0,"state and rewind resumed after handoff; TAS remains guarded");
    ok&=check(readBinary(cheatPath)==existingCheats&&cheats.size()==1&&cheats[0].code=="AAAAAA","temporary code never written to persistent cheat list");
    toggleCheats();ok&=check(!cheatsEnabled&&ciphernes_game_genie_boot_code_count(core)==1,"master cheat toggle does not erase temporary layer");
    dispatchCommand(CMD_SOFT_RESET);ok&=check(!ggMenuActive()&&ciphernes_game_genie_boot_code_count(core)==1,"soft reset retains temporary codes");
    dispatchCommand(CMD_HARD_RESET);ok&=check(ggMenuActive()&&!ciphernes_game_genie_boot_code_count(core)&&!enabled(CMD_SAVE_STATE),"power cycle clears codes and reopens firmware");
    dispatchCommand(CMD_BOOT_GG);ok&=check(!ggBootEnabled&&ggMenuActive(),"toggle off applies to next ROM load");
    ok&=check(loadRom("gg-test-target.nes")&&!ggSessionActive()&&enabled(CMD_TAS_RECORD_INPUTS),"normal reload clears temporary session and restores TAS");
    dispatchCommand(CMD_BOOT_GG);if(!writeBinary(ggInstalledPath,damaged))return 2;
    ok&=check(loadRom("gg-test-target.nes")&&!ggSessionActive()&&!enabled(CMD_BOOT_GG)&&!menuChecked(CMD_BOOT_GG),"corruption after startup detected at boot; safe normal boot");
    ok&=check(importGameGenie(rom)&&!ggBootEnabled&&enabled(CMD_BOOT_GG),"re-import re-enables unchecked toggle");
    keyboardState=nullptr;keyboardStateCount=0;std::cout<<"GAME GENIE UI "<<count<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runGameGenieStartupSelfTest(){
    bool available=false;for(const auto& m:menus)for(const auto& i:m.items){if(i.command==CMD_BOOT_GG)available=i.enabled;for(const auto& sub:submenuItemsFor(i.submenu))if(sub.command==CMD_BOOT_GG)available=sub.enabled;}
    const bool ok=available&&ggRomAvailable&&!ggBootEnabled&&!menuChecked(CMD_BOOT_GG);
    std::cout<<(ok?"PASS ":"FAIL ")<<"new App startup detects installed ROM but leaves toggle unchecked\n";
    return ok?0:31;
}

int App::runFamilyBasicSelfTest(const std::string& rom){
    unsigned count=0,total=0;auto check=[&](bool ok,const char* what){++total;std::cout<<(ok?"PASS ":"FAIL ")<<what<<"\n";if(ok)++count;return ok;};bool ok=true;
    if(!loadRom(rom))return 30;
    ok&=check(hasBasic(),"NES2 keyboard auto-detection");dispatchCommand(CMD_BASIC_ON);ok&=check(hasBasic()&&menuChecked(CMD_BASIC_ON),"manual connect");
    Uint8 keys[512]={};keyboardState=keys;keyboardStateCount=512;matFocus=true;
    keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_RETURN]=1;auto rows=familyMatrix(keys,512,basicMap,{});ok&=check(rows[6]==8&&rows[0]==2,"simultaneous mapped keys");updateBasic();auto state=captureState();keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_RETURN]=0;updateBasic();ok&=check(state!=captureState(),"host key state reaches serialized hardware");
    SDL_KeyboardEvent ev{};ev.keysym.scancode=SDL_SCANCODE_SPACE;bool wasPaused=paused;handleKey(ev);ok&=check(paused==wasPaused,"capture suppresses Space pause");ev.keysym.scancode=SDL_SCANCODE_ESCAPE;bool wasFull=fullscreen;handleKey(ev);ok&=check(fullscreen==wasFull,"capture suppresses Escape fullscreen");ev.keysym.scancode=SDL_SCANCODE_F12;handleKey(ev);ok&=check(!basicCapture,"F12 releases capture");handleKey(ev);ok&=check(basicCapture,"F12 restores capture");
    dispatchCommand(CMD_BASIC_KEYS);int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto rect=basicKeyRect(7,w,h);handleMouseDown(rect.x+2,rect.y+2);ok&=check(basicMomentary==7&&basicPulse==7,"virtual STOP key");basicMomentary=-1;updateBasic();ok&=check(basicPulse==-1,"short click consumed on frame");
    dispatchCommand(CMD_BASIC_REMAP);handleMouseDown(rect.x+2,rect.y+2);ev.keysym.scancode=SDL_SCANCODE_F10;handleKey(ev);ok&=check(basicMap[7]==SDL_SCANCODE_F10&&basicRemapIndex==-1,"virtual remap capture");basicMap=familyKeys;loadInputBindings();ok&=check(basicMap[7]==SDL_SCANCODE_F10,"mapping config reload");dispatchCommand(CMD_BASIC_DEFAULTS);ok&=check(basicMap==familyKeys,"restore defaults");
    startTasRecording();ok&=check(tasMode==TAS_IDLE,"legacy TAS rejects keyboard");dispatchCommand(CMD_PORT2_MAT_B);ok&=check(hasBasic()&&!hasMat(),"mat conflict guard");
    dispatchCommand(CMD_TAPE_PANEL);ok&=check(tapePanel,"recorder panel visible");dispatchCommand(CMD_TAPE_NEW);ok&=check(ciphernes_tape_mode(core)==0,"new cassette");dispatchCommand(CMD_TAPE_RECORD);ok&=check(ciphernes_tape_mode(core)==2,"record transport");runOneFrame(true);dispatchCommand(CMD_TAPE_STOP);ok&=check(ciphernes_tape_mode(core)==0&&ciphernes_tape_length(core)>10000,"record and auto-save");
    ok&=check(fileExists("Cassettes/tape_1.cnt"),"automatic native tape file");dispatchCommand(CMD_TAPE_REWIND);dispatchCommand(CMD_TAPE_PLAY);ok&=check(ciphernes_tape_mode(core)==1&&ciphernes_tape_position(core)==0,"rewind and play");auto snapshot=captureState();runOneFrame(true);ok&=check(restoreState(snapshot)&&captureState()==snapshot,"cassette state exact restore");dispatchCommand(CMD_TAPE_STOP);dispatchCommand(CMD_TAPE_WAV);ok&=check(fileExists("Cassettes/tape_1.wav"),"WAV export");ok&=check(openTape("Cassettes/tape_1.wav")&&ciphernes_tape_length(core)>10000,"WAV import");ok&=check(openTape("Cassettes/tape_1.cnt"),"native import");dispatchCommand(CMD_TAPE_EJECT);ok&=check(ciphernes_tape_mode(core)==-1,"eject cassette");
    dispatchCommand(CMD_BASIC_OFF);ok&=check(!hasBasic(),"disconnect keyboard");dispatchCommand(CMD_TRAINER_B);ok&=check(hasMat()&&ciphernes_get_power_pad_connected(core,2),"Family Trainer restored");dispatchCommand(CMD_PORT2_CONTROLLER);dispatchCommand(CMD_BASIC_AUTO);ok&=check(hasBasic(),"restore automatic keyboard");
    keyboardState=nullptr;keyboardStateCount=0;std::cout<<"FAMILY BASIC UI "<<count<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runExtendedInputSelfTest(const std::string& rom) {
    unsigned pass=0,total=0;auto check=[&](bool x,const char*label){++total;pass+=x;std::cout<<(x?"PASS ":"FAIL ")<<label<<std::endl;};
    if(!loadRom(rom))return 30;
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);
    const int idx=int(std::find_if(menus.begin(),menus.end(),[](const auto&r){return r.text=="Settings";})-menus.begin());
    handleMouseDown(menuRootX(menus,idx)+5,10);auto drop=menuDrop(menus,idx,w);
    handleMouseDown(drop.x+12,drop.y+7*MENU_ITEM_H+5);
    check(screenMode==SCREEN_EXTENDED,"new Settings menu opens extended controller screen");render();int previousTab=preferencesTab;preferencesTab=3;auto items=preferenceItems();check(std::any_of(items.begin(),items.end(),[](const auto&i){return i.command==CMD_EXTENDED_INPUTS;}),"Preferences Input tab exposes the extended configuration");preferencesTab=previousTab;
    if(screenMode!=SCREEN_EXTENDED)dispatchCommand(CMD_EXTENDED_INPUTS);
    handleMouseDown(w-25,100);check(extChoice[0]==1&&ciphernes_get_extended_input_device(core,0)==1,"front SNES controller selected using UI arrows");
    handleMouseDown(w-25,134);handleMouseDown(w-25,134);check(extChoice[1]==2&&ciphernes_get_extended_input_device(core,1)==2,"second front mouse selected");
    handleMouseDown(22,192);chooseExtended(3,9);check(extChoice[3]==9&&ciphernes_get_extended_input_device(core,3)==9,"expansion PartyTap selection");
    chooseExtended(2,1);check(extChoice[2]==1,"independent expansion data line");
    chooseExtended(3,12);check(extChoice[3]==9,"Vaus pair conflict rejected without losing PartyTap");
    chooseExtended(2,0);chooseExtended(3,12);check(ciphernes_get_vaus_chain_mode(core)==1&&extChoice[3]==12,"Famicom paired paddle selected");
    chooseExtended(3,0);chooseExtended(0,10);check(extChoice[0]==10&&ciphernes_piano_note(core,60,90)&&ciphernes_piano_note(core,60,0),"Miracle note transport");
    int colX=20+70;handleMouseDown(colX,318);SDL_KeyboardEvent k{};k.keysym.scancode=SDL_SCANCODE_K;handleKey(k);
    check(extKeys[extSelected][0]==SDL_SCANCODE_K,"extended keyboard binding capture");
    check(saveInputBindings(),"persist extended selections and mapping");
    auto oldSlot=extSelected;resetExtendedBindings();loadInputBindings();check(extKeys[oldSlot][0]==SDL_SCANCODE_K&&extChoice[0]==10&&extChoice[1]==2,"load persisted settings and mapping");
    handleMouseDown(28,482);check(screenMode==SCREEN_GAME,"Save and return");
    check(!submenuItemsFor(12)[0].enabled,"TAS restricted while extended peripherals connected");
    auto state=captureState();check(!state.empty()&&state[4]==32,"extended version 32 state written");
    chooseExtended(0,0);chooseExtended(1,0);check(restoreState(state)&&extChoice[0]==10&&extChoice[1]==2,"restore synchronizes desktop and core device selection");
    // Exercise the actual SDL raw virtual controller and remapping path.
    chooseExtended(0,1);chooseExtended(1,2);extMouseSlot=1;extSelected=0;
    Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;matFocus=true;
    auto attach=reinterpret_cast<int(*)(int,int,int,int)>(dlsym(sdl.library,"SDL_JoystickAttachVirtual"));
    auto detach=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_JoystickDetachVirtual"));
    auto setButton=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualButton"));
    auto update=reinterpret_cast<void(*)()>(dlsym(sdl.library,"SDL_JoystickUpdate"));
    bool rawOk=false;int virtualIndex=(attach&&detach&&setButton&&update)?attach(0,2,12,1):-1;
    if(virtualIndex>=0){openControllers();for(auto& device:controllers)if(!device.mapped&&device.buttons>=12&&device.joystick){portDeviceChoice[0]=device.persistentId;dispatchCommand(CMD_EXTENDED_INPUTS);extSelected=0;handleMouseDown(20+70+(w/2-92)/2,318);setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_BUTTON,5,0),device.instanceId);handleMouseDown(28,482);rawOk=extPads[0][0].kind==PAD_BIND_JOYSTICK_BUTTON&&setButton(device.joystick,5,1)==0;update();rawOk=rawOk&&extendedKeyDown(0,0);setButton(device.joystick,5,0);update();rawOk=rawOk&&!extendedKeyDown(0,0);break;}closeControllers();detach(virtualIndex);openControllers();portDeviceChoice[0]="AUTO";}
    check(rawOk,"raw SDL virtual gamepad captured and press/release polled");
    for(int k:{14,15,16}){chooseExtended(1,k);check(extChoice[1]==k&&ciphernes_get_extended_input_device(core,1)==k,"distinct direct PS/2 variant selected");}
    extMouseSlot=1;auto ps2Neutral=captureState();extMotionX=7;extMotionY=-3;extMousePulse=4;zapperInside=true;updateExtended();check(captureState()!=ps2Neutral,"PS/2 host movement and middle button delivered");auto ps2State=captureState();chooseExtended(1,2);check(restoreState(ps2State)&&extChoice[1]==16,"PS/2 state and UI selection round-trip");keys[extKeys[1][0]]=0;updateExtended();auto beforeMid=captureState();keys[extKeys[1][0]]=1;updateExtended();check(captureState()!=beforeMid&&extendedKeyDown(1,0),"mapped PS/2 middle-button input delivered");keys[extKeys[1][0]]=0;chooseExtended(1,11);extMouseSlot=0;extPaddle[1]=483;keys[controllerKeys[1][3]]=1;updateExtended();check(extPaddle[1]==484,"Vaus keyboard clamps at upper calibrated endpoint");keys[controllerKeys[1][3]]=0;extPaddle[1]=197;keys[controllerKeys[1][2]]=1;updateExtended();check(extPaddle[1]==196,"Vaus keyboard clamps at lower calibrated endpoint");keys[controllerKeys[1][2]]=0;chooseExtended(1,2);extMouseSlot=1;
    auto neutral=captureState();extMotionX=14;extMotionY=-6;extMousePulse=3;zapperInside=true;updateExtended();check(captureState()!=neutral,"relative mouse and two button state enter core");check(extMotionX==0&&extMotionY==0&&extMousePulse==0,"host pointer queue consumed once");
    chooseExtended(0,10);keys[SDL_SCANCODE_Z]=1;keys[SDL_SCANCODE_SPACE]=1;updateExtended();check(pianoDown[0]&&pianoSustain,"virtual keyboard note and sustain enter core");keys[SDL_SCANCODE_Z]=0;keys[SDL_SCANCODE_SPACE]=0;updateExtended();check(!pianoDown[0]&&!pianoSustain,"keyboard and sustain release");
    keys[226]=1;keys[SDL_SCANCODE_1]=1;updateExtended();check(pianoPanel[0],"front panel Alt mapping");matFocus=false;updateExtended();check(!pianoPanel[0],"focus loss releases panel");matFocus=true;keys[226]=keys[SDL_SCANCODE_1]=0;
    MiracleHost one;std::vector<int16_t> tone(1024);one.note(60,90);one.mix(tone,44100,1);check(std::any_of(tone.begin(),tone.end(),[](int16_t x){return x!=0;}),"generic isolated piano tone monitor produces samples");one.silence();std::fill(tone.begin(),tone.end(),0);one.mix(tone,44100,1);check(std::all_of(tone.begin(),tone.end(),[](int16_t x){return x==0;}),"monitor reset silent");
    keyboardState=nullptr;keyboardStateCount=0;
    chooseExtended(0,0);chooseExtended(1,0);check(!hasExtended()&&captureState()[4]<=31,"standard controllers retain legacy save layout");
    std::cout<<"EXTENDED UI "<<pass<<"/"<<total<<std::endl;return pass==total?0:32;
}
int App::runPowerPadSelfTest(const std::string& rom) {
    unsigned count=0,total=0;auto check=[&](bool ok,const char* what){++total;std::cout<<(ok?"PASS ":"FAIL ")<<what<<"\n";if(ok)++count;return ok;};
    if(!loadRom(rom))return 30;
    bool ok=true;selectPortDevice(0,false);selectPortDevice(1,false);
    resetInputBindings();dispatchCommand(CMD_PORT2_MAT_B);
    ok&=check(portMat[1]==2&&menuChecked(CMD_PORT2_MAT_B)&&ciphernes_get_power_pad_connected(core,1),"Power Pad side B selection");
    Uint8 keys[512]={};keyboardState=keys;keyboardStateCount=512;matFocus=true;
    keys[95]=keys[96]=keys[86]=1;
    ok&=check(readMat(1)==0x803,"simultaneous keypad cells");
    dispatchCommand(CMD_PORT2_MAT_A);ok&=check(readMat(1)==0x10c,"side A row reversal");
    dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);ok&=check(screenMode==SCREEN_CONTROLLER&&readMat(1)==0,"configuration suspends mat input");
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto tab=inputTab(w,h,1);handleMouseDown(tab.x+2,tab.y+2);auto cell=inputCell(w,h,1,0,false);handleMouseDown(cell.x+2,cell.y+2);
    SDL_KeyboardEvent key{};key.keysym.scancode=SDL_SCANCODE_B;handleKey(key);
    ok&=check(matKeys[1][0]==SDL_SCANCODE_B&&captureIndex==-1,"sensor key remapping");
    ok&=check(saveInputBindings(),"persist input bindings");resetInputBindings();loadInputBindings();
    ok&=check(portMat[1]==1&&matKeys[1][0]==SDL_SCANCODE_B&&matKeys[1][1]==96,"reload peripheral and remap");
    screenMode=SCREEN_GAME;activeMenu=-1;keys[95]=keys[96]=keys[86]=0;keys[SDL_SCANCODE_B]=1;
    ok&=check(readMat(1)==8,"remapped side A sensor");matFocus=false;ok&=check(readMat(1)==0,"focus loss neutralizes mat");matFocus=true;
    // Virtual twelve-button dance mat, using the same SDL enumeration and raw
    // polling path as a real USB HID adapter, with two simultaneous cells.
    auto attach=reinterpret_cast<int(*)(int,int,int,int)>(dlsym(sdl.library,"SDL_JoystickAttachVirtual"));
    auto detach=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_JoystickDetachVirtual"));
    auto setButton=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualButton"));
    auto update=reinterpret_cast<void(*)()>(dlsym(sdl.library,"SDL_JoystickUpdate"));
    bool rawOk=false;int virtualIndex=(attach&&detach&&setButton&&update)?attach(0,0,12,0):-1;
    if(virtualIndex>=0){openControllers();for(auto& device:controllers)if(!device.mapped&&device.buttons>=12&&device.joystick){portDeviceChoice[1]=device.persistentId;keys[SDL_SCANCODE_B]=0;rawOk=setButton(device.joystick,0,1)==0&&setButton(device.joystick,11,1)==0;update();rawOk=rawOk&&readMat(1)==0x108;break;}closeControllers();detach(virtualIndex);openControllers();portDeviceChoice[1]="AUTO";}
    ok&=check(rawOk,"virtual USB mat multi-button polling");
    dispatchCommand(CMD_TRAINER_B);ok&=check(portMat[1]==4&&ciphernes_get_power_pad_connected(core,2)&&!ciphernes_get_power_pad_connected(core,1),"expansion trainer selection");
    updateMats();runOneFrame(true);const auto state=captureState();runOneFrame(true);ok&=check(restoreState(state)&&captureState()==state,"mat save state exact restore");
    startTasRecording();ok&=check(tasMode==TAS_IDLE,"legacy TAS rejects unrecordable mat input");
    dispatchCommand(CMD_PORT2_ZAPPER);ok&=check(!hasMat()&&hasZapper()&&!ciphernes_get_power_pad_connected(core,2),"switch to Zapper");
    dispatchCommand(CMD_PORT1_MAT_B);ok&=check(ciphernes_get_power_pad_connected(core,0),"port 1 mat selection");
    dispatchCommand(CMD_PORT1_NONE);dispatchCommand(CMD_PORT2_CONTROLLER);ok&=check(!hasMat()&&!hasZapper()&&!ciphernes_get_power_pad_connected(core,0),"disconnect and restore controller");
    keyboardState=nullptr;keyboardStateCount=0;
    std::cout<<"POWER PAD UI "<<count<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runTasBranchSelfTest(const std::string& rom) {
    if (!loadRom(rom)) return 30;
    tasMode = TAS_RECORDING;
    tasFrames.clear();
    clearRewindHistory();
    audioScratch.clear(); captureRewindFrame();
    const auto advance = [this](uint8_t port1) {
        tasFrames.push_back(TasInputFrame(port1, 0));
        ciphernes_run_frame_with_input(core, port1, 0);
        drainAudio(false, false);
        captureRewindFrame();
    };
    for (int i = 0; i < 10; ++i) advance(i % 2 ? 0x80 : 0x40);
    const std::vector<unsigned char> savedMachine = captureState();
    saveState();
    for (int i = 0; i < 5; ++i) advance(0x10);
    const std::vector<unsigned char> oldFuture = captureState();
    stateSlot = 2; saveState(); // a future state whose original frames will be abandoned
    for (int i = 0; i < 3; ++i) if (!rewindOneFrame()) return 31;
    if (tasFrames.size() != 12 || rewindHistory.tasCursor() != 12) return 32;
    commitRewindBranch();
    for (int i = 0; i < 2; ++i) advance(0x02);
    if (tasFrames.size() != 14 || tasFrames[13].port1 != 0x02) return 33;
    stateSlot = 1; loadState();
    if (tasFrames.size() != 10 || captureState() != savedMachine || !restoredDisplayVisible) return 34;
    stateSlot = 2; loadState();
    if (tasFrames.size() != 15 || captureState() != oldFuture || tasFrames[14].port1 != 0x10) return 35;
    // Ensure the output contains no discarded inputs after branching again.
    for (int i=0; i<4; ++i) advance(0x08);
    for (int i=0; i<3; ++i) if (!rewindOneFrame()) return 36;
    commitRewindBranch();
    advance(0x01);
    std::string savedPath;
    if (!saveTasRecording(savedPath)) return 37;
    std::vector<TasInputFrame> loaded;
    std::string recordedRom, error;
    if (!loadTasRecording(savedPath, loaded, recordedRom, error) || loaded.size()!=17 ||
        loaded.back().port1 != 0x01 || recordedRom != romBase) return 38;
    // Keep the test movie from being auto-exported by the App destructor.
    tasMode = TAS_IDLE;
    tasFrames.clear();
    std::cout << "TAS BRANCH TEST PASS: rewind/commit, slot 1, restored future slot 2, "
                 "exact state + input-prefix, clean .ci export.\n";
    return 0;
}

int App::runArcadeUiSelfTest(){
    int total=0,passed=0;auto check=[&](bool ok,const char* name){++total;passed+=ok;std::cout<<(ok?"PASS ":"FAIL ")<<name<<"\n";};
    auto fixture=[](bool vs,int marker){std::vector<uint8_t> b(16+32768+8192,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=1;b[6]=0x30;b[7]=vs?0x61:0x60;b[16]=0x4c;b[17]=0;b[18]=0x80;b[19]=uint8_t(marker);for(int i=0;i<3;++i){b[16+32762+i*2]=0;b[16+32763+i*2]=0x80;}return b;};
    auto vs=fixture(true,0),other=fixture(true,1),home=fixture(false,0);
    auto countMenu=[&](){return std::count_if(menus.begin(),menus.end(),[](const auto& r){return r.text=="Arcade";});};
    auto load=[&](const auto& b,const char* name){return loadRomImage(b.data(),uint32_t(b.size()),name,name);};
    auto press=[&](SDL_Scancode key){SDL_KeyboardEvent e{};e.keysym.scancode=key;handleKey(e);};
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto click=[&](SDL_Rect r){handleMouseDown(r.x+r.w/2,r.y+r.h/2);};
    check(countMenu()==0,"Arcade hidden without ROM");
    check(load(home,"home.nes")&&countMenu()==0&&!hasArcade(),"ordinary home mapper 99 not detected as Vs");
    check(load(vs,"vs.nes")&&countMenu()==1&&hasArcade()&&vs_arcade::validHash(arcadeHash),"recognized Vs shows Arcade menu");
    const auto hash=arcadeHash;const int idx=int(std::find_if(menus.begin(),menus.end(),[](const auto& r){return r.text=="Arcade";})-menus.begin());
    handleMouseDown(menuRootX(menus,idx)+5,10);check(activeMenu==idx,"Arcade menu mouse open");auto menu=menuDrop(menus,idx,w);handleMouseDown(menu.x+12,menu.y+3*MENU_ITEM_H+5);check(screenMode==SCREEN_ARCADE,"Arcade settings opened via menu");
    click(arcadeDip(w,h,0));click(arcadeDip(w,h,7));check(arcadeSettings.dips==129,"independent DIP changes");
    click(arcadeBinding(w,h,0,false));press(SDL_SCANCODE_F5);check(arcadeCapture==0&&arcadeKeys[0]==SDL_SCANCODE_F3,"reserved save shortcut rejected");press(SDL_SCANCODE_F7);check(arcadeCapture==0,"duplicate arcade key rejected");press(SDL_SCANCODE_B);check(arcadeKeys[0]==SDL_SCANCODE_B&&arcadeCapture<0,"keyboard remap accepted");
    click(arcadeBinding(w,h,1,true));setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_BUTTON,SDL_CONTROLLER_BUTTON_A,0),-1);check(arcadeCapture==1,"gamepad gameplay collision rejected");setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_BUTTON,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,0),-1);check(arcadeCapture<0&&arcadePads[1].control==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,"gamepad capture accepted");
    render();click(arcadeButton(w,h,3));check(screenMode==SCREEN_GAME,"close resumes game screen");
    Uint8 keys[512]={};keyboardState=keys;keyboardStateCount=512;matFocus=true;arcadePoll();keys[SDL_SCANCODE_B]=1;arcadePoll();for(int i=0;i<12;++i){arcadePoll();runOneFrame(true);}check(arcadeSettings.coins[0]==1,"held keyboard generates exactly one pulse");keys[SDL_SCANCODE_B]=0;arcadePoll();keys[SDL_SCANCODE_B]=1;arcadePoll();runOneFrame(true);check(arcadeSettings.coins[0]==2,"release and re-press generates another pulse");keys[SDL_SCANCODE_B]=0;arcadePoll();
    arcadeCancel();check(arcadePulses.pending[0]==0&&arcadePulses.remaining[0]==0,"focus/reset cancellation releases pending contacts");
    paused=true;dispatchCommand(CMD_ARCADE_COIN2);check(arcadePulses.pending[1]==1&&arcadeSettings.coins[1]==0,"paused menu queues coin without counting it");paused=false;runOneFrame(true);check(arcadeSettings.coins[1]==1,"queued coin delivered on next emulated frame");
    auto tas=submenuItemsFor(12);check(!tas[0].enabled&&!tas[2].enabled&&!actionHeld(REWIND_SPECIAL),"TAS and rewind gated for cabinet sessions");
    dispatchCommand(CMD_HARD_RESET);check(arcadeHash==hash&&arcadeSettings.dips==129&&arcadeSettings.coins[0]==2&&arcadeSettings.coins[1]==1,"hard reset retains settings/counters");
    check(load(other,"vs.nes")&&arcadeHash!=hash&&arcadeSettings.dips==0&&arcadeSettings.coins[0]==0,"different image same filename isolated");
    check(load(vs,"renamed.nes")&&arcadeHash==hash&&arcadeSettings.dips==129&&arcadeSettings.coins[0]==2,"renamed exact image restores DIP and counters");
    arcadeKeys[0]=SDL_SCANCODE_F3;arcadePads[1]=PadBinding();check(loadInputBindings()&&arcadeKeys[0]==SDL_SCANCODE_B&&arcadePads[1].control==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,"global remap persisted and reloaded");
    check(!load(std::vector<uint8_t>(16,0),"invalid.nes")&&arcadeHash==hash&&countMenu()==1,"failed replacement retains cabinet session");
    check(load(home,"home2.nes")&&!hasArcade()&&countMenu()==0&&arcadeHash.empty(),"successful home replacement removes menu and cabinet levels");
    keyboardState=nullptr;keyboardStateCount=0;unloadRom();check(!hasArcade()&&countMenu()==0,"unload clears cabinet state");
    // Optional authorized original-ROM trial. Private raw captures stay in the isolated runtime.
    if(const char* rom=std::getenv("CIPHERNES_ARCADE_TEST_ROM")){
        check(loadRom(rom)&&hasArcade(),"original arcade image recognized through file load");
        if(hasArcade()){
            const auto initial=arcadeSettings.coins[0];Uint8 k[512]={};keyboardState=k;keyboardStateCount=512;matFocus=true;
            for(int frame=1;frame<=600;++frame){
                if(frame==181||frame==361)dispatchCommand(CMD_ARCADE_COIN1);
                k[SDL_SCANCODE_RETURN]=k[SDL_SCANCODE_BACKSPACE]=(frame>=210&&frame<=214)||(frame>=390&&frame<=394);
                arcadePoll();runOneFrame(true);
                if(frame==180||frame==200||frame==240||frame==360||frame==380||frame==420||frame==600){const auto* p=ciphernes_get_framebuffer(core);std::ofstream out("arcade_"+std::to_string(frame)+".raw",std::ios::binary);out.write(reinterpret_cast<const char*>(p),256*240*4);}
            }
            check(arcadeSettings.coins[0]==initial+2,"two menu actions delivered two original-ROM cabinet pulses");keyboardState=nullptr;keyboardStateCount=0;unloadRom();
        }
    }
    std::cout<<"ARCADE UI "<<passed<<"/"<<total<<" "<<(passed==total?"PASS":"FAIL")<<"\n";return passed==total?0:32;
}

int App::runDesktopUiSelfTest(){
    int passed=0,total=0; bool ok=true;
    auto check=[&](bool pass,const char* msg){++total;passed+=pass;ok&=pass;std::cout<<(pass?"PASS ":"FAIL ")<<msg<<"\n";};
    auto press=[&](SDL_Scancode key,bool ctrl=false){SDL_KeyboardEvent e{};e.keysym.scancode=key;e.keysym.mod=ctrl?KMOD_LCTRL:0;handleKey(e);};
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto click=[&](SDL_Rect b){handleMouseDown(b.x+b.w/2,b.y+b.h/2);};
    auto reachable=[&](int cmd){for(auto& m:menus)for(auto& i:m.items){if(i.command==cmd)return true;for(auto& sub:submenuItems(i.submenu))if(sub.command==cmd)return true;}return false;};
    bool coverage=true;for(int cmd:{CMD_APU_DMC,CMD_APU_NOISE,CMD_APU_PULSE1,CMD_APU_PULSE2,CMD_APU_TRIANGLE,CMD_BASIC_AUTO,CMD_BASIC_CAPTURE,CMD_BASIC_DEFAULTS,CMD_BASIC_KEYS,CMD_BASIC_OFF,CMD_BASIC_ON,CMD_BASIC_REMAP,CMD_BOOT_GG,CMD_CONFIG_CHEATS,CMD_CONFIG_CONTROLLER_INPUT,CMD_CUSTOM_AVI,CMD_DEFAULT_AVI,CMD_ENABLE_CHEATS,CMD_FDS_BIOS,CMD_FDS_EJECT,CMD_FDS_NEXT_SIDE,CMD_FULLSCREEN,CMD_FULLSCREEN_STRETCHED,CMD_GAME_GENIE,CMD_HARD_RESET,CMD_IMPORT_GG,CMD_INFO,CMD_LOAD_NSF,CMD_LOAD_ROM,CMD_LOAD_STATE,CMD_MUTE,CMD_PAUSE,CMD_PORT1_CONTROLLER,CMD_PORT1_MAT_A,CMD_PORT1_MAT_B,CMD_PORT1_NONE,CMD_PORT1_ZAPPER,CMD_PORT2_CONTROLLER,CMD_PORT2_MAT_A,CMD_PORT2_MAT_B,CMD_PORT2_NONE,CMD_PORT2_ZAPPER,CMD_QUIT,CMD_RECORD,CMD_RECORD_WITH_TIMER,CMD_RECORD_WITH_TOAST,CMD_SAVE_STATE,CMD_SCREENSHOT,CMD_SOFT_RESET,CMD_SPEED_100,CMD_SPEED_25,CMD_SPEED_50,CMD_STATE_SLOT_1,CMD_STATE_SLOT_2,CMD_STATE_SLOT_3,CMD_STATE_SLOT_4,CMD_STATE_SLOT_5,CMD_STOP_RECORDING,CMD_TAPE_EJECT,CMD_TAPE_END,CMD_TAPE_NEW,CMD_TAPE_OPEN,CMD_TAPE_PANEL,CMD_TAPE_PLAY,CMD_TAPE_RECORD,CMD_TAPE_REWIND,CMD_TAPE_SAVE,CMD_TAPE_STOP,CMD_TAPE_WAV,CMD_TAS_RECORD_INPUTS,CMD_TAS_RESET_BEFORE_INPUT_RECORDING,CMD_TAS_STOP_RECORDING_INPUTS,CMD_TAS_STOP_VIEWING_INPUTS,CMD_TAS_VIEW_RECORDED_INPUTS,CMD_TRAINER_A,CMD_TRAINER_B,CMD_WINDOWED})if(!reachable(cmd)){coverage=false;std::cout<<"Missing menu command "<<cmd<<"\n";}
    check(coverage,"all prior menu commands reachable");check(menus.size()==6&&menus[0].text=="File"&&menus[5].text=="Help","six desktop menus");
    press(SDL_SCANCODE_F1,true);for(int i=0;i<3;i++)press(SDL_SCANCODE_RIGHT);press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_RETURN);
    check(screenMode==SCREEN_PREFERENCES,"keyboard opens preferences");press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_RETURN);check(desktop::appearance==1,"keyboard preference activation");press(SDL_SCANCODE_RIGHT);check(preferencesTab==1&&preferenceFocus==-1,"keyboard category navigation");
    click(preferencesNav(w,h,0));click(preferencesRow(w,h,2));check(desktop::appearance==2&&menuChecked(CMD_UI_DARK),"dark theme selected");
    click(preferencesRow(w,h,3));check(!desktop::statusBar,"status bar disabled");desktop::appearance=0;desktop::statusBar=true;loadInputBindings();check(desktop::appearance==2&&!desktop::statusBar,"theme and status bar persisted");
    click(preferencesRow(w,h,1));click(preferencesRow(w,h,3));check(desktop::appearance==1&&desktop::statusBar,"light theme and status bar restored");
    click(preferencesNav(w,h,6));check(!menuChecked(CMD_UI_COMPATIBILITY),"compatibility starts strict");
    click(preferencesRow(w,h,3));check(menuChecked(CMD_UI_COMPATIBILITY),"advanced toggle is checked after click");
    ciphernes_set_compatibility_mode(core,0);loadInputBindings();check(menuChecked(CMD_UI_COMPATIBILITY),"compatibility enabled persists");
    render();
    if(const char* exact=std::getenv("CIPHERNES_COMPAT_TEST_ROM")){
        check(loadRom(exact)&&ciphernes_active_compatibility_profile(core)==1,"desktop normal ROM loader selects Stars SE profile");
        for(int i=0;i<180;++i)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_F97_0")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==10,"desktop normal loader: Colour 2001 Streetfighter II (KOF 97)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_F97_1")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==11,"desktop normal loader: King of Fighters 99 (KOF 97 conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    {
        const int oldPage=compatibilityPage;compatibilityPage=0;
        const int n=ciphernes_compatibility_entry_count(),per=compatibilityPageSize(900,650,n);
        const auto next=compatibilityPager(900,650,true),back=compatibilityPager(900,650,false);
        desktopScreenClick(next.x+3,next.y+3,900,650);
        check(per>0 && per<n && compatibilityPage==1,"compact preferences: next page exposes all remaining profiles");
        desktopScreenClick(back.x+3,back.y+3,900,650);check(compatibilityPage==0,"compact preferences: back to first profiles");compatibilityPage=oldPage;
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_DB_0")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==15,"desktop normal loader: Dragon Ball: Shen Long no Nazo (mapper-16 conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_DB_1")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==16,"desktop normal loader: Dragon Ball: Shen Long no Nazo (alternate conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_M15_0")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==12,"desktop normal loader: A Chinese Odyssey (mapper-15 conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_M15_1")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==13,"desktop normal loader: A Chinese Odyssey (alternate conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_M15_2")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==14,"desktop normal loader: Pocket Monsters Gold (Mars conversion)");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_SUBOR_TEST_ROM")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==9,"desktop normal loader: Subor III archival conversion");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if (const char* image=std::getenv("CIPHERNES_COMPAT_BIOSENSHI_TEST_ROM")) {
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==8,"desktop normal loader: Bio Senshi Dan archival conversion");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    for(int i=0;i<2;++i){
        const char* image=std::getenv(i ? "CIPHERNES_COMPAT_TOPSECRET_ALT_TEST_ROM" : "CIPHERNES_COMPAT_TOPSECRET_TEST_ROM");
        if(!image)continue;
        check(loadRom(image)&&ciphernes_active_compatibility_profile(core)==6+i,i?"desktop normal loader: Top Secret Chinese alternate":"desktop normal loader: Top Secret Chinese");
        for(int f=0;f<180;++f)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if(const char* jump=std::getenv("CIPHERNES_COMPAT_JUMPY_TEST_ROM")){
        check(loadRom(jump)&&ciphernes_active_compatibility_profile(core)==5,"desktop normal loader: Jumpy Demo");
        for(int i=0;i<180;++i)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    if(const char* chess=std::getenv("CIPHERNES_COMPAT_CHESS_TEST_ROM")){
        check(loadRom(chess)&&ciphernes_active_compatibility_profile(core)==4,"desktop normal loader: Matrixz Chess");
        for(int i=0;i<180;++i)runOneFrame(true);
        unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
    }
    for(int phase=1;phase<=2;++phase){
        const char* var=phase==1?"CIPHERNES_COMPAT_FOLLY1_TEST_ROM":"CIPHERNES_COMPAT_FOLLY2_TEST_ROM";
        if(const char* file=std::getenv(var)){
            check(loadRom(file)&&ciphernes_active_compatibility_profile(core)==1+phase,
                  phase==1?"desktop normal loader: Folly phase 1":"desktop normal loader: Folly phase 2");
            for(int i=0;i<(phase==1?51:53);++i)runOneFrame(true);
            unloadRom();dispatchCommand(CMD_PREFERENCES);click(preferencesNav(w,h,6));
        }
    }
    click(preferencesRow(w,h,3));ciphernes_set_compatibility_mode(core,1);loadInputBindings();check(!menuChecked(CMD_UI_COMPATIBILITY),"compatibility disabled persists");
    click(preferencesNav(w,h,4));click(preferencesRow(w,h,1));check(requestedTimingRegion==1,"PAL selected before load");click(preferencesRow(w,h,0));check(requestedTimingRegion==0,"NTSC restored");
    click(preferencesNav(w,h,1));click(preferencesRow(w,h,4));check(requestedCompositeVideo,"composite selected before load");click(preferencesRow(w,h,3));check(!requestedCompositeVideo,"RGB restored");
    click(preferencesNav(w,h,3));click(preferencesRow(w,h,0));check(screenMode==SCREEN_CONTROLLER,"controller configuration opens");
    const auto old=controllerKeys[0][0];click(inputTab(w,h,1));click(inputCell(w,h,1,0,false));press(SDL_SCANCODE_B);check(controllerKeys[1][0]==SDL_SCANCODE_B&&controllerKeys[0][0]==old,"port 2 remap isolated from port 1");
    click(inputBottom(w,h,2));click(inputCell(w,h,1,0,false));press(SDL_SCANCODE_C);click(inputBottom(w,h,3));check(controllerKeys[1][0]==SDL_SCANCODE_B&&screenMode==SCREEN_GAME,"Save persists; Return discards unsaved change");
    dispatchCommand(CMD_SHORTCUTS);check(screenMode==SCREEN_SHORTCUTS,"shortcut reference opens");press(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_GAME,"Escape closes shortcut reference");
    render();std::cout<<"DESKTOP UI "<<passed<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runNsfUiSelfTest(const std::string& path){
    auto check=[&](bool pass,const char* name){std::cout<<(pass?"PASS ":"FAIL ")<<name<<"\n";return pass;};
    bool ok=true;nsfAutoplay=nsfDefaultStart=nsfWrap=nsfActivity=true;nsfAutoNext=false;nsfMuted=false;nsfMask=31;nsfVolume=100;nsfAudioFolder="NSF_UI_TEST";nsfCustomTiming=nsfLinkedTiming=false;nsfClockHz=1789773;nsfPlayCentiHz=nsfSampleRequest=0;muted=true;apuMask=27;
    ok&=check(loadRom(path,true)&&isNsf(),"NSF direct or ZIP load");if(!isNsf())return 30;
    const int count=ciphernes_nsf_get_track_count(core),def=ciphernes_nsf_get_default_track(core);
    ok&=check(count>1&&ciphernes_nsf_get_track(core)==def&&!paused,"header default/autoplay");
    bool menuClean=menus.size()==6,loadEntry=false;for(auto& m:menus){menuClean&=m.text!="NSF";for(auto& i:m.items){if(i.command==CMD_LOAD_NSF)loadEntry=m.text=="File";else menuClean&=i.command<CMD_LOAD_NSF||i.command>=CMD_PREFERENCES;for(auto& sub:submenuItems(i.submenu))menuClean&=sub.command<CMD_LOAD_NSF;}}ok&=check(menuClean&&loadEntry,"six roots; only NSF-specific menu item File Open NSF");
    bool basicDisabled=true;for(int sub:{9,10})for(auto& i:submenuItemsFor(sub))basicDisabled&=!i.enabled;ok&=check(basicDisabled,"BASIC and cassette disabled in NSF mode");
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto l=NsfLayout(w,h,fullscreen,stretched);
    auto click=[&](SDL_Rect b){handleMouseDown(b.x+b.w/2,b.y+b.h/2);};auto tab=[&](int i){click(l.tab(i));};auto tr=[&](){return ciphernes_nsf_get_track(core);};
    click(l.transport(2));ok&=check(paused,"transport pause");click(l.transport(2));ok&=check(!paused,"transport resume");
    click(l.transport(4));ok&=check(tr()==(def==count?1:def+1),"transport next");click(l.transport(0));ok&=check(tr()==def,"transport previous");
    for(int i=0;i<10;i++)runOneFrame(true);double elapsed=ciphernes_nsf_elapsed(core);tab(1);render();ok&=check(nsfTab==1&&tr()==def&&!paused&&ciphernes_nsf_elapsed(core)==elapsed,"tab preserves playback");
    runOneFrame(true);ok&=check(ciphernes_nsf_elapsed(core)>elapsed,"clock advances on Tracks tab");
    click(l.track(0));ok&=check(tr()==nsfTrackOffset+1&&nsfTab==1,"select track in place");click(l.rect(570,112,206,34));ok&=check(tr()==def,"default track button");
    if(count>9){const int oldOffset=nsfTrackOffset;click(l.rect(280,514,240,32));const int expected=std::min(count-9,oldOffset+9);const bool pageMoved=nsfTrackOffset==expected&&expected>oldOffset;click(l.track(0));ok&=check(pageMoved&&tr()==expected+1,"paged track selection");click(l.track(8));ok&=check(tr()==expected+9&&tr()>9,"last visible track selectable");click(l.rect(24,514,240,32));ok&=check(nsfTrackOffset==std::max(0,expected-9),"page up");}
    tab(0);click(l.transport(1));ok&=check(ciphernes_nsf_elapsed(core)==0,"restart resets elapsed");click(l.transport(3));ok&=check(paused&&ciphernes_nsf_is_stopped(core),"stop");click(l.transport(2));ok&=check(!paused&&!ciphernes_nsf_is_stopped(core),"play after stop");
    click(l.volume());nsfVolumeDragging=false;ok&=check(nsfVolume>=49&&nsfVolume<=51,"volume slider");click(l.rect(24,474,104,28));ok&=check(muted&&nsfMuted,"mute");click(l.rect(24,474,104,28));ok&=check(!muted,"unmute");
    for(int i=0;i<5;i++)click(l.rect(670,274+i*27,106,24));ok&=check(apuMask==0&&nsfMask==0,"five APU toggles");for(int i=0;i<5;i++)click(l.rect(670,274+i*27,106,24));ok&=check(apuMask==31,"restore APU channels");
    click(l.rect(657,116,103,30));ok&=check(nsfInfoDialog,"info opens");click(l.rect(63,485,674,40));ok&=check(!nsfInfoDialog,"info closes");
    tab(3);click(l.setting(0));click(l.setting(1));click(l.setting(2));click(l.setting(6));ok&=check(!nsfAutoplay&&!nsfDefaultStart&&!nsfWrap&&!nsfActivity,"settings toggles");click(l.setting(4));ok&=check(nsfDuration==120,"duration disabled without auto-next");click(l.setting(3));click(l.setting(4));click(l.setting(5));ok&=check(nsfAutoNext&&nsfDuration==180&&nsfFade==10,"auto-next duration fade controls");
    nsfSelect(count);nsfAdvance(1);ok&=check(tr()==count,"no-wrap next");saveInputBindings();nsfAutoNext=false;nsfDuration=60;nsfFade=0;nsfVolume=0;loadInputBindings();ok&=check(nsfAutoNext&&nsfDuration==180&&nsfFade==10&&nsfVolume>=49&&nsfVolume<=51,"settings persistence");
    click(l.rect(24,514,370,32));ok&=check(nsfAutoplay&&nsfDefaultStart&&nsfWrap&&nsfActivity&&!nsfAutoNext&&nsfDuration==120&&nsfFade==5&&nsfVolume==100,"restore settings defaults");
    nsfSelect(def);nsfAutoNext=true;nsfDuration=0;runOneFrame(true);ok&=check(tr()==(def==count?1:def+1)&&nsfTab==3,"auto-next preserves tab");nsfAutoNext=false;nsfDuration=120;
    tab(0);click(l.rect(406,514,370,32));ok&=check(nsfWav.active(),"player record shortcut");std::string recording=nsfWavPath;tab(2);ok&=check(nsfWav.active()&&nsfTab==2,"recording persists across tabs");for(int i=0;i<12;i++)runOneFrame(true);click(l.rect(24,245,752,45));auto wav=readBinary(recording);ok&=check(!nsfWav.active()&&wav.size()>44&&std::memcmp(wav.data(),"RIFF",4)==0&&std::memcmp(wav.data()+36,"data",4)==0,"WAV from player and recording tabs");
    click(l.rect(280,417,240,44));ok&=check(nsfAudioFolder.empty(),"restore default folder");
    tab(4);ok&=check(nsfTab==4&&!nsfCustomTiming&&ciphernes_nsf_get_clock(core)==1789773,"timing tab original mode");
    auto press=[&](int sc){SDL_KeyboardEvent e{};e.keysym.scancode=SDL_Scancode(sc);handleKey(e);};
    auto exact=[&](SDL_Rect r,const std::string& val){click(r);for(char c:val)press(c=='.'?55:c=='0'?SDL_SCANCODE_0:SDL_SCANCODE_1+c-'1');press(SDL_SCANCODE_RETURN);};
    click(l.clockSlider());ok&=check(ciphernes_nsf_get_clock(core)==1789773&&!nsfTimingDrag,"original locks sliders");
    click(l.rect(557,110,219,35));const double before=ciphernes_nsf_elapsed(core);const int trackBefore=tr();const auto callsBefore=ciphernes_nsf_play_calls(core);
    exact(l.clockField(),"2000000");ok&=check(nsfCustomTiming&&ciphernes_nsf_get_clock(core)==2000000&&!nsfTimingEdit&&ciphernes_nsf_elapsed(core)==before&&tr()==trackBefore&&ciphernes_nsf_play_calls(core)==callsBefore,"exact clock edit preserves execution");
    exact(l.playField(),"75.25");ok&=check(std::abs(ciphernes_nsf_get_play_rate(core)-75.25)<1e-6,"exact decimal PLAY rate");
    exact(l.clockField(),"1");ok&=check(nsfTimingEdit==1&&ciphernes_nsf_get_clock(core)==2000000,"invalid clock rejected");press(SDL_SCANCODE_ESCAPE);
    click(l.clockSlider());ok&=check(nsfTimingDrag==1&&nsfClockHz>2200000&&nsfClockHz<2300000,"clock slider");nsfTimingAt(l.clockSlider().x,w,h);ok&=check(nsfClockHz==500000&&ciphernes_nsf_get_clock(core)==500000,"clock drag endpoint");nsfTimingDrag=0;
    click(l.playSlider());ok&=check(nsfTimingDrag==2&&ciphernes_nsf_get_play_rate(core)>124&&ciphernes_nsf_get_play_rate(core)<126,"rate slider");nsfTimingAt(l.playSlider().x+l.playSlider().w-1,w,h);ok&=check(ciphernes_nsf_get_play_rate(core)==240,"rate drag endpoint");nsfTimingDrag=0;
    click(l.rect(40,324,720,30));click(l.rect(24+5*126,395,122,31));const double header=ciphernes_nsf_get_original_play_rate(core);ok&=check(nsfLinkedTiming&&ciphernes_nsf_get_clock(core)==3579546&&std::abs(ciphernes_nsf_get_play_rate(core)-std::clamp(header*2,10.,240.))<1e-6,"linked 200 percent preset");
    click(l.playField());ok&=check(!nsfTimingEdit,"linked rate field disabled");
    runOneFrame(true);ok&=check(ciphernes_nsf_elapsed(core)>before&&tr()==trackBefore,"custom timing continues track");
    click(l.rect(338,110,211,35));ok&=check(!nsfCustomTiming&&ciphernes_nsf_get_clock(core)==1789773&&ciphernes_nsf_get_play_rate(core)==header,"original mode restores header timing");
    click(l.rect(557,110,219,35));ok&=check(ciphernes_nsf_get_clock(core)==3579546,"custom settings retained on mode toggle");
    const int rates[]={22050,32000,44100,48000,96000};for(int i=0;i<5;++i){click(l.rect(24+(i+1)*126,459,122,30));ok&=check(nsfSampleRequest==rates[i]&&audioSampleRate==rates[i]&&audioDevice,"SDL sample rate selection");}
    nsfAudioFolder="NSF_UI_TEST";nsfStartWav();const std::string customWav=nsfWavPath;runOneFrame(true);click(l.rect(24+4*126,459,122,30));ok&=check(nsfWav.active()&&audioSampleRate==96000&&nsfSampleRequest==96000,"sample rate locked during WAV");
    nsfStopWav();auto captured=readBinary(customWav);auto word32=[&](int i){return uint32_t(captured[i])|uint32_t(captured[i+1])<<8|uint32_t(captured[i+2])<<16|uint32_t(captured[i+3])<<24;};ok&=check(captured.size()>44&&word32(24)==96000&&word32(28)==192000&&word32(40)==captured.size()-44,"96 kHz WAV sample rate and data length");
    saveInputBindings();nsfCustomTiming=nsfLinkedTiming=false;nsfClockHz=1789773;nsfSampleRequest=0;loadInputBindings();ok&=check(nsfCustomTiming&&nsfLinkedTiming&&nsfClockHz==3579546&&nsfSampleRequest==96000,"timing settings persist");
    click(l.rect(24,514,370,32));ok&=check(!nsfCustomTiming&&!nsfLinkedTiming&&ciphernes_nsf_get_clock(core)==1789773&&ciphernes_nsf_get_play_rate(core)==header&&audioSampleRate==gameSampleBeforeNsf&&nsfSampleRequest==0,"restore original timing and output");
    bool stateDisabled=false,recordDisabled=false;for(auto& root:menus)for(auto& item:root.items){if(item.command==CMD_SAVE_STATE)stateDisabled=!item.enabled;if(item.command==CMD_RECORD)recordDisabled=!item.enabled;for(auto& sub:submenuItemsFor(item.submenu))if(sub.command==CMD_RECORD)recordDisabled=!sub.enabled;}ok&=check(stateDisabled&&recordDisabled&&!actionHeld(REWIND_SPECIAL),"game-only commands disabled");
    for(bool stretch:{false,true}){setFullscreenMode(true,stretch);sdl.GetRendererOutputSize(renderer,&w,&h);l=NsfLayout(w,h,fullscreen,stretched);tab(3);ok&=check(nsfTab==3&&l.tab(3).y>=MENU_BAR_H,"fullscreen settings reachable");tab(4);ok&=check(nsfTab==4&&l.tab(4).y>=MENU_BAR_H,"fullscreen timing reachable");tab(0);render();}setFullscreenMode(false,false);
    sdl.GetRendererOutputSize(renderer,&w,&h);l=NsfLayout(w,h,fullscreen,stretched);tab(5);ok&=check(nsfTab==5,"mixer tab reachable");
    click(l.rect(175,163,170,24));click(l.rect(435,163,150,24));click(l.rect(660,160,116,30));ok&=check(nsfGains[0]>=95&&nsfGains[0]<=105&&nsfPans[0]>=-5&&nsfPans[0]<=5&&nsfSolo==0,"gain pan solo controls");
    click(l.rect(618,104,158,30));ok&=check(nsfStereo&&audioChannels==2,"stereo device");nsfStartWav();auto stereoWav=nsfWavPath;runOneFrame(true);click(l.rect(618,104,158,30));ok&=check(nsfStereo&&nsfWav.active(),"stereo locked during recording");nsfStopWav();auto stereoBytes=readBinary(stereoWav);ok&=check(stereoBytes.size()>44&&stereoBytes[22]==2&&stereoBytes[23]==0,"stereo WAV header");
    click(l.rect(214,486,180,28));nsfSelect(tr());runOneFrame(true);click(l.rect(214,486,180,28));ok&=check(!nsfLogging&&std::filesystem::exists("NSF_UI_TEST/NSF_registers.tsv"),"register log saved");click(l.rect(594,486,182,28));ok&=check(std::filesystem::exists("NSF_UI_TEST/DMC_sample.dmc"),"DMC export saved");click(l.rect(24,486,180,28));ok&=check(!nsfStereo&&nsfSolo==-1&&audioChannels==1,"original mix restored");
    nsfSeek(.1);while(ciphernes_nsf_seek_step(core,8)==0){}nsfSeekActive=false;paused=nsfSeekPaused;ok&=check(ciphernes_nsf_elapsed(core)>=.1&&ciphernes_nsf_elapsed(core)<.12,"seek controls execute");
    tab(3);nsfAutoNext=true;nsfAutoMode=0;click(l.setting(7));int previous=tr();nsfAdvance(1,true);ok&=check(nsfAutoMode==1&&tr()==previous,"repeat track");click(l.setting(7));nsfAdvance(1,true);ok&=check(nsfAutoMode==2&&(count==1||tr()!=previous),"shuffle within file");nsfAutoMode=0;nsfAutoNext=false;
    tab(2);nsfDuration=1;nsfFade=0;click(l.rect(536,491,240,54));click(l.rect(24,491,240,54));ok&=check(nsfExport.active(),"offline stems export started");while(nsfExport.active())nsfExport.pump(30);ok&=check(nsfExport.done==1&&nsfExport.status=="EXPORT COMPLETE","offline export completes");nsfDuration=120;nsfFade=5;
    nsfSetOutputRate(48000);const int restoreRate=gameSampleBeforeNsf;
    std::vector<uint8_t> game(16+16384+8192,0);game[0]='N';game[1]='E';game[2]='S';game[3]=0x1a;game[4]=1;game[5]=1;
    ok&=check(loadRomImage(game.data(),game.size(),"synthetic.nes","NSF SWITCH TEST")&&!isNsf()&&ciphernes_get_state_size(core)>0,"switch back to game");ok&=check(muted&&apuMask==27&&audioSampleRate==restoreRate,"game audio settings and sample rate restored");
    bool gameMenus=false;for(auto& root:menus)for(auto& item:root.items){if(item.command==CMD_RECORD)gameMenus=item.enabled;for(auto& sub:submenuItemsFor(item.submenu))if(sub.command==CMD_RECORD)gameMenus=sub.enabled;}ok&=check(gameMenus,"game menu restored");return ok?0:31;
}

int App::runControllerSelfTest() {
    std::cout << "Controller self-test: initializing virtual controller checks..." << std::endl;
    typedef int (*AttachVirtualFn)(int, int, int, int);
    typedef int (*DetachVirtualFn)(int);
    typedef int (*SetVirtualAxisFn)(SDL_Joystick*, int, Sint16);
    typedef int (*SetVirtualButtonFn)(SDL_Joystick*, int, Uint8);
    typedef int (*SetVirtualHatFn)(SDL_Joystick*, int, Uint8);
    typedef void (*JoystickUpdateFn)();
    AttachVirtualFn attachVirtual = reinterpret_cast<AttachVirtualFn>(dlsym(sdl.library, "SDL_JoystickAttachVirtual"));
    DetachVirtualFn detachVirtual = reinterpret_cast<DetachVirtualFn>(dlsym(sdl.library, "SDL_JoystickDetachVirtual"));
    SetVirtualAxisFn setAxis = reinterpret_cast<SetVirtualAxisFn>(dlsym(sdl.library, "SDL_JoystickSetVirtualAxis"));
    SetVirtualButtonFn setButton = reinterpret_cast<SetVirtualButtonFn>(dlsym(sdl.library, "SDL_JoystickSetVirtualButton"));
    SetVirtualHatFn setHat = reinterpret_cast<SetVirtualHatFn>(dlsym(sdl.library, "SDL_JoystickSetVirtualHat"));
    JoystickUpdateFn joystickUpdate = reinterpret_cast<JoystickUpdateFn>(dlsym(sdl.library, "SDL_JoystickUpdate"));
    if (!attachVirtual || !detachVirtual || !setAxis || !setButton || !setHat || !joystickUpdate) {
        std::cerr << "Controller self-test needs SDL 2.0.14 or newer virtual joystick support.\n";
        return 2;
    }

    int virtualIndex = attachVirtual(0, 4, 12, 1);
    std::cout << "Controller self-test: virtual joystick attach returned " << virtualIndex << std::endl;
    if (virtualIndex < 0) {
        std::cerr << "Could not attach SDL virtual joystick: " << sdl.GetError() << "\n";
        return 3;
    }
    openControllers();
    std::cout << "Controller self-test: controller enumeration complete (" << controllers.size() << " devices)." << std::endl;
    int deviceIndex = -1;
    for (int i = int(controllers.size()) - 1; i >= 0; --i) {
        if (!controllers[i].mapped && controllers[i].axes >= 4 && controllers[i].buttons >= 12 && controllers[i].hats >= 1) {
            deviceIndex = i;
            break;
        }
    }
    if (deviceIndex < 0) {
        closeControllers(); detachVirtual(virtualIndex);
        std::cerr << "Virtual joystick was not enumerated by the controller manager.\n";
        return 4;
    }

    portDeviceChoice[0] = controllers[deviceIndex].persistentId;
    SDL_Joystick* joystick = controllers[deviceIndex].joystick;
    SDL_Event testEvent;
    while (sdl.PollEvent(&testEvent)) {}

    const bool rawSetButton = setButton(joystick, 3, 1) == 0;
    joystickUpdate();
    bool sawRawButtonEvent = false;
    while (sdl.PollEvent(&testEvent))
        if (testEvent.type == SDL_JOYBUTTONDOWN && testEvent.jbutton.button == 3) sawRawButtonEvent = true;
    const bool rawButtonPolling = padBindingDown(0, PadBinding(PAD_BIND_JOYSTICK_BUTTON, 3, 0));
    setButton(joystick, 3, 0);

    const bool rawSetAxis = setAxis(joystick, 0, -26000) == 0;
    joystickUpdate();
    const bool rawAxisPolling = padBindingDown(0, PadBinding(PAD_BIND_JOYSTICK_AXIS, 0, -1));
    const bool rawStandardLeft = padBindingDown(0, PadBinding(PAD_BIND_STANDARD_DIRECTION, 2, 0));
    setAxis(joystick, 0, 0);

    const bool rawSetHat = setHat(joystick, 0, SDL_HAT_UP) == 0;
    joystickUpdate();
    const bool rawHatPolling = padBindingDown(0, PadBinding(PAD_BIND_JOYSTICK_HAT, 0, SDL_HAT_UP));
    const bool rawStandardUp = padBindingDown(0, PadBinding(PAD_BIND_STANDARD_DIRECTION, 0, 0));
    setHat(joystick, 0, SDL_HAT_CENTERED);

    bool serializationOk = true;
    const PadBinding samples[] = {
        PadBinding(PAD_BIND_STANDARD_DIRECTION, 1, 0), PadBinding(PAD_BIND_GAMEPAD_BUTTON, 9, 0),
        PadBinding(PAD_BIND_GAMEPAD_AXIS, 5, 1), PadBinding(PAD_BIND_JOYSTICK_BUTTON, 7, 0),
        PadBinding(PAD_BIND_JOYSTICK_AXIS, 2, -1), PadBinding(PAD_BIND_JOYSTICK_HAT, 0, SDL_HAT_RIGHT)
    };
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        PadBinding parsed = parsePadBinding(padBindingToken(samples[i]));
        serializationOk = serializationOk && parsed.kind == samples[i].kind &&
            parsed.control == samples[i].control && parsed.direction == samples[i].direction;
    }

    const bool rawPollingOk = rawSetButton && rawButtonPolling && rawSetAxis &&
        rawAxisPolling && rawStandardLeft && rawSetHat && rawHatPolling &&
        rawStandardUp && serializationOk;
    const bool rawPathOk = rawPollingOk && sawRawButtonEvent;
    bool ok = rawPathOk;

    std::cout << "Controller self-test raw details:"
              << " set-button=" << (rawSetButton ? "PASS" : "FAIL")
              << " event=" << (sawRawButtonEvent ? "PASS" : "FAIL")
              << " button-poll=" << (rawButtonPolling ? "PASS" : "FAIL")
              << " set-axis=" << (rawSetAxis ? "PASS" : "FAIL")
              << " axis-poll=" << (rawAxisPolling ? "PASS" : "FAIL")
              << " std-left=" << (rawStandardLeft ? "PASS" : "FAIL")
              << " set-hat=" << (rawSetHat ? "PASS" : "FAIL")
              << " hat-poll=" << (rawHatPolling ? "PASS" : "FAIL")
              << " std-up=" << (rawStandardUp ? "PASS" : "FAIL")
              << " bindings=" << (serializationOk ? "PASS" : "FAIL")
              << std::endl;

    const bool allowMappedSkip = std::getenv("CIPHERNES_CONTROLLER_TEST_ALLOW_MAPPED_SKIP") != NULL;
    bool mappedPathTested = false;
    if (sdl.GameControllerAddMapping) {
        std::cout << "Controller self-test: checking SDL GameController mapping path..." << std::endl;
        std::string guid = controllers[deviceIndex].guid;
        std::string mapping = guid + ",CipherNES Virtual Controller,a:b0,b:b1,x:b2,y:b3,back:b4,guide:b5,start:b6,"
            "leftstick:b7,rightstick:b8,leftshoulder:b9,rightshoulder:b10,dpup:h0.1,dpdown:h0.4,"
            "dpleft:h0.8,dpright:h0.2,leftx:a0,lefty:a1,rightx:a2,righty:a3,platform:" + std::string(PLATFORM_SDL_MAPPING_TAG) + ",";
        ok = ok && sdl.GameControllerAddMapping(mapping.c_str()) >= 0;
        closeControllers();
        openControllers();
        deviceIndex = -1;
        for (int i = int(controllers.size()) - 1; i >= 0; --i) {
            if (controllers[i].guid == guid && controllers[i].mapped) { deviceIndex = i; break; }
        }
        if (deviceIndex >= 0) {
            mappedPathTested = true;
            portDeviceChoice[0] = controllers[deviceIndex].persistentId;
            joystick = controllers[deviceIndex].joystick;
            while (sdl.PollEvent(&testEvent)) {}
            ok = ok && setButton(joystick, 0, 1) == 0;
            joystickUpdate();
            bool sawMappedButtonEvent = false;
            while (sdl.PollEvent(&testEvent))
                if (testEvent.type == SDL_CONTROLLERBUTTONDOWN && testEvent.cbutton.button == SDL_CONTROLLER_BUTTON_A) sawMappedButtonEvent = true;
            ok = ok && sawMappedButtonEvent;
            ok = ok && padBindingDown(0, PadBinding(PAD_BIND_GAMEPAD_BUTTON, SDL_CONTROLLER_BUTTON_A, 0));
            setButton(joystick, 0, 0);
            ok = ok && setAxis(joystick, 1, -26000) == 0;
            joystickUpdate();
            ok = ok && padBindingDown(0, PadBinding(PAD_BIND_GAMEPAD_AXIS, SDL_CONTROLLER_AXIS_LEFTY, -1));
            ok = ok && padBindingDown(0, PadBinding(PAD_BIND_STANDARD_DIRECTION, 0, 0));
            setAxis(joystick, 1, 0);
        } else ok = false;
    }

    if (allowMappedSkip && !mappedPathTested) {
        // Older baseline SDL2 releases may omit synthetic joystick events and
        // may fail to re-enumerate virtual joysticks through GameController.
        // standard-direction fallback, and binding serialization. Normal
        // --controller-test remains strict about events and mapped controllers.
        ok = rawPollingOk;
        std::cout << "Controller self-test: synthetic event/mapped virtual paths skipped for compatibility baseline." << std::endl;
    }
    std::cout << "Controller self-test: cleaning up virtual controller..." << std::endl;
    closeControllers();
    detachVirtual(virtualIndex);
    // This command-line self-test exits immediately, so there is no reason to
    // rescan physical HID devices after detaching the virtual controller.
    if (!ok) {
        std::cerr << "Controller self-test FAILED.\n";
        return 5;
    }
    std::cout << "Controller self-test PASS\n"
              << "- Raw joystick enumeration PASS\n"
              << "- SDL joystick/controller event ABI " << (rawPathOk ? "PASS" : (allowMappedSkip ? "SKIPPED" : "FAIL")) << "\n"
              << "- Button polling PASS\n"
              << "- Axis and dead-zone polling PASS\n"
              << "- Hat/D-pad polling PASS\n"
              << "- Standard direction fallback PASS\n"
              << "- SDL GameController mapping/polling " << (mappedPathTested ? "PASS" : "SKIPPED") << "\n"
              << "- Binding serialization round-trip PASS\n";
    return 0;
}

int validateCore(const std::string& rom, int frames, bool benchmark,
                 const std::string& barcode=std::string(), int barcodeFrame=0, int mmc3Profile=-1,
                 const std::string& captureOutput=std::string()) {
    std::cout << ciphernes_get_core_version_string() << "\nAPI version: " << ciphernes_get_api_version() << "\n";
    if (ciphernes_get_api_version() != CIPHERNES_API_VERSION) { std::cerr << "Core/header API mismatch\n"; return 2; }
    CIPHERNES_Handle* core = ciphernes_create(); if (!core) return 3;
    ciphernes_set_timing_region(core, requestedTimingRegion);
    ciphernes_enable_composite_video(core, requestedCompositeVideo);

    PreparedRomPath prepared; std::string prepareError;
    if (!prepareRomPath(rom, prepared, prepareError)) {
        std::cerr << "Could not prepare validation ROM: " << prepareError << "\n";
        ciphernes_destroy(core); return 4;
    }
    const std::string zipEntry = prepared.displayBase;
    if (!ciphernes_load_rom(core, prepared.corePath.c_str())) {
        cleanupPreparedRom(prepared);
        std::cerr << "Could not load validation ROM: " << rom << "\n"; ciphernes_destroy(core); return 4;
    }
    cleanupPreparedRom(prepared);
    const double nominalFps = ciphernes_get_nominal_frame_rate(core);
    std::cout << "Region: " << (ciphernes_get_timing_region(core)==2 ? "Dendy" : ciphernes_get_pal_timing(core) ? "PAL" : "NTSC") << " (" << nominalFps << " nominal FPS)\n";
    if (mmc3Profile >= 0) {
        if (!ciphernes_set_mmc3_alternate_irq_revision(core, mmc3Profile)) {
            std::cerr << "The requested MMC3 IRQ revision requires a mapper 4 cartridge.\n";
            ciphernes_destroy(core); return 6;
        }
        std::cout << "MMC3 IRQ revision override: "
                  << (mmc3Profile ? "NEC/alternate" : "Sharp/default") << "\n";
    }
    ciphernes_set_audio_sample_rate(core, 44100.0);
    std::vector<int16_t> audio(8192); uint64_t clocks = 0;
    uint64_t emittedAudioSamples = 0, nonzeroAudioSamples = 0; int maxAbsAudio = 0;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int i = 0; i < frames; ++i) {
        if (!barcode.empty() && i == barcodeFrame) {
            if (!ciphernes_queue_datach_barcode(core,barcode.c_str())) {
                std::cerr << "Datach barcode rejected (requires mapper 157 and valid EAN/UPC digits).\n";
                ciphernes_destroy(core); return 6;
            }
            std::cout << "Datach barcode accepted at frame " << i << ": " << barcode << "\n";
        }
        clocks += ciphernes_run_frame(core);
        const int n = ciphernes_take_audio_samples_i16(core, &audio[0], audio.size());
        if (n > 0) {
            emittedAudioSamples += unsigned(n);
            for (int j=0;j<n;++j) {
                const int magnitude = std::abs(int(audio[j]));
                if (magnitude) ++nonzeroAudioSamples;
                if (magnitude > maxAbsAudio) maxAbsAudio = magnitude;
            }
        }
    }
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    if(ciphernes_is_nsf(core)){
        std::cout<<"NSF: "<<ciphernes_nsf_get_metadata(core,0)<<"\nTrack: "<<ciphernes_nsf_get_track(core)<<"/"<<ciphernes_nsf_get_track_count(core)<<"\nEmulated seconds: "<<ciphernes_nsf_elapsed(core)<<"\nPLAY calls: "<<ciphernes_nsf_play_calls(core)<<"; completed INIT/PLAY: "<<ciphernes_nsf_completed_calls(core)<<"\nPCM samples: "<<emittedAudioSamples<<"; nonzero: "<<nonzeroAudioSamples<<"; peak: "<<maxAbsAudio<<"\nExecution-only check; NSF cartridge state and framebuffer validation not applicable.\n";
        ciphernes_destroy(core);return captureOutput.empty()&&clocks>0&&emittedAudioSamples>0?0:5;
    }
    const uint32_t* frame = ciphernes_get_framebuffer(core); uint32_t frameCrc = crc32(frame, NES_W * NES_H * 4u);
    const bool captureOk = captureOutput.empty() || writePng(captureOutput, presentationFrame(core), NES_W, NES_H);
    std::vector<uint32_t> distinct(frame, frame + NES_W*NES_H);
    std::sort(distinct.begin(), distinct.end());
    const size_t distinctColors = size_t(std::unique(distinct.begin(), distinct.end()) - distinct.begin());
    uint32_t stateSize = ciphernes_get_state_size(core); std::vector<unsigned char> state(stateSize + 4096u);
    uint32_t written = ciphernes_save_state(core, &state[0], state.size()); bool reload = written && ciphernes_load_state(core, &state[0], written);
    std::cout << "ROM: " << rom << (hasExtension(rom, ".zip") ? " (entry " + zipEntry + ")" : std::string()) << "\nFrames: " << frames << "\nMaster clocks: " << clocks << "\nFramebuffer CRC32: ";
    char crcText[16]; std::snprintf(crcText, sizeof(crcText), "%08X", frameCrc); std::cout << crcText << "\n";
    std::cout << "Framebuffer distinct colors: " << distinctColors << "\n";
    std::cout << "Audio emitted samples: " << emittedAudioSamples
              << ", nonzero: " << nonzeroAudioSamples << ", peak magnitude: " << maxAbsAudio << "\n";
    if (!captureOutput.empty()) std::cout << "Screenshot: " << (captureOk ? "SAVED " : "FAILED ") << captureOutput << "\n";
    std::cout << "State bytes: " << written << "\nState round-trip: " << (reload ? "PASS" : "FAIL") << "\n";
    std::cout << "Elapsed: " << seconds << " s, emulated FPS: " << (seconds > 0 ? frames / seconds : 0) << "\n";
    ciphernes_destroy(core);
    if (!reload || frameCrc == 0 || !captureOk) return 5;
    if (benchmark) std::cout << "Real-time multiple: " << (seconds > 0 ? (frames / seconds) / nominalFps : 0) << "x\n";
    return 0;
}

std::string absoluteBeforeChdir(const std::string& path) {
    if (path.empty() || path[0] == '/') return path;
    char cwd[PATH_MAX]; if (!getcwd(cwd, sizeof(cwd))) return path;
    return std::string(cwd) + "/" + path;
}

bool enterRuntimeDirectory() {
    // Resolve a relative test override once, before changing working directory.
    if (const char* overridePath = std::getenv("CIPHERNES_RUNTIME_DIR")) {
        if (*overridePath && overridePath[0] != '/') {
            const std::string absolute = absoluteBeforeChdir(overridePath);
            if (absolute.empty() || absolute[0] != '/' || setenv("CIPHERNES_RUNTIME_DIR", absolute.c_str(), 1) != 0) return false;
        }
    }
    if (!ciphernes_initialise_runtime_directory()) {
        std::cerr << "Could not create CipherNES user-data folders: " << ciphernes_runtime_directory() << "\n";
        return false;
    }
    const std::string directory = ciphernes_runtime_directory();
    if (chdir(directory.c_str()) != 0) {
        std::cerr << "Could not enter CipherNES user-data directory: " << directory << "\n";
        return false;
    }
    return true;
}

void printUsage() {
    std::cout << "CipherNES " << PLATFORM_DISPLAY_NAME << "\n"
              << "Usage: CipherNES [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip]\n"
              << "       CipherNES --validate [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip] [frames] [--mmc3-irq=auto|nec|sharp]\n"
              << "       CipherNES --capture-image game.nes screenshot.png [frames]  (headless)\n"
              << "       CipherNES --benchmark [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip] [frames] [--mmc3-irq=auto|nec|sharp]\n"
              << "       CipherNES --barcode UPC_OR_EAN_DIGITS game.nes [frames] [scan-frame]  (headless)\n"
              << "       CipherNES --nsf-ui-test multitrack.nsf\n"
              << "       CipherNES --controller-test\n"
              << "       CipherNES --game-genie-test owned-game-genie.nes (isolated test runtime)\n"
              << "       CipherNES --tas-branch-test owned-rom.nes\n"
              << "       CipherNES --power-pad-test owned-rom.nes\n"
              << "       CipherNES --family-basic-test synthetic-keyboard-tape.nes\n"
              << "       CipherNES --ui-preview output.png [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip]\n"
              << "       CipherNES --vs-dual first.nes second.nes\n"
              << "       CipherNES --vs-dual-combined combined.nes\n"
              << "       CipherNES --arcade-ui-test (isolated runtime directory)\n"
              << "       CipherNES --desktop-ui-test (isolated runtime directory)\n"
              << "       CipherNES --sdl-runtime-test\n";
    std::cout << "Use --region=pal, --region=dendy or --region=ntsc with GUI or headless commands (default NTSC).\n";
    std::cout << "Use --video=composite for experimental NTSC composite display/capture (RGB default).\n";
    std::cout << "Use --mmc3-irq=auto (default), nec or sharp for GUI and headless ROM loads.\n";
    std::cout << "The GUI needs libsdl2-2.0-0. Validation and benchmarks are headless.\n";
}

} // namespace

int main(int argc, char** argv) {
    if(argc>1 && std::string(argv[1])=="--native-chooser-helper")return nesui::runNativeChooserHelper(argc,argv);
    // A session-wide region option can appear before or after the command/path.
    // Strip it so existing positional command arguments are unchanged.
    int kept = 1;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--video=composite") requestedCompositeVideo = true;
        else if (arg == "--video=rgb") requestedCompositeVideo = false;
        else if (arg == "--mmc3-irq=auto") requestedMmc3IrqProfile = -1;
        else if (arg == "--mmc3-irq=nec" || arg == "--mmc3-irq=old") requestedMmc3IrqProfile = 1;
        else if (arg == "--mmc3-irq=sharp" || arg == "--mmc3-irq=new") requestedMmc3IrqProfile = 0;
        else if (arg.compare(0, 11, "--mmc3-irq=") == 0) { std::cerr << "Unsupported MMC3 IRQ profile: " << arg << "\n"; return 2; }
        else if (arg == "--region=pal") requestedTimingRegion = 1;
        else if (arg == "--region=dendy") requestedTimingRegion = 2;
        else if (arg == "--region=ntsc") requestedTimingRegion = 0;
        else if (arg.compare(0, 9, "--region=") == 0) { std::cerr << "Unsupported region: " << arg << "\n"; return 2; }
        else argv[kept++] = argv[i];
    }
    argc = kept; argv[argc] = nullptr;
    std::string command = argc > 1 ? argv[1] : "";
    std::string suppliedPath, previewOutput, previewRom;
    if (!command.empty() && command[0] != '-') suppliedPath = absoluteBeforeChdir(command);
    else if ((command == "--validate" || command == "--benchmark" || command == "--tas-branch-test" || command == "--game-genie-test" || command == "--power-pad-test" || command == "--extended-input-test" || command == "--family-basic-test" || command == "--nsf-ui-test" || command == "--capture-image") && argc > 2) suppliedPath = absoluteBeforeChdir(argv[2]);
    if (command == "--capture-image" && argc > 3) previewOutput = absoluteBeforeChdir(argv[3]);
    else if (command == "--barcode" && argc > 3) suppliedPath = absoluteBeforeChdir(argv[3]);
    else if(command=="--ui-preview"&&argc>2){previewOutput=absoluteBeforeChdir(argv[2]);if(argc>3)previewRom=absoluteBeforeChdir(argv[3]);}
    std::string dualA,dualB;
    if(command=="--vs-dual-auto-ui-test"){if(argc!=4)return 2;dualA=absoluteBeforeChdir(argv[2]);}
    if(command=="--vs-dual"||command=="--vs-dual-ui-test"){if(argc<4)return 2;dualA=absoluteBeforeChdir(argv[2]);dualB=absoluteBeforeChdir(argv[3]);}
    if(command=="--vs-dual-combined"||command=="--vs-dual-combined-ui-test"){if(argc<3)return 2;dualA=absoluteBeforeChdir(argv[2]);}
    if (!enterRuntimeDirectory()) return 1;
    if(command=="--vs-dual-auto-ui-test"){
        if(!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;
        const int frames=std::atoi(argv[3]);if(frames<1||frames>1800)return 2;
        const auto match=vs_dual_autodetect::find(dualA);if(!match.pair||match.partner.empty())return 3;
        App app;if(!app.initialize())return 1;return app.runDualDesktop(dualA,match.partner.string(),frames);
    }
    if(command=="--vs-dual-combined"||command=="--vs-dual-combined-ui-test"){
        const bool test=command=="--vs-dual-combined-ui-test";
        if((test&&(!std::getenv("CIPHERNES_RUNTIME_DIR")||argc!=4))||(!test&&argc!=3))return 2;
        int frames=test?std::atoi(argv[3]):0;if(test&&(frames<1||frames>1800))return 2;
        App app;if(!app.initialize())return 1;return app.runDualDesktop(dualA,{},frames);
    }
    if(command=="--vs-dual"||command=="--vs-dual-ui-test"){
        const bool test=command=="--vs-dual-ui-test";
        if(test&&(!std::getenv("CIPHERNES_RUNTIME_DIR")||argc!=5))return 2;
        int frames=test?std::atoi(argv[4]):0;if(test&&(frames<1||frames>1800))return 2;
        App app;if(!app.initialize())return 1;return app.runDualDesktop(dualA,dualB,frames);
    }
    if (command == "--help" || command == "-h") { printUsage(); return 0; }
    if (command == "--sdl-runtime-test") {
        // Probe SDL2 symbols without initializing the graphics or input backend.
        // A real desktop launch must still be tested.
        SDLApi api;
        if (!api.load()) {
            std::cerr << "CipherNES: SDL2 runtime loading or symbol verification failed.\n";
            return 1;
        }
        std::cout << "CipherNES: SDL2 runtime loaded and required symbols resolved.\n";
        return 0;
    }
    if (command == "--barcode") {
        if (argc<4) {printUsage();return 2;}
        const int frames=argc>4 ? std::max(1,std::atoi(argv[4])) : 180;
        const int scanFrame=argc>5 ? std::max(0,std::min(frames-1,std::atoi(argv[5]))) : std::min(60,frames-1);
        return validateCore(suppliedPath,frames,false,argv[2],scanFrame,requestedMmc3IrqProfile);
    }
    if (command == "--capture-image") {
        if (argc < 4) { printUsage(); return 2; }
        const std::string capturePath = previewOutput;
        const int frames = (argc > 4) ? std::max(1, std::atoi(argv[4])) : 240;
        return validateCore(suppliedPath, frames, false, std::string(), 0, requestedMmc3IrqProfile, capturePath);
    }
    if (command == "--validate" || command == "--benchmark") {
        std::string rom = suppliedPath.empty() ? "TestRoms/nestest.nes" : suppliedPath;
        int frames = (argc > 3 && argv[3][0] != '-') ? std::max(1, std::atoi(argv[3])) : (command == "--benchmark" ? 600 : 180);
        int mmc3Profile = requestedMmc3IrqProfile; // Keep cartridge metadata or the established default.
        for (int i=3;i<argc;++i) {
            const std::string arg=argv[i];
            if (arg == "--mmc3-irq=nec" || arg == "--mmc3-irq=old") mmc3Profile=1;
            else if (arg == "--mmc3-irq=sharp" || arg == "--mmc3-irq=new") mmc3Profile=0;
            else if (arg.size() && arg[0] == '-') {
                std::cerr << "Unknown validation option: " << arg << "\n";
                return 2;
            }
        }
        return validateCore(rom, frames, command == "--benchmark", std::string(),0,mmc3Profile);
    }
    if(command=="--game-genie-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;{App app;if(!app.initialize())return 1;int rc=app.runGameGenieSelfTest(suppliedPath);if(rc)return rc;}App fresh;if(!fresh.initialize())return 1;return fresh.runGameGenieStartupSelfTest();}
    if(command=="--family-basic-test"){if(suppliedPath.empty())return 2;App app;if(!app.initialize())return 1;return app.runFamilyBasicSelfTest(suppliedPath);}
    if(command=="--extended-input-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runExtendedInputSelfTest(suppliedPath);}
    if(command=="--power-pad-test"){if(suppliedPath.empty())return 2;App app;if(!app.initialize())return 1;return app.runPowerPadSelfTest(suppliedPath);}
    if (command == "--tas-branch-test") {
        if (suppliedPath.empty()) { printUsage(); return 2; }
        App app;
        if (!app.initialize()) return 1;
        return app.runTasBranchSelfTest(suppliedPath);
    }
    if(command=="--arcade-ui-test"){if(!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runArcadeUiSelfTest();}
    if(command=="--desktop-ui-test"){if(!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runDesktopUiSelfTest();}
    if(command=="--nsf-ui-test"){if(suppliedPath.empty())return 2;App app;if(!app.initialize())return 1;return app.runNsfUiSelfTest(suppliedPath);}
    if(command=="--vs-dual-input-test"){if(!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runDualInputSelfTest();}
    if (command == "--controller-test") {
        setenv("SDL_VIDEODRIVER", "dummy", 0);
        setenv("SDL_AUDIODRIVER", "dummy", 0);
        App app; if (!app.initialize()) return 1; return app.runControllerSelfTest();
    }
    if(command=="--ui-preview"){
        if(argc<3){printUsage();return 2;}App app;if(!app.initialize())return 1;return app.savePreview(previewOutput,previewRom)?0:3;
    }
    App app; if (!app.initialize()) return 1; return app.run(suppliedPath);
}
