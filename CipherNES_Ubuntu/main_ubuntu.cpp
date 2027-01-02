#include "nsf_wav.h"
#include "../CipherNES_Core/demoboy_board.h"
#include "../CipherNES_Core/milogb_adapter.h"
#include "../CipherNES_Core/demoboy_firmware.h"
#include "vs_arcade.h"
#include "../CipherNES_Core/vs_dual_machine.h"
#include "../CipherNES_Core/vs_dual_autodetect.h"
#include "nsf_export.h"
#include "NativeChooser.hpp"
#include "../CipherNES_Core/custom_palette.h"
#include "family_basic_keys.h"
#include "family_basic_wav.h"
#include "zapper_viewport.h"
#include "miracle_host.h"
#include "sdl2_minimal.h"
#include "ui/DesktopStyle.h"
#include "ui/GameLibrary.h"
#include "ui/LocalArtwork.h"
#include "ui/ArtworkStore.h"
#include <climits>
#include "ui/ArtworkPack.h"
#include "../assets/brand/ciphernes_logo_pixels.h"
#include "zip_rom_loader.h"
#include "tas_movie.h"
#include "tas_playback.h"
#include "../CipherNES_Core/ciphernes_core.h"
#include "../CipherNES_Core/image_identity.h"
#include "../CipherNES_Core/state_io.h"
#include "../CipherNES_Core/rewind_history.h"
#include "../CipherNES_Core/rewind_state_view.h"
#include "../CipherNES_Core/host_audio_resampler.h"
#include "../CipherNES_Core/platform_compat.h"

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <ctime>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <dlfcn.h>
#include <cstdio>
#include <fstream>
#include <functional>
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
int requestedClockAlignment = -1; // saved desktop preference; validate defaults to Legacy
bool requestedCompositeVideo = false;
// Session-only override, applied before the first frame of every mapper-4 load.
int requestedMmc3IrqProfile = -1;
const uint32_t* presentationFrame(CIPHERNES_Handle* core) {
    return requestedCompositeVideo&&!ciphernes_demoboy_active(core) ? ciphernes_get_composite_framebuffer(core) : ciphernes_get_rgb_presentation_framebuffer(core);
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
const int SPECIAL_ACTION_COUNT = 9;
const int REWIND_SPECIAL = 6;
const int FAST_FORWARD_SPECIAL = 7;
const int TAS_TAKEOVER_SPECIAL = 8;
const int MAT_BINDING_BASE = 8+SPECIAL_ACTION_COUNT;
const int MENU_BAR_H = 0; // No desktop menubar.
constexpr int SIDEBAR_W = 208;
const int STATUS_BAR_H = 24;
const int MENU_ITEM_H = 28;

const char* PLATFORM_DISPLAY_NAME = "Ubuntu";
const char* PLATFORM_WINDOW_TITLE = "CipherNES";
constexpr char ABOUT_VERSION[] = "Version 0.4.2";
const char* PLATFORM_SDL_MAPPING_TAG = "Linux";

enum CommandId {
    CMD_DEMOBOY_WORKSPACE=1750,CMD_DEMOBOY_IMPORT,CMD_LOAD_GB,CMD_DEMOBOY_TIMER=1756,CMD_DEMOBOY_RETURN,CMD_DEMOBOY_CLOSE,
    CMD_CUSTOM_PALETTE_TOGGLE = 1600, CMD_CUSTOM_PALETTE_IMPORT, CMD_SPRITE_LIMIT_REMOVAL,
    CMD_PREFERENCES = 1100, CMD_UI_STATUS, CMD_SHORTCUTS, CMD_UI_SYSTEM, CMD_UI_LIGHT, CMD_UI_DARK, CMD_UI_RGB, CMD_UI_COMPOSITE, CMD_UI_NTSC, CMD_UI_PAL, CMD_UI_DENDY, CMD_UI_MMC3_AUTO, CMD_UI_MMC3_NEC, CMD_UI_MMC3_SHARP, CMD_UI_PORT1, CMD_UI_PORT2, CMD_UI_COMPATIBILITY,
    CMD_HOME=1400, CMD_LIBRARY, CMD_CLOSE_ROM, CMD_UNUSED_LIBRARY_START, CMD_SAVE_MANAGER, CMD_ROM_DETAILS, CMD_PERFORMANCE, CMD_UI_PERF_OVERLAY, CMD_FRAME_STEP, CMD_VOLUME_UP, CMD_VOLUME_DOWN, CMD_ASPECT_CORRECT, CMD_PIXEL_INTEGER, CMD_FILTER_NEAREST, CMD_FILTER_LINEAR, CMD_AUDIO_DEVICE, CMD_AUDIO_LATENCY, CMD_PAUSE_FOCUS, CMD_TRACK_PLAYTIME, CMD_LIBRARY_FOLDERS, CMD_SAVE_BACKUP, CMD_SAVE_IMPORT, CMD_SAVE_EXPORT, CMD_INPUT_DIAGNOSTICS, CMD_SCREENSHOT_RAW, CMD_REWIND_MEMORY, CMD_WINDOW_SCALE, CMD_UI_VSYNC, CMD_INPUT_DEADZONE, CMD_PROFILE_SAVE, CMD_PROFILE_CLEAR, CMD_AUTO_RECOVERY, CMD_LOAD_RECOVERY, CMD_SCREENSHOT_DISPLAY, CMD_HIGH_CONTRAST, CMD_UI_SCALE, CMD_LIBRARY_RECURSIVE, CMD_LIBRARY_SCAN_STARTUP, CMD_LIBRARY_HISTORY, CMD_LIBRARY_CLEAR_HISTORY, CMD_LIBRARY_RESCAN, CMD_LIBRARY_ADD, CMD_LIBRARY_CANCEL, CMD_FIRMWARE_VERIFY, CMD_ARTWORK_ROTATION, CMD_NSF_LIBRARY, CMD_NSF_PLAYER, CMD_NSF_FOLDERS, CMD_SPEED_CUSTOM, CMD_SPEED_RESET, CMD_AUDIO_ALL_ON=CMD_SPEED_RESET+6, CMD_AUDIO_ALL_OFF, CMD_ART_PACK, CMD_ART_PACK_REPLACE, CMD_ART_PACK_CANCEL, CMD_BASIC_CONFIG, CMD_LIBRARY_IMAGE, CMD_ART_PACK_SKIP,
    CMD_CONSOLE_NES001=1700,CMD_CONSOLE_NES101,CMD_CONSOLE_HVC001,CMD_VIRTUAL_SWAP,
    CMD_CLOCK_ALIGN_PAGE=1720,CMD_CLOCK_LEGACY,CMD_CLOCK_P0,CMD_CLOCK_P1,CMD_CLOCK_P2,CMD_CLOCK_P3,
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
    CMD_TAS_RESET_BEFORE_INPUT_RECORDING = 804, CMD_TAS_TAKEOVER=805,
    CMD_LOAD_NSF=900, CMD_NSF_PLAY, CMD_NSF_STOP, CMD_NSF_RESTART, CMD_NSF_PREV, CMD_NSF_NEXT, CMD_NSF_SELECT, CMD_NSF_DEFAULT, CMD_NSF_INFO,
    CMD_NSF_AUTOPLAY, CMD_NSF_DEFAULT_START, CMD_NSF_WRAP, CMD_NSF_AUTO_NEXT, CMD_NSF_DURATION, CMD_NSF_FADE, CMD_NSF_ACTIVITY,
    CMD_NSF_VOLUME_UP, CMD_NSF_VOLUME_DOWN, CMD_NSF_WAV, CMD_NSF_WAV_STOP, CMD_NSF_WAV_FOLDER, CMD_NSF_WAV_DEFAULT,


};

enum TasMode {
    TAS_IDLE = 0,
    TAS_COUNTDOWN = 1,
    TAS_RECORDING = 2,
    TAS_PLAYBACK = 3,
    TAS_TAKEOVER = 4
};


enum ScreenMode { SCREEN_GAME, SCREEN_CONTROLLER, SCREEN_CHEATS, SCREEN_GAME_GENIE, SCREEN_INFO, SCREEN_PREFERENCES, SCREEN_SHORTCUTS, SCREEN_ARCADE, SCREEN_UNUSED_EXTENDED, SCREEN_HOME, SCREEN_LIBRARY, SCREEN_SAVE_MANAGER, SCREEN_ROM_DETAILS, SCREEN_PERFORMANCE, SCREEN_LIBRARY_DETAIL, SCREEN_INPUT_DIAGNOSTICS, SCREEN_NSF_LIBRARY, SCREEN_SYSTEM, SCREEN_SPEED, SCREEN_CAPTURE, SCREEN_AUDIO, SCREEN_TAPE, SCREEN_TAS, SCREEN_INPUT_SETUP, SCREEN_CHEAT_SETUP, SCREEN_CLOCK_ALIGNMENT, SCREEN_DEMOBOY, SCREEN_DEMOBOY_DETAIL };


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
    if(submenu==12)return {{CMD_TAS_RECORD_INPUTS,"Record inputs"},{CMD_TAS_STOP_RECORDING_INPUTS,"Stop recording inputs"},{CMD_TAS_VIEW_RECORDED_INPUTS,"Replay CI / FM2 / BK2..."},{CMD_TAS_STOP_VIEWING_INPUTS,"Take over / stop replay"},{CMD_TAS_RESET_BEFORE_INPUT_RECORDING,"Reset before recording"}};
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
    void (*StartTextInput)()=nullptr;void (*StopTextInput)()=nullptr;
    int (*SetTextureScaleMode)(SDL_Texture*,int)=nullptr;
    int (*RenderSetScale)(SDL_Renderer*,float,float)=nullptr;
    int (*GetNumAudioDevices)(int)=nullptr;const char* (*GetAudioDeviceName)(int,int)=nullptr;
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
        StartTextInput=reinterpret_cast<void(*)()>(dlsym(library,"SDL_StartTextInput"));StopTextInput=reinterpret_cast<void(*)()>(dlsym(library,"SDL_StopTextInput"));
        SetTextureScaleMode=reinterpret_cast<int(*)(SDL_Texture*,int)>(dlsym(library,"SDL_SetTextureScaleMode"));
        RenderSetScale=reinterpret_cast<int(*)(SDL_Renderer*,float,float)>(dlsym(library,"SDL_RenderSetScale"));
        GetNumAudioDevices=reinterpret_cast<int(*)(int)>(dlsym(library,"SDL_GetNumAudioDevices"));GetAudioDeviceName=reinterpret_cast<const char*(*)(int,int)>(dlsym(library,"SDL_GetAudioDeviceName"));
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

// Read at most one supported palette, without allocating based on arbitrary file size.
std::vector<uint8_t> readPaletteFile(const std::string& path) {
    std::ifstream in(path,std::ios::binary|std::ios::ate);
    if (!in) return {};
    const auto n=in.tellg();
    if (n < 0 || !ciphernes_palette::validSize(size_t(n))) return {};
    std::vector<uint8_t> bytes(static_cast<size_t>(n));
    in.seekg(0);
    if (!in.read(reinterpret_cast<char*>(bytes.data()),n)) return {};
    if (in.peek()!=std::char_traits<char>::eof()) return {};
    return bytes;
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

bool prepareRomPath(const std::string& inputPath, PreparedRomPath& prepared, std::string& errorText, bool nsfOnly=false,bool gameOnly=false) {
    prepared = PreparedRomPath();
    errorText.clear();
    if (!hasExtension(inputPath, ".zip")) {
        if(nsfOnly && !(hasExtension(inputPath,".nsf") || hasExtension(inputPath,".nsfe") || hasExtension(inputPath,".nsf2"))){errorText="Select an NSF file or ZIP archive.";return false;}
        prepared.corePath = inputPath;
        prepared.displayBase = stemName(inputPath);
        return true;
    }

    ZipRomLoadResult zip;
    if (!loadNesRomFromZip(inputPath, zip, errorText,nsfOnly,gameOnly)) return false;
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
            "zenity --file-selection --title='Open TAS movie' --file-filter='TAS movies | *.ci *.CI *.fm2 *.FM2 *.bk2 *.BK2 *.cntas *.cnmovie *.autosave' 2>/dev/null" :
            "kdialog --getopenfilename . '*.ci *.CI *.fm2 *.FM2 *.bk2 *.BK2 *.cntas *.cnmovie *.autosave' 2>/dev/null");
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
    int runWorkspaceSelfTest(const std::string& path);
    int runDemoBoySelfTest(const std::string& firmware,const std::string& gb,const std::string& output);
    int runControllerHardwareSelfTest(const std::string& path);
    int runClockAlignmentSelfTest(const std::string& path);
    int runVirtualSwapSelfTest(const std::string& source,const std::string& target);
    int runArcadeUiSelfTest();
    int runDualDesktop(const std::string& first,const std::string& second,int testFrames=0);
    void openDualDesktop();
    int runTasBranchSelfTest(const std::string& rom);
    int runExternalTasSelfTest(const std::string& rom);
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
    ciphernes_demoboy::BootSelection bootSelection;
    bool ggRomAvailable=false;
    bool gameGenieSelected()const{return bootSelection.selected(ciphernes_demoboy::BootMode::GameGenie);}
    ciphernes_demoboy::Firmware demoFirmware;
    uint8_t demoDip=6;
    bool flushKiosk(){if(ciphernes_demoboy_flush(core))return true;toast("Could not write GB battery save; session retained");return false;}
    bool demoFirmwareInstalled()const{return ciphernes_demoboy_supported()&&!demoFirmware.original.empty();}
    bool demoWorkspaceView()const{return screenMode==SCREEN_DEMOBOY||screenMode==SCREEN_DEMOBOY_DETAIL;}
    bool demoBoyAvailable()const{return demoFirmwareInstalled()&&requestedTimingRegion==0&&!clockSelected()&&!ciphernes_has_nondefault_controller_hardware(core)&&!requestedCompositeVideo;}
    bool kioskActive()const{return ciphernes_demoboy_active(core)!=0;}
    const char* demoBoyUnavailableReason()const{
        if(!ciphernes_demoboy_supported())return "MiloGB unavailable on this build";
        if(demoFirmware.original.empty())return "Import Demo Boy II firmware in Preferences > Firmware";
        if(requestedTimingRegion!=0||clockSelected()||requestedCompositeVideo)return "Demo Boy II requires NTSC Legacy RGB";
        if(ciphernes_has_nondefault_controller_hardware(core))return "Demo Boy II requires standard input hardware";
        return "Demo Boy II ready";
    }
    bool loadGb(const std::string&,const std::string& expectedHash={});
    void refreshDemoFirmware();double lastDemoFirmwareCheck=0;
    bool launchLibraryEntry(const desktop::GameEntry& e,bool nsfOnly=false,bool gameOnly=true){if(desktop::isGameBoy(e))return demoWorkspaceView()&&loadGb(e.path,e.hash);if(demoWorkspaceView())return false;return loadRom(e.path,nsfOnly,gameOnly);}
    bool kioskCommandUnavailable(int)const;
    // Private, one-shot chooser result used only by explicit desktop self-test.
    // Production always invokes the normal GTK native chooser.
    bool selfTestRomChoiceReady=false;nesui::NativeChoice selfTestRomChoice;
    nesui::NativeChoice chooseRomFile(const char* title,const std::filesystem::path& initial,bool folders,const std::vector<const char*>& patterns){
        if(selfTestRomChoiceReady){selfTestRomChoiceReady=false;return std::move(selfTestRomChoice);}
        return nesui::NativeChooser().choose(title,initial,folders,patterns);
    }
    void inspectDemoBoyFirmware();
    bool importDemoBoyFirmware(const std::string&);
    std::string ggLoadNotice;
    bool ggMenuActive() const { return ciphernes_game_genie_boot_stage(core)==1; }
    bool ggSessionActive() const { return ciphernes_game_genie_boot_stage(core)!=0; }
    void refreshGameGenie();
    bool importGameGenie(const std::string& path);
    std::vector<uint8_t> customPaletteBytes;
    bool useCustomPalette = false;
    bool removeSpriteLimit = false;
    bool spriteLimitOptionAvailable() const {
        return !clockSelected()&&!requestedCompositeVideo && (!romLoaded || ciphernes_sprite_limit_removal_supported(core));
    }
    void applySpriteLimit(CIPHERNES_Handle* target) const {
        ciphernes_enable_sprite_limit_removal(target,removeSpriteLimit && !requestedCompositeVideo);
    }
    void applyCustomPalette(CIPHERNES_Handle* target) const {
        ciphernes_set_custom_palette(target,customPaletteBytes.data(),
            useCustomPalette && !requestedCompositeVideo ? uint32_t(customPaletteBytes.size()) : 0);
    }
    bool importCustomPalette(const std::string& path);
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
    void cycleExtended(int,int);void applyExtendedHint();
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
    int mouseX, mouseY, activeMenu, screenMode;
    desktop::GameLibrary library;
    desktop::GameLibrary musicLibrary{true};
    desktop::GameLibrary gbLibrary{desktop::LibraryMediaKind::GameBoy};
    desktop::GameLibrary& viewLibrary(){return screenMode==SCREEN_NSF_LIBRARY||(screenMode==SCREEN_PREFERENCES&&preferencesTab==10)?musicLibrary:((screenMode==SCREEN_PREFERENCES&&preferencesTab==14)||demoWorkspaceView()?gbLibrary:library);}
    const desktop::GameLibrary& viewLibrary()const{return screenMode==SCREEN_NSF_LIBRARY||(screenMode==SCREEN_PREFERENCES&&preferencesTab==10)?musicLibrary:((screenMode==SCREEN_PREFERENCES&&preferencesTab==14)||demoWorkspaceView()?gbLibrary:library);}
    std::thread artPackWorker;std::atomic<bool> artPackBusy{false},artPackCancel{false},artPackReady{false};std::atomic<int> artPackProgress{0};desktop::artwork_pack::Result artPackResult;std::atomic<int> artPackChoice{0},artPackConflicts{0};
    int pageActionFocus=-1; bool speedEdit=false; std::string speedEntry;
    int disconnectedChoice[2]={-1,-1},disconnectedOptions[2]={0,0};
    std::vector<MenuItemDef> pageActions()const; void drawActionPage(int,int); bool actionPageClick(int,int,int,int); bool actionPageKey(const SDL_KeyboardEvent&);
    bool actionPage()const{return screenMode>=SCREEN_SYSTEM&&screenMode<=SCREEN_CLOCK_ALIGNMENT;}
    void togglePortDisconnect(int); int selectedPortKind(int)const; void setPortKind(int,int); void cyclePortKind(int,int);
    desktop::GameEntry currentGame;
    bool musicGrid=true,musicFavourites=false,musicRecentView=false,gbGrid=true,gbFavourites=false;
    bool libraryGrid=true,libraryFavourites=false,librarySearchActive=false,perfOverlay=false;
    bool libraryRecursive=true,libraryScanStartup=true,rememberHistory=true,confirmClearHistory=false;
    int libraryPage=0,libraryFocus=-1,masterVolume=100,homeFocus=-1;
    bool confirmOverwrite=false;
    std::array<SDL_Texture*,5> slotTexture{};std::array<bool,5> slotPresent{};std::array<std::string,5> slotDates{};
    void refreshSlots();void clearSlots();
    std::string librarySearch,collectionFilter,collectionEdit;
    int folderPage=0,selectedLibrary=-1; bool collectionEditing=false,trackPlaytime=true;
    double pendingPlaySeconds=0;
    std::unordered_map<std::string,desktop::ArtTexture> artwork;
    void clearArtwork();void commitPlaytime();void beginText(bool);void importArtwork();
    void importMedia(const std::string&,desktop::MediaKind);
    bool importMediaPath(const std::string&,desktop::MediaKind,const std::string&,bool);
    void drawMediaStrip(const std::string&,SDL_Rect,bool);
    bool mediaStripClick(const std::string&,SDL_Rect,int,int,bool);
    void drawMediaDialog(int,int);bool mediaDialogClick(int,int,int,int);bool mediaDialogKey(const SDL_KeyboardEvent&);
    void libraryContext(int,int,int,int);
    std::string mediaHash,mediaPendingPath,mediaSwapHash,mediaSwapName;
    std::string gbArchivePending;std::vector<ZipGbMember> gbArchiveMembers;
    void finishGbArchive(bool select);int mediaMode=0,mediaKind=0,mediaIndex=0,mediaFocus=0,mediaCtxX=0,mediaCtxY=0;
    int libraryImage=0;std::unordered_map<std::string,std::vector<std::string>> libraryImagePaths;std::string libraryCover(const desktop::GameEntry&,uint32_t);int rotationSeconds=5;uint32_t lastLibraryClick=0;std::string lastLibraryPath;
    std::unordered_map<std::string,uint64_t> artUse;uint64_t artTick=0;size_t artBytes=0;
    desktop::ArtTexture& cachedArt(const std::string&,int=256);
    void drawMediaImage(const std::string&,SDL_Rect,int=256);
    bool aspectCorrect=false,linearFilter=false,pauseOnFocus=false,focusPaused=false;
    int latencySamples=1024,actualLatencySamples=0,inputDeadzone=12000,zapperOffsetX=0,zapperOffsetY=0;
    void adjustZapperAim(int& x,int& y)const;std::string preferredAudio;
    bool profileActive=false,autoRecovery=false;desktop::PresentationProfile activeProfile;
    std::string recoveryPath()const;void saveRecovery();
    struct PageOrigin {int screen,tab,focus;};std::vector<PageOrigin> pageOrigins;
    void openPage(int);void returnPage();void returnToGame();void leavePage();void returnFromPreferences();
    std::array<Uint8,512> resumeKeys{};Uint32 resumeMouse=0;bool resumeInputGuard=false;
    void captureUiInput();void updateUiInputGuard();
    int volumeNow()const{return profileActive?activeProfile.volume:masterVolume;}
    bool aspectNow()const{return profileActive?activeProfile.aspect:aspectCorrect;}
    bool filterNow()const{return profileActive?activeProfile.linear:linearFilter;}
    void activatePresentationProfile();void persistPresentation();
    void applyVideoFilter();void pickAudioDevice(bool cycle=true);
    bool vsyncRequested=false;int windowScale=2,rewindMemory=64,navFocus=-1,uiScalePercent=100;
    float renderUiScale=1.f;float uiScaleFor(int w,int h)const;void uiDimensions(int& w,int& h)const;
    bool uiDirty=true; double lastWorkspaceRender=0;bool lastToastVisible=false;uint64_t emptyQueueSamples=0,presentCount=0;double measuredPresentationFps=0,presentationSince=0;
    void saveDataAction(int);
    bool importStateFile(const std::string& source);bool exportStateFile(const std::string& directory);
    bool saveStateIdentity(const std::string& path,const std::vector<unsigned char>& data);
    int checkStateIdentity(const std::string& path,const std::vector<unsigned char>& data)const;
    std::vector<size_t> libraryFiltered;
    std::array<double,120> frameCosts{};size_t costIndex=0,costCount=0;
    double lastRenderCost=0;uint64_t missedDeadlines=0, audioQueueRecoveries=0;
    bool workspaceScreen() const {return screenMode>=SCREEN_HOME;}
    void drawWorkspace(int w,int h);void workspaceClick(int x,int y,int w,int h);bool workspaceKey(const SDL_KeyboardEvent&);
    void migrateMusicLibrary(); void refreshLibraryFilter(bool preserve=false);void removeLibraryFolder(int);void openLibraryFolder();void navigateWorkspace(int);
    void drawPerformance(int,int);
    int controllerTab=0, preferencesTab=0, preferencesPort=0, compatibilityPage=0, preferenceFocus=-1;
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
    Uint32 lastMenuHover;
    const Uint8* keyboardState;
    int keyboardStateCount;
    Uint32 audioQueueCheckCountdown;
    uint32_t stateBufferCapacity;
    bool frameTextureDirty;
    std::vector<MenuRootDef> menus;
    std::vector<GameGenieCheat> cheats;
    std::vector<int16_t> audioScratch,hostGainScratch;
    std::vector<uint32_t> videoFrameScratch;
    // The replay runs on a private cartridge until the exact handoff boundary.
    CIPHERNES_Handle* tasLiveCore=nullptr;
    tas::Origin tasRecordingOrigin;
    int tasRamProfile=-1;
    std::string tasBlocked() const;
    void takeoverTas();
    bool finishTasCore(bool handoff);
    void applyTasPresentation();
    // Kiosk-only windowed chrome target. Never caches a guest pixel.
    SDL_Texture* kioskChrome=nullptr;int kioskChromeW=0,kioskChromeH=0;
    bool kioskChromeValid=false,kioskTargetUnavailable=false;
    unsigned kioskChromeBuilds=0,kioskChromeHits=0;
    bool kioskRenderPlaying(int,int);
    std::vector<TasInputFrame> tasFrames;
    ciphernes_rewind::History rewindHistory;
    std::vector<uint8_t> rewindRestoredState;
    std::vector<int16_t> rewindAudioScratch;
    std::vector<int16_t> resampledAudioScratch; // reused for audio resampling
    int16_t lastQueuedAudioSample;
    ciphernes_audio::SpeedResampler speedResampler;
    bool rewindHeld, fastForwardHeld, rewindShowingFrame;
    bool restoredDisplayVisible;
    std::vector<uint32_t> restoredDisplay;
    double fastForwardMultiplier, lastSpeedTick;
    double actualSpeedMultiplier, speedMeasureSince;
    int speedMeasureFrames;
    size_t tasPlaybackPosition;
    bool externalTasPlayback = false;
    tas_movie::FrameBoundary tasPlaybackBoundary = tas_movie::FrameBoundary::Render;
    SDL_Scancode controllerKeys[4][8], specialKeys[2][SPECIAL_ACTION_COUNT];
    PadBinding controllerPadBindings[4][8], specialPadBindings[2][SPECIAL_ACTION_COUNT];
    SDL_Scancode matKeys[2][12];
    PadBinding matPadBindings[2][12];
    std::string portDeviceChoice[4];
    int fourScorePlayer=0;
    SDL_Scancode microphoneKey=SDL_SCANCODE_V;
    bool microphoneCapture=false;
    bool fourScore()const{return ciphernes_get_four_score(core)!=0;}
    int consoleModel()const{return ciphernes_get_console_model(core);}
    int clockAlignment()const{return ciphernes_get_ntsc_clock_alignment(core);}
    bool clockSelected()const{return clockAlignment()!=0;}
    bool clockActive()const{return ciphernes_active_ntsc_clock_alignment(core)!=0;}
    bool clockAlignmentAllowed(int mode)const;
    void selectClockAlignment(int mode);
    bool clockCommandUnavailable(int command)const;
    void selectConsoleModel(int);
    void toggleFourScore();
    bool hardwareSelectionAllowed(int model,bool four)const;
    bool microphoneDown()const;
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
    bool loadRom(const std::string& path,bool nsfOnly=false,bool gameOnly=false);
    bool loadRomImage(const uint8_t* data, uint32_t bytes, const std::string& virtualPath, const std::string& displayName);
    void unloadRom();
    void updateTitle();
    void updateTasTimers();
    void updateTasMenuState();
    void restartRomForTas();
    void startTasRecording();
    void stopTasRecording();
    bool saveTasRecording(std::string& savedPath);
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
    void drawSidebar(int w,int h,bool controls=true);
    bool sidebarClick(int x,int y,int w,int h);
    bool sidebarKey(const SDL_KeyboardEvent&);
    void sidebarSelect(int index);
    void closeSidebar();
    void openSidebar();
    std::vector<MenuItemDef> sidebarActions() const;
    bool sidebarVisible() const {return !fullscreen||screenMode!=SCREEN_GAME||activeMenu>=0;}
    int sidebarGroup=-1,sidebarScroll=0,sidebarActionFocus=-1;
    bool captureDisplay=false;
    bool fullscreenControlsVisible(int w)const{return activeMenu>=0||(mouseX>=w-184&&mouseY<44&&mouseY>=0)||Uint32(sdl.GetTicks()-lastMenuHover)<2500u;}
    void handleContentMouseDown(int x,int y,int outW,int outH);
    void contentRender(int w,int h, bool nsf);
    int reservedSidebar()const{return (!fullscreen||screenMode!=SCREEN_GAME)?SIDEBAR_W:0;}
    void setFullscreenMode(bool enable, bool useStretch);
    bool pointerOverMenu(int x, int y) const;
    std::vector<MenuItemDef> preferenceItems() const;
    void drawDesktopScreen(int w,int h);
    void desktopScreenClick(int x,int y,int w,int h);
    void drawCurrentScreen(int outW, int outH);
    struct InputControl{int id;SDL_Rect r;bool enabled;std::function<void()> action;};
    int inputTestSlot=0,testPaddle[2]={340,340};bool inputExpansion=false,inputPicker=false,inputResetConfirm=false,inputTechnical=false,inputTestTechnical=false,inputHintConfirm=false;int inputPendingSlot=-1,inputPendingKind=-1;int inputFocus=-1,inputBindingPage=0,inputPickerPage=0;
    std::vector<InputControl> inputControls(int,int,bool);std::vector<int> inputConflicts(int,int)const;void inputSelectDevice(int,int,bool=false);
    void inputClick(int,int,int,int,bool=false);bool inputKey(const SDL_KeyboardEvent&);SDL_Rect inputControlRect(int,int,int);
    void drawControllerScreen(int outW, int outH);
    void drawCheatsScreen(int outW, int outH);
    void drawGameGenieScreen(int outW, int outH);
    void drawInfoScreen(int outW, int outH);
    void drawAboutCard(SDL_Rect available,bool compact=false);
    std::vector<std::string> artworkPreferenceStatus() const;
    void openBrowser(int kind);
    bool virtualSwapActive()const{return ciphernes_virtual_swap_active(core)!=0;}
    bool virtualSwapCanOpen()const;
    bool stageVirtualSwap(const std::string& path);
    bool confirmVirtualSwap();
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
    void saveState(const std::string& destination={});
    void loadState(const std::string& source={});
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
    bool bindingConflict(int port,int index,bool pad)const;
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
    mouseX(0), mouseY(0), activeMenu(-1), screenMode(SCREEN_GAME),
    capturePort(-1), captureIndex(-1), selectedCheat(-1), cheatScroll(0), cheatEditMode(0), activeTextField(0),
    apuMask(0x1F), toastUntil(0), recordingStartedAt(0), tasCountdownStartedAt(0), tasTitleMessageUntil(0),
    nextFrameAt(0), nextRenderAt(0), performanceSecondsPerTick(0.0), audioSampleRate(44100),
    rendererOutputW(0), rendererOutputH(0), lastMenuHover(0), keyboardState(NULL), keyboardStateCount(0), audioQueueCheckCountdown(0),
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
    artPackCancel=true;if(artPackWorker.joinable())artPackWorker.join();if(artPackReady)writeTextFile("ArtworkImportReport.txt",artPackResult.report);
    saveRecovery();autoRecovery=false;
    if(nsfExport.active())nsfExport.finish(true);
    if (tasMode == TAS_COUNTDOWN || tasMode == TAS_RECORDING) stopTasRecording();
    else if (tasMode == TAS_PLAYBACK || tasMode == TAS_TAKEOVER) stopTasForRomChange();
    nsfStopWav();
    stopRecording();
    unloadRom();
    if (core) ciphernes_destroy(core);
    closeControllers();
    if (audioDevice) sdl.CloseAudioDevice(audioDevice);
    clearSlots();clearArtwork();
    if(kioskChrome)sdl.DestroyTexture(kioskChrome);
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
    uiDirty=true;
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
    int initialW=1280+SIDEBAR_W,initialH=820,minW=900+SIDEBAR_W,minH=650;
    // Fit a smaller real desktop if the requested extra rail width cannot fit.
    // Dummy SDL keeps the deterministic reference geometry used by tests.
    auto usable=reinterpret_cast<int(*)(int,SDL_Rect*)>(dlsym(sdl.library,"SDL_GetDisplayUsableBounds"));
    const char* driver=std::getenv("SDL_VIDEODRIVER");SDL_Rect display{};
    if(usable&&(!driver||std::string(driver)!="dummy")&&usable(0,&display)==0&&display.w>0&&display.h>0){
        initialW=std::min(initialW,display.w);initialH=std::min(initialH,display.h);minW=std::min(minW,display.w);minH=std::min(minH,display.h);
    }
    window = sdl.CreateWindow(PLATFORM_WINDOW_TITLE, SDL_WINDOWPOS_CENTERED_MASK, SDL_WINDOWPOS_CENTERED_MASK,
        initialW, initialH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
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

    sdl.SetWindowMinimumSize(window,minW,minH);
    // The frontend has its own monotonic 60 Hz presentation clock. Blocking on
    // SDL's vsync in RenderPresent causes the emulation thread to miss its 3-4x
    // deadlines (and causes stalls when releasing the fast-forward button).
    // Hosts preferring vsync can opt in; never make it the default limiter.
    auto preconfig=readBinary("CipherNES.cfg");std::string prexml(preconfig.begin(),preconfig.end());
    vsyncRequested=xmlTag(prexml,"VsyncRequested")=="1";
    const bool requestVsync = (vsyncRequested||std::getenv("CIPHERNES_ENABLE_VSYNC") != NULL) &&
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


    auto latency=xmlTag(prexml,"AudioLatency");if(!latency.empty()){int l=std::atoi(latency.c_str());if(l==512||l==1024||l==2048)latencySamples=l;}
    auto previousDevice=xmlTag(prexml,"AudioDevice");for(const auto& e:std::vector<std::pair<std::string,std::string>>{{"&lt;","<"},{"&gt;",">"},{"&quot;","\""},{"&apos;","'"},{"&amp;","&"}}){size_t at=0;while((at=previousDevice.find(e.first,at))!=std::string::npos){previousDevice.replace(at,e.first.size(),e.second);at+=e.second.size();}}
    preferredAudio=previousDevice;
    SDL_AudioSpec wanted; std::memset(&wanted, 0, sizeof(wanted));
    wanted.freq = 44100; wanted.format = SDL_AUDIO_S16SYS; wanted.channels = 1; wanted.samples = latencySamples;
    SDL_AudioSpec obtained; std::memset(&obtained, 0, sizeof(obtained));
    audioDevice = sdl.OpenAudioDevice(preferredAudio.empty()?nullptr:preferredAudio.c_str(), 0, &wanted, &obtained, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE | SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
    if(!audioDevice&&!preferredAudio.empty()){preferredAudio.clear();audioDevice=sdl.OpenAudioDevice(nullptr,0,&wanted,&obtained, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE|SDL_AUDIO_ALLOW_SAMPLES_CHANGE);}
    core = ciphernes_create();
    if (!core) { std::cerr << "Could not create CipherNES core.\n"; return false; }
    ciphernes_set_timing_region(core, requestedTimingRegion);
    ciphernes_enable_composite_video(core, requestedCompositeVideo);
    audioSampleRate = audioDevice && obtained.freq > 0 ? obtained.freq : 44100;actualLatencySamples=audioDevice?obtained.samples:0;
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
    resetExtendedBindings();loadInputBindings(); if(requestedClockAlignment>=0&&clockAlignment()!=requestedClockAlignment){std::cerr<<"Requested clock alignment could not be selected with current hardware\n";return false;} applyVideoFilter(); if(sdl.StopTextInput)sdl.StopTextInput(); library.load();musicLibrary.load();gbLibrary.load();migrateMusicLibrary();refreshLibraryFilter(); applyExtended(); refreshGameGenie(); buildMenus();screenMode=SCREEN_HOME;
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
    const int count=fourScore()?4:2;
    if (port < 0 || port >= count || portDeviceChoice[port] == "NONE") return -1;
    int assigned[4] = { -1,-1,-1,-1 };
    for (int p = 0; p < count; ++p) {
        if (portDeviceChoice[p] == "AUTO" || portDeviceChoice[p] == "NONE") continue;
        for (size_t i = 0; i < controllers.size(); ++i)
            if (controllers[i].persistentId == portDeviceChoice[p]) { assigned[p] = int(i); break; }
    }
    for (int p = 0; p < count; ++p) {
        if (portDeviceChoice[p] != "AUTO") continue;
        for (size_t i = 0; i < controllers.size(); ++i) {
            bool used = false;
            for (int q = 0; q < count; ++q) if (q != p && assigned[q] == int(i)) used = true;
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
    if (port < 0 || port >= (fourScore()?4:2)) return;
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
    if (port >= 0 && port < (fourScore()?4:2) && index >= 0) portDeviceChoice[port] = controllers[index].persistentId;
}

bool App::padBindingDown(int port, const PadBinding& binding) const {
    int index = assignedControllerIndex(port);
    if (index < 0 || index >= int(controllers.size())) return false;
    const HostController& device = controllers[index];
    const int deadzone = inputDeadzone;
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

// Warn only: shared controls can be intentional. Compare the active mapping
// table on the same port and do not overwrite another assignment.
bool App::bindingConflict(int port,int index,bool pad)const{
    auto keyboard=[&](int i){return i>=MAT_BINDING_BASE?matKeys[port][i-MAT_BINDING_BASE]:i<8?controllerKeys[port][i]:specialKeys[port][i-8];};
    auto gamepad=[&](int i){return i>=MAT_BINDING_BASE?matPadBindings[port][i-MAT_BINDING_BASE]:i<8?controllerPadBindings[port][i]:specialPadBindings[port][i-8];};
    const auto key=keyboard(index);const auto bind=gamepad(index);
    int begin=index>=MAT_BINDING_BASE?MAT_BINDING_BASE:0,end=port>=2?8:index>=MAT_BINDING_BASE?MAT_BINDING_BASE+12:MAT_BINDING_BASE;
    for(int i=begin;i<end;++i)if(i!=index){
        if(!pad&&key>0&&key==keyboard(i))return true;
        if(pad&&bind.kind!=PAD_BIND_NONE){auto other=gamepad(i);if(bind.kind==other.kind&&bind.control==other.control&&bind.direction==other.direction)return true;}
    }
    return false;
}
void App::setCapturedPadBinding(const PadBinding& binding, SDL_JoystickID instanceId) {
    if(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad){assignCaptureController(extSelected%2,instanceId);extPads[extSelected][extCapture]=binding;extCapture=-1;saveInputBindings();return;}
    if(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad){if(arcadePadAllowed(arcadeCapture,binding)){arcadePads[arcadeCapture]=binding;arcadeCapture=-1;toast(saveInputBindings()?"ARCADE BINDING SAVED":"SAVE FAILED");}else toast("BUTTON ALREADY BOUND OR UNSUPPORTED");return;}
    if (capturePort < 0 || captureIndex < 0 || !capturePad || screenMode != SCREEN_CONTROLLER) return;
    assignCaptureController(capturePort, instanceId);
    if (captureIndex>=MAT_BINDING_BASE && captureIndex<MAT_BINDING_BASE+12) matPadBindings[capturePort][captureIndex-MAT_BINDING_BASE]=binding;
    else if (captureIndex < 8) controllerPadBindings[capturePort][captureIndex] = binding;
    else specialPadBindings[capturePort][captureIndex - 8] = binding;
    toast(bindingConflict(capturePort,captureIndex,true)?"SHARED GAMEPAD BINDING: CHECK DUPLICATES":"BOUND TO "+padBindingName(binding));
    capturePort = captureIndex = -1;
}

void App::resetInputBindings() {
    constexpr int grid[]={95,96,97,84,92,93,94,85,89,90,91,86};
    for(int p=0;p<2;++p)for(int i=0;i<12;++i){matKeys[p][i]=grid[i];matPadBindings[p][i]=PadBinding(PAD_BIND_JOYSTICK_BUTTON,i,0); }
    SDL_Scancode p1[8] = { SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
        SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_RETURN, SDL_SCANCODE_BACKSPACE };
    SDL_Scancode special[SPECIAL_ACTION_COUNT] = { SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E,
        SDL_SCANCODE_P, SDL_SCANCODE_K, SDL_SCANCODE_J, SDL_SCANCODE_R, SDL_SCANCODE_T, SDL_SCANCODE_Y };
    for (int i = 0; i < 8; ++i) {
        controllerKeys[0][i] = p1[i]; controllerKeys[1][i] = p1[i];
        controllerKeys[2][i]=controllerKeys[3][i]=SDL_SCANCODE_UNKNOWN;
        PadBinding pad = i < 4 ? PadBinding(PAD_BIND_STANDARD_DIRECTION, i, 0) :
            PadBinding(PAD_BIND_GAMEPAD_BUTTON, i == 4 ? SDL_CONTROLLER_BUTTON_A : i == 5 ? SDL_CONTROLLER_BUTTON_X :
                i == 6 ? SDL_CONTROLLER_BUTTON_START : SDL_CONTROLLER_BUTTON_BACK, 0);
        for(int p=0;p<4;++p)controllerPadBindings[p][i]=pad;
    }
    for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) {
        specialKeys[0][i] = special[i]; specialKeys[1][i] = special[i];
        specialPadBindings[0][i] = specialPadBindings[1][i] = PadBinding();
    }
    for(auto& choice:portDeviceChoice)choice="AUTO";
    microphoneKey=SDL_SCANCODE_V;
    std::memset(specialWasDown, 0, sizeof(specialWasDown));
}

bool App::loadInputBindings() {
    std::vector<unsigned char> bytes = readBinary("CipherNES.cfg");
    if (bytes.empty()) {
        if(requestedClockAlignment>0&&(!clockAlignmentAllowed(requestedClockAlignment)||!ciphernes_set_ntsc_clock_alignment(core,requestedClockAlignment)))
            toast("Requested clock alignment conflicts with current hardware; select Legacy or change hardware");
        return saveInputBindings();
    }
    std::string xml(bytes.begin(), bytes.end());
    for(int i=0;i<3;++i){auto k=xmlTag(xml,"ArcadeKey"+std::to_string(i));if(!k.empty()){try{int v=std::stoi(k);arcadeKeys[i]=(v>=0&&v<512)?v:SDL_SCANCODE_UNKNOWN;}catch(...){arcadeKeys[i]=SDL_SCANCODE_UNKNOWN;}}auto b=xmlTag(xml,"ArcadePad"+std::to_string(i));if(!b.empty())arcadePads[i]=parsePadBinding(b);}
    customPaletteBytes=readPaletteFile("CustomPalette.pal");
    useCustomPalette=!customPaletteBytes.empty() && xmlTag(xml,"CustomPaletteEnabled")=="1";
    applyCustomPalette(core);
    removeSpriteLimit=xmlTag(xml,"RemoveSpriteLimit")=="1";
    applySpriteLimit(core);
    if(!romLoaded&&!isNsf())ciphernes_set_ntsc_clock_alignment(core,0);
    ciphernes_set_compatibility_mode(core,xmlTag(xml,"CompatibilityMode")=="1");
    auto dz=xmlTag(xml,"InputDeadzone");if(!dz.empty())inputDeadzone=std::clamp(std::atoi(dz.c_str()),4000,24000);
    auto rm=xmlTag(xml,"RewindMemory");if(!rm.empty()){int n=std::atoi(rm.c_str());if(n==32||n==64||n==128||n==256)rewindMemory=n;}rewindHistory.configure(rewindMemory,ciphernes_rewind::kRewindMaxFrames);
    auto appearance=xmlTag(xml,"UiAppearance");desktop::appearance=appearance.empty()?2:std::clamp(std::atoi(appearance.c_str()),0,2); desktop::statusBar=xmlTag(xml,"UiStatusBar")!="0";desktop::highContrast=xmlTag(xml,"HighContrast")=="1";auto us=xmlTag(xml,"UiScale");if(!us.empty()){int n=std::atoi(us.c_str());if(n==100||n==125||n==150||n==200)uiScalePercent=n;}
    zapperOffsetX=std::clamp(std::atoi(xmlTag(xml,"ZapperOffsetX").c_str()),-16,16);zapperOffsetY=std::clamp(std::atoi(xmlTag(xml,"ZapperOffsetY").c_str()),-16,16);
    aspectCorrect=xmlTag(xml,"AspectCorrect")=="1";linearFilter=xmlTag(xml,"LinearFilter")=="1";pauseOnFocus=xmlTag(xml,"PauseOnFocus")=="1";autoRecovery=xmlTag(xml,"AutoRecovery")=="1";trackPlaytime=xmlTag(xml,"TrackPlaytime")!="0";
    auto mute=xmlTag(xml,"GameMuted"),mask=xmlTag(xml,"GameApuMask");if(!isNsf()){muted=mute=="1";apuMask=mask.empty()?31:std::clamp(std::atoi(mask.c_str()),0,31);}else{gameMutedBeforeNsf=mute=="1";gameMaskBeforeNsf=mask.empty()?31:std::clamp(std::atoi(mask.c_str()),0,31);}
    for(int p=0;p<2;++p){auto v=xmlTag(xml,"DisconnectedChoice"+std::to_string(p));disconnectedChoice[p]=v.empty()?-1:std::clamp(std::atoi(v.c_str()),-1,116);disconnectedOptions[p]=std::clamp(std::atoi(xmlTag(xml,"DisconnectedOptions"+std::to_string(p)).c_str()),0,3);}
    musicGrid=xmlTag(xml,"MusicGrid")!="0";musicFavourites=xmlTag(xml,"MusicFavourites")=="1";gbGrid=xmlTag(xml,"GbGrid")!="0";gbFavourites=xmlTag(xml,"GbFavourites")=="1";
    libraryImage=std::clamp(std::atoi(xmlTag(xml,"LibraryImage").c_str()),0,3);auto rot=xmlTag(xml,"ArtworkRotation");if(!rot.empty())rotationSeconds=std::clamp(std::atoi(rot.c_str()),0,30);libraryGrid=xmlTag(xml,"LibraryGrid")!="0";libraryFavourites=xmlTag(xml,"LibraryFavourites")=="1";libraryRecursive=xmlTag(xml,"LibraryRecursive")!="0";libraryScanStartup=xmlTag(xml,"LibraryScanStartup")!="0";rememberHistory=xmlTag(xml,"RememberHistory")!="0";perfOverlay=xmlTag(xml,"PerformanceOverlay")=="1";auto volume=xmlTag(xml,"MasterVolume");masterVolume=volume.empty()?100:std::clamp(std::atoi(volume.c_str()),0,100);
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
    const char* specialTags[SPECIAL_ACTION_COUNT] = { "SaveState", "LoadState", "ChangeSlot", "Screenshot", "StartRecord", "StopRecord", "Rewind", "FastForward", "TasTakeover" };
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
    for(int port=2;port<4;++port){
        auto section=xmlTag(xml,"ExtraPad"+std::to_string(port+1));auto device=xmlTag(section,"Device");
        if(!device.empty())portDeviceChoice[port]=device;
        for(int i=0;i<8;++i){
            auto token=xmlTag(section,controllerTags[i]);if(!token.empty())controllerKeys[port][i]=parseScancode(token);
            token=xmlTag(section,std::string(controllerTags[i])+"Pad");if(!token.empty())controllerPadBindings[port][i]=parsePadBinding(token);
            if(controllerKeys[port][i]==SDL_SCANCODE_ESCAPE)controllerKeys[port][i]=SDL_SCANCODE_UNKNOWN;
        }
    }
    auto mic=xmlTag(xml,"FamicomMicrophoneKey");if(!mic.empty())microphoneKey=parseScancode(mic);
    if(microphoneKey==SDL_SCANCODE_ESCAPE||(microphoneKey>=SDL_SCANCODE_F1&&microphoneKey<=SDL_SCANCODE_F12))microphoneKey=SDL_SCANCODE_UNKNOWN;
    if(!romLoaded && !isNsf()){
        int model=std::clamp(std::atoi(xmlTag(xml,"ConsoleIoModel").c_str()),0,2);
        bool four=xmlTag(xml,"FourScoreConnected")=="1";
        if(!hardwareSelectionAllowed(model,four)){toast("Saved controller hardware conflicts with accessories; default console kept");model=0;four=false;}
        // Clear the previous optional adapter before changing the model and reconnecting ports.
        bool ok=ciphernes_set_four_score(core,0)&&ciphernes_set_console_model(core,0);
        for(int p=0;p<2;++p)ok=bool(ciphernes_set_standard_pad_connected(core,p,portConnected[p]))&&ok;
        ok=bool(ciphernes_set_console_model(core,model))&&ok;
        ok=bool(ciphernes_set_four_score(core,four))&&ok;
        if(!ok)toast("Saved controller hardware could not be restored");
        const auto savedClock=xmlTag(xml,"NtscClockAlignment");
        int mode=requestedClockAlignment>=0?requestedClockAlignment:(savedClock.empty()?0:(savedClock.size()==1&&savedClock[0]>='0'&&savedClock[0]<='4'?savedClock[0]-'0':-1));
        if(mode<0||mode>4||!clockAlignmentAllowed(mode)||!ciphernes_set_ntsc_clock_alignment(core,mode))
            toast("Saved clock alignment was not applied: select compatible hardware or Legacy");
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
    const char* specialTags[SPECIAL_ACTION_COUNT] = { "SaveState", "LoadState", "ChangeSlot", "Screenshot", "StartRecord", "StopRecord", "Rewind", "FastForward", "TasTakeover" };
    std::ostringstream xml; xml << "<CipherNES>\r\n"; xml<<"<UiAppearance>"<<desktop::appearance<<"</UiAppearance>\n<UiStatusBar>"<<desktop::statusBar<<"</UiStatusBar>\n";
    xml<<"<UiScale>"<<uiScalePercent<<"</UiScale>\n";
    xml<<"<HighContrast>"<<desktop::highContrast<<"</HighContrast>\n<ZapperOffsetX>"<<zapperOffsetX<<"</ZapperOffsetX>\n<ZapperOffsetY>"<<zapperOffsetY<<"</ZapperOffsetY>\n";
    xml<<"<RemoveSpriteLimit>"<<removeSpriteLimit<<"</RemoveSpriteLimit>\n";
    xml<<"<CustomPaletteEnabled>"<<useCustomPalette<<"</CustomPaletteEnabled>\n";
    xml<<"<AutoRecovery>"<<autoRecovery<<"</AutoRecovery>\n";
    xml<<"<InputDeadzone>"<<inputDeadzone<<"</InputDeadzone>\n";
    xml<<"<VsyncRequested>"<<vsyncRequested<<"</VsyncRequested>\n<AudioLatency>"<<latencySamples<<"</AudioLatency>\n<AudioDevice>"<<xmlEscape(preferredAudio)<<"</AudioDevice>\n<RewindMemory>"<<rewindMemory<<"</RewindMemory>\n";
    xml<<"<AspectCorrect>"<<aspectCorrect<<"</AspectCorrect>\n<LinearFilter>"<<linearFilter<<"</LinearFilter>\n<PauseOnFocus>"<<pauseOnFocus<<"</PauseOnFocus>\n<TrackPlaytime>"<<trackPlaytime<<"</TrackPlaytime>\n";
    xml<<"<GameMuted>"<<(isNsf()?gameMutedBeforeNsf:muted)<<"</GameMuted>\n<GameApuMask>"<<int(isNsf()?gameMaskBeforeNsf:apuMask)<<"</GameApuMask>\n";for(int p=0;p<2;++p)xml<<"<DisconnectedChoice"<<p<<">"<<disconnectedChoice[p]<<"</DisconnectedChoice"<<p<<">\n<DisconnectedOptions"<<p<<">"<<disconnectedOptions[p]<<"</DisconnectedOptions"<<p<<">\n";
    xml<<"<MusicGrid>"<<musicGrid<<"</MusicGrid>\n<MusicFavourites>"<<musicFavourites<<"</MusicFavourites>\n<GbGrid>"<<gbGrid<<"</GbGrid>\n<GbFavourites>"<<gbFavourites<<"</GbFavourites>\n";
    xml<<"<LibraryImage>"<<libraryImage<<"</LibraryImage>\n<ArtworkRotation>"<<rotationSeconds<<"</ArtworkRotation>\n<LibraryGrid>"<<libraryGrid<<"</LibraryGrid>\n<LibraryFavourites>"<<libraryFavourites<<"</LibraryFavourites>\n<LibraryRecursive>"<<libraryRecursive<<"</LibraryRecursive>\n<LibraryScanStartup>"<<libraryScanStartup<<"</LibraryScanStartup>\n<RememberHistory>"<<rememberHistory<<"</RememberHistory>\n<PerformanceOverlay>"<<perfOverlay<<"</PerformanceOverlay>\n<MasterVolume>"<<masterVolume<<"</MasterVolume>\n";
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
    xml<<"<NtscClockAlignment>"<<clockAlignment()<<"</NtscClockAlignment>\n";
    xml<<"<ConsoleIoModel>"<<consoleModel()<<"</ConsoleIoModel>\n<FourScoreConnected>"<<fourScore()<<"</FourScoreConnected>\n<FamicomMicrophoneKey>"<<scancodeName(microphoneKey)<<"</FamicomMicrophoneKey>\n";
    for(int p=2;p<4;++p){xml<<"<ExtraPad"<<p+1<<">\n<Device>"<<xmlEscape(portDeviceChoice[p])<<"</Device>\n";for(int i=0;i<8;++i)xml<<"<"<<controllerTags[i]<<">"<<scancodeName(controllerKeys[p][i])<<"</"<<controllerTags[i]<<">\n<"<<controllerTags[i]<<"Pad>"<<padBindingToken(controllerPadBindings[p][i])<<"</"<<controllerTags[i]<<"Pad>\n";xml<<"</ExtraPad"<<p+1<<">\n";}
    xml << "<NsfCustomTiming>"<<nsfCustomTiming<<"</NsfCustomTiming>\n<NsfLinkedTiming>"<<nsfLinkedTiming<<"</NsfLinkedTiming>\n<NsfClockHz>"<<nsfClockHz<<"</NsfClockHz>\n<NsfPlayCentiHz>"<<nsfPlayCentiHz<<"</NsfPlayCentiHz>\n<NsfSampleRequest>"<<nsfSampleRequest<<"</NsfSampleRequest>\n";
    xml << "<NsfStereo>"<<nsfStereo<<"</NsfStereo>\n";for(int i=0;i<11;++i)xml<<"<NsfGain"<<i<<">"<<nsfGains[i]<<"</NsfGain"<<i<<">\n<NsfPan"<<i<<">"<<nsfPans[i]<<"</NsfPan"<<i<<">\n";
    xml << "<NsfAutoMode>"<<nsfAutoMode<<"</NsfAutoMode>\n";
    xml << "<NsfAutoplay>"<<nsfAutoplay<<"</NsfAutoplay>\n<NsfDefaultStart>"<<nsfDefaultStart<<"</NsfDefaultStart>\n<NsfWrap>"<<nsfWrap<<"</NsfWrap>\n<NsfAutoNext>"<<nsfAutoNext<<"</NsfAutoNext>\n<NsfActivity>"<<nsfActivity<<"</NsfActivity>\n<NsfDuration>"<<nsfDuration<<"</NsfDuration>\n<NsfFade>"<<nsfFade<<"</NsfFade>\n<NsfVolume>"<<nsfVolume<<"</NsfVolume>\n<NsfMuted>"<<nsfMuted<<"</NsfMuted>\n<NsfMask>"<<int(nsfMask)<<"</NsfMask>\n<NsfAudioFolder>"<<xmlEscape(nsfAudioFolder)<<"</NsfAudioFolder>\n";
    xml << "<AviDirectory>" << xmlEscape(customAviOutput?customAviDirectory:std::string()) << "</AviDirectory>\n<RecordToast>" << recordWithToast << "</RecordToast>\n<RecordTimer>" << recordWithTimer << "</RecordTimer>\n<StateSlot>" << stateSlot << "</StateSlot>\n</CipherNES>\r\n"; return writeTextFile("CipherNES.cfg.tmp", xml.str())&&std::rename("CipherNES.cfg.tmp","CipherNES.cfg")==0;
}

void App::buildMenus() {
    menus.clear(); MenuRootDef root;
    auto add=[&](const char* title,std::initializer_list<MenuItemDef> items){root.text=title;root.items=items;menus.push_back(root);};
    add("File",{{CMD_HOME,"Home"},{CMD_LOAD_ROM,"Load NES ROM..."},{CMD_CLOSE_ROM,"Close ROM"},{CMD_OPEN_DUAL,"Open Vs. DualSystem..."},{CMD_LOAD_NSF,"Open NSF..."},{CMD_FDS_BIOS,"Import FDS BIOS..."},{CMD_IMPORT_GG,"Import Game Genie ROM..."},{CMD_QUIT,"Quit"}});
    add("Emulation",{{CMD_PAUSE,"Pause / resume"},{0,"Reset",1},{CMD_SAVE_STATE,"Save state (F5)"},{CMD_LOAD_STATE,"Load state (F8)"},{CMD_SAVE_MANAGER,"Save state manager"},{CMD_FRAME_STEP,"Advance one frame"},{0,"State slot",6},{0,"Speed",8},{0,"FDS disk",7}});
    add("View",{{CMD_WINDOWED,"Windowed"},{CMD_FULLSCREEN,"Fullscreen"},{CMD_FULLSCREEN_STRETCHED,"Fullscreen (stretched)"},{CMD_UI_STATUS,"Show status bar"},{CMD_UI_PERF_OVERLAY,"Performance overlay"},{CMD_SCREENSHOT,"Screenshot (F9)"},{CMD_SCREENSHOT_RAW,"Raw framebuffer screenshot"},{CMD_SCREENSHOT_DISPLAY,"Displayed viewport screenshot"}});
    add("Settings",{{CMD_PREFERENCES,"Preferences..."},{CMD_CONFIG_CONTROLLER_INPUT,"Input Configuration"},{0,"Port 1",2},{0,"Port 2",3},{0,"Family BASIC keyboard",9},{CMD_MUTE,"Mute"},{0,"APU channels",5},{CMD_EXTENDED_INPUTS,"Input Configuration (Expansion)"}});
    add("Tools",{{CMD_ROM_DETAILS,"ROM information"},{CMD_PERFORMANCE,"Performance monitor"},{CMD_INPUT_DIAGNOSTICS,"Input Test"},{0,"Video recording",11},{0,"TAS recording / playback",12},{0,"Game Genie",13},{0,"Data Recorder",10}});
    if(hasArcade())add("Arcade",{{CMD_ARCADE_COIN1,"Insert Coin 1"},{CMD_ARCADE_COIN2,"Insert Coin 2"},{CMD_ARCADE_SERVICE,"Service pulse"},{CMD_ARCADE_SETTINGS,"Cabinet settings..."}});
    add("Help",{{CMD_SHORTCUTS,"Keyboard shortcuts"},{CMD_INFO,"About CipherNES"}});
    updateTasMenuState();
}

std::vector<MenuItemDef> App::submenuItemsFor(int submenu) const {
    auto v=submenuItems(submenu);if(submenu==10&&!hasBasic())for(auto& i:v)i.enabled=false;if(submenu==9&&(!romLoaded||isNsf()||tasMode!=TAS_IDLE))for(auto& i:v)i.enabled=false;if(isNsf() && (submenu==1||submenu==2||submenu==3||submenu==6||submenu==7||submenu==8||submenu==5||submenu==11))for(auto& i:v)i.enabled=false;
    if(submenu==12){const bool idle=tasBlocked().empty();for(auto& i:v){if(i.command==CMD_TAS_STOP_RECORDING_INPUTS)i.enabled=tasMode==TAS_COUNTDOWN||tasMode==TAS_RECORDING;else if(i.command==CMD_TAS_STOP_VIEWING_INPUTS)i.enabled=tasMode==TAS_PLAYBACK;else i.enabled=idle;}}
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
    else if (tasMode == TAS_COUNTDOWN || tasMode == TAS_TAKEOVER)
        title << " - " << tasCountdownDigit;
    else if (tasMode == TAS_RECORDING)
        title << " [RECORDING INPUTS]";
    else if (tasMode == TAS_PLAYBACK)
        title << " [VIEWING INPUTS]";
    if(hasArcade())title<<" [VS]";
    if(virtualSwapActive())title<<" [VIRTUAL REPLACEMENT]";
    if(isNsf())title<<" [NSF "<<ciphernes_nsf_get_track(core)<<"/"<<ciphernes_nsf_get_track_count(core)<<"]";
    if (paused) title << " [PAUSED]";
    if (avi.isOpen()) title << " [RECORDING]";
    sdl.SetWindowTitle(window, title.str().c_str());
}

void App::updateTasMenuState() {
    const bool idleWithRom=tasBlocked().empty();
    for (size_t r = 0; r < menus.size(); ++r) {
        for (size_t i = 0; i < menus[r].items.size(); ++i) {
            MenuItemDef& item = menus[r].items[i];
            if(clockCommandUnavailable(item.command)||kioskCommandUnavailable(item.command)){item.enabled=false;continue;}
            if(item.command==CMD_BOOT_GG){item.enabled=ggRomAvailable;continue;}
            if(item.command==CMD_EXTENDED_INPUTS){item.enabled=!isNsf()&&!hasArcade()&&!ggMenuActive()&&tasMode==TAS_IDLE;continue;}
            if(item.command==CMD_FRAME_STEP){item.enabled=romLoaded&&!isNsf()&&!ggMenuActive()&&tasMode==TAS_IDLE&&!avi.isOpen();continue;}
            if(item.command==CMD_SAVE_STATE||item.command==CMD_LOAD_STATE||item.command==CMD_SAVE_MANAGER){item.enabled=romLoaded&&!isNsf()&&!ggMenuActive()&&!virtualSwapActive();continue;}
            if(item.command==CMD_SCREENSHOT_RAW||item.command==CMD_SCREENSHOT_DISPLAY){item.enabled=romLoaded&&!isNsf()&&!ggMenuActive();continue;}
            if(item.command==CMD_CLOSE_ROM||item.command==CMD_ROM_DETAILS||item.command==CMD_PAUSE||item.command==CMD_SCREENSHOT||item.submenu==1||item.submenu==6||item.submenu==8){item.enabled=romLoaded;continue;}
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

std::string App::tasBlocked() const {
    if(kioskActive()||!romLoaded||isNsf())return "Load an ordinary NES cartridge first.";
    if(clockSelected()||virtualSwapActive()||hasArcade()||ciphernes_is_fds(core))return "Select Legacy clock and an ordinary cartridge.";
    if(ggSessionActive()||cheatsEnabled||ciphernes_active_compatibility_profile(core))return "Disable cheats, Game Genie and compatibility substitutions.";
    if(avi.isOpen()||tasMode!=TAS_IDLE)return "Stop the existing capture or TAS first.";
    if(hasZapper()||hasMat()||hasBasic()||hasExtended()||ciphernes_has_nondefault_controller_hardware(core)||ciphernes_has_karaoke_input(core))return "Only standard or disconnected NES pads are supported.";
    if(requestedMmc3IrqProfile>=0)return "Select the cartridge-default IRQ profile.";
    return {};
}

void App::updateTasTimers() {
    const Uint32 now=sdl.GetTicks();
    if (!tasTitleMessage.empty() && tasTitleMessageUntil && Sint32(tasTitleMessageUntil-now)<=0) {
        tasTitleMessage.clear();tasTitleMessageUntil=0;updateTitle();
    }
    if(tasMode!=TAS_COUNTDOWN&&tasMode!=TAS_TAKEOVER)return;
    if(screenMode!=SCREEN_GAME||activeMenu>=0){tasCountdownStartedAt=now;tasCountdownDigit=3;return;}
    const Uint32 elapsed=now-tasCountdownStartedAt;
    tasCountdownDigit=elapsed<1000u?3:elapsed<2000u?2:elapsed<3000u?1:0;
    if(elapsed<3000u)return;
    const bool takeover=tasMode==TAS_TAKEOVER;
    tasMode=takeover?TAS_IDLE:TAS_RECORDING;
    paused=false;resumeInputGuard=false;focusPaused=false;
    audioScratch.clear();captureRewindFrame();
    resetAudioQueue(true);nextFrameAt=nowSeconds();updateTasMenuState();updateTitle();
    if(takeover)toast("PLAYER CONTROL",1200);
}

void App::startTasRecording() {
    auto error=tasBlocked();if(!error.empty()){toast(error);return;}
    if(tasResetBeforeInputRecording)restartRomForTas();
    tasRecordingOrigin={};auto& o=tasRecordingOrigin;
    o.romSha=currentGame.hash;o.romName=romBase;o.region=ciphernes_get_timing_region(core);
    o.connected=(ciphernes_get_standard_pad_connected(core,0)?1:0)|(ciphernes_get_standard_pad_connected(core,1)?2:0);
    o.initialState=captureState(false);
    if(o.initialState.empty()){toast("Cannot capture recording origin");return;}
    clearRewindHistory();tasFrames.clear();tasMode=TAS_COUNTDOWN;
    paused=true;focusPaused=false;returnToGame();tasCountdownDigit=3;tasCountdownStartedAt=sdl.GetTicks();
    updateTasMenuState();updateTitle();
}

bool App::saveTasRecording(std::string& savedPath) {
    makeDir("TAS");std::string base="TAS/"+currentGame.hash.substr(0,12)+"-inputs";
    savedPath=base+".cnmovie";
    for(int suffix=2;fileExists(savedPath);++suffix)savedPath=base+"-"+std::to_string(suffix)+".cnmovie";
    tas::MovieDocument d;d.origin=tasRecordingOrigin;d.branch().track.rows=tasFrames;
    std::string error;
    if(!tas::saveMovie(savedPath,d,true,error)){toast(error,4000);return false;}
    return true;
}

void App::stopTasRecording() {
    if (tasMode != TAS_COUNTDOWN && tasMode != TAS_RECORDING) return;
    if (rewindShowingFrame) commitRewindBranch();
    paused = true;
    resetAudioQueue(false);
    std::string savedPath;
    const bool saved = saveTasRecording(savedPath);
    if(!saved){paused=true;toast("Save failed: take retained. Stop again to retry.",4000);return;}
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

void App::applyTasPresentation() {
    ciphernes_set_audio_sample_rate(core,double(audioSampleRate));
    ciphernes_set_apu_channel_mask(core,apuMask);
    ciphernes_set_audio_enabled(core,!muted);
    applyCustomPalette(core);
    ciphernes_enable_composite_video(core,requestedCompositeVideo);applySpriteLimit(core);
}

void App::startTasPlayback(const std::string& path) {
    auto error=tasBlocked();if(!error.empty()){toast(error);return;}
    tas::MovieDocument movie;tas::Bytes rom;
    if(!tas::loadImage(romPath,rom,error)||tas::hash(rom)!=currentGame.hash){toast("Cartridge changed: reopen it first.");return;}
    if(!tas::loadMovie(path,movie,error)){toast(error,3500);return;}
    auto& o=movie.origin;const int region=ciphernes_get_timing_region(core);
    const int pads=(ciphernes_get_standard_pad_connected(core,0)?1:0)|(ciphernes_get_standard_pad_connected(core,1)?2:0);
    const bool ci=o.source=="CI"&&o.romSha.empty();
    if(o.region<0)o.region=region;
    if(ci)o.connected=pads;
    if(o.region!=region||o.connected!=pads){toast("Movie region or controller wiring does not match.");return;}
    if(movie.branch().track.size()==0){toast("Empty input recording.");return;}
    if(ci)o.initialState=captureState(false);
    if(ci&&o.initialState.empty()){toast("Cannot capture CI start state.");return;}
    std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)> candidate(ciphernes_create(),ciphernes_destroy);
    if(!tas::prepareCore(candidate.get(),rom,o,error)){toast(error,3500);return;}
    if(ci&&tasResetBeforeInputRecording)ciphernes_reset_hard(candidate.get());
    // Keep the original core (and its battery file) untouched during replay.
    clearRewindHistory();tasLiveCore=core;core=candidate.release();tasRamProfile=o.ramProfile;
    stateBufferCapacity=0;applyTasPresentation();
    tasFrames=std::move(movie.branch().track.rows);tasPlaybackPosition=0;tasPlaybackBoundary=o.boundary;
    tasPlaybackPath=path;externalTasPlayback=true;tasMode=TAS_PLAYBACK;
    paused=false;focusPaused=false;returnToGame();resumeInputGuard=false;
    frameTextureDirty=true;restoredDisplay=std::move(o.initialImage);restoredDisplayVisible=!restoredDisplay.empty();
    updateTasMenuState();updateTitle();toast(ci?"CI REPLAY - START NOT VERIFIED":"INPUT PLAYBACK",1800);
}

bool App::finishTasCore(bool handoff) {
    if(!tasLiveCore)return true;
    bool ok=true;std::vector<uint32_t> image;
    if(handoff){
        auto pixels=restoredDisplayVisible?restoredDisplay.data():presentationFrame(core);
        if(pixels)image.assign(pixels,pixels+NES_W*NES_H);
        auto state=captureState(false);
        ok=!state.empty()&&ciphernes_load_state(tasLiveCore,state.data(),uint32_t(state.size()));
        if(!ok){paused=true;toast("TAS handoff failed; replay paused. Stop or reload cartridge.",4000);return false;}
        ciphernes_set_power_on_ram_profile(tasLiveCore,tasRamProfile);
    }
    ciphernes_destroy(core);core=tasLiveCore;tasLiveCore=nullptr;stateBufferCapacity=0;
    clearRewindHistory();applyTasPresentation();
    restoredDisplay=std::move(image);restoredDisplayVisible=!restoredDisplay.empty();frameTextureDirty=true;
    return true;
}

void App::stopTasPlayback(bool completed) {
    if(tasMode!=TAS_PLAYBACK)return;
    // Preserve the host audio queue and the frame clock at EOF.
    const double deadline=nextFrameAt;
    if(!finishTasCore(true))return;
    tasMode=TAS_IDLE;externalTasPlayback=false;tasPlaybackBoundary=tas_movie::FrameBoundary::Render;
    tasPlaybackPosition=0;tasPlaybackPath.clear();tasFrames.clear();resumeInputGuard=false;
    nextFrameAt=deadline;paused=false;focusPaused=false;updateTasMenuState();updateTitle();
    toast(completed?"INPUT PLAYBACK COMPLETE - PLAYER CONTROL":"PLAYER CONTROL",1800);
}

void App::takeoverTas() {
    if(tasMode!=TAS_PLAYBACK)return;
    stopTasPlayback(false);if(tasMode!=TAS_IDLE)return;
    tasMode=TAS_TAKEOVER;paused=true;focusPaused=false;
    returnToGame();resumeInputGuard=false;tasCountdownDigit=3;tasCountdownStartedAt=sdl.GetTicks();
    toastUntil=0;resetAudioQueue(false);updateTasMenuState();updateTitle();uiDirty=true;
}

void App::stopTasForRomChange() {
    if(tasMode==TAS_COUNTDOWN||tasMode==TAS_RECORDING)stopTasRecording();
    else if(tasMode==TAS_PLAYBACK||tasMode==TAS_TAKEOVER){
        finishTasCore(false);tasMode=TAS_IDLE;externalTasPlayback=false;tasFrames.clear();tasPlaybackPosition=0;
        tasPlaybackPath.clear();tasPlaybackBoundary=tas_movie::FrameBoundary::Render;tasCountdownDigit=0;
    }
    tasTitleMessage.clear();tasTitleMessageUntil=0;updateTitle();
}

bool App::loadRom(const std::string& path,bool nsfOnly,bool gameOnly) {
    if(desktop::gameBoyPath(path)){toast("Use Demo Boy II to open a Game Boy cartridge");return false;}
    beginText(false);collectionEditing=false;
    // A verified split image is a cabinet component, not a standalone game.
    // Resolve the original counterpart by SHA-256, independent of its name.
    if(!nsfOnly){
        auto match=vs_dual_autodetect::find(path);
        if(match.pair){
            if(clockSelected()){toast("Select Legacy for Vs. DualSystem");return false;}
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
    PreparedRomPath prepared;
    std::string loadError;
    if (!prepareRomPath(path, prepared, loadError,nsfOnly,gameOnly)) {
        std::cerr << "ROM preparation failed for " << path << ": " << loadError << "\n";
        toast(hasExtension(path, ".zip") ? "ZIP ROM LOAD FAILED" : "ROM LOAD FAILED");
        return false;
    }

    if(!saveTape(false,true)){cleanupPreparedRom(prepared);return false;}
    basicVirtual={};basicMomentary=-1;basicPulse=-1;
    saveRecovery();nsfStopWav();
    stopTasForRomChange();
    if(tasMode==TAS_RECORDING){cleanupPreparedRom(prepared);return false;}
    stopRecording();
    clearRewindHistory();
    const bool wasNsf=isNsf();
    const bool previousCheats=cheatsEnabled;
    const bool loaded = ciphernes_load_rom(core, prepared.corePath.c_str()) != 0;
    const std::string displayBase = prepared.displayBase;
    const std::string archiveNotice = prepared.notice;
    // Read the exact loaded payload for library identity, including ZIP members.
    if(loaded){commitPlaytime();pendingPlaySeconds=0;currentGame=desktop::inspectGame(prepared.corePath);currentGame.path=std::filesystem::absolute(path).string();if(currentGame.format!="NSF")currentGame.title=displayBase;if(rememberHistory)(currentGame.format=="NSF"?musicLibrary:library).launched(currentGame);}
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
    nsfSeekActive=false;nsfLogging=false;nsfSolo=-1;nsfTab=0;nsfInfoDialog=false;nsfVolumeDragging=false;nsfTimingEdit=nsfTimingDrag=0;pageOrigins.clear();captureUiInput();screenMode=SCREEN_GAME;
    nsfModeChanged(wasNsf);activatePresentationProfile();costIndex=costCount=0;missedDeadlines=emptyQueueSamples=0;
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
    saveRecovery();nsfStopWav();
    stopTasForRomChange();
    if(tasMode==TAS_RECORDING)return false;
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
    commitPlaytime();pendingPlaySeconds=0;romLoaded = true;
    currentGame={};currentGame.title=displayName;currentGame.hash=ciphernes_image::sha256(data,bytes);currentGame.bytes=bytes;currentGame.format="Memory image";
    romPath = virtualPath;
    romBase = displayName.empty() ? stemName(virtualPath) : displayName;
    paused = false; cheatsEnabled = false;
    nsfSeekActive=false;nsfLogging=false;nsfSolo=-1;nsfTab=0;nsfInfoDialog=false;nsfVolumeDragging=false;nsfTimingEdit=nsfTimingDrag=0;pageOrigins.clear();captureUiInput();screenMode=SCREEN_GAME;
    nsfModeChanged(wasNsf);activatePresentationProfile();costIndex=costCount=0;missedDeadlines=emptyQueueSamples=0;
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
    if(!flushKiosk())return;
    if(tasLiveCore)stopTasForRomChange();
    commitPlaytime();saveTape(false,true);saveRecovery();
    nsfStopWav();const bool wasNsf=isNsf();
    if (core && romLoaded) {

        ciphernes_unload_rom(core);
    }
    if(wasNsf)nsfModeChanged(true);
    romLoaded = false;pageOrigins.clear();screenMode=SCREEN_HOME;uiDirty=true;pendingPlaySeconds=0;currentGame={};activatePresentationProfile();
    syncArcade();
    clearRewindHistory();
    tasMode = TAS_IDLE; externalTasPlayback = false; tasPlaybackBoundary = tas_movie::FrameBoundary::Render; tasFrames.clear(); tasPlaybackPosition = 0; tasPlaybackPath.clear();
    stateBufferCapacity = 0; frameTextureDirty = true; updateTasMenuState(); updateTitle();
}

uint8_t App::readPad(int port) const {
    const bool gg=ggMenuActive();
    if(port<0||port>=(fourScore()?4:2))return 0;
    if (resumeInputGuard||(!gg&&port<2&&(portZapper[port] || portMat[port]==1 || portMat[port]==2 || !portConnected[port])) || screenMode != SCREEN_GAME || activeMenu >= 0) return 0;
    int keyCount = keyboardStateCount;
    const Uint8* keys = keyboardState;
    if (!keys) keys = sdl.GetKeyboardState(&keyCount);
    uint8_t pad = 0;
    const uint8_t bits[8] = { PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, PAD_A, PAD_B, PAD_START, PAD_SELECT };
    for (int i = 0; i < 8; ++i) {
        SDL_Scancode key = controllerKeys[port][i];
        if (((gg||!hasBasic()||!basicCapture ? (key != SDL_SCANCODE_UNKNOWN && key >= 0 && key < keyCount && keys[key]) : false)) || ((gg||port>=2||!portMat[port]) && padBindingDown(port, controllerPadBindings[port][i]))) pad |= bits[i];
    }
    if ((pad & PAD_LEFT) && (pad & PAD_RIGHT)) pad &= ~(PAD_LEFT | PAD_RIGHT);
    if ((pad & PAD_UP) && (pad & PAD_DOWN)) pad &= ~(PAD_UP | PAD_DOWN);
    return pad;
}

bool App::specialDown(int port, int index) const {
    if(resumeInputGuard)return false;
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
    if(kioskActive())return;
    if (isNsf() || screenMode != SCREEN_GAME || activeMenu >= 0 || (hasBasic()&&basicCapture)) return;
    for (int i = 0; i < SPECIAL_ACTION_COUNT; ++i) {
        bool down0 = specialDown(0, i), down1 = specialDown(1, i);
        bool down = down0 || down1;
        bool wasDown = specialWasDown[0][i] || specialWasDown[1][i];
        if (down && !wasDown) {
            if(i==TAS_TAKEOVER_SPECIAL){takeoverTas();}
            else if(tasMode==TAS_TAKEOVER){}
            else
            if (i == 0) {if(tasMode!=TAS_PLAYBACK)saveState();} else if (i == 1) loadState(); else if (i == 2) { stateSlot = stateSlot % 5 + 1; saveInputBindings(); toast("STATE SLOT " + std::to_string(stateSlot)); }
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
        auto queued=sdl.GetQueuedAudioSize(audioDevice);if(!queued)++emptyQueueSamples;
        if (queued > maxQueueBytes) {
            ++audioQueueRecoveries;
            resetAudioQueue(false); // last-resort recovery after a host stall
        }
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
        // Presentation gain only; keep recorded/core PCM unchanged.
        const int gain=volumeNow();if(!isNsf()&&gain!=100){hostGainScratch=audioScratch;for(auto& sample:hostGainScratch)sample=int16_t(int(sample)*gain/100);}
        const auto& playback=(!isNsf()&&gain!=100)?hostGainScratch:audioScratch;
        if (fastForwardMultiplier > 1.001 && !isNsf()) {
            // At the attainable 150% target, follow the request directly for
            // sample-accurate 90-fps/44.1-kHz output. Only limit to measured
            // throughput on underpowered hosts; the allowance covers noise in
            // a 160ms measurement window without a low-speed initial hiccup.
            const double audibleSpeed = std::max(1.0, std::min(fastForwardMultiplier,
                                                        actualSpeedMultiplier + 0.45));
            queueAudioForSpeed(playback, audibleSpeed);
        } else {
            sdl.QueueAudio(audioDevice, playback.data(), static_cast<Uint32>(playback.size() * sizeof(int16_t)));
            lastQueuedAudioSample = playback.back();
            speedResampler.reset(lastQueuedAudioSample);
        }
    }
}

bool App::actionHeld(int index) const {
    if(index==REWIND_SPECIAL&&kioskActive())return false;
    if (isNsf() || !romLoaded || screenMode != SCREEN_GAME || activeMenu >= 0 || extChoice[0]==10 || (hasBasic()&&basicCapture) || (index==REWIND_SPECIAL&&(hasArcade()||virtualSwapActive()||clockSelected()))) return false;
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
    if(kioskActive())return;
    if(clockSelected())return;
    if (isNsf() || !romLoaded || ggMenuActive() || hasArcade() || virtualSwapActive()) return;
    // History encodes and owns its bytes before append returns. Borrow the
    // existing core scratch only for this synchronous call; a second complete
    // frontend staging copy is unnecessary. Composite retrieval is host-only
    // and precedes the borrow so no core call intervenes while it is live.
    const uint32_t* frame=restoredDisplayVisible&&restoredDisplay.size()==NES_W*NES_H?restoredDisplay.data():presentationFrame(core);
    const auto state=ciphernes_rewind_state::borrow(core);
    if (state) {
        rewindHistory.append(state.data,state.size,frame,audioScratch,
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
    if(virtualSwapActive())return false;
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
        if (sdl.GetQueuedAudioSize(audioDevice) > static_cast<Uint32>(audioSampleRate / 8 * sizeof(int16_t))) {
            ++audioQueueRecoveries;
            sdl.ClearQueuedAudio(audioDevice);
        }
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
    const int rail=fullscreen?0:SIDEBAR_W;w=std::max(1,w-rail);
    const int top=fullscreen?0:28,bottom=fullscreen||!desktop::statusBar?0:STATUS_BAR_H;
    if(!aspectNow()||stretched){auto v=nesViewport(w,h,top,bottom,stretched);v.x+=rail;return v;}
    const int content=std::max(1,h-top-bottom);const int dw=std::max(1,std::min(w,content*4/3)),dh=std::max(1,std::min(content,dw*3/4));
    return {rail+(w-dw)/2,top+(content-dh)/2,dw,dh};
}
// UI-only scaling: clamp to the minimum layout size. Actual console
// rendering remains in physical pixels and uses the original viewport math.
float App::uiScaleFor(int w,int h)const{
    if(screenMode==SCREEN_GAME||!sdl.RenderSetScale)return 1.f;
    return std::max(1.f,std::min({uiScalePercent/100.f,w/(900.f+SIDEBAR_W),h/650.f}));
}
void App::uiDimensions(int& w,int& h)const{
    sdl.GetRendererOutputSize(renderer,&w,&h);float factor=uiScaleFor(w,h);
    w=int(w/factor);h=int(h/factor);
}
void App::mouseToOutput(int& x,int& y) const {
    int ww=0,wh=0,ow=0,oh=0;
    sdl.GetWindowSize(window,&ww,&wh); sdl.GetRendererOutputSize(renderer,&ow,&oh);
    if(ww>0 && wh>0) {const double factor=uiScaleFor(ow,oh);x=int(double(x)*ow/ww/factor);y=int(double(y)*oh/wh/factor);}
}
bool App::clockAlignmentAllowed(int mode)const{
    if(mode==0)return true;
    if(mode<1||mode>4||requestedTimingRegion!=0||consoleModel()!=0||fourScore()||
        ciphernes_get_compatibility_mode(core)||gameGenieSelected()||cheatsEnabled||basicSelection==1||
        removeSpriteLimit||portZapper[0]||portZapper[1]||portMat[0]||portMat[1]||hasExtended()||hasBasic()||
        std::any_of(std::begin(extChoice),std::end(extChoice),[](int x){return x!=0;}))return false;
    return true;
}
void App::selectClockAlignment(int mode){
    if(romLoaded||isNsf()){toast("Close the ROM before changing clock alignment");return;}
    if(!clockAlignmentAllowed(mode)||!ciphernes_set_ntsc_clock_alignment(core,mode)){
        toast("Clock alignment requires strict NTSC and NES-001 standard/absent pads; disable conflicting options");return;
    }
    clearRewindHistory();saveInputBindings();updateTasMenuState();
    toast(std::string(ciphernes_ntsc_clock_alignment_name(mode))+" set for next cold boot");
}
bool App::clockCommandUnavailable(int command)const{
    if(!clockSelected())return false;
    switch(command){
    case CMD_SOFT_RESET:case CMD_HARD_RESET:case CMD_AUDIO_ALL_ON:case CMD_AUDIO_ALL_OFF:case CMD_APU_PULSE1:case CMD_APU_PULSE2:case CMD_APU_TRIANGLE:case CMD_APU_NOISE:case CMD_APU_DMC:
    case CMD_SAVE_STATE:case CMD_LOAD_STATE:case CMD_SAVE_MANAGER:
    case CMD_LOAD_RECOVERY:case CMD_TAS_RECORD_INPUTS:case CMD_TAS_VIEW_RECORDED_INPUTS:case CMD_TAS_RESET_BEFORE_INPUT_RECORDING:
    case CMD_RECORD:case CMD_CONFIG_CHEATS:case CMD_ENABLE_CHEATS:case CMD_BOOT_GG:case CMD_OPEN_DUAL:case CMD_VIRTUAL_SWAP:
    case CMD_LOAD_NSF:case CMD_UI_COMPATIBILITY: return true;
    default:return false;
    }
}
bool App::hardwareSelectionAllowed(int model,bool four)const{
    if(clockSelected()&&(model!=0||four))return false;
    if(model!=0&&requestedTimingRegion!=0)return false;
    if(four&&(model==2||!portConnected[0]||!portConnected[1]||hasZapper()||hasMat()||hasExtended()||hasBasic()||basicSelection==1||
        std::any_of(std::begin(extChoice),std::end(extChoice),[](int x){return x!=0;})))return false;
    if(model==2&&(!portConnected[0]||!portConnected[1]||portZapper[0]||portZapper[1]||
        (portMat[0]>0&&portMat[0]<3)||(portMat[1]>0&&portMat[1]<3)||extChoice[0]||extChoice[1]))return false;
    if(model==1&&(portMat[1]>=3||extChoice[2]||extChoice[3]||hasBasic()||basicSelection==1))return false;
    return true;
}
void App::selectConsoleModel(int model){
    if(romLoaded||isNsf()){toast("Close the ROM before changing the console model");return;}
    if(!hardwareSelectionAllowed(model,fourScore())||!ciphernes_set_console_model(core,model)){toast("Console model conflicts with region or input hardware");return;}
    if(model!=0)bootSelection.clear(ciphernes_demoboy::BootMode::GameGenie);
    clearRewindHistory();saveInputBindings();updateTasMenuState();toast("Controller I/O model set for next cold boot");
}
void App::toggleFourScore(){
    const bool next=!fourScore();
    if(isNsf()||hasArcade()||ggSessionActive()||tasMode!=TAS_IDLE||avi.isOpen()||
       !hardwareSelectionAllowed(consoleModel(),next)||!ciphernes_set_four_score(core,next)){toast("Four Score requires two standard connected ports and no conflicting accessories");return;}
    if(next)bootSelection.clear(ciphernes_demoboy::BootMode::GameGenie);fourScorePlayer=0;inputExpansion=false;inputBindingPage=0;inputPicker=false;
    capturePort=captureIndex=extCapture=-1;clearRewindHistory();saveInputBindings();updateTasMenuState();
    toast(next?"Four Score connected: four logical pads":"Four Score disconnected");
}
bool App::microphoneDown()const{
    int count=keyboardStateCount;const auto* keys=keyboardState;if(!keys)keys=sdl.GetKeyboardState(&count);
    return microphoneKey!=SDL_SCANCODE_UNKNOWN&&microphoneKey>=0&&microphoneKey<count&&keys&&keys[microphoneKey];
}
void App::selectPortDevice(int port,bool zapper) {
    if(clockSelected()&&(zapper||(clockActive()&&!portConnected[port]))){toast("Clock alignment requires fixed standard/absent pads; close ROM or select Legacy");return;}
    if(fourScore()||(zapper&&consoleModel()==2)){toast("Access unavailable with selected controller hardware");return;}
    if(port==1&&zapper&&hasBasic()){toast("DISCONNECT BASIC KEYBOARD FIRST");return;}
    if (tasMode != TAS_IDLE) { toast("STOP TAS BEFORE CHANGING INPUT"); return; }
    if(extChoice[port]){detachExtended(port);extChoice[port]=0;}
    const bool changed = portZapper[port] != zapper || !portConnected[port] || portMat[port];
    portMat[port]=0;
    ciphernes_set_power_pad_connected(core,port,0);
    if(port==1)ciphernes_set_power_pad_connected(core,2,0);
    if (zapper) { portConnected[port]=true; portZapper[port]=true; }
    else { portConnected[port]=true; portZapper[port]=false; }
    ciphernes_set_standard_pad_connected(core,port,1);
    zapperHeld=zapperClick=false;
    ciphernes_set_zapper_connected(core,port,portZapper[port]);
    if (changed) clearRewindHistory();
    saveInputBindings(); updateTasMenuState();
    toast("PORT " + std::to_string(port+1) + (portZapper[port] ? " ZAPPER" : portConnected[port] ? " CONTROLLER" : " UNPLUGGED"));
}
// The 12 keypad positions are physical cells, left to right, top to bottom.
// Raw joystick buttons 1..12 provide an alternative for USB dance mats.
uint16_t App::readMat(int port) const {
    if(resumeInputGuard||!matFocus || screenMode!=SCREEN_GAME || activeMenu>=0) return 0;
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
    if(clockSelected()&&mode){toast("Select Legacy for mat accessories");return;}
    if(fourScore()||(consoleModel()==2&&mode<3)||(consoleModel()==1&&mode>=3)){toast("Mat conflicts with console hardware");return;}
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
    portMat[port]=mode;portConnected[port]=true;portZapper[port]=false;ciphernes_set_standard_pad_connected(core,port,1);
    clearRewindHistory();saveInputBindings();updateTasMenuState();
    toast(std::string(mode>=3?"FAMILY TRAINER":"POWER PAD")+(mode&1?" SIDE A":" SIDE B")+" - NUMPAD / USB MAT",3000);
}
void App::configureBasic(){
    const bool want=(basicSelection==1||(basicSelection==0&&basicAutoDetected))&&!fourScore()&&consoleModel()!=1;
    if(want){
        if(portMat[1]||portZapper[1]){portMat[1]=0;portZapper[1]=false;ciphernes_set_power_pad_connected(core,1,0);ciphernes_set_power_pad_connected(core,2,0);ciphernes_set_zapper_connected(core,1,0);}
        if(!ciphernes_set_family_keyboard_connected(core,1))toast("KEYBOARD CONFLICTS WITH EXPANSION DEVICE");
    }else ciphernes_set_family_keyboard_connected(core,0);
    basicCapture=true;basicVirtual={};basicMomentary=-1;basicPulse=-1;basicRemapIndex=-1;basicRemap=false;
}
void App::updateBasic(){
    if(!hasBasic())return;
    std::array<uint8_t,9> rows{};
    if(!resumeInputGuard&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0){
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
    if(cmd>=CMD_BASIC_AUTO&&cmd<=CMD_BASIC_OFF){if(cmd!=CMD_BASIC_OFF&&(fourScore()||consoleModel()==1)){toast("Keyboard unavailable with selected console hardware");return;}if((cmd==CMD_BASIC_ON||(cmd==CMD_BASIC_AUTO&&basicAutoDetected))&&(portMat[1]||portZapper[1]||extChoice[2]||extChoice[3])){toast("Disconnect the conflicting port 2 or expansion accessory first");return;}if(!saveTape(false,true))return;basicSelection=cmd-CMD_BASIC_AUTO;configureBasic();clearRewindHistory();saveInputBindings();updateTasMenuState();toast(hasBasic()?"FAMILY BASIC KEYBOARD CONNECTED":"FAMILY BASIC KEYBOARD DISCONNECTED");return;}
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
void App::adjustZapperAim(int& x,int& y)const{
    if(x<0||y<0)return;
    x+=zapperOffsetX;y+=zapperOffsetY;
    if(x<0||x>=NES_W||y<0||y>=NES_H)x=y=-1;
}
void App::updateZappers() {
    int x=-1,y=-1;
    if (!resumeInputGuard && hasZapper() && zapperInside && screenMode==SCREEN_GAME && activeMenu<0) {
        int w=0,h=0,mx=0,my=0; sdl.GetRendererOutputSize(renderer,&w,&h);
        sdl.GetMouseState(&mx,&my); mouseToOutput(mx,my);
        nesAim(gameViewport(w,h),mx,my,x,y);adjustZapperAim(x,y);
        if(pointerOverMenu(mx,my))x=y=-1;
    }
    for (int port=0;port<2;++port) {
        ciphernes_set_zapper_connected(core,port,portZapper[port]);
        if (portZapper[port]) ciphernes_set_zapper_input(core,port,x,y,!resumeInputGuard&&(zapperHeld || zapperClick));
    }
    zapperClick=false;
}
void App::runOneFrame(bool unpaced) {
    if(tasMode==TAS_COUNTDOWN||tasMode==TAS_TAKEOVER)return;
    if(tasMode==TAS_PLAYBACK&&tasPlaybackPosition>=tasFrames.size()){stopTasPlayback(true);return;}
    if(kioskActive()){
        if(!ciphernes_run_frame_with_input(core,readPad(0),0)){paused=true;toast("Demo Boy II stopped");resetAudioQueue(false);return;}
        frameTextureDirty=true;restoredDisplayVisible=false;drainAudio(!muted&&!unpaced,false);return;
    }
    if(isNsf()){
        if(!ciphernes_nsf_is_stopped(core)){ciphernes_run_frame(core);drainAudio(!muted&&!unpaced,false);if(nsfAutoNext&&ciphernes_nsf_elapsed(core)>=nsfTrackEnd())nsfAdvance(1,true);}
        return;
    }
    const bool wasGenieMenu=ggMenuActive();
    if(!wasGenieMenu&&tasMode!=TAS_PLAYBACK){updateMats();updateBasic();updateZappers();updateExtended();}
    // The microphone is cartridge-mounted, independent of controller ports.
    // These keys expose its two switches and a virtual ADC test level; no
    // host audio capture is requested or implied.
    if(ciphernes_has_karaoke_input(core)) {
        const bool active=!resumeInputGuard&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0;
        auto down=[&](int k){return active&&keyboardState&&k<keyboardStateCount&&keyboardState[k];};
        ciphernes_set_karaoke_input(core,uint8_t((down(SDL_SCANCODE_7)?1:0)|(down(SDL_SCANCODE_8)?2:0)),down(SDL_SCANCODE_9)?1:0);
    }
    uint8_t p1 = readPad(0), p2 = readPad(1);
    if(fourScore()){ciphernes_set_controller(core,2,matFocus?readPad(2):0);ciphernes_set_controller(core,3,matFocus?readPad(3):0);}
    if(consoleModel()==2)ciphernes_set_famicom_microphone(core,!resumeInputGuard&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0&&microphoneDown());

    if(tasMode==TAS_RECORDING)tasFrames.push_back(TasInputFrame(p1,p2));
    arcadeFrame();
    const bool replay=tasMode==TAS_PLAYBACK;
    const auto ticks=replay ? tas::runRow(core,tasFrames.at(tasPlaybackPosition),tasPlaybackBoundary) :
                              ciphernes_run_frame_with_input(core,p1,p2);
    if(replay&&!ticks){paused=true;resetAudioQueue(false);toast("Movie frame failed");return;}
    if(replay)++tasPlaybackPosition;
    if(clockActive()&&(!ticks||ciphernes_ntsc_clock_fault(core))){
        paused=true;resetAudioQueue(false);audioScratch.clear();toast("Clock alignment bus forecast stopped; cold reload or select Legacy",5000);updateTitle();return;
    }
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
    if(replay){if(tasPlaybackPosition==tasFrames.size())stopTasPlayback(true);}
    else captureRewindFrame();
}

std::vector<unsigned char> App::captureState(bool persistBatterySave) {
    std::vector<unsigned char> state;
    if (!romLoaded||kioskActive()) return state;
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

std::string App::recoveryPath()const{
    if(virtualSwapActive()||clockSelected())return {};
    if(currentGame.hash.size()!=64||currentGame.hash.find_first_not_of("0123456789abcdef")!=std::string::npos)return {};
    return "SaveState/Recovery/"+currentGame.hash+".nss";
}
void App::saveRecovery(){
    if(kioskActive())return;
    if(clockSelected())return;
    if(!autoRecovery||!romLoaded||isNsf()||tasMode!=TAS_IDLE||avi.isOpen()||ggSessionActive())return;
    const auto path=recoveryPath();if(path.empty())return;
    std::error_code ec;std::filesystem::create_directories("SaveState/Recovery",ec);
    if(!ec)saveState(path);
}
void App::saveState(const std::string& destination) {
    if(tasMode==TAS_PLAYBACK||tasMode==TAS_TAKEOVER||tasMode==TAS_COUNTDOWN){toast("Finish TAS countdown or playback first.");return;}
    if(kioskActive()){toast("Paired Demo Boy II states are not supported");return;}
    if(clockSelected()){toast("Select Legacy to save states");return;}
    if(virtualSwapActive()){toast("Cold reload ROM before saving state");return;}
    if(ggMenuActive()){toast("FINISH GAME GENIE ENTRY FIRST");return;}
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::ostringstream targetStream;targetStream<<"SaveState/"<<romBase<<stateSlot<<".nss";
    const auto target=destination.empty()?targetStream.str():destination;
    if(fileExists(target+".identity")&&checkStateIdentity(target,readBinary(target))<0){toast("STATE IDENTITY MISMATCH - BACK UP THE EXISTING SLOT");return;}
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
    const bool written=writeBinary(target+".tmp",nss)&&std::rename((target+".tmp").c_str(),target.c_str())==0;
    const bool identified=written&&saveStateIdentity(target,nss);
    toast(identified ? (destination.empty()?"SAVED STATE SLOT "+std::to_string(stateSlot):"RECOVERY STATE SAVED") : "COULD NOT WRITE STATE");
}

void App::loadState(const std::string& source) {
    if(tasMode==TAS_PLAYBACK||tasMode==TAS_TAKEOVER||tasMode==TAS_COUNTDOWN){toast("Finish TAS countdown or playback first.");return;}
    if(kioskActive()){toast("Paired Demo Boy II states are not supported");return;}
    if(clockSelected()){toast("Select Legacy to load states");return;}
    if(virtualSwapActive()){toast("Cold reload ROM before loading state");return;}
    if(ggMenuActive()){toast("FINISH GAME GENIE ENTRY FIRST");return;}
    if(!saveTape(false,true))return;
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::ostringstream path; path << "SaveState/" << romBase << stateSlot << ".nss";
    const auto target=source.empty()?path.str():source;
    std::error_code sizeError;auto stateSize=std::filesystem::file_size(target,sizeError);
    if(sizeError||stateSize>64ull*1024*1024){toast("STATE FILE UNAVAILABLE OR TOO LARGE");return;}
    std::vector<unsigned char> bytes = readBinary(target); if (bytes.empty()) { toast("NO STATE IN THIS SLOT"); return; }
    if(checkStateIdentity(target,bytes)<0){toast("STATE IMAGE OR CHECKSUM MISMATCH");return;}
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
                if (prefix <= rs && (count == UINT64_MAX || count <= 20000000ull) &&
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
    if (tasMode == TAS_PLAYBACK || tasMode == TAS_TAKEOVER) { toast("STOP TAS PLAYBACK BEFORE LOADING A STATE", 2800); return; }
    const auto rollback=captureState(false);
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
        resetAudioQueue(!paused); toast(source.empty()?"LOADED STATE SLOT " + std::to_string(stateSlot):"RECOVERY STATE LOADED");
    } else {bool recovered=!rollback.empty()&&restoreState(rollback);toast(recovered?"LOAD STATE FAILED - SESSION RESTORED":"LOAD STATE FAILED - RELOAD ROM");}
}

void App::takeScreenshot() {
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::string prefix = "Screenshots/" + romBase; std::string path = prefix + ".png";
    for (int i = 1; fileExists(path); ++i) path = prefix + "_" + std::to_string(i) + ".png";
    if(isNsf()){int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);std::vector<uint32_t> pixels(size_t(w)*h);bool ok=w>0&&h>0&&sdl.RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,pixels.data(),w*4)==0&&writePng(path,pixels.data(),w,h);toast(ok?"SAVED "+baseName(path):"SCREENSHOT FAILED");return;}
    toast(writePng(path, presentationFrame(core), NES_W, NES_H) ? "SAVED " + baseName(path) : "SCREENSHOT FAILED");
}

void App::toggleRecording() {
    if(clockSelected()){toast("Select Legacy for video recording");return;}
    if(isNsf()){nsfStartWav();return;}
    if (avi.isOpen()) { stopRecording(); return; }
    if (!romLoaded) { toast("NO ROM LOADED"); return; }
    std::string directory = customAviOutput && !customAviDirectory.empty() ? customAviDirectory : "Videos";
    makeDir(directory); std::string prefix = directory + "/" + romBase; std::string path = prefix + ".avi";
    for (int i = 1; fileExists(path); ++i) path = prefix + "_" + std::to_string(i) + ".avi";
    if (avi.open(path, NES_W, NES_H, ciphernes_get_timing_region(core) != 0 ? 50 : 60, audioSampleRate)) { currentVideoPath = path; recordingStartedAt = sdl.GetTicks(); toast("RECORDING STARTED"); updateTitle(); }
    else toast("RECORDING FAILED");
}

void App::stopRecording() {
    if (!avi.isOpen()) return;
    avi.close(); toast("SAVED " + baseName(currentVideoPath), 2200); currentVideoPath.clear(); updateTitle();
}

void App::toggleCheats() {
    if(clockSelected()){toast("Select Legacy to use cheats");return;}
    if(virtualSwapActive()){toast("Cheats unavailable in virtual replacement session");return;}
    if (externalTasPlayback || tasMode==TAS_TAKEOVER) { toast("STOP EXTERNAL TAS FIRST"); return; }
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
namespace {
constexpr const char* demoPath="DemoBoy/Firmware.nes";
ciphernes_demoboy::Firmware readDemoFirmware(const std::string& path){
    ciphernes_demoboy::Firmware f;std::error_code ec;
    if(std::filesystem::file_size(path,ec)!=24592||ec)return f;
    std::vector<uint8_t> data(24592);std::ifstream in(path,std::ios::binary);
    if(in.read(reinterpret_cast<char*>(data.data()),data.size())&&in.peek()==EOF)f.load(std::move(data));
    return f;
}
}
void App::refreshDemoFirmware(){
    auto fresh=readDemoFirmware(demoPath);
    if(fresh.hash!=demoFirmware.hash){demoFirmware=std::move(fresh);uiDirty=true;}
    lastDemoFirmwareCheck=nowSeconds();
}
void App::refreshGameGenie(){
    refreshDemoFirmware();
    ggRomAvailable=!readValidatedGenie(ggInstalledPath).empty();
    if(!ggRomAvailable)bootSelection.clear(ciphernes_demoboy::BootMode::GameGenie);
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
    if(clockSelected()){ggLoadNotice.clear();cheatsEnabled=false;cheats.clear();ciphernes_clear_game_genie(core);return;}
    ggLoadNotice.clear();
    const bool requested=gameGenieSelected()&&!isNsf()&&!ciphernes_is_fds(core)&&!ciphernes_has_nondefault_controller_hardware(core);
    cheatsEnabled=requested&&previouslyEnabled;
    if(cheatsEnabled)loadCheats();else cheats.clear();
    applyCheats();
    if(!requested)return;
    auto image=readValidatedGenie(ggInstalledPath);
    if(image.empty()){refreshGameGenie();ggLoadNotice="GAME GENIE MISSING OR INVALID - NORMAL BOOT";return;}
    if(!ciphernes_begin_game_genie_boot(core,image.data(),uint32_t(image.size())))ggLoadNotice="GAME GENIE UNSUPPORTED FOR THIS CARTRIDGE";
}

#include "vs_dual_desktop.inl"

bool App::virtualSwapCanOpen()const{
    if(clockSelected())return false;
    if(!romLoaded||isNsf()||(screenMode==SCREEN_GAME&&!paused)||tasMode!=TAS_IDLE||avi.isOpen()||ggSessionActive()||hasArcade())return false;
    int status=ciphernes_virtual_swap_status(core);
    return status==CIPHERNES_SWAP_READY||status==CIPHERNES_SWAP_FINISH_INSTRUCTION;
}
bool App::stageVirtualSwap(const std::string& path){
    if(!virtualSwapCanOpen()){toast(ciphernes_virtual_swap_status_text(ciphernes_virtual_swap_status(core)));return false;}
    PreparedRomPath prepared;std::string error;
    if(!prepareRomPath(path,prepared,error,false,true)){toast("Invalid virtual replacement target");return false;}
    auto target=desktop::inspectGame(prepared.corePath,false,true);
    mediaSwapName=prepared.displayBase;cleanupPreparedRom(prepared);
    if(target.hash.size()!=64||target.format=="NSF"){
        toast("Select a valid cartridge or disk image");mediaSwapName.clear();return false;
    }
    mediaSwapHash=target.hash;mediaPendingPath=std::filesystem::absolute(path).string();mediaMode=5;mediaFocus=0;uiDirty=true;
    return true;
}
bool App::confirmVirtualSwap(){
    const auto path=mediaPendingPath,expected=mediaSwapHash;mediaMode=0;mediaPendingPath.clear();mediaSwapHash.clear();mediaSwapName.clear();
    if(!virtualSwapCanOpen()){toast("Virtual replacement no longer ready");return false;}
    PreparedRomPath prepared;std::string error;
    if(!prepareRomPath(path,prepared,error,false,true)){toast("Invalid virtual replacement target");return false;}
    auto target=desktop::inspectGame(prepared.corePath,false,true);
    if(target.hash!=expected||target.hash.empty()){cleanupPreparedRom(prepared);toast("Target changed since confirmation");return false;}
    const auto displayName=prepared.displayBase;
    uint32_t dots=0;
    const int status=ciphernes_virtual_swap_cartridge(core,prepared.corePath.c_str(),&dots);
    cleanupPreparedRom(prepared);
    if(status!=CIPHERNES_SWAP_READY){frameTextureDirty=true;toast(std::string(ciphernes_virtual_swap_status_text(status))+(dots?" (advanced "+std::to_string(dots)+" dots; no replacement)":""));return false;}
    // Finish the old playtime record; the displayed identity is now the
    // verified target. No automatic title/play history or cheats are earned.
    commitPlaytime();pendingPlaySeconds=0;currentGame=target;currentGame.path=path;currentGame.title=displayName;
    romPath=path;romBase=displayName;cheatsEnabled=false;cheats.clear();bootSelection.clear(ciphernes_demoboy::BootMode::GameGenie);
    clearRewindHistory();stateBufferCapacity=0;frameTextureDirty=true;paused=true;
    clearArtwork();updateTasMenuState();returnToGame();resetAudioQueue(false);updateTitle();
    toast("VIRTUAL REPLACEMENT ACTIVE - COLD RELOAD FOR STATES / TAS",4200);return true;
}
void App::inspectDemoBoyFirmware(){
    auto choice=chooseRomFile("Import Demo Boy II firmware",{},false,{"*.nes","*.NES","*.rom","*.ROM","*.bin","*.BIN"});
    if(choice.result!=nesui::NativeChoice::Selected)return;
    importDemoBoyFirmware(choice.path.string());
}
bool App::importDemoBoyFirmware(const std::string& path){
    auto candidate=readDemoFirmware(path);
    if(candidate.original.empty()){toast("Unrecognized or invalid Demo Boy II firmware; installation unchanged",5000);return false;}
    std::error_code ec;std::filesystem::create_directories("DemoBoy",ec);
    if(ec){toast("Demo Boy II firmware directory unavailable");return false;}
    char tmp[]="DemoBoy/.import-XXXXXX";int fd=mkstemp(tmp);
    if(fd<0){toast("Demo Boy II firmware import failed");return false;}
    size_t written=0;while(written<candidate.original.size()){
        auto n=::write(fd,candidate.original.data()+written,candidate.original.size()-written);
        if(n<0&&errno==EINTR)continue;
        if(n<=0)break;
        written+=size_t(n);
    }
    int closed=::close(fd);
    if(written!=candidate.original.size()||closed||readDemoFirmware(tmp).hash!=candidate.hash||std::rename(tmp,demoPath)!=0){
        std::remove(tmp);toast("Demo Boy II firmware import failed");return false;
    }
    refreshGameGenie();toast("Demo Boy II firmware imported: "+candidate.stableId);return true;
}
void App::finishGbArchive(bool select){
    auto path=std::move(gbArchivePending);std::string hash;
    if(select&&mediaFocus>=0&&mediaFocus<int(gbArchiveMembers.size()))hash=gbArchiveMembers[mediaFocus].hash;
    gbArchiveMembers.clear();mediaMode=0;nextFrameAt=nowSeconds();resetAudioQueue(screenMode==SCREEN_GAME&&!paused);
    if(!hash.empty())loadGb(path,hash);
    uiDirty=true;
}
bool App::loadGb(const std::string& path,const std::string& expectedHash){
    refreshGameGenie();
    if(!demoWorkspaceView()){toast("Open Game Boy cartridges from Demo Boy II");return false;}
    if(!demoBoyAvailable()){toast(demoBoyUnavailableReason());return false;}
    desktop::GameEntry entry;std::vector<uint8_t> gb;
    if(desktop::gameBoyArchive(path)){
        std::string error,hash=expectedHash;std::vector<ZipGbMember> members;
        if(hash.empty()){
            if(!listGbRomMembers(path,members,error)){toast(error);return false;}
            if(members.size()>1){
                            gbArchivePending=std::filesystem::absolute(path).string();gbArchiveMembers=std::move(members);
                mediaMode=6;mediaFocus=0;activeMenu=-1;sidebarGroup=-1;beginText(false);resetAudioQueue(false);uiDirty=true;return false;
            }
            hash=members.front().hash;
        }
        ZipRomLoadResult selected;
        if(!loadGbRomMember(path,hash,selected,error)){toast(error);return false;}
        gb=std::move(selected.romData);std::error_code ec;
        auto stamp=std::filesystem::last_write_time(path,ec).time_since_epoch().count();
        entry=desktop::gbArchiveEntry(path,{selected.entryName,hash,uint32_t(gb.size())},0,ec?0:stamp);
    }else{
        entry=desktop::inspectGameBoy(path);
        if(entry.hash.empty()||entry.format!="GB: DMG candidate"||(!expectedHash.empty()&&entry.hash!=expectedHash)){toast("Unsupported, invalid or changed Game Boy cartridge");return false;}
        gb.resize(size_t(entry.bytes));std::ifstream in(path,std::ios::binary);
        if(!in.read(reinterpret_cast<char*>(gb.data()),gb.size())||in.peek()!=EOF||ciphernes_image::sha256(gb.data(),gb.size())!=entry.hash){
            toast("Game Boy cartridge changed during open");return false;
        }
    }
    if(!saveTape(false,true))return false;
    const bool wasNsf=isNsf();
    commitPlaytime();saveRecovery();
    if(!ciphernes_load_demoboy(core,demoFirmware.original.data(),uint32_t(demoFirmware.original.size()),gb.data(),uint32_t(gb.size()),"GBSaves")){
        toast("Demo Boy II launch rejected: unsupported cartridge or save data");return false;
    }
    ciphernes_demoboy_set_dip(core,demoDip);
    stopTasForRomChange();stopRecording();nsfStopWav();clearRewindHistory();
    currentGame=entry;currentGame.path=std::filesystem::absolute(path).string();const bool persisted=gbLibrary.rememberImported(currentGame);if(rememberHistory)gbLibrary.launched(currentGame);
    pendingPlaySeconds=0;romLoaded=true;romPath=path;romBase=entry.title;paused=false;cheatsEnabled=false;cheats.clear();
    pageOrigins.clear();captureUiInput();screenMode=SCREEN_GAME;nsfModeChanged(wasNsf);activatePresentationProfile();
    stateBufferCapacity=0;frameTextureDirty=true;restoredDisplayVisible=false;audioScratch.clear();
    ciphernes_set_audio_enabled(core,!muted);resetAudioQueue(true);nextFrameAt=nowSeconds();updateTasMenuState();updateTitle();
    toast(persisted?"Demo Boy II (experimental): "+entry.title:"Game launched; GB library entry could not be saved");return true;
}
bool App::kioskCommandUnavailable(int cmd)const{
    if(!kioskActive())return false;
    if((cmd>=CMD_TAS_RECORD_INPUTS&&cmd<=CMD_TAS_TAKEOVER)||(cmd>=CMD_PORT1_MAT_A&&cmd<=CMD_TRAINER_B)||(cmd>=CMD_BASIC_AUTO&&cmd<=CMD_TAPE_PANEL))return true;
    switch(cmd){
    case CMD_AUDIO_ALL_ON:case CMD_AUDIO_ALL_OFF:case CMD_APU_PULSE1:case CMD_APU_PULSE2:case CMD_APU_TRIANGLE:case CMD_APU_NOISE:case CMD_APU_DMC:
    case CMD_SAVE_STATE:case CMD_LOAD_STATE:case CMD_SAVE_MANAGER:case CMD_LOAD_RECOVERY:case CMD_CONFIG_CHEATS:case CMD_ENABLE_CHEATS:case CMD_GAME_GENIE:case CMD_VIRTUAL_SWAP:case CMD_OPEN_DUAL:case CMD_EXTENDED_INPUTS:case CMD_RECORD:case CMD_PORT1_ZAPPER:case CMD_PORT2_ZAPPER:case CMD_UI_COMPATIBILITY:return true;
    default:return false;
    }
}
void App::openBrowser(int kind) {
    // Release SDL UI menus before displaying the operating system's dialog.
    activeMenu=-1;sidebarGroup=-1;
    resetAudioQueue(false);
    auto choice=chooseRomFile(kind==10?"Choose virtual replacement image":kind==9?"Import Game Genie ROM":kind==8?"Choose audio output folder":kind==7?"Open NSF":kind==4?"Choose AVI output folder":kind==5?"Open TAS movie":kind==6?"Import FDS BIOS":"Open NES ROM",kind==4?std::filesystem::absolute("Videos"):std::filesystem::path(),(kind==4||kind==8),kind==7?std::vector<const char*>{"*.nsf","*.NSF","*.nsfe","*.NSFE","*.nsf2","*.NSF2","*.zip","*.ZIP"}:kind==5?std::vector<const char*>{"*.ci","*.CI","*.fm2","*.FM2","*.bk2","*.BK2","*.cntas","*.cnmovie","*.autosave"}:(kind==6||kind==9)?std::vector<const char*>{"*.rom","*.bin","*.ROM","*.BIN","*.nes","*.NES"}:std::vector<const char*>{"*.nes","*.NES","*.unf","*.unif","*.fds","*.qd","*.zip","*.ZIP"});
    std::string path;
    if(choice.result==nesui::NativeChoice::Selected) path=choice.path.string();
    else if(choice.result==nesui::NativeChoice::Unavailable){if(std::system("command -v zenity >/dev/null 2>&1")==0||std::system("command -v kdialog >/dev/null 2>&1")==0)path=nativeSelectPath(kind,window);else toast("INSTALL LIBGTK-3-0 OR ZENITY",3500);}
    nextFrameAt=nowSeconds(); resetAudioQueue(screenMode==SCREEN_GAME&&!paused);
    if (path.empty()) return;
    if(kind==10){stageVirtualSwap(path);}
    else if (kind == 9) {importGameGenie(path);}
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
    if(command==CMD_AUTO_RECOVERY)return autoRecovery;
    if(command==CMD_HIGH_CONTRAST)return desktop::highContrast;
    if(command==CMD_ASPECT_CORRECT||command==CMD_PIXEL_INTEGER)return aspectNow()==(command==CMD_ASPECT_CORRECT);
    if(command==CMD_FILTER_LINEAR||command==CMD_FILTER_NEAREST)return filterNow()==(command==CMD_FILTER_LINEAR);
    if(command==CMD_PAUSE_FOCUS)return pauseOnFocus;
    if(command==CMD_UI_VSYNC)return vsyncRequested;
    if(command==CMD_TRACK_PLAYTIME)return trackPlaytime;
    if(command==CMD_LIBRARY_RECURSIVE)return libraryRecursive;
    if(command==CMD_LIBRARY_SCAN_STARTUP)return libraryScanStartup;
    if(command==CMD_LIBRARY_HISTORY)return rememberHistory;
    if(command==CMD_UI_PERF_OVERLAY)return perfOverlay;
    if(command>=CMD_UI_SYSTEM&&command<=CMD_UI_DARK)return desktop::appearance==command-CMD_UI_SYSTEM;
    if(command==CMD_SPRITE_LIMIT_REMOVAL)return removeSpriteLimit;
    if(command==CMD_CUSTOM_PALETTE_TOGGLE)return useCustomPalette;
    if(command==CMD_UI_RGB||command==CMD_UI_COMPOSITE)return requestedCompositeVideo==(command==CMD_UI_COMPOSITE);
    if(command>=CMD_CONSOLE_NES001&&command<=CMD_CONSOLE_HVC001)return consoleModel()==command-CMD_CONSOLE_NES001;
    if(command>=CMD_CLOCK_LEGACY&&command<=CMD_CLOCK_P3)return clockAlignment()==command-CMD_CLOCK_LEGACY;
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
    if (command == CMD_BOOT_GG) return gameGenieSelected();
    if (command == CMD_ENABLE_CHEATS) return cheatsEnabled;
    if (command == CMD_TAS_RESET_BEFORE_INPUT_RECORDING) return tasResetBeforeInputRecording;
    return false;
}

bool App::itemChecked(const MenuItemDef& item) const {
    return menuChecked(item.command);
}

bool App::importCustomPalette(const std::string& path) {
    auto bytes=readPaletteFile(path);
    if (bytes.empty()) { toast("INVALID PALETTE - EXPECTED 192 OR 1536 RGB BYTES"); return false; }
    if (!writeBinary("CustomPalette.pal.tmp",bytes) ||
        std::rename("CustomPalette.pal.tmp","CustomPalette.pal")!=0) {
        std::remove("CustomPalette.pal.tmp"); toast("PALETTE IMPORT FAILED"); return false;
    }
    customPaletteBytes=std::move(bytes);
    useCustomPalette=true;
    applyCustomPalette(core);
    restoredDisplayVisible=false; frameTextureDirty=true;
    if (!saveInputBindings()) toast("PALETTE IMPORTED - COULD NOT SAVE PREFERENCE");
    else toast("CUSTOM PALETTE IMPORTED");
    return true;
}
void App::dispatchCommand(int command) {

    if(command!=CMD_SPEED_CUSTOM)speedEdit=false;
    activeTextField=0; cheatEditMode=0;
    if(librarySearchActive||collectionEditing){beginText(false);collectionEditing=false;}
    uiDirty=true;if(command!=CMD_LIBRARY_CLEAR_HISTORY)confirmClearHistory=false;
    activeMenu=-1;sidebarGroup=-1;
    if((tasMode==TAS_PLAYBACK||tasMode==TAS_TAKEOVER||tasMode==TAS_COUNTDOWN)&&(command==CMD_LOAD_STATE||command==CMD_SAVE_STATE||command==CMD_BOOT_GG||command==CMD_OPEN_DUAL||command==CMD_CONFIG_CHEATS||command==CMD_ENABLE_CHEATS||command==CMD_SOFT_RESET||command==CMD_HARD_RESET)){toast("Take over the movie first.");return;}
    if(kioskCommandUnavailable(command)){toast("Unavailable during Demo Boy II session");return;}
    if(clockCommandUnavailable(command)){toast(romLoaded?"Close ROM and select Legacy for this action":"Select Legacy in System for this action");return;}
    if(clockSelected()&&(command==CMD_BASIC_ON||command==CMD_BASIC_AUTO)){toast("Select Legacy for Family BASIC accessory");return;}
    if((command>=CMD_BASIC_AUTO&&command<=CMD_BASIC_DEFAULTS)||(command>=CMD_TAPE_NEW&&command<=CMD_TAPE_PANEL)){basicCommand(command);return;}

    switch (command) {
        case CMD_ARCADE_COIN1: case CMD_ARCADE_COIN2: case CMD_ARCADE_SERVICE: arcadeRequest(command-CMD_ARCADE_COIN1);break;
        case CMD_ARCADE_SETTINGS: if(hasArcade()){arcadeCancel();openPage(SCREEN_ARCADE);arcadeCapture=-1;}break;
        case CMD_HOME: navigateWorkspace(SCREEN_HOME);break;
        case CMD_LIBRARY: navigateWorkspace(SCREEN_LIBRARY);break;
        case CMD_NSF_LIBRARY: navigateWorkspace(SCREEN_NSF_LIBRARY);break;
        case CMD_NSF_PLAYER: if(isNsf())returnToGame();break;
        case CMD_NSF_FOLDERS: openPage(SCREEN_PREFERENCES);preferencesTab=10;preferenceFocus=-1;break;
        case CMD_CLOSE_ROM: if(romLoaded&&saveTape(false,true)&&flushKiosk()){saveRecovery();bool oldAuto=autoRecovery;autoRecovery=false;stopTasForRomChange();if(tasMode==TAS_RECORDING){autoRecovery=oldAuto;break;}stopRecording();unloadRom();autoRecovery=oldAuto;resetAudioQueue(false);navigateWorkspace(SCREEN_HOME);}break;
        case CMD_ART_PACK_CANCEL: if(artPackBusy){artPackCancel=true;toast("Cancelling artwork import");}break;
        case CMD_ART_PACK_SKIP: if(artPackBusy&&artPackConflicts>0){int expected=0;artPackChoice.compare_exchange_strong(expected,1);}break;
        case CMD_ART_PACK_REPLACE: if(artPackBusy&&artPackConflicts>0){int expected=0;artPackChoice.compare_exchange_strong(expected,2);}break;
        case CMD_ART_PACK: {
            if(artPackBusy||artPackReady){toast("Artwork importer is busy");break;}
            auto c=nesui::NativeChooser().choose("Import image ZIP (must contain Map.xml)",{},false,{"*.zip","*.ZIP"});
            if(c.result==nesui::NativeChoice::Selected){
                if(artPackWorker.joinable())artPackWorker.join();
                artPackBusy=true;artPackReady=false;artPackCancel=false;artPackProgress=0;artPackChoice=0;artPackConflicts=0;
                try{artPackWorker=std::thread([this,path=c.path.string()]{try{artPackResult=desktop::artwork_pack::run(path,false,false,&artPackCancel,&artPackProgress,&artPackChoice,&artPackConflicts);}catch(...){artPackResult={};artPackResult.report="ERROR: resource or filesystem failure\n";}artPackConflicts=0;artPackReady=true;artPackBusy=false;});}
                catch(...){artPackBusy=false;toast("Artwork worker unavailable");}
            }break;}
        case CMD_LIBRARY_IMAGE: libraryImage=(libraryImage+1)%4;clearArtwork();saveInputBindings();break;
        case CMD_ARTWORK_ROTATION: rotationSeconds=rotationSeconds==0?5:rotationSeconds==5?10:rotationSeconds==10?15:0;saveInputBindings();break;

        case CMD_LIBRARY_FOLDERS: openPage(SCREEN_PREFERENCES);preferencesTab=8;preferenceFocus=-1;break;
        case CMD_LIBRARY_ADD: openLibraryFolder();break;
        case CMD_LIBRARY_RESCAN: if(!viewLibrary().start(libraryRecursive))toast("Scan already in progress");break;
        case CMD_LIBRARY_CANCEL: viewLibrary().cancelScan();toast("Library scan cancelled; previous index retained");break;
        case CMD_LIBRARY_RECURSIVE: libraryRecursive=!libraryRecursive;saveInputBindings();break;
        case CMD_LIBRARY_SCAN_STARTUP: libraryScanStartup=!libraryScanStartup;saveInputBindings();break;
        case CMD_LIBRARY_HISTORY: rememberHistory=!rememberHistory;saveInputBindings();break;
        case CMD_LIBRARY_CLEAR_HISTORY: if(!confirmClearHistory){confirmClearHistory=true;break;}viewLibrary().recent.clear();if(!viewLibrary().save())toast("Could not save history");confirmClearHistory=false;break;
        case CMD_FIRMWARE_VERIFY: refreshGameGenie();toast("Firmware status refreshed");break;
        case CMD_ASPECT_CORRECT: case CMD_PIXEL_INTEGER: (profileActive?activeProfile.aspect:aspectCorrect)=command==CMD_ASPECT_CORRECT;persistPresentation();break;
        case CMD_FILTER_NEAREST: case CMD_FILTER_LINEAR: (profileActive?activeProfile.linear:linearFilter)=command==CMD_FILTER_LINEAR;applyVideoFilter();persistPresentation();break;
        case CMD_INPUT_DEADZONE: inputDeadzone=inputDeadzone>=20000?8000:inputDeadzone+4000;saveInputBindings();break;
        case CMD_PROFILE_SAVE: if(romLoaded&&!isNsf()&&!currentGame.hash.empty()){activeProfile={volumeNow(),aspectNow(),filterNow()};profileActive=true;persistPresentation();toast("Presentation profile saved for this image");}break;
        case CMD_UI_SCALE: if(sdl.RenderSetScale){uiScalePercent=uiScalePercent==100?125:uiScalePercent==125?150:uiScalePercent==150?200:100;uiDirty=true;saveInputBindings();}break;
        case CMD_HIGH_CONTRAST: desktop::highContrast=!desktop::highContrast;saveInputBindings();break;
        case CMD_AUTO_RECOVERY: autoRecovery=!autoRecovery;saveInputBindings();break;
        case CMD_LOAD_RECOVERY: if(romLoaded&&!isNsf()&&tasMode==TAS_IDLE&&!recoveryPath().empty()&&fileExists(recoveryPath()))loadState(recoveryPath());else toast("No compatible recovery state available");break;
        case CMD_SCREENSHOT_DISPLAY: if(romLoaded&&!isNsf()){int oldScreen=screenMode;screenMode=SCREEN_GAME;int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto vp=gameViewport(w,h);SDL_Rect region{vp.x,vp.y,vp.w,vp.h};if(vp.w>0&&vp.h>0&&uint64_t(vp.w)*vp.h<=16777216){captureDisplay=true;render(false);captureDisplay=false;std::vector<uint32_t> pixels(size_t(vp.w)*vp.h);std::string prefix="Screenshots/"+romBase+"_display",p=prefix+".png";for(int i=1;fileExists(p);++i)p=prefix+"_"+std::to_string(i)+".png";toast(sdl.RenderReadPixels(renderer,&region,SDL_PIXELFORMAT_ARGB8888,pixels.data(),vp.w*4)==0&&writePng(p,pixels.data(),vp.w,vp.h)?"Displayed viewport saved":"Display screenshot failed");}screenMode=oldScreen;uiDirty=true;}else toast("Resume gameplay before capturing the displayed viewport");break;
        case CMD_PROFILE_CLEAR: if(profileActive){auto& index=desktop::isGameBoy(currentGame)?gbLibrary:library;index.profiles.erase(currentGame.hash);index.save();activatePresentationProfile();toast("Global presentation defaults restored");}break;
        case CMD_PAUSE_FOCUS: pauseOnFocus=!pauseOnFocus;saveInputBindings();break;
        case CMD_TRACK_PLAYTIME: commitPlaytime();trackPlaytime=!trackPlaytime;saveInputBindings();break;
        case CMD_AUDIO_DEVICE: pickAudioDevice();break;
        case CMD_AUDIO_LATENCY: if(!romLoaded){latencySamples=latencySamples==1024?512:latencySamples==512?2048:1024;pickAudioDevice(false);}break;
        case CMD_UI_VSYNC: vsyncRequested=!vsyncRequested;saveInputBindings();toast("Restart CipherNES to apply VSync");break;
        case CMD_WINDOW_SCALE: {auto resize=reinterpret_cast<void(*)(SDL_Window*,int,int)>(dlsym(sdl.library,"SDL_SetWindowSize"));if(!fullscreen&&resize){windowScale=windowScale==4?2:windowScale+1;resize(window,SIDEBAR_W+std::max(900,NES_W*windowScale),std::max(650,NES_H*windowScale+28+STATUS_BAR_H));}}break;
        case CMD_REWIND_MEMORY: if(!rewindHeld){rewindMemory=rewindMemory==256?32:rewindMemory*2;rewindHistory.configure(rewindMemory,ciphernes_rewind::kRewindMaxFrames);saveInputBindings();}break;
        case CMD_INPUT_DIAGNOSTICS: navigateWorkspace(SCREEN_INPUT_DIAGNOSTICS);break;
        case CMD_SCREENSHOT_RAW: if(romLoaded&&!isNsf()){std::string prefix="Screenshots/"+romBase+"_raw",p=prefix+".png";for(int i=1;fileExists(p);++i)p=prefix+"_"+std::to_string(i)+".png";toast(writePng(p,ciphernes_get_framebuffer(core),NES_W,NES_H)?"Raw framebuffer saved":"Screenshot failed");}break;
        case CMD_SAVE_BACKUP: case CMD_SAVE_IMPORT: case CMD_SAVE_EXPORT: saveDataAction(command);break;

        case CMD_SAVE_MANAGER: if(virtualSwapActive()){toast("Cold reload ROM before using save states");break;}if(romLoaded&&!isNsf()&&!ggMenuActive())navigateWorkspace(SCREEN_SAVE_MANAGER);break;
        case CMD_ROM_DETAILS: if(romLoaded)navigateWorkspace(SCREEN_ROM_DETAILS);break;
        case CMD_PERFORMANCE: navigateWorkspace(SCREEN_PERFORMANCE);break;
        case CMD_UI_PERF_OVERLAY: perfOverlay=!perfOverlay;saveInputBindings();break;
        case CMD_FRAME_STEP: if(romLoaded&&!isNsf()&&!ggMenuActive()&&tasMode==TAS_IDLE&&!avi.isOpen()){paused=true;resetAudioQueue(false);runOneFrame(true);updateTitle();}break;
        case CMD_VOLUME_UP: case CMD_VOLUME_DOWN: (profileActive?activeProfile.volume:masterVolume)=std::clamp(volumeNow()+(command==CMD_VOLUME_UP?5:-5),0,100);persistPresentation();break;
        case CMD_PREFERENCES: openPage(SCREEN_PREFERENCES);preferenceFocus=-1;refreshGameGenie();break;
        case CMD_SHORTCUTS: openPage(SCREEN_SHORTCUTS);break;
        case CMD_UI_COMPATIBILITY: {
            if(tasMode!=TAS_IDLE){toast("STOP TAS FIRST");break;}
            auto old=ciphernes_active_compatibility_profile(core);
            if(!ciphernes_set_compatibility_mode(core,!ciphernes_get_compatibility_mode(core))){
                toast("CLOSE ROM BEFORE CHANGING COMPATIBILITY");break;
            }
            if(old!=ciphernes_active_compatibility_profile(core)){
                clearRewindHistory();resetAudioQueue(!paused);syncArcade();updateTasMenuState();
                toast("COMPATIBILITY CHANGED: GAME RESTARTED");
            }
            if(!saveInputBindings())toast("COULD NOT SAVE COMPATIBILITY SETTING");
            break;
        }
        case CMD_UI_STATUS: desktop::statusBar=!desktop::statusBar;saveInputBindings();break;
        case CMD_UI_SYSTEM: case CMD_UI_LIGHT: case CMD_UI_DARK: desktop::appearance=command-CMD_UI_SYSTEM;saveInputBindings();break;
        case CMD_SPRITE_LIMIT_REMOVAL:
            if (spriteLimitOptionAvailable()) {
                removeSpriteLimit=!removeSpriteLimit; applySpriteLimit(core);
                restoredDisplayVisible=false; frameTextureDirty=true;
                if(!saveInputBindings())toast("COULD NOT SAVE SPRITE LIMIT PREFERENCE");
                else toast(removeSpriteLimit?"SPRITE LIMIT REMOVAL ON":"HARDWARE SPRITE LIMIT ON");
            } break;
        case CMD_CUSTOM_PALETTE_TOGGLE:
            if (!customPaletteBytes.empty() && !requestedCompositeVideo) {
                useCustomPalette=!useCustomPalette; applyCustomPalette(core); restoredDisplayVisible=false; frameTextureDirty=true;
                if (!saveInputBindings()) toast("COULD NOT SAVE PALETTE PREFERENCE");
            } break;
        case CMD_CUSTOM_PALETTE_IMPORT: {
            resetAudioQueue(false);
            auto c=nesui::NativeChooser().choose("Import NES RGB palette",{},false,{"*.pal","*.PAL"});
            if (c.result==nesui::NativeChoice::Selected) importCustomPalette(c.path.string());
            else if (c.result==nesui::NativeChoice::Unavailable) toast("FILE CHOOSER UNAVAILABLE");
            resetAudioQueue(!paused); break;
        }
        case CMD_UI_RGB: case CMD_UI_COMPOSITE: if(!romLoaded){requestedCompositeVideo=command==CMD_UI_COMPOSITE;ciphernes_enable_composite_video(core,requestedCompositeVideo);applyCustomPalette(core);applySpriteLimit(core);}break;
        case CMD_VIRTUAL_SWAP: if(virtualSwapCanOpen())openBrowser(10);else toast("Suspend a RAM-resident session before virtual replacement");break;
        case CMD_CONSOLE_NES001: case CMD_CONSOLE_NES101: case CMD_CONSOLE_HVC001: selectConsoleModel(command-CMD_CONSOLE_NES001);break;
        case CMD_CLOCK_ALIGN_PAGE:openPage(SCREEN_CLOCK_ALIGNMENT);break;
        case CMD_CLOCK_LEGACY:case CMD_CLOCK_P0:case CMD_CLOCK_P1:case CMD_CLOCK_P2:case CMD_CLOCK_P3:selectClockAlignment(command-CMD_CLOCK_LEGACY);break;
        case CMD_UI_NTSC: case CMD_UI_PAL: case CMD_UI_DENDY: if(!romLoaded&&ciphernes_set_timing_region(core,command-CMD_UI_NTSC)){requestedTimingRegion=command-CMD_UI_NTSC;updateTitle();}else toast("Region unavailable for current console or session");break;
        case CMD_UI_MMC3_AUTO: case CMD_UI_MMC3_NEC: case CMD_UI_MMC3_SHARP: if(!romLoaded)requestedMmc3IrqProfile=command==CMD_UI_MMC3_AUTO?-1:command==CMD_UI_MMC3_NEC?1:0;break;
        case CMD_UI_PORT1: case CMD_UI_PORT2: preferencesPort=command-CMD_UI_PORT1;break;
        case CMD_LOAD_ROM: openBrowser(0);break;
        case CMD_DEMOBOY_WORKSPACE: refreshDemoFirmware();if(demoFirmwareInstalled()||kioskActive())navigateWorkspace(SCREEN_DEMOBOY);else toast(demoBoyUnavailableReason());break;
        case CMD_DEMOBOY_RETURN: if(kioskActive())returnToGame();break;
        case CMD_DEMOBOY_CLOSE: if(kioskActive()){dispatchCommand(CMD_CLOSE_ROM);if(!romLoaded&&demoFirmwareInstalled())navigateWorkspace(SCREEN_DEMOBOY);}break;
        case CMD_LOAD_GB: refreshDemoFirmware();if(!demoWorkspaceView()||!demoBoyAvailable()){toast(demoWorkspaceView()?demoBoyUnavailableReason():"Open Demo Boy II first");break;}else{
            auto choice=chooseRomFile("Load GB ROM",{},false,{"*.gb","*.GB","*.gbc","*.GBC","*.zip","*.ZIP"});
            if(choice.result==nesui::NativeChoice::Selected)loadGb(choice.path.string());break;}
        case CMD_DEMOBOY_IMPORT: inspectDemoBoyFirmware();break;
        case CMD_DEMOBOY_TIMER: demoDip=demoDip==6?0:demoDip==4?6:demoDip+1;ciphernes_demoboy_set_dip(core,demoDip);toast("Kiosk timer applies after firmware reset");break;
        case CMD_OPEN_DUAL: openDualDesktop(); break;
        case CMD_IMPORT_GG: openBrowser(9);break;
        case CMD_BOOT_GG: if(virtualSwapActive()||ciphernes_has_nondefault_controller_hardware(core)){toast("Game Genie requires default controller hardware");break;}refreshGameGenie();if(ggRomAvailable){bootSelection.select(ciphernes_demoboy::BootMode::GameGenie,ggRomAvailable);toast(gameGenieSelected()?"GAME GENIE BOOT ENABLED":"GAME GENIE BOOT DISABLED");}break;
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
        case CMD_SOFT_RESET: if(virtualSwapActive()){toast("Cold reload ROM to reset virtual replacement");break;}if(externalTasPlayback||tasMode==TAS_TAKEOVER){toast("STOP EXTERNAL TAS FIRST");break;} if(isNsf()){nsfSelect(ciphernes_nsf_get_track(core));break;} if (romLoaded) { ciphernes_reset_soft(core); arcadeCancel(); syncArcade(); clearRewindHistory(); resetAudioQueue(!paused); toast("SOFT RESET"); } break;
        case CMD_HARD_RESET: if(virtualSwapActive()){toast("Cold reload ROM to reset virtual replacement");break;}if(externalTasPlayback||tasMode==TAS_TAKEOVER){toast("STOP EXTERNAL TAS FIRST");break;} if(isNsf()){nsfSelect(ciphernes_nsf_get_track(core));break;} if (romLoaded) { ciphernes_reset_hard(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); resetAudioQueue(!paused); toast("HARD RESET"); } break;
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
        case CMD_QUIT: if(saveTape(false,true)&&flushKiosk())running = false; break;
        case CMD_PORT1_NONE: case CMD_PORT2_NONE: { if(clockActive()){toast("Close ROM before changing measured controller topology");break;} if(tasMode!=TAS_IDLE){toast("STOP TAS FIRST");break;} int p=command-CMD_PORT1_NONE; if(fourScore()||consoleModel()==2||!ciphernes_set_standard_pad_connected(core,p,0)){toast("Hardwired or adapter controller cannot be disconnected");break;}detachExtended(p);extChoice[p]=0;portConnected[p]=portZapper[p]=false; portMat[p]=0;ciphernes_set_power_pad_connected(core,p,0);if(p==1)ciphernes_set_power_pad_connected(core,2,0); zapperHeld=zapperClick=false; ciphernes_set_zapper_connected(core,p,0); clearRewindHistory(); saveInputBindings(); updateTasMenuState(); break; }
        case CMD_PORT1_MAT_A: case CMD_PORT1_MAT_B: case CMD_PORT2_MAT_A: case CMD_PORT2_MAT_B: selectMat((command-CMD_PORT1_MAT_A)/2,1+(command-CMD_PORT1_MAT_A)%2);break;
        case CMD_TRAINER_A: case CMD_TRAINER_B: selectMat(1,3+command-CMD_TRAINER_A);break;
        case CMD_PORT1_CONTROLLER: selectPortDevice(0,false); break;
        case CMD_PORT1_ZAPPER: selectPortDevice(0,true); break;
        case CMD_PORT2_CONTROLLER: selectPortDevice(1,false); break;
        case CMD_PORT2_ZAPPER: selectPortDevice(1,true); break;
        case CMD_PAUSE: if(isNsf()){dispatchCommand(CMD_NSF_PLAY);break;} if(tasMode!=TAS_COUNTDOWN&&tasMode!=TAS_TAKEOVER){paused=!paused; resetAudioQueue(!paused); nextFrameAt=nowSeconds(); updateTitle();} break;
        case CMD_EXTENDED_INPUTS: case CMD_CONFIG_CONTROLLER_INPUT: mouseCapture(false);releaseExtendedPiano();openPage(SCREEN_CONTROLLER);inputExpansion=command==CMD_EXTENDED_INPUTS;extSelected=inputExpansion?2:controllerTab;inputPicker=false;inputPendingSlot=-1;inputHintConfirm=false;inputBindingPage=0;inputFocus=-1;capturePort=captureIndex=extCapture=-1;break;
        case CMD_BASIC_CONFIG: openPage(SCREEN_INPUT_SETUP);break;

        case CMD_RECORD_WITH_TOAST: recordWithToast = !recordWithToast; saveInputBindings(); break;
        case CMD_RECORD_WITH_TIMER: recordWithTimer = !recordWithTimer; saveInputBindings(); break;
        case CMD_CUSTOM_AVI: openBrowser(4); break;
        case CMD_DEFAULT_AVI: customAviDirectory.clear(); customAviOutput=false; saveInputBindings(); toast("DEFAULT AVI FOLDER"); break;
        case CMD_SPEED_100: case CMD_SPEED_50: case CMD_SPEED_25: case CMD_SPEED_RESET:
            speedPercent=command==CMD_SPEED_50?50:command==CMD_SPEED_25?25:100;nextFrameAt=nowSeconds();resetAudioQueue(false);updateTitle();break;
        case CMD_SPEED_CUSTOM:
            // Bounded percentage entry changes host pacing only; use native regional cadence.
            speedEdit=true;speedEntry.clear();break;
        case CMD_AUDIO_ALL_ON: case CMD_AUDIO_ALL_OFF: apuMask=command==CMD_AUDIO_ALL_ON?31:0;if(isNsf())nsfMask=apuMask;saveInputBindings();ciphernes_set_apu_channel_mask(core,apuMask);break;
        case CMD_WINDOWED: setFullscreenMode(false, false); break;
        case CMD_FULLSCREEN: setFullscreenMode(true, false); break;
        case CMD_FULLSCREEN_STRETCHED: setFullscreenMode(true, true); break;
        case CMD_MUTE: muted = !muted; if(isNsf())nsfMuted=muted;saveInputBindings(); ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0); resetAudioQueue(!muted && !paused); break;
        case CMD_APU_PULSE1: case CMD_APU_PULSE2: case CMD_APU_TRIANGLE: case CMD_APU_NOISE: case CMD_APU_DMC:
            apuMask ^= uint8_t(1u << (command - CMD_APU_PULSE1)); if(isNsf())nsfMask=apuMask;saveInputBindings(); ciphernes_set_apu_channel_mask(core, apuMask); break;
        case CMD_SAVE_STATE: saveState(); break; case CMD_LOAD_STATE: loadState(); break;
        case CMD_STATE_SLOT_1: case CMD_STATE_SLOT_2: case CMD_STATE_SLOT_3: case CMD_STATE_SLOT_4: case CMD_STATE_SLOT_5:
            stateSlot = command - CMD_STATE_SLOT_1 + 1; saveInputBindings(); toast("STATE SLOT " + std::to_string(stateSlot)); break;
        case CMD_SCREENSHOT: if(isNsf()&&screenMode!=SCREEN_GAME){int old=screenMode;screenMode=SCREEN_GAME;render(false);takeScreenshot();screenMode=old;uiDirty=true;}else takeScreenshot();break; case CMD_RECORD: if (!avi.isOpen()) toggleRecording(); break; case CMD_STOP_RECORDING: stopRecording(); break;
        case CMD_TAS_RECORD_INPUTS: startTasRecording(); break;
        case CMD_TAS_STOP_RECORDING_INPUTS: stopTasRecording(); break;
        case CMD_TAS_VIEW_RECORDED_INPUTS:if(tasBlocked().empty())openBrowser(5);else toast(tasBlocked());break;
        case CMD_TAS_STOP_VIEWING_INPUTS: case CMD_TAS_TAKEOVER: takeoverTas();break;
        case CMD_TAS_RESET_BEFORE_INPUT_RECORDING:
            if (romLoaded && tasMode == TAS_IDLE) tasResetBeforeInputRecording = !tasResetBeforeInputRecording;
            break;
        case CMD_CONFIG_CHEATS: if(isNsf())cheats.clear();else loadCheats();openPage(SCREEN_CHEATS);selectedCheat=cheats.empty()?-1:0;refreshGameGenie();break;
        case CMD_GAME_GENIE: openPage(SCREEN_GAME_GENIE); activeTextField = 3; ggStatus.clear(); break;
        case CMD_ENABLE_CHEATS: toggleCheats(); break;
        case CMD_INFO: openPage(SCREEN_INFO); break;
    }
}

static int inputRowH(int h){return std::max(22,std::min(30,(h-STATUS_BAR_H-218)/(8+SPECIAL_ACTION_COUNT)));}
static SDL_Rect inputArea(int w,int h){int cw=std::min(w-48,760);return {(w-cw)/2,102,cw,h-STATUS_BAR_H-172};}
static SDL_Rect inputTab(int w,int h,int p){auto r=inputArea(w,h);return {r.x+p*114, r.y,108,30};}
static void drawCipherCheckbox(SDLApi& sdl,SDL_Renderer* renderer,SDL_Rect box,const std::string& label,bool checked,bool enabled){
    auto& t=desktop::theme();borderUi(sdl,renderer,box,enabled?t.border:t.disabled);
    if(checked&&enabled){fillUi(sdl,renderer,box,t.accent);sdl.SetRenderDrawColor(renderer,255,255,255,255);sdl.RenderDrawLine(renderer,box.x+5,box.y+12,box.x+10,box.y+17);sdl.RenderDrawLine(renderer,box.x+10,box.y+17,box.x+19,box.y+5);}
    auto c=enabled?t.text:t.disabled;drawText(sdl,renderer,box.x+34,box.y+4,label,2,c.r,c.g,c.b);
}
static SDL_Rect inputPeripheral(int w,int h,int i){auto r=inputArea(w,h);int cw=(r.w-16)/3;return {r.x+i*(cw+8),42,cw,30};}
static SDL_Rect inputTop(int w,int h,int i){auto r=inputArea(w,h);return {r.x+r.w-340+i*174,5,166,30};}
static SDL_Rect inputDevice(int w,int h){auto r=inputArea(w,h);return {r.x+236,r.y,r.w-236,30};}
static SDL_Rect inputCell(int w,int h,int p,int i,bool pad){(void)p;auto r=inputArea(w,h);int kx=r.x+r.w*36/100,kw=r.w*29/100;return {pad?kx+kw+8:kx,160+i*inputRowH(h),pad?r.x+r.w-kx-kw-8:kw,inputRowH(h)-3};}
static SDL_Rect inputBottom(int w,int h,int i){auto r=inputArea(w,h);int bw=(r.w-24)/4;return {r.x+i*(bw+8),h-STATUS_BAR_H-50,bw,34};}
bool App::pointerOverMenu(int x,int y) const {
    int w=0,h=0;uiDimensions(w,h);
    return (sidebarVisible()&&x>=0&&x<SIDEBAR_W)||activeMenu>=0||
        (fullscreen&&screenMode==SCREEN_GAME&&fullscreenControlsVisible(w)&&x>=w-184&&y>=0&&y<44);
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
    activeMenu=-1;sidebarGroup=-1;
    lastMenuHover = sdl.GetTicks();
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

void App::handleMouseMotion(int x,int y){mouseX=x;mouseY=y;lastMenuHover=sdl.GetTicks();uiDirty=true;}
void App::handleMouseDown(int x,int y){
    mouseX=x;mouseY=y;int w=0,h=0;uiDimensions(w,h);
    if(mediaMode&&mediaDialogClick(x,y,w,h))return;
    if(sidebarClick(x,y,w,h))return;
    if(!workspaceScreen()){x-=reservedSidebar();w-=reservedSidebar();}
    handleContentMouseDown(x,y,w,h);
}
void App::handleContentMouseDown(int x,int y,int outW,int outH){
    if(workspaceScreen()){workspaceClick(x,y,outW,outH);return;}

    if(screenMode==SCREEN_ARCADE){arcadeClick(x,y,outW,outH);return;}
    if(screenMode==SCREEN_PREFERENCES||screenMode==SCREEN_SHORTCUTS){desktopScreenClick(x,y,outW,outH);return;}
    if(hasBasic()&&tapePanel&&screenMode==SCREEN_GAME&&tapePanelClick(x,y,outW,outH))return;
    if(hasBasic()&&basicOverlay&&screenMode==SCREEN_GAME&&basicClick(x,y,outW,outH))return;
    if(isNsf()&&screenMode==SCREEN_GAME&&nsfClick(x,y,outW,outH))return;
    if(screenMode==SCREEN_CONTROLLER){inputClick(x,y,outW,outH);return;}
    if (screenMode == SCREEN_CHEATS) {
        if(!cheatEditMode&&pointInRect(x,y,{24,82,250,32})){if(romLoaded&&!isNsf()&&!ggMenuActive())dispatchCommand(CMD_ENABLE_CHEATS);return;}
        if(!cheatEditMode&&pointInRect(x,y,{286,82,330,32})){if(ggRomAvailable)dispatchCommand(CMD_BOOT_GG);return;}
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
            if (b == 0 && romLoaded&&!isNsf()&&!ggMenuActive()) { cheatEditMode = 1; editCheatName.clear(); editCheatCode.clear(); activeTextField = 1; }
            else if (b == 1 && selectedCheat >= 0) { cheats.erase(cheats.begin() + selectedCheat); selectedCheat = cheats.empty() ? -1 : std::min(selectedCheat, int(cheats.size()) - 1); saveCheats(); applyCheats(); }
            else if (b == 2 && selectedCheat >= 0) { cheatEditMode = 2; editCheatName = cheats[selectedCheat].name; editCheatCode = cheats[selectedCheat].code; activeTextField = 1; }
            else if (b == 3) { if (selectedCheat >= 0) ggCode = cheats[selectedCheat].code; openPage(SCREEN_GAME_GENIE); activeTextField = 3; }
            else if (b == 4 &&romLoaded&&!isNsf()) { if(virtualSwapActive()){toast("Cold reload ROM to reset virtual replacement");return;}if(externalTasPlayback||tasMode==TAS_TAKEOVER){toast("STOP EXTERNAL TAS FIRST");return;} if(romLoaded){ciphernes_reset_hard(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); }returnToGame();toast("HARD RESET"); }
            else if(b==5){returnPage(); activeTextField=0;}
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
            else if (b == 3) { if (!romLoaded||isNsf()) toast("LOAD A GAME ROM FIRST"); else { loadCheats(); GameGenieCheat c; c.name="Game Genie Code";c.code=ggCode;c.enabled=true;cheats.push_back(c);saveCheats();applyCheats();toast("ADDED TO CHEATS"); } }
            else {returnPage(); activeTextField=0;}
        }
        return;
    }
    if (screenMode == SCREEN_INFO && pointInRect(x,y,{20,outH-STATUS_BAR_H-50,outW-40,34})) { returnPage(); }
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
    if(tasMode==TAS_PLAYBACK&&screenMode==SCREEN_GAME&&activeMenu<0&&!ctrl&&
       key!=SDL_SCANCODE_UNKNOWN&&key!=SDL_SCANCODE_ESCAPE&&
       (key==specialKeys[0][TAS_TAKEOVER_SPECIAL]||key==specialKeys[1][TAS_TAKEOVER_SPECIAL])){
        takeoverTas();return;
    }
    if(mediaMode&&mediaDialogKey(event))return;
    if(capturePort<0&&extCapture<0&&arcadeCapture<0&&!activeTextField&&!(screenMode==SCREEN_GAME&&hasBasic()&&basicCapture)&&sidebarKey(event))return;
    if(ctrl&&key==SDL_SCANCODE_O&&screenMode!=SCREEN_GAME&&activeMenu<0&&capturePort<0&&extCapture<0&&arcadeCapture<0&&!activeTextField){dispatchCommand(demoWorkspaceView()?CMD_LOAD_GB:CMD_LOAD_ROM);return;}
    if(screenMode==SCREEN_CONTROLLER&&microphoneCapture&&activeMenu<0){if(key==SDL_SCANCODE_ESCAPE){microphoneCapture=false;return;}if(key>=SDL_SCANCODE_F1&&key<=SDL_SCANCODE_F12){toast("Function key reserved");return;}microphoneKey=key==SDL_SCANCODE_BACKSPACE?SDL_SCANCODE_UNKNOWN:key;microphoneCapture=false;return;}
    if(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&activeMenu<0){if(key==SDL_SCANCODE_ESCAPE)extCapture=-1;else if(!extCapturePad){if(key>=SDL_SCANCODE_F1&&key<=SDL_SCANCODE_F12){toast("Function key reserved");return;}extKeys[extSelected][extCapture]=key==SDL_SCANCODE_BACKSPACE?0:key;extCapture=-1;saveInputBindings();}return;}
    if(screenMode==SCREEN_ARCADE && activeMenu<0){
        if(key==SDL_SCANCODE_ESCAPE){if(arcadeCapture>=0)arcadeCapture=-1;else returnPage();return;}
        if(arcadeCapture>=0&&!arcadeCapturePad){if(key==SDL_SCANCODE_BACKSPACE)key=SDL_SCANCODE_UNKNOWN;if(arcadeKeyAllowed(arcadeCapture,key)){arcadeKeys[arcadeCapture]=key;arcadeCapture=-1;toast(saveInputBindings()?"ARCADE BINDING SAVED":"SAVE FAILED");}else toast("KEY RESERVED OR ALREADY BOUND");}
        return;
    }
    if (capturePort >= 0 && captureIndex >= 0) {
        if (key == SDL_SCANCODE_ESCAPE) { capturePort = captureIndex = -1; toast("ESC RESERVED FOR DISPLAY MODES"); return; }
        if(capturePad)return;
        if (captureIndex>=MAT_BINDING_BASE){if(scancodeName(key)=="Unassigned"){toast("UNSUPPORTED KEY");return;}matKeys[capturePort][captureIndex-MAT_BINDING_BASE]=key;}
        else if (captureIndex < 8) controllerKeys[capturePort][captureIndex] = key; else specialKeys[capturePort][captureIndex - 8] = key;
        toast(bindingConflict(capturePort,captureIndex,false)?"SHARED KEY BINDING: CHECK DUPLICATES":"BOUND TO "+scancodeName(key)); capturePort = captureIndex = -1; return;
    }
    if(screenMode==SCREEN_CONTROLLER&&inputKey(event))return;
    if(screenMode==SCREEN_GAME&&isNsf()&&nsfTimingEdit){nsfEditTiming(event);return;}
    if (activeTextField) { editActiveText(event); return; }
    if(workspaceScreen()&&workspaceKey(event))return;
    if(screenMode==SCREEN_PREFERENCES&&key!=SDL_SCANCODE_ESCAPE){
        if((preferencesTab==8||preferencesTab==10||preferencesTab==14)&&(key==SDL_SCANCODE_PAGEUP||key==SDL_SCANCODE_PAGEDOWN)){preferenceFocus=-1;folderPage=std::clamp(folderPage+(key==SDL_SCANCODE_PAGEUP?-1:1),0,std::max(0,int(viewLibrary().roots.size())-1));return;}
        if((preferencesTab==8||preferencesTab==10||preferencesTab==14)&&key==SDL_SCANCODE_DELETE&&preferenceFocus>=int(preferenceItems().size())){removeLibraryFolder(preferenceFocus-int(preferenceItems().size()));preferenceFocus=-1;return;}

        if(preferencesTab==6&&(key==SDL_SCANCODE_N||key==SDL_SCANCODE_P)){
            int outW=0,outH=0;uiDimensions(outW,outH);
            const int n=ciphernes_compatibility_entry_count(),per=compatibilityPageSize(outW,outH,n),pages=(n+per-1)/per;
            compatibilityPage=(compatibilityPage+(key==SDL_SCANCODE_N?1:-1)+pages)%pages;return;
        }
        if(key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT){const int order[]={0,8,10,14,1,13,2,3,4,7,5,9,6,11,12};auto pos=std::find(std::begin(order),std::end(order),preferencesTab)-std::begin(order);preferencesTab=order[(pos+(key==SDL_SCANCODE_RIGHT?1:14))%15];preferenceFocus=-1;confirmClearHistory=false;if(preferencesTab==9)refreshGameGenie();}
        else if(key==SDL_SCANCODE_DOWN||key==SDL_SCANCODE_UP||key==SDL_SCANCODE_TAB){auto items=preferenceItems();const int n=int(items.size())+((preferencesTab==8||preferencesTab==10||preferencesTab==14)&&!viewLibrary().scanning()?int(viewLibrary().roots.size()):0);if(n){int direction=(key==SDL_SCANCODE_UP||(key==SDL_SCANCODE_TAB&&(event.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))))?-1:1;if(preferenceFocus<0&&direction<0)preferenceFocus=0;for(int i=0;i<n;++i){preferenceFocus=(preferenceFocus+direction+n)%n;if(preferenceFocus>=int(items.size())||items[preferenceFocus].enabled)break;}}}
        else if(key==SDL_SCANCODE_RETURN){auto items=preferenceItems();if(preferenceFocus>=0&&preferenceFocus<int(items.size())&&items[preferenceFocus].enabled)dispatchCommand(items[preferenceFocus].command);}return;
    }
    if (screenMode != SCREEN_GAME) { if (key == SDL_SCANCODE_ESCAPE) {if(screenMode==SCREEN_PREFERENCES){returnFromPreferences();return;}returnPage();} return; }
    if(!ctrl&&!isNsf()&&consoleModel()==2&&key==microphoneKey)return;
    if(hasBasic()){
        if(basicRemapIndex>=0){if(key!=SDL_SCANCODE_F11&&key!=SDL_SCANCODE_F12){basicMap[basicRemapIndex]=key;saveInputBindings();toast("KEY MAPPING SAVED");}basicRemapIndex=-1;return;}
        if(key==SDL_SCANCODE_F12){basicCapture=!basicCapture;basicVirtual={};basicMomentary=-1;basicPulse=-1;toast(basicCapture?"BASIC KEYBOARD CAPTURED":"HOST SHORTCUTS ENABLED");return;}
        if(basicCapture&&key!=SDL_SCANCODE_F11)return;
    }
    if(ctrl&&key==SDL_SCANCODE_F7&&hasExtended()){extMouseRelative=!extMouseRelative;mouseCapture(extMouseRelative);saveInputBindings();toast(extMouseRelative?"MOUSE CAPTURE ENABLED":"MOUSE CAPTURE RELEASED");return;}
    if(!ctrl&&hasExtended()){if(extChoice[0]==10&&(key==SDL_SCANCODE_SPACE||(key>=SDL_SCANCODE_1&&key<=SDL_SCANCODE_8)))return;if(extChoice[0]==10&&std::find(std::begin(pianoKeys),std::end(pianoKeys),key)!=std::end(pianoKeys))return;for(int i=0;i<4;++i)if(extChoice[i])for(int j=0;j<10;++j)if(extKeys[i][j]==key)return;}
    if(!ctrl && !isNsf() && hasMat()){for(int p=0;p<2;++p)if(portMat[p])for(auto k:matKeys[p])if(k==key)return;}
    if (ctrl && key == SDL_SCANCODE_F1) {openSidebar();return;}
    if (ctrl && key == SDL_SCANCODE_O) { dispatchCommand(CMD_LOAD_ROM); return; }
    if(isNsf()){
        if(key==SDL_SCANCODE_ESCAPE&&nsfInfoDialog){nsfInfoDialog=false;return;}
        int cmd=0;
        if(key==SDL_SCANCODE_LEFT)cmd=CMD_NSF_PREV;else if(key==SDL_SCANCODE_RIGHT)cmd=CMD_NSF_NEXT;else if(key==SDL_SCANCODE_SPACE)cmd=CMD_NSF_PLAY;else if(key==SDL_SCANCODE_F2)cmd=CMD_NSF_RESTART;else if(key==SDL_SCANCODE_S)cmd=CMD_NSF_STOP;else if(key==SDL_SCANCODE_M)cmd=CMD_MUTE;else if(key==SDL_SCANCODE_EQUALS)cmd=CMD_NSF_VOLUME_UP;else if(key==SDL_SCANCODE_MINUS)cmd=CMD_NSF_VOLUME_DOWN;else if(key==SDL_SCANCODE_F10)cmd=CMD_NSF_WAV;else if(key==SDL_SCANCODE_F12)cmd=CMD_NSF_WAV_STOP;else if(key==SDL_SCANCODE_F9)cmd=CMD_SCREENSHOT;
        if(cmd){dispatchCommand(cmd);return;}if(key!=SDL_SCANCODE_ESCAPE&&key!=SDL_SCANCODE_F11)return;
    }
    if (ctrl && key == SDL_SCANCODE_C) { dispatchCommand(CMD_ENABLE_CHEATS); return; }
    if (key == SDL_SCANCODE_F2) { if(tasMode!=TAS_IDLE){toast("Stop TAS first.");return;}if(virtualSwapActive()){toast("Cold reload ROM to reset virtual replacement");return;}if (romLoaded) { bool hard = (event.keysym.mod & (KMOD_LSHIFT | KMOD_RSHIFT)) != 0; if (hard) ciphernes_reset_hard(core); else ciphernes_reset_soft(core); arcadeCancel(); syncArcade(); updateTasMenuState(); clearRewindHistory(); resetAudioQueue(!paused); toast("RESET"); } return; }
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
    if (key == SDL_SCANCODE_F10) { if(!avi.isOpen())dispatchCommand(CMD_RECORD); return; }
    if (key == SDL_SCANCODE_F12) { stopRecording(); return; }
    if (key == SDL_SCANCODE_SPACE) { if (tasMode == TAS_COUNTDOWN || tasMode == TAS_TAKEOVER) { toast("INPUT RECORDING COUNTDOWN ACTIVE"); return; } paused = !paused; resetAudioQueue(!paused); nextFrameAt = nowSeconds(); updateTitle(); toast(paused ? "PAUSED" : "RESUMED"); return; }
    if (key == SDL_SCANCODE_M) { muted = !muted; ciphernes_set_audio_enabled(core, isNsf() || !muted ? 1 : 0); resetAudioQueue(!muted && !paused); toast(muted ? "MUTED" : "AUDIO ON"); return; }
    if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_5) { int channel = key - SDL_SCANCODE_1; apuMask ^= uint8_t(1u << channel); ciphernes_set_apu_channel_mask(core, apuMask); toast("APU MASK " + std::to_string(apuMask)); return; }
    if (key == SDL_SCANCODE_MINUS) { speedPercent = speedPercent == 100 ? 50 : 25; updateTitle(); toast("SPEED " + std::to_string(speedPercent) + "%"); return; }
    if (key == SDL_SCANCODE_EQUALS) { speedPercent = speedPercent == 25 ? 50 : 100; updateTitle(); toast("SPEED " + std::to_string(speedPercent) + "%"); return; }
}

void App::handleEvents() {
    SDL_Event event;
    bool refreshControllers = false;
    while (sdl.PollEvent(&event)) {
        uiDirty=true;
        if (event.type == SDL_QUIT) {if(saveTape(false,true)&&flushKiosk())running=false;}
        else if (event.type == SDL_KEYDOWN) handleKey(event.key);
        else if(event.type==SDL_TEXTINPUT&&(librarySearchActive||collectionEditing)&&workspaceScreen()){
            auto& str=collectionEditing?collectionEdit:librarySearch;
            if(str.size()+std::strlen(event.text.text)<=128){str+=event.text.text;if(!collectionEditing)refreshLibraryFilter();}
        }
        else if (event.type == SDL_MOUSEMOTION) {
            if(hasExtended()&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0&&(extMouseGrabbed||!pointerOverMenu(mouseX,mouseY))){extMotionX=std::clamp(extMotionX+event.motion.xrel,-32767,32767);extMotionY=std::clamp(extMotionY+event.motion.yrel,-32767,32767);}
            int x=event.motion.x,y=event.motion.y; mouseToOutput(x,y); zapperInside=true; handleMouseMotion(x,y); if((nsfVolumeDragging||nsfTimingDrag)&&isNsf()&&screenMode==SCREEN_GAME){int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);if(nsfVolumeDragging)nsfVolumeAt(x-reservedSidebar(),w-reservedSidebar(),h);if(nsfTimingDrag)nsfTimingAt(x-reservedSidebar(),w-reservedSidebar(),h);}
        } else if(event.type==SDL_MOUSEBUTTONDOWN&&(event.button.button==3||event.button.button==2)){if(activeMenu>=0&&screenMode==SCREEN_GAME){int x=event.button.x,y=event.button.y,w=0,h=0;mouseToOutput(x,y);uiDimensions(w,h);if(x>=SIDEBAR_W)closeSidebar();uiDirty=true;}else if(event.button.button==3&&(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY)&&activeMenu<0&&mediaMode!=6){int x=event.button.x,y=event.button.y,w=0,h=0;mouseToOutput(x,y);uiDimensions(w,h);libraryContext(x,y,w,h);uiDirty=true;}else if(event.button.button==3&&screenMode==SCREEN_CONTROLLER&&activeMenu<0){int x=event.button.x,y=event.button.y,w=0,h=0;mouseToOutput(x,y);uiDimensions(w,h);inputClick(x-reservedSidebar(),y,w-reservedSidebar(),h,true);uiDirty=true;}else if(hasExtended()&&screenMode==SCREEN_GAME&&activeMenu<0){int x=event.button.x,y=event.button.y;mouseToOutput(x,y);if(!pointerOverMenu(x,y))extMousePulse|=event.button.button==3?2:4;}}
        else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            int x=event.button.x,y=event.button.y; mouseToOutput(x,y); zapperInside=true;
            {int w=0,h=0;uiDimensions(w,h);if(mediaMode&&mediaDialogClick(x,y,w,h)){uiDirty=true;continue;}if(sidebarClick(x,y,w,h)){captureUiInput();uiDirty=true;continue;}}
            if(hasExtended()&&screenMode==SCREEN_GAME&&activeMenu<0)extMousePulse|=1;
            if(hasBasic()&&screenMode==SCREEN_GAME&&activeMenu<0&&(tapePanel||basicOverlay)){handleMouseDown(x,y);continue;}
            if (!isNsf() && hasZapper() && romLoaded && !paused && screenMode==SCREEN_GAME && activeMenu<0) {
                zapperHeld=zapperClick=true; mouseX=x; mouseY=y;
            } else { zapperHeld=zapperClick=false; handleMouseDown(x,y); }
        } else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) { zapperHeld=false; basicMomentary=-1; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();} }
        else if (event.type == SDL_CONTROLLERBUTTONDOWN && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)||(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad)))
            setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_BUTTON, event.cbutton.button, 0), event.cbutton.which);
        else if (event.type == SDL_CONTROLLERAXISMOTION && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)) && std::abs(int(event.caxis.value)) > std::max(16000,inputDeadzone+1000))
            setCapturedPadBinding(PadBinding(PAD_BIND_GAMEPAD_AXIS, event.caxis.axis, event.caxis.value < 0 ? -1 : 1), event.caxis.which);
        else if (event.type == SDL_JOYBUTTONDOWN && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)||(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad))) {
            int device = controllerIndexForInstance(event.jbutton.which);
            if (device >= 0 && !controllers[device].mapped)
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_BUTTON, event.jbutton.button, 0), event.jbutton.which);
        }
        else if (event.type == SDL_JOYAXISMOTION && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)) && std::abs(int(event.jaxis.value)) > std::max(16000,inputDeadzone+1000)) {
            int device = controllerIndexForInstance(event.jaxis.which);
            if (device >= 0 && !controllers[device].mapped)
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_AXIS, event.jaxis.axis, event.jaxis.value < 0 ? -1 : 1), event.jaxis.which);
        }
        else if (event.type == SDL_JOYHATMOTION && ((capturePort >= 0 && captureIndex >= 0)||(screenMode==SCREEN_CONTROLLER&&extCapture>=0&&extCapturePad)||(screenMode==SCREEN_ARCADE&&arcadeCapture>=0&&arcadeCapturePad)) && event.jhat.value != SDL_HAT_CENTERED) {
            int device = controllerIndexForInstance(event.jhat.which);
            if (device >= 0 && !controllers[device].mapped) {
                int direction = (event.jhat.value & SDL_HAT_UP) ? SDL_HAT_UP : (event.jhat.value & SDL_HAT_DOWN) ? SDL_HAT_DOWN :
                    (event.jhat.value & SDL_HAT_LEFT) ? SDL_HAT_LEFT : SDL_HAT_RIGHT;
                setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_HAT, event.jhat.hat, direction), event.jhat.which);
            }
        }
        else if (event.type == SDL_DROPFILE) {
            if (event.drop.file) { std::string path = event.drop.file; if (hasExtension(path, ".nes") || hasExtension(path, ".unf") || hasExtension(path, ".unif") || hasExtension(path, ".fds") || hasExtension(path, ".qd") || (hasExtension(path, ".nsf") || hasExtension(path,".nsfe") || hasExtension(path,".nsf2")) || hasExtension(path, ".zip")) loadRom(path); else if ((hasExtension(path,".cnt")||hasExtension(path,".wav"))&&hasBasic())openTape(path); else if(hasExtension(path,".ci")||hasExtension(path,".fm2")||hasExtension(path,".bk2")||hasExtension(path,".cntas")||hasExtension(path,".cnmovie"))startTasPlayback(path); sdl.Free(event.drop.file); }
        } else if (event.type == SDL_CONTROLLERDEVICEADDED || event.type == SDL_CONTROLLERDEVICEREMOVED ||
                   event.type == SDL_CONTROLLERDEVICEREMAPPED || event.type == SDL_JOYDEVICEADDED || event.type == SDL_JOYDEVICEREMOVED) {
            refreshControllers = true;
        }
        else if (event.type == SDL_WINDOWEVENT && event.window.windowID == mainWindowId &&
                 (event.window.event == SDL_WINDOWEVENT_RESIZED || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)) {
            rendererOutputW = rendererOutputH = 0;
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_LEAVE) {
            zapperInside=false; zapperHeld=zapperClick=false; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();}
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {matFocus=true;if(focusPaused){focusPaused=false;paused=false;resetAudioQueue(!muted);nextFrameAt=nowSeconds();}
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            if(pauseOnFocus&&romLoaded&&!paused&&screenMode==SCREEN_GAME&&tasMode==TAS_IDLE){paused=true;focusPaused=true;resetAudioQueue(false);}
            arcadeCancel();matFocus=false;mouseCapture(false);releaseExtendedPiano();extMotionX=extMotionY=extMousePulse=0;basicVirtual={};basicMomentary=-1;basicPulse=-1;for(int r=0;r<9;++r)ciphernes_set_family_keyboard_row(core,r,0);for(int p=0;p<3;++p)ciphernes_set_power_pad_input(core,p,0);
            zapperInside=false; zapperHeld=zapperClick=false; if(nsfVolumeDragging||nsfTimingDrag){nsfVolumeDragging=false;nsfTimingDrag=0;saveInputBindings();}
            ciphernes_set_controller(core, 0, 0); ciphernes_set_controller(core, 1, 0);
            if(fourScore()){ciphernes_set_controller(core,2,0);ciphernes_set_controller(core,3,0);}if(consoleModel()==2)ciphernes_set_famicom_microphone(core,0);
        } else if(event.type==SDL_MOUSEWHEEL&&sidebarVisible()&&mouseX<SIDEBAR_W){sidebarScroll=std::max(0,sidebarScroll-event.wheel.y*3);uiDirty=true;}
        else if(event.type==SDL_MOUSEWHEEL&&(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY)){libraryPage=std::max(0,libraryPage-event.wheel.y);}
        else if(event.type==SDL_MOUSEWHEEL&&activeMenu>=0){sidebarScroll=std::max(0,sidebarScroll-event.wheel.y*3);uiDirty=true;}
        else if(event.type==SDL_MOUSEWHEEL&&isNsf()&&nsfTab==1&&activeMenu<0){nsfTrackOffset=std::max(0,std::min(nsfTrackOffset-event.wheel.y*3,std::max(0,ciphernes_nsf_get_track_count(core)-9)));
        } else if(event.type==SDL_MOUSEWHEEL&&screenMode==SCREEN_CHEATS){cheatScroll=std::max(0,std::min(cheatScroll-event.wheel.y*3,std::max(0,int(cheats.size())-1)));
        }
    }
    if (refreshControllers) {
        openControllers();
        arcadeCancel();
        toast(controllers.empty() ? "NO CONTROLLERS CONNECTED" : std::to_string(controllers.size()) + " CONTROLLER(S) CONNECTED", 1800);
    }
}

#include "ui/Sidebar.inc"


static std::string desktopKeyName(SDL_Scancode key){switch(key){case SDL_SCANCODE_UP:return "Up arrow";case SDL_SCANCODE_DOWN:return "Down arrow";case SDL_SCANCODE_LEFT:return "Left arrow";case SDL_SCANCODE_RIGHT:return "Right arrow";case SDL_SCANCODE_BACKSPACE:return "Backspace";default:return scancodeName(key);}}
static std::string desktopPadName(const PadBinding& binding){if(binding.kind==PAD_BIND_STANDARD_DIRECTION){const char* names[]={"D-pad / stick up","D-pad / stick down","D-pad / stick left","D-pad / stick right"};return binding.control>=0&&binding.control<4?names[binding.control]:"D-pad / stick";}auto v=padBindingName(binding);if(v.rfind("PAD ",0)==0)return "Pad "+v.substr(4);return desktop::labelCase(v);}
#include "ui/UnifiedInput.inc"

void App::drawCheatsScreen(int outW, int outH) {
    SDL_Rect bg={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};fillUi(sdl,renderer,bg,desktop::theme().surface);
    drawText(sdl,renderer,24,MENU_BAR_H+18,"Game Genie cheats",3,102,196,255);
    drawText(sdl,renderer,24,MENU_BAR_H+55,"Select a checkbox to enable or disable a code",2,180,207,228);
    drawCipherCheckbox(sdl,renderer,{24,82,24,24},"Enable cheats",cheatsEnabled,romLoaded&&!isNsf()&&!ggMenuActive());
    drawCipherCheckbox(sdl,renderer,{286,82,24,24},"Launch ROM through Game Genie",gameGenieSelected(),ggRomAvailable);
    int visible=std::max(1,(outH-250)/34);cheatScroll=std::max(0,std::min(cheatScroll,int(cheats.size())-visible));
    for(int row=0;row<visible;++row){int index=cheatScroll+row;if(index>=int(cheats.size()))break;int y=130+row*34;SDL_Rect rr={22,y-7,outW-44,30};if(index==selectedCheat){fillUi(sdl,renderer,rr,desktop::theme().selected);}drawText(sdl,renderer,34,y,cheats[index].enabled?"[X]":"[ ]",2,cheats[index].enabled?255:160,cheats[index].enabled?216:180,90);drawText(sdl,renderer,90,y,cheats[index].name,2,232,239,245);drawText(sdl,renderer,std::max(400,outW-180),y,cheats[index].code,2,145,205,245);}
    if(cheats.empty())drawText(sdl,renderer,30,150,romLoaded&&!isNsf()?"No codes yet. Choose Add.":"Open a game ROM to manage its cheats.",2,180,198,216);
    int by=outH-STATUS_BAR_H-54,bw=std::max(94,(outW-80)/6);const char* buttons[6]={"ADD","REMOVE","EDIT","ENCODER","RESET","RETURN"};for(int i=0;i<6;++i){SDL_Rect b={15+i*(bw+8),by,bw,38};drawButton(sdl,renderer,b,buttons[i],pointInRect(mouseX,mouseY,b));}
    if(cheatEditMode){SDL_Rect shade={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};sdl.SetRenderDrawColor(renderer,0,0,0,180);sdl.RenderFillRect(renderer,&shade);SDL_Rect dialog={outW/2-320,outH/2-140,640,285};drawPanel(sdl,renderer,dialog,15,27,41);drawText(sdl,renderer,dialog.x+22,dialog.y+18,cheatEditMode==1?"ADD CHEAT":"EDIT CHEAT",3,255,215,90);SDL_Rect n={outW/2-280,outH/2-60,560,38},c={outW/2-280,outH/2+10,560,38};drawTextBox(sdl,renderer,n,"NAME",editCheatName,activeTextField==1);drawTextBox(sdl,renderer,c,"GAME GENIE CODE",editCheatCode,activeTextField==2);SDL_Rect ok={outW/2-280,outH/2+70,260,38},cancel={outW/2+20,outH/2+70,260,38};drawButton(sdl,renderer,ok,"OK",pointInRect(mouseX,mouseY,ok));drawButton(sdl,renderer,cancel,"CANCEL",pointInRect(mouseX,mouseY,cancel));}
}

void App::drawGameGenieScreen(int outW, int outH) {
    SDL_Rect bg={0,MENU_BAR_H,outW,outH-MENU_BAR_H-STATUS_BAR_H};fillUi(sdl,renderer,bg,desktop::theme().surface);
    drawText(sdl,renderer,28,MENU_BAR_H+18,"Game Genie encoder / decoder",3,102,196,255);
    drawText(sdl,renderer,28,MENU_BAR_H+55,"NES 6 or 8 letter code. Compare byte optional.",2,180,207,228);
    SDL_Rect fields[4]={{60,150,outW-120,38},{60,240,outW-120,38},{60,320,outW-120,38},{60,400,outW-120,38}};drawTextBox(sdl,renderer,fields[0],"GAME GENIE CODE",ggCode,activeTextField==3);drawTextBox(sdl,renderer,fields[1],"CPU ADDRESS (8000-FFFF)",ggAddress,activeTextField==4);drawTextBox(sdl,renderer,fields[2],"REPLACE BYTE (00-FF)",ggValue,activeTextField==5);drawTextBox(sdl,renderer,fields[3],"OPTIONAL COMPARE BYTE (00-FF)",ggCompare,activeTextField==6);
    drawText(sdl,renderer,60,465,ggStatus,2,255,215,90);
    int by=outH-STATUS_BAR_H-58,bw=std::max(110,(outW-70)/5);const char* buttons[5]={"DECODE","ENCODE","CLEAR","USE IN CHEATS","RETURN"};for(int i=0;i<5;++i){SDL_Rect b={15+i*(bw+8),by,bw,40};drawButton(sdl,renderer,b,buttons[i],pointInRect(mouseX,mouseY,b));}
}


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
        auto open=[&](int rate){SDL_AudioSpec want{},got{};want.freq=rate;want.format=SDL_AUDIO_S16SYS;want.channels=uint8_t(wantedChannels);want.samples=latencySamples;
            auto device=sdl.OpenAudioDevice(preferredAudio.empty()?nullptr:preferredAudio.c_str(),0,&want,&got,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE|SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
            if(device){audioSampleRate=got.freq;actualLatencySamples=got.samples;sdl.PauseAudioDevice(device,0);}return device;};
        audioDevice=open(requested);if(!audioDevice)audioDevice=open(old);if(!audioDevice&&!preferredAudio.empty()){preferredAudio.clear();audioDevice=open(requested);saveInputBindings();}
        if(!audioDevice){audioSampleRate=requested;actualLatencySamples=0;} // still allow offline WAV capture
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

#include "ui/WorkspaceScreens.inc"
#include "ui/ActionScreens.inc"

void App::drawCurrentScreen(int outW, int outH) {
    if(workspaceScreen())drawWorkspace(outW,outH);else if(screenMode==SCREEN_ARCADE)drawArcade(outW,outH);else if(screenMode==SCREEN_CONTROLLER)drawControllerScreen(outW,outH);else if(screenMode==SCREEN_CHEATS)drawCheatsScreen(outW,outH);else if(screenMode==SCREEN_GAME_GENIE)drawGameGenieScreen(outW,outH);else if(screenMode==SCREEN_INFO)drawInfoScreen(outW,outH);else if(screenMode==SCREEN_PREFERENCES||screenMode==SCREEN_SHORTCUTS)drawDesktopScreen(outW,outH);
}

void App::contentRender(int w,int h,bool nsf){
    const int rail=reservedSidebar();
    auto viewport=reinterpret_cast<int(*)(SDL_Renderer*,const SDL_Rect*)>(dlsym(sdl.library,"SDL_RenderSetViewport"));
    SDL_Rect r{rail,0,std::max(1,w-rail),h};
    if(rail&&viewport)viewport(renderer,&r);
    int previous=mouseX;mouseX-=rail;
    if(nsf)drawNsf(w-rail,h);else drawCurrentScreen(w-rail,h);
    mouseX=previous;if(rail&&viewport)viewport(renderer,nullptr);
}

void App::drawOverlay(int outW, int outH) {
    SDL_Rect bar = { 0, outH - STATUS_BAR_H, outW, STATUS_BAR_H };
    if ((!fullscreen && desktop::statusBar) || screenMode!=SCREEN_GAME) {
        drawPanel(sdl,renderer,bar,7,13,21);
        std::ostringstream status; status << (romLoaded ? romBase : "Ready"); if(kioskActive())status<<"  Demo Boy II / DMG";else status << (isNsf()?"  NSF track ":"  Slot ") << (isNsf()?ciphernes_nsf_get_track(core):stateSlot);status << (ciphernes_get_timing_region(core)==2 ? "  DENDY  " : ciphernes_get_pal_timing(core) ? "  PAL  " : "  NTSC  ") << speedPercent << "%";
        if(hasBasic()){status<<"  BASIC";int m=ciphernes_tape_mode(core);if(m>=0)status<<" TAPE "<<(m==1?"PLAY":m==2?"REC":"STOP");} if (muted) status << "  MUTED"; if (cheatsEnabled) status << "  CHEATS"; if(ggMenuActive()) status<<"  GAME GENIE ENTRY";else if(ggSessionActive())status<<"  GG "<<ciphernes_game_genie_boot_code_count(core); if (avi.isOpen()) status << "  REC";
        if (rewindHeld) status << "  REWIND";
        else if (fastForwardMultiplier > 1.01) status << "  FF " << int(fastForwardMultiplier * 100) << "% target / "
            << int(actualSpeedMultiplier * 100) << "% actual";
        if (tasMode == TAS_RECORDING) status << "  TAS REC " << tasFrames.size();
        else if (tasMode == TAS_PLAYBACK) status << "  TAS PLAY " << tasPlaybackPosition << "/" << tasFrames.size();
        std::string st=status.str()+(paused?"  PAUSED":"");st.resize(std::min(st.size(),size_t(std::max(0,(outW-reservedSidebar()-20)/12))));drawText(sdl,renderer,reservedSidebar()+10,bar.y+6,st,2,225,235,245);
    }
    if (avi.isOpen() && (recordWithToast||recordWithTimer) && screenMode==SCREEN_GAME) {SDL_Rect r{reservedSidebar()+8,5,150,28};fillUi(sdl,renderer,r,desktop::theme().panel);drawText(sdl,renderer,r.x+7,r.y+6,recordWithTimer?"REC "+std::to_string((sdl.GetTicks()-recordingStartedAt)/1000)+" sec":"REC",2,255,110,100);}
    if (toastUntil && Sint32(toastUntil - sdl.GetTicks()) > 0 && isNsf() && screenMode==SCREEN_GAME) {
        SDL_Rect notice={0,fullscreen?0:outH-STATUS_BAR_H,outW,fullscreen?STATUS_BAR_H:STATUS_BAR_H};
        drawPanel(sdl,renderer,notice,7,13,21);auto msg=toastText.substr(0,size_t(std::max(0,(outW-20)/12)));
        drawText(sdl,renderer,10,notice.y+(notice.h-14)/2,msg,2,255,215,120);
    } else if (toastUntil && Sint32(toastUntil - sdl.GetTicks()) > 0) {
        int width = textWidth(toastText, 2) + 30; SDL_Rect box = { std::max(8, (outW - width) / 2), outH - (fullscreen ? 58 : STATUS_BAR_H + 58), std::min(width, outW - 16), 42 };
        fillUi(sdl,renderer,box,desktop::theme().panel); borderUi(sdl,renderer,box,desktop::theme().border);
        drawText(sdl, renderer, box.x + 15, box.y + 13, desktop::labelCase(toastText), 2, 232, 239, 245);
    }
    if(perfOverlay&&romLoaded&&screenMode==SCREEN_GAME&&!isNsf()){char metric[96];std::snprintf(metric,sizeof(metric),"Frame %.2f ms | Render %.2f ms",costCount?frameCosts[(costIndex-1)%frameCosts.size()]:0.,lastRenderCost);auto r=SDL_Rect{outW-300,fullscreen?4:MENU_BAR_H+4,296,26};fillUi(sdl,renderer,r,desktop::theme().panel);drawText(sdl,renderer,r.x+8,r.y+5,metric,2,232,239,245);}
    if(hasBasic()&&(tapePanel||basicOverlay)&&screenMode==SCREEN_GAME){
        int rail=reservedSidebar();auto vp=reinterpret_cast<int(*)(SDL_Renderer*,const SDL_Rect*)>(dlsym(sdl.library,"SDL_RenderSetViewport"));SDL_Rect r{rail,0,outW-rail,outH};
        if(rail&&vp)vp(renderer,&r);int mx=mouseX;mouseX-=rail;
        if(tapePanel)drawTapePanel(outW-rail,outH);if(basicOverlay)drawBasic(outW-rail,outH);
        mouseX=mx;if(rail&&vp)vp(renderer,nullptr);
    }
    if (screenMode != SCREEN_GAME) {if(workspaceScreen())drawCurrentScreen(outW,outH);else contentRender(outW,outH,false);}
    if(!captureDisplay){drawSidebar(outW,outH);if(mediaMode)drawMediaDialog(outW,outH);}
    if(screenMode==SCREEN_GAME&&(tasMode==TAS_COUNTDOWN||tasMode==TAS_TAKEOVER)&&tasCountdownDigit>0){
        auto vp=gameViewport(outW,outH);const int scale=std::clamp(std::min(vp.w,vp.h)/35,4,16);
        const std::string digit=std::to_string(tasCountdownDigit);
        const int cx=vp.x+vp.w/2,cy=vp.y+vp.h/2;
        SDL_Rect panel{cx-5*scale,cy-5*scale,10*scale,10*scale};
        fillUi(sdl,renderer,panel,{12,16,22});drawText(sdl,renderer,cx-textWidth(digit,scale)/2,cy-7*scale/2,digit,scale,255,255,255);
    }
}

bool App::kioskRenderPlaying(int w,int h) {
    // The game viewport is disjoint from the sidebar and status bar.
    // Only cache stable windowed gameplay; overlays, transitions, pause,
    // fullscreen/controls and screenshots always use the ordinary renderer.
    if(kioskTargetUnavailable||!kioskActive()||screenMode!=SCREEN_GAME||fullscreen||paused||
       activeMenu>=0||mediaMode||captureDisplay||perfOverlay||avi.isOpen()||rewindHeld||
       fastForwardMultiplier>1.01||(toastUntil&&Sint32(toastUntil-sdl.GetTicks())>0)){
        kioskChromeValid=false;return false;
    }
    using SetTarget=int(*)(SDL_Renderer*,SDL_Texture*);
    auto target=reinterpret_cast<SetTarget>(dlsym(sdl.library,"SDL_SetRenderTarget"));
    if(!target){kioskTargetUnavailable=true;return false;}
    if(!kioskChrome||kioskChromeW!=rendererOutputW||kioskChromeH!=rendererOutputH){
        if(kioskChrome)sdl.DestroyTexture(kioskChrome);
        kioskChrome=sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,2,rendererOutputW,rendererOutputH);
        kioskChromeValid=false;
        if(!kioskChrome){kioskTargetUnavailable=true;return false;}
        sdl.SetTextureBlendMode(kioskChrome,0);kioskChromeW=rendererOutputW;kioskChromeH=rendererOutputH;
    }
    if(!kioskChromeValid||uiDirty){
        if(target(renderer,kioskChrome)!=0){kioskTargetUnavailable=true;return false;}
        if(sdl.RenderSetScale)sdl.RenderSetScale(renderer,1,1);
        sdl.SetRenderDrawColor(renderer,16,16,16,255);sdl.RenderClear(renderer);
        drawOverlay(w,h);
        if(target(renderer,nullptr)!=0){kioskTargetUnavailable=true;return false;}
        if(sdl.RenderSetScale)sdl.RenderSetScale(renderer,1,1);
        kioskChromeValid=true;++kioskChromeBuilds;
    }else ++kioskChromeHits;
    if(sdl.RenderCopy(renderer,kioskChrome,nullptr,nullptr)!=0){kioskChromeValid=false;return false;}
    if(frameTextureDirty){
        if(sdl.UpdateTexture(texture,nullptr,presentationFrame(core),NES_W*4)!=0){kioskChromeValid=false;return false;}
        frameTextureDirty=false;
    }
    const auto viewport=gameViewport(w,h);SDL_Rect dst{viewport.x,viewport.y,viewport.w,viewport.h};
    return sdl.RenderCopy(renderer,texture,nullptr,&dst)==0;
}

void App::render(bool present) {
    if(extMouseGrabbed&&(screenMode!=SCREEN_GAME||activeMenu>=0||paused||!matFocus))mouseCapture(false);
    if (rendererOutputW <= 0 || rendererOutputH <= 0)
        sdl.GetRendererOutputSize(renderer, &rendererOutputW, &rendererOutputH);
    const float wantedScale=uiScaleFor(rendererOutputW,rendererOutputH);
    if(sdl.RenderSetScale&&renderUiScale!=wantedScale){
        if(sdl.RenderSetScale(renderer,wantedScale,wantedScale)==0){renderUiScale=wantedScale;int mx=0,my=0;sdl.GetMouseState(&mx,&my);mouseToOutput(mx,my);mouseX=mx;mouseY=my;}
    }
    desktop::uiRasterScale=renderUiScale;
    const int outW = int(rendererOutputW/renderUiScale);
    const int outH = int(rendererOutputH/renderUiScale);
    if(present&&kioskActive()&&kioskRenderPlaying(outW,outH)){
        sdl.RenderPresent(renderer);++presentCount;return;
    }
    kioskChromeValid=false;
    sdl.SetRenderDrawColor(renderer, 16, 16, 16, 255); sdl.RenderClear(renderer);
    if(screenMode!=SCREEN_GAME)fillUi(sdl,renderer,{0,MENU_BAR_H,outW,outH-MENU_BAR_H},desktop::theme().surface);
    else if(isNsf())contentRender(outW,outH,true);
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
    }
    drawOverlay(outW, outH); if(present){sdl.RenderPresent(renderer);++presentCount;}
}

int App::run(const std::string& initialRom) {
    running = true; navigateWorkspace(SCREEN_HOME);if (!initialRom.empty()) loadRom(initialRom);if(libraryScanStartup&&!library.roots.empty())library.start(libraryRecursive);if(libraryScanStartup&&!musicLibrary.roots.empty())musicLibrary.start(libraryRecursive);if(libraryScanStartup&&!gbLibrary.roots.empty())gbLibrary.start(libraryRecursive);
    // Explicit test-only benchmark: no pacing sleeps, measure identical
    // frontend work with dummy SDL or a real renderer selected by the caller.
    if(const char* requested=std::getenv("CIPHERNES_FRONTEND_BENCHMARK")){
        if(!romLoaded)return 2;
        int count=std::clamp(std::atoi(requested),60,3600);std::vector<double> frame,draw;
        for(int i=0;i<count+30;++i){double a=nowSeconds();runOneFrame(true);double b=nowSeconds();render(true);double c=nowSeconds();if(i>=30){frame.push_back((b-a)*1000);draw.push_back((c-b)*1000);}}
        std::vector<double> together;for(size_t i=0;i<frame.size();++i)together.push_back(frame[i]+draw[i]);
        auto stats=[](std::vector<double>& v){std::sort(v.begin(),v.end());return std::make_pair(v[v.size()/2],v[(v.size()*99+99)/100-1]);};
        auto f=stats(frame),d=stats(draw),t=stats(together);
        std::cout<<"FRONTEND_BENCHMARK frames="<<count<<" frame_median_ms="<<f.first<<" frame_p99_ms="<<f.second<<" render_median_ms="<<d.first<<" render_p99_ms="<<d.second<<" total_median_ms="<<t.first<<" total_p99_ms="<<t.second<<"\n";
        return 0;
    }
    // Explicit performance fixture in an isolated runtime. The regular event,
    // pacing, audio and rendering loop below performs every measured step.
    int rewindBenchCount=0,rewindBenchSteps=0,rewindBenchPresents=0;
    int forwardBenchCount=0,forwardBenchSteps=0,forwardBenchPresents=0;
    std::vector<double> rewindBenchWork,rewindBenchRender,rewindBenchIntervals;
    std::vector<double> forwardBenchWork,forwardBenchRender,forwardBenchIntervals;
    std::vector<double> forwardBenchCpu,rewindBenchCpu,forwardBenchRenderCpu,rewindBenchRenderCpu;
    auto benchmarkThreadCpu=[](){timespec t{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return double(t.tv_sec)*1000.0+double(t.tv_nsec)*1e-6;};
    double rewindBenchStarted=0.0,rewindBenchPrevious=0.0,rewindBenchFirst=0.0;
    double forwardBenchStarted=0.0,forwardBenchPrevious=0.0,forwardBenchFirst=0.0;
    if(const char* requested=std::getenv("CIPHERNES_REWIND_BENCHMARK")){
        if(!std::getenv("CIPHERNES_RUNTIME_DIR")||!romLoaded||isNsf()||hasArcade())return 2;
        rewindBenchCount=std::clamp(std::atoi(requested),60,480);
        if(std::getenv("CIPHERNES_REWIND_BENCHMARK_FULLSCREEN"))setFullscreenMode(true,false);
        rewindHistory.configure(64,600);
        audioScratch.clear();captureRewindFrame();
        for(int i=0;i<rewindBenchCount+1;++i)runOneFrame(true);
        if(rewindHistory.size()<=size_t(rewindBenchCount))return 3;
        rewindBenchStarted=nowSeconds();
    }
    if(const char* requested=std::getenv("CIPHERNES_PACED_FORWARD_BENCHMARK")){
        if(rewindBenchCount||!std::getenv("CIPHERNES_RUNTIME_DIR")||!romLoaded||isNsf()||hasArcade())return 2;
        forwardBenchCount=std::clamp(std::atoi(requested),60,1200);
        if(std::getenv("CIPHERNES_PACED_FORWARD_FULLSCREEN"))setFullscreenMode(true,false);
        speedPercent=100;for(int i=0;i<30;++i)runOneFrame(true);
        resetAudioQueue(true);forwardBenchStarted=nowSeconds();
    }
    nextFrameAt = nextRenderAt = nowSeconds();
    const bool timingDiagnostics = std::getenv("CIPHERNES_TIMING_DIAGNOSTICS") != NULL;
    double diagnosticSince = nowSeconds();
    uint64_t diagnosticFrames = 0;
    while (running) {
        handleEvents();
        if(artPackReady.exchange(false)){if(artPackWorker.joinable())artPackWorker.join();writeTextFile("ArtworkImportReport.txt",artPackResult.report);clearArtwork();toast(artPackResult.ok?"Artwork: "+std::to_string(artPackResult.imported)+" imported, "+std::to_string(artPackResult.skipped)+" skipped":"Artwork import stopped; see ArtworkImportReport.txt");uiDirty=true;}
        if((screenMode!=SCREEN_GAME||activeMenu>=0)&&nowSeconds()-lastDemoFirmwareCheck>=1.0){refreshDemoFirmware();}
        if(gbLibrary.hasPending()&&!(demoWorkspaceView()&&(screenMode==SCREEN_DEMOBOY_DETAIL||mediaMode))&&gbLibrary.poll()){if(screenMode==SCREEN_DEMOBOY)refreshLibraryFilter(true);uiDirty=true;toast("Game Boy library scan complete");}
        if(musicLibrary.hasPending()&&musicLibrary.poll()){if(screenMode==SCREEN_NSF_LIBRARY)refreshLibraryFilter();uiDirty=true;toast("NSF library scan complete");}
        if(!library.scanning()&&library.hasPending()){
            std::string focused,detail;
            if(libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())&&libraryFiltered[libraryFocus]<library.entries.size())focused=library.entries[libraryFiltered[libraryFocus]].path;
            if(selectedLibrary>=0&&selectedLibrary<int(library.entries.size()))detail=library.entries[selectedLibrary].path;
            if(library.poll()&&screenMode!=SCREEN_NSF_LIBRARY&&!demoWorkspaceView()){int previousPage=libraryPage;refreshLibraryFilter();int w=0,h=0;uiDimensions(w,h);int per=workspace_ui::pageSize(w,h,libraryGrid);
                for(size_t i=0;i<libraryFiltered.size();++i)if(library.entries[libraryFiltered[i]].path==focused)libraryFocus=int(i);
                for(size_t i=0;i<library.entries.size();++i)if(library.entries[i].path==detail)selectedLibrary=int(i);
                libraryPage=libraryFocus>=0?libraryFocus/per:std::clamp(previousPage,0,std::max(0,(int(libraryFiltered.size())-1)/per));
                uiDirty=true;toast("Library scan complete");}
        }
        if(nsfExport.active())nsfExport.pump();
        if(nsfSeekActive&&isNsf()&&screenMode==SCREEN_GAME&&activeMenu<0){if(ciphernes_nsf_seek_step(core,8)==1){nsfSeekActive=false;paused=nsfSeekPaused;resetAudioQueue(!paused&&!muted);nextFrameAt=nowSeconds();}}
        const double nominalFps=ciphernes_get_nominal_frame_rate(core);
        keyboardState = sdl.GetKeyboardState(&keyboardStateCount);
        if(resumeInputGuard)updateUiInputGuard();
        updateTasTimers();
        pollSpecialBindings();
        arcadePoll();
        const bool uiClear = screenMode == SCREEN_GAME && activeMenu < 0 && mediaMode!=6;
        const bool tasFrameBlocked = tasMode == TAS_COUNTDOWN || tasMode == TAS_TAKEOVER;
        const bool normalPacedGameplay = romLoaded && !paused && !nsfSeekActive && uiClear && !tasFrameBlocked;
        const bool wantsRewind = romLoaded && !ggMenuActive() && uiClear && !tasFrameBlocked && tasMode!=TAS_PLAYBACK && !avi.isOpen() && (rewindBenchCount || actionHeld(REWIND_SPECIAL));
        const bool wantsFast = normalPacedGameplay && !wantsRewind && tasMode == TAS_IDLE && !avi.isOpen() && actionHeld(FAST_FORWARD_SPECIAL);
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
                const double rewindStarted=nowSeconds(), cpuStarted=rewindBenchCount?benchmarkThreadCpu():0.0;
                emulatedFrame = rewindOneFrame();
                const double rewindCost=(nowSeconds()-rewindStarted)*1000.0;
                if(emulatedFrame){
                    frameCosts[costIndex++%frameCosts.size()]=rewindCost;
                    costCount=std::min(costCount+1,frameCosts.size());
                    ++emulatedFrameCount;
                }
                if(rewindBenchCount){
                    if(!emulatedFrame)return 4;
                    rewindBenchWork.push_back(rewindCost);rewindBenchCpu.push_back(benchmarkThreadCpu()-cpuStarted);
                    if(rewindBenchSteps++)rewindBenchIntervals.push_back((rewindStarted-rewindBenchPrevious)*1000.0);
                    else rewindBenchFirst=rewindStarted;
                    rewindBenchPrevious=rewindStarted;
                }
                nextFrameAt += interval;
                // Keep the absolute native cadence through ordinary host
                // jitter. Every due rewind frame is still presented in order;
                // never batch multiple backward states into one presentation.
                // Rebase only after a genuinely long host stall instead of
                // adding an extra idle frame to every missed deadline.
                const double completed=nowSeconds();
                if (completed > nextFrameAt+interval) ++missedDeadlines;
                if (completed > nextFrameAt+0.250) nextFrameAt=completed;
            }
        } else if (normalPacedGameplay) {
            const double interval = (1.0 / nominalFps) * (100.0 / speedPercent) / fastForwardMultiplier;
            double now = speedNow;
            int framesThisPresentation = 0;
            // At ordinary console speed, every emulated frame is presented.
            // Faster-than-native playback retains its existing bounded batch
            // policy; it is a deliberate user-selected presentation rate.
            const bool nativePresentation = !isNsf() && speedPercent<=100 && fastForwardMultiplier<=1.01;
            const int maxFrames = nativePresentation ? 1 : fastForwardMultiplier > 1.01 ? 4 : 2;
            while (now >= nextFrameAt && framesThisPresentation < maxFrames && romLoaded && !paused) {
                const double frameStart=nowSeconds(), cpuStarted=forwardBenchCount?benchmarkThreadCpu():0.0;
                runOneFrame(false);
                const double frameCost=(nowSeconds()-frameStart)*1000.0;
                frameCosts[costIndex++%frameCosts.size()]=frameCost;
                costCount=std::min(costCount+1,frameCosts.size());
                if(forwardBenchCount){
                    forwardBenchWork.push_back(frameCost);forwardBenchCpu.push_back(benchmarkThreadCpu()-cpuStarted);
                    if(forwardBenchSteps++)forwardBenchIntervals.push_back((frameStart-forwardBenchPrevious)*1000.0);
                    else forwardBenchFirst=frameStart;
                    forwardBenchPrevious=frameStart;
                }
                emulatedFrame = true;
                ++framesThisPresentation;
                ++emulatedFrameCount;
                if(trackPlaytime&&!currentGame.hash.empty())pendingPlaySeconds+=interval;
                nextFrameAt += interval;
                now = nowSeconds();

            }
            if (now >= nextFrameAt + interval) {
                ++missedDeadlines;
                if(!nativePresentation)nextFrameAt=now+interval;
                else if(now>nextFrameAt+0.250)nextFrameAt=now;
            }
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
        if (periodicUiRender || (emulatedFrame && (rewindHeld || fastForwardMultiplier <= 1.01))) {
            bool toastVisible=toastUntil&&Sint32(toastUntil-sdl.GetTicks())>0;
            bool workspaceNeedsRender=uiDirty||toastVisible!=lastToastVisible||((library.scanning()||musicLibrary.scanning()||gbLibrary.scanning()||artPackBusy||screenMode==SCREEN_INPUT_DIAGNOSTICS)&&renderNow-lastWorkspaceRender>=0.08)||((screenMode==SCREEN_LIBRARY||screenMode==SCREEN_LIBRARY_DETAIL||demoWorkspaceView())&&rotationSeconds>0&&renderNow-lastWorkspaceRender>=0.5);
            if (emulatedFrame || ((!workspaceScreen()||activeMenu>=0||workspaceNeedsRender)&&!normalPacedGameplay) || rewindHeld){
                const double start=nowSeconds(), cpuStarted=(rewindBenchCount||forwardBenchCount)?benchmarkThreadCpu():0.0;
                render();lastRenderCost=(nowSeconds()-start)*1000.0;uiDirty=false;lastToastVisible=toastVisible;lastWorkspaceRender=renderNow;
                if(rewindBenchCount&&emulatedFrame){
                    ++rewindBenchPresents;rewindBenchRender.push_back(lastRenderCost);rewindBenchRenderCpu.push_back(benchmarkThreadCpu()-cpuStarted);
                }
                if(forwardBenchCount&&emulatedFrame){
                    ++forwardBenchPresents;forwardBenchRender.push_back(lastRenderCost);forwardBenchRenderCpu.push_back(benchmarkThreadCpu()-cpuStarted);
                }
            }
            if(!presentationSince)presentationSince=renderNow;
            if(renderNow-presentationSince>=1.0){if(normalPacedGameplay||rewindHeld)measuredPresentationFps=presentCount/(renderNow-presentationSince);presentCount=0;presentationSince=renderNow;}
            const double renderedAt = nowSeconds();
            nextRenderAt += 1.0 / nominalFps;
            if (nextRenderAt < renderedAt) nextRenderAt = renderedAt + 1.0 / nominalFps;
        }

        if(rewindBenchCount&&rewindBenchSteps==rewindBenchCount){
            const double elapsed=nowSeconds()-rewindBenchStarted;
            auto stats=[](std::vector<double>&v){std::sort(v.begin(),v.end());return std::array<double,3>{v[v.size()/2],v[(v.size()*99+99)/100-1],v.back()};};
            const auto f=stats(rewindBenchWork),d=stats(rewindBenchRender),i=stats(rewindBenchIntervals),
                cpu=stats(rewindBenchCpu),drawCpu=stats(rewindBenchRenderCpu);
            std::cout<<"REWIND_BENCHMARK steps="<<rewindBenchSteps<<" presented="<<rewindBenchPresents
                <<" nominal_fps="<<nominalFps<<" achieved_percent="<<(rewindBenchSteps/(elapsed*nominalFps)*100.0)
                <<" elapsed_seconds="<<elapsed
                <<" cadence_percent="<<((rewindBenchSteps-1)/(nominalFps*(rewindBenchPrevious-rewindBenchFirst))*100.0)
                <<" queue_recoveries="<<audioQueueRecoveries
                <<" rewind_cpu_median_ms="<<cpu[0]<<" rewind_cpu_p99_ms="<<cpu[1]
                <<" render_cpu_median_ms="<<drawCpu[0]<<" render_cpu_p99_ms="<<drawCpu[1]
                <<" rewind_median_ms="<<f[0]<<" rewind_p99_ms="<<f[1]<<" rewind_max_ms="<<f[2]
                <<" render_median_ms="<<d[0]<<" render_p99_ms="<<d[1]<<" render_max_ms="<<d[2]
                <<" interval_median_ms="<<i[0]<<" interval_p99_ms="<<i[1]<<" interval_max_ms="<<i[2]
                <<" final_cursor="<<rewindHistory.cursor()<<" history_bytes="<<rewindHistory.usedBytes()<<"\n";
            return rewindBenchPresents==rewindBenchSteps?0:5;
        }
        if(forwardBenchCount&&forwardBenchSteps>=forwardBenchCount){
            const double elapsed=nowSeconds()-forwardBenchStarted;
            auto stats=[](std::vector<double>&v){std::sort(v.begin(),v.end());return std::array<double,3>{v[v.size()/2],v[(v.size()*99+99)/100-1],v.back()};};
            const auto f=stats(forwardBenchWork),d=stats(forwardBenchRender),i=stats(forwardBenchIntervals),
                cpu=stats(forwardBenchCpu),drawCpu=stats(forwardBenchRenderCpu);
            std::cout<<"PACED_FORWARD_BENCHMARK steps="<<forwardBenchSteps<<" presented="<<forwardBenchPresents
                <<" nominal_fps="<<nominalFps<<" achieved_percent="<<(forwardBenchSteps/(elapsed*nominalFps)*100.0)
                <<" cadence_percent="<<((forwardBenchSteps-1)/(nominalFps*(forwardBenchPrevious-forwardBenchFirst))*100.0)
                <<" elapsed_seconds="<<elapsed<<" frame_cpu_median_ms="<<cpu[0]<<" frame_cpu_p99_ms="<<cpu[1]
                <<" render_cpu_median_ms="<<drawCpu[0]<<" render_cpu_p99_ms="<<drawCpu[1]<<" frame_median_ms="<<f[0]<<" frame_p99_ms="<<f[1]<<" frame_max_ms="<<f[2]
                <<" render_median_ms="<<d[0]<<" render_p99_ms="<<d[1]<<" render_max_ms="<<d[2]
                <<" interval_median_ms="<<i[0]<<" interval_p99_ms="<<i[1]<<" interval_max_ms="<<i[2]
                <<" queue_recoveries="<<audioQueueRecoveries<<" empty_queue_observations="<<emptyQueueSamples<<"\n";
            return forwardBenchSteps==forwardBenchCount&&forwardBenchPresents==forwardBenchSteps?0:5;
        }
        if (timingDiagnostics) {
            diagnosticFrames += static_cast<uint64_t>(emulatedFrameCount);
            const double sampleAt = nowSeconds();
            if (sampleAt - diagnosticSince >= 1.0) {
                const double achieved = double(diagnosticFrames) / ((sampleAt - diagnosticSince) * nominalFps);
                std::cerr << "[Pacing] target=" << (rewindHeld ? 100.0 : fastForwardMultiplier * speedPercent) << "% achieved="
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
    if(which=="clock-alignment")openPage(SCREEN_CLOCK_ALIGNMENT);else if(which=="system")openPage(SCREEN_SYSTEM);else if(which=="speed")openPage(SCREEN_SPEED);else if(which=="capture")openPage(SCREEN_CAPTURE);else if(which=="audio")openPage(SCREEN_AUDIO);else if(which=="data-recorder")openPage(SCREEN_TAPE);else if(which=="tas")openPage(SCREEN_TAS);else if(which=="input-configuration")dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);else if(which=="cheat-setup")openPage(SCREEN_CHEAT_SETUP);else if(which=="nsf-library")navigateWorkspace(SCREEN_NSF_LIBRARY);else if(which=="extended"||which=="expansion"){dispatchCommand(CMD_EXTENDED_INPUTS);}else if(which=="device-picker"){dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);inputPicker=true;}else if(which=="library-list"){navigateWorkspace(SCREEN_LIBRARY);libraryGrid=false;}else if((which=="input-diagnostics"||which=="input-test"))navigateWorkspace(SCREEN_INPUT_DIAGNOSTICS);else if(which=="folders")dispatchCommand(CMD_LIBRARY_FOLDERS);else if(which=="home")navigateWorkspace(SCREEN_HOME);else if(which=="library"||which=="library-art"||which=="game-details"){navigateWorkspace(SCREEN_LIBRARY);if(!libraryFiltered.empty()&&which!="library"){libraryFocus=0;for(size_t i=0;i<libraryFiltered.size();++i)if(library.entries[libraryFiltered[i]].hash==currentGame.hash){libraryFocus=int(i);break;}selectedLibrary=int(libraryFiltered[libraryFocus]);if(which=="game-details")navigateWorkspace(SCREEN_LIBRARY_DETAIL);}}else if(which=="save-manager")navigateWorkspace(SCREEN_SAVE_MANAGER);else if(which=="rom-details")navigateWorkspace(SCREEN_ROM_DETAILS);else if(which=="performance")navigateWorkspace(SCREEN_PERFORMANCE);else if(which=="nsf-player"){activeMenu=-1;}else if(which=="nsf-tracks"){activeMenu=-1;nsfTab=1;nsfTrackOffset=std::max(0,ciphernes_nsf_get_track(core)-5);}else if(which=="nsf-recording"){activeMenu=-1;nsfTab=2;}else if(which=="nsf-settings"){activeMenu=-1;nsfTab=3;}else if(which=="nsf-timing"){activeMenu=-1;nsfTab=4;}else if(which=="nsf-mixer"){activeMenu=-1;nsfTab=5;}else if(which.rfind("preferences",0)==0){screenMode=SCREEN_PREFERENCES;preferencesTab=which=="preferences-video"?1:which=="preferences-audio"?2:which=="preferences-input"?3:which=="preferences-emulation"?4:which=="preferences-recording"?5:which=="preferences-advanced"?6:which=="preferences-library"?8:which=="preferences-firmware"?9:which=="preferences-nsf"?10:which=="preferences-artwork"?11:which=="preferences-about"?12:0;}else if(which=="arcade-settings"&&hasArcade())screenMode=SCREEN_ARCADE;else if(which=="shortcuts")screenMode=SCREEN_SHORTCUTS;else if(which=="idle")navigateWorkspace(SCREEN_HOME);else if(which=="controller")screenMode=SCREEN_CONTROLLER;else if(which=="cheats")screenMode=SCREEN_CHEATS;else if(which=="genie")screenMode=SCREEN_GAME_GENIE;else if(which=="info")screenMode=SCREEN_INFO;else if(which=="tools")openPage(SCREEN_CAPTURE);else openSidebar();
    // Optional static framebuffer preview of fullscreen behavior for packaging audits.
    const char* previewFullscreen = std::getenv("CIPHERNES_UI_PREVIEW_FULLSCREEN");
    if (previewFullscreen) {
        const bool wantStretch = lowerText(previewFullscreen) == "stretch";
        setFullscreenMode(true, wantStretch);
        activeMenu=-1;sidebarGroup=-1;
        mouseX = 600;
        mouseY = 300;
        if (std::getenv("CIPHERNES_UI_PREVIEW_HOVER")) {
            openSidebar();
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
    dispatchCommand(CMD_BOOT_GG);ok&=check(!gameGenieSelected(),"missing firmware cannot be toggled");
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
    navigateWorkspace(SCREEN_HOME);int homeW=0,homeH=0;uiDimensions(homeW,homeH);auto home=workspace_ui::body(homeW,homeH);handleMouseDown(home.x+10,home.y+135);ok&=check(gameGenieSelected()&&menuChecked(CMD_BOOT_GG),"Home Game Genie toggle synchronizes checked boot menu");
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
    dispatchCommand(CMD_BOOT_GG);ok&=check(!gameGenieSelected()&&ggMenuActive(),"toggle off applies to next ROM load");
    ok&=check(loadRom("gg-test-target.nes")&&!ggSessionActive()&&enabled(CMD_TAS_RECORD_INPUTS),"normal reload clears temporary session and restores TAS");
    dispatchCommand(CMD_BOOT_GG);if(!writeBinary(ggInstalledPath,damaged))return 2;
    ok&=check(loadRom("gg-test-target.nes")&&!ggSessionActive()&&!enabled(CMD_BOOT_GG)&&!menuChecked(CMD_BOOT_GG),"corruption after startup detected at boot; safe normal boot");
    ok&=check(importGameGenie(rom)&&!gameGenieSelected()&&enabled(CMD_BOOT_GG),"re-import re-enables unchecked toggle");
    keyboardState=nullptr;keyboardStateCount=0;std::cout<<"GAME GENIE UI "<<count<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runGameGenieStartupSelfTest(){
    bool available=false;for(const auto& m:menus)for(const auto& i:m.items){if(i.command==CMD_BOOT_GG)available=i.enabled;for(const auto& sub:submenuItemsFor(i.submenu))if(sub.command==CMD_BOOT_GG)available=sub.enabled;}
    const bool ok=available&&ggRomAvailable&&!gameGenieSelected()&&!menuChecked(CMD_BOOT_GG);
    std::cout<<(ok?"PASS ":"FAIL ")<<"new App startup detects installed ROM but leaves toggle unchecked\n";
    return ok?0:31;
}

int App::runFamilyBasicSelfTest(const std::string& rom){
    auto testClick=[&](int x,int y){handleMouseDown(x+reservedSidebar(),y);};
    unsigned count=0,total=0;auto check=[&](bool ok,const char* what){++total;std::cout<<(ok?"PASS ":"FAIL ")<<what<<"\n";if(ok)++count;return ok;};bool ok=true;
    if(!loadRom(rom))return 30;
    ok&=check(hasBasic(),"NES2 keyboard auto-detection");dispatchCommand(CMD_BASIC_ON);ok&=check(hasBasic()&&menuChecked(CMD_BASIC_ON),"manual connect");
    Uint8 keys[512]={};keyboardState=keys;keyboardStateCount=512;matFocus=true;
    keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_RETURN]=1;auto rows=familyMatrix(keys,512,basicMap,{});ok&=check(rows[6]==8&&rows[0]==2,"simultaneous mapped keys");updateBasic();auto state=captureState();keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_RETURN]=0;updateBasic();ok&=check(state!=captureState(),"host key state reaches serialized hardware");
    SDL_KeyboardEvent ev{};ev.keysym.scancode=SDL_SCANCODE_SPACE;bool wasPaused=paused;handleKey(ev);ok&=check(paused==wasPaused,"capture suppresses Space pause");ev.keysym.scancode=SDL_SCANCODE_ESCAPE;bool wasFull=fullscreen;handleKey(ev);ok&=check(fullscreen==wasFull,"capture suppresses Escape fullscreen");ev.keysym.scancode=SDL_SCANCODE_F12;handleKey(ev);ok&=check(!basicCapture,"F12 releases capture");handleKey(ev);ok&=check(basicCapture,"F12 restores capture");
    dispatchCommand(CMD_BASIC_KEYS);int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=SIDEBAR_W;auto rect=basicKeyRect(7,w,h);testClick(rect.x+2,rect.y+2);ok&=check(basicMomentary==7&&basicPulse==7,"virtual STOP key");basicMomentary=-1;updateBasic();ok&=check(basicPulse==-1,"short click consumed on frame");
    dispatchCommand(CMD_BASIC_REMAP);testClick(rect.x+2,rect.y+2);ev.keysym.scancode=SDL_SCANCODE_F10;handleKey(ev);ok&=check(basicMap[7]==SDL_SCANCODE_F10&&basicRemapIndex==-1,"virtual remap capture");basicMap=familyKeys;loadInputBindings();ok&=check(basicMap[7]==SDL_SCANCODE_F10,"mapping config reload");dispatchCommand(CMD_BASIC_DEFAULTS);ok&=check(basicMap==familyKeys,"restore defaults");
    startTasRecording();ok&=check(tasMode==TAS_IDLE,"legacy TAS rejects keyboard");dispatchCommand(CMD_PORT2_MAT_B);ok&=check(hasBasic()&&!hasMat(),"mat conflict guard");
    dispatchCommand(CMD_TAPE_PANEL);ok&=check(tapePanel,"recorder panel visible");dispatchCommand(CMD_TAPE_NEW);ok&=check(ciphernes_tape_mode(core)==0,"new cassette");dispatchCommand(CMD_TAPE_RECORD);ok&=check(ciphernes_tape_mode(core)==2,"record transport");runOneFrame(true);dispatchCommand(CMD_TAPE_STOP);ok&=check(ciphernes_tape_mode(core)==0&&ciphernes_tape_length(core)>10000,"record and auto-save");
    ok&=check(fileExists("Cassettes/tape_1.cnt"),"automatic native tape file");dispatchCommand(CMD_TAPE_REWIND);dispatchCommand(CMD_TAPE_PLAY);ok&=check(ciphernes_tape_mode(core)==1&&ciphernes_tape_position(core)==0,"rewind and play");auto snapshot=captureState();runOneFrame(true);ok&=check(restoreState(snapshot)&&captureState()==snapshot,"cassette state exact restore");dispatchCommand(CMD_TAPE_STOP);dispatchCommand(CMD_TAPE_WAV);ok&=check(fileExists("Cassettes/tape_1.wav"),"WAV export");ok&=check(openTape("Cassettes/tape_1.wav")&&ciphernes_tape_length(core)>10000,"WAV import");ok&=check(openTape("Cassettes/tape_1.cnt"),"native import");dispatchCommand(CMD_TAPE_EJECT);ok&=check(ciphernes_tape_mode(core)==-1,"eject cassette");
    dispatchCommand(CMD_BASIC_OFF);ok&=check(!hasBasic(),"disconnect keyboard");dispatchCommand(CMD_TRAINER_B);ok&=check(hasMat()&&ciphernes_get_power_pad_connected(core,2),"Family Trainer restored");dispatchCommand(CMD_PORT2_CONTROLLER);dispatchCommand(CMD_BASIC_AUTO);ok&=check(hasBasic(),"restore automatic keyboard");
    keyboardState=nullptr;keyboardStateCount=0;std::cout<<"FAMILY BASIC UI "<<count<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runExtendedInputSelfTest(const std::string& rom) {
    auto testClick=[&](int x,int y){handleMouseDown(x+reservedSidebar(),y);};
    unsigned pass=0,total=0;auto check=[&](bool x,const char*label){++total;pass+=x;std::cout<<(x?"PASS ":"FAIL ")<<label<<std::endl;};
    if(!loadRom(rom))return 30;
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=SIDEBAR_W;
    auto nav=sidebar_ui::nav(9);handleMouseDown(nav.x+10,nav.y+10);
    auto clickControl=[&](int id){auto r=inputControlRect(w,h,id);testClick(r.x+r.w/2,r.y+r.h/2);};
    check(screenMode==SCREEN_CONTROLLER,"Direct Input Configuration opens unified screen");
    int previousTab=preferencesTab;preferencesTab=3;auto items=preferenceItems();check(std::any_of(items.begin(),items.end(),[](const auto&i){return i.command==CMD_CONFIG_CONTROLLER_INPUT;}),"Preferences Input exposes unified configuration");preferencesTab=previousTab;
    clickControl(30);clickControl(1101);check(extChoice[0]==1&&ciphernes_get_extended_input_device(core,0)==1,"SNES controller selected from device picker");
    clickControl(21);clickControl(30);clickControl(1102);check(extChoice[1]==2&&ciphernes_get_extended_input_device(core,1)==2,"Second front mouse selected from picker");
    clickControl(11);clickControl(21);chooseExtended(3,9);check(extChoice[3]==9&&ciphernes_get_extended_input_device(core,3)==9,"Expansion Party Tap selection");
    chooseExtended(2,1);check(extChoice[2]==1,"independent expansion data line");
    chooseExtended(3,12);check(extChoice[3]==9,"Vaus pair conflict rejected without losing PartyTap");
    inputSelectDevice(3,112);check(inputPendingSlot==3&&extChoice[2]==1&&extChoice[3]==9,"conflict requires approval without removing accessories");
    clickControl(82);check(inputPendingSlot<0&&extChoice[2]==1&&extChoice[3]==9,"conflict cancellation retains both devices");
    inputSelectDevice(3,112);clickControl(81);check(extChoice[2]==0&&ciphernes_get_vaus_chain_mode(core)==1&&extChoice[3]==12,"approved conflict disconnects accessory and selects paired paddle");
    auto minimumControls=inputControls(900-SIDEBAR_W,650,false);check(std::all_of(minimumControls.begin(),minimumControls.end(),[](const auto& c){return c.r.w>0&&c.r.h>0&&c.r.x>=0&&c.r.y>=0&&c.r.x+c.r.w<=900-SIDEBAR_W&&c.r.y+c.r.h<=650-STATUS_BAR_H;}),"unified control bounds at minimum window");
    chooseExtended(3,0);chooseExtended(0,10);check(extChoice[0]==10&&ciphernes_piano_note(core,60,90)&&ciphernes_piano_note(core,60,0),"Miracle note transport");
    clickControl(10);clickControl(21);chooseExtended(1,1);inputBindingPage=0;for(int page=0;page<20;++page){inputBindingPage=page;if(inputControlRect(w,h,300).w)break;}clickControl(300);SDL_KeyboardEvent k{};k.keysym.scancode=SDL_SCANCODE_K;handleKey(k);
    check(extKeys[extSelected][0]==SDL_SCANCODE_K,"extended keyboard binding capture");chooseExtended(1,2);
    check(saveInputBindings(),"persist extended selections and mapping");
    auto oldSlot=extSelected;resetExtendedBindings();loadInputBindings();check(extKeys[oldSlot][0]==SDL_SCANCODE_K&&extChoice[0]==10&&extChoice[1]==2,"load persisted settings and mapping");
    clickControl(72);clickControl(73);check(screenMode==SCREEN_GAME,"Unified Save and Return restores game");returnToGame();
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
    if(virtualIndex>=0){openControllers();for(auto& device:controllers)if(!device.mapped&&device.buttons>=12&&device.joystick){portDeviceChoice[0]=device.persistentId;dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);controllerTab=0;inputBindingPage=0;for(int page=0;page<20;++page){inputBindingPage=page;if(inputControlRect(w,h,301).w)break;}clickControl(301);setCapturedPadBinding(PadBinding(PAD_BIND_JOYSTICK_BUTTON,5,0),device.instanceId);clickControl(73);rawOk=extPads[0][0].kind==PAD_BIND_JOYSTICK_BUTTON&&setButton(device.joystick,5,1)==0;update();rawOk=rawOk&&extendedKeyDown(0,0);setButton(device.joystick,5,0);update();rawOk=rawOk&&!extendedKeyDown(0,0);break;}closeControllers();detach(virtualIndex);openControllers();portDeviceChoice[0]="AUTO";}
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
    auto testClick=[&](int x,int y){handleMouseDown(x+reservedSidebar(),y);};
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
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=SIDEBAR_W;auto tab=inputControlRect(w,h,21);testClick(tab.x+2,tab.y+2);auto cell=inputControlRect(w,h,100+MAT_BINDING_BASE*2);testClick(cell.x+2,cell.y+2);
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

int App::runExternalTasSelfTest(const std::string& rom) {
    const auto dir = std::filesystem::path(rom).parent_path();
    auto file = [&](const char* name){return (dir/name).string();};
    int count=0,passed=0;
    auto check = [&](bool result, const std::string& name){
        ++count; passed += result;
        std::cout << (result?"PASS ":"FAIL ") << name << "\n"; return result;
    };
    const std::vector<TasInputFrame> expected = {
        {128,1,0},{64,2,0},{32,4,1},{16,8,0},{8,16,2},
        {4,32,0},{2,64,0},{1,128,0},{255,0,0}
    };
    auto match = [&](const tas_movie::Movie& m) {
        if(m.frames.size()!=expected.size())return false;
        for(size_t i=0;i<expected.size();++i) {
            const auto a=m.frames[i],b=expected[i];
            if(a.port1!=b.port1||a.port2!=b.port2||a.commands!=b.commands)return false;
        }
        return true;
    };
    for(auto name:{"movie.fm2","binary.FM2","neutral-lead.fm2","movie.bk2","stored.BK2"}) {
        tas_movie::Movie m;std::string error;
        const auto boundary = hasExtension(name,".fm2") ? tas_movie::FrameBoundary::Vblank : tas_movie::FrameBoundary::Render;
        check(tas_movie::load(file(name),m,error)&&match(m)&&m.boundary==boundary,std::string("all pad bits / reset / power / boundary ")+name+" "+error);
    }
    for(auto name:{"bad.fm2","state.fm2","fds.fm2","truncated.fm2","active-lead.fm2","active-lead-binary.fm2","lead-only.fm2","short-length.fm2","wrong.bk2","state.bk2","bad.bk2","width.bk2","duplicate.bk2","crc.bk2"}) {
        tas_movie::Movie m;std::string error;
        check(!tas_movie::load(file(name),m,error)&&m.frames.empty()&&!error.empty(),std::string("reject ")+name);
    }
    {tas_movie::Movie m;std::string e;
     check(tas_movie::load(file("length.fm2"),m,e)&&m.frames.size()==1,"FM2 length-bounded log");
     check(tas_movie::load(file("none.fm2"),m,e)&&m.frames.size()==1&&m.frames[0].port1==128&&m.frames[0].port2==0,"FM2 unplugged port");
     check(tas_movie::load(file("pal.bk2"),m,e)&&m.region==1,"BK2 sync region");}
    // Exercise each clock profile on a ROM that never enables rendering.
    // In PAL two CPU boundaries may fall in the vblank dot window; a movie
    // step must never stop twice in that same scanline.
    for(int region=0;region<3;++region) {
        std::unique_ptr<CIPHERNES_Handle, decltype(&ciphernes_destroy)> probe(ciphernes_create(), ciphernes_destroy);
        bool exact=probe&&ciphernes_set_timing_region(probe.get(),region)&&ciphernes_load_rom(probe.get(),rom.c_str());
        if(exact) {
            const uint64_t first=uint64_t(region==2?291:241)*341;
            const auto ticks=ciphernes_run_vblank_frame_with_input(probe.get(),0,0);
            exact=ticks>=first+2&&ticks<=first+(region==1?5:4);
            const uint64_t full=uint64_t(region==0?262:312)*341;
            for(int i=0;i<12;++i) {
                const auto step=ciphernes_run_vblank_frame_with_input(probe.get(),0,0);
                exact &= step>=full-4&&step<=full+4;
            }
        }
        check(exact,std::string("one vblank per step in ")+(region==0?"NTSC":region==1?"PAL":"Dendy"));
    }
    if(!loadRom(rom))return 31;
    runOneFrame(true);
    const auto before = captureState();
    auto history=rewindHistory.size();
    for(auto name:{"bad.fm2","pal.fm2","pal.bk2"}) {
        startTasPlayback(file(name));
        check(tasMode==TAS_IDLE&&captureState()==before&&rewindHistory.size()==history,std::string("rejection preserves machine/timeline ")+name);
    }
    tasResetBeforeInputRecording=false; // external movies must ignore the CI toggle.
    // Independent reference states for each scheduler. Only FM2 uses the
    // vblank-aligned movie clock; CI/BK2 retain the legacy renderer boundary.
    for (const auto boundary : {tas_movie::FrameBoundary::Vblank, tas_movie::FrameBoundary::Render}) {
        const bool fm2 = boundary == tas_movie::FrameBoundary::Vblank;
        const char* first = fm2 ? "movie.fm2" : "movie.bk2";
        std::vector<std::vector<unsigned char>> reference;
        startTasPlayback(file(first));
        if(!check(tasMode==TAS_PLAYBACK&&screenMode==SCREEN_GAME&&tasPlaybackPosition==0&&tasPlaybackBoundary==boundary,std::string("direct power-on baseline ")+first))return 32;
        const auto baseline=captureState();stopTasForRomChange();
        auto legacy=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>(ciphernes_create(),ciphernes_destroy);
        if(!legacy||!ciphernes_load_rom(legacy.get(),rom.c_str()))return 2;
        ciphernes_set_audio_sample_rate(legacy.get(),double(audioSampleRate));
        for(size_t i=0;i<expected.size();++i) {
            const auto f=expected[i];
            if(f.commands&2)ciphernes_reset_hard(legacy.get());else if(f.commands&1)ciphernes_reset_soft(legacy.get());
            const auto ticks=fm2?ciphernes_run_vblank_frame_with_input(legacy.get(),f.port1,f.port2):ciphernes_run_frame_with_input(legacy.get(),f.port1,f.port2);
            if(i==0)check(ticks==(fm2?82185u:89342u),std::string("cold first frame ticks ")+first);
            std::array<int16_t,2048> sink{};while(ciphernes_take_audio_samples_i16(legacy.get(),sink.data(),sink.size())){}
            tas::Bytes state(ciphernes_get_state_size(legacy.get()));state.resize(ciphernes_save_state_transient(legacy.get(),state.data(),state.size()));reference.push_back(std::move(state));
        }
        const std::vector<const char*> names=fm2?std::vector<const char*>{"movie.fm2","binary.FM2","neutral-lead.fm2"}:std::vector<const char*>{"movie.bk2","stored.BK2"};
        Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;
        for(auto name:names){
            startTasPlayback(file(name));
            if(!check(tasMode==TAS_PLAYBACK&&captureState()==baseline,std::string("fresh repeatable boot ")+name))return 33;
            keys[controllerKeys[0][4]]=1; // physical input must never replace movie rows.
            bool exact=true;
            for(size_t i=0;i<expected.size();++i){
                runOneFrame(true);
                if(captureState()!=reference[i]){std::cout<<"Mismatch at row "<<i<<" in "<<name<<"\n";exact=false;}
            }
            check(exact,std::string("exact frame states including EOF ")+name);
            check(tasMode==TAS_IDLE&&!paused&&screenMode==SCREEN_GAME&&!tasLiveCore&&tasFrames.empty(),"EOF immediately releases live control");
            auto live=captureState();
            auto manual=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>(ciphernes_create(),ciphernes_destroy);
            bool exactLive=manual&&ciphernes_load_rom(manual.get(),rom.c_str());
            if(exactLive){ciphernes_set_audio_sample_rate(manual.get(),double(audioSampleRate));exactLive=ciphernes_load_state(manual.get(),live.data(),live.size());}
            if(exactLive){ciphernes_run_frame_with_input(manual.get(),PAD_A,PAD_A);std::array<int16_t,2048> sink{};while(ciphernes_take_audio_samples_i16(manual.get(),sink.data(),sink.size())){}}
            runOneFrame(true);
            if(exactLive){tas::Bytes m(ciphernes_get_state_size(manual.get()));m.resize(ciphernes_save_state_transient(manual.get(),m.data(),m.size()));exactLive=captureState()==m;}
            check(exactLive&&!paused,"next ordinary frame uses held physical input without countdown");
            keys[controllerKeys[0][4]]=0;
        }
        // Test actual rebound key, preserved state and image, 3/2/1 expiry,
        // no guest stepping during the countdown, and normal live frame after.
        specialKeys[0][TAS_TAKEOVER_SPECIAL]=SDL_SCANCODE_U;
        specialKeys[1][TAS_TAKEOVER_SPECIAL]=SDL_SCANCODE_UNKNOWN;
        specialPadBindings[0][TAS_TAKEOVER_SPECIAL]=PadBinding(PAD_BIND_GAMEPAD_BUTTON,SDL_CONTROLLER_BUTTON_Y,0);
        check(saveInputBindings(),"save takeover binding");resetInputBindings();loadInputBindings();
        check(specialKeys[0][TAS_TAKEOVER_SPECIAL]==SDL_SCANCODE_U&&specialPadBindings[0][TAS_TAKEOVER_SPECIAL].control==SDL_CONTROLLER_BUTTON_Y,"takeover keyboard and pad bindings round-trip");
        startTasPlayback(file(first));runOneFrame(true);runOneFrame(true);
        auto handoff=captureState();SDL_KeyboardEvent key{};key.keysym.scancode=SDL_SCANCODE_U;
        handleKey(key);
        check(tasMode==TAS_TAKEOVER&&paused&&!tasLiveCore&&tasFrames.empty()&&tasCountdownDigit==3,"takeover detaches replay at exact frame");
        check(captureState()==handoff&&restoredDisplayVisible,"handoff preserves state and visible frame");
        runOneFrame(true);check(captureState()==handoff,"countdown blocks guest frames");
        for(int digit:{3,2,1}){tasCountdownStartedAt=sdl.GetTicks()-Uint32((3-digit)*1000+100);updateTasTimers();check(tasCountdownDigit==digit&&paused&&captureState()==handoff,"countdown digit "+std::to_string(digit));render(false);}
        tasCountdownStartedAt=sdl.GetTicks()-3001u;updateTasTimers();
        check(tasMode==TAS_IDLE&&!paused&&captureState()==handoff,"countdown expiration resumes same machine");
        runOneFrame(true);check(captureState()!=handoff,"manual gameplay advances after takeover");
        keyboardState=nullptr;keyboardStateCount=0;
    }
    // New native recording and legacy selected branch import on ordinary game screen.
    tasResetBeforeInputRecording=false;auto originState=captureState();startTasRecording();
    check(tasMode==TAS_COUNTDOWN&&paused&&screenMode==SCREEN_GAME,"recording starts on frozen ordinary screen");
    tasCountdownStartedAt=sdl.GetTicks()-3001u;updateTasTimers();
    runOneFrame(true);runOneFrame(true);auto endState=captureState();
    std::string nativePath;check(saveTasRecording(nativePath),"save native recording");
    tasMode=TAS_IDLE;tasFrames.clear();startTasPlayback(nativePath);
    check(tasMode==TAS_PLAYBACK&&captureState()==originState,"native recording restores exact origin");
    runOneFrame(true);runOneFrame(true);check(tasMode==TAS_IDLE&&!paused&&captureState()==endState,"native recording reaches exact EOF and resumes");
    tas::MovieDocument legacyProject;std::string ioError;
    if(tas::loadMovie(nativePath,legacyProject,ioError)){
        legacyProject.branches.push_back(legacyProject.branch());legacyProject.selected=1;
        legacyProject.branch().track.rows.resize(1);
        check(tas::saveMovie("selected.cntas",legacyProject,false,ioError),"write legacy multibranch fixture");
        startTasPlayback("selected.cntas");
        check(tasMode==TAS_PLAYBACK&&tasFrames.size()==1,"legacy CNTAS replays selected branch only");
        runOneFrame(true);check(tasMode==TAS_IDLE&&!paused,"legacy selected branch natural handoff");
    }else check(false,"load native recording");
    std::cout<<"EXTERNAL TAS "<<passed<<"/"<<count<<" "<<(passed==count?"PASS":"FAIL")<<"\n";
    return passed==count?0:34;
}

int App::runTasBranchSelfTest(const std::string& rom) {
    if (!loadRom(rom)) return 30;
    tasRecordingOrigin={};tasRecordingOrigin.romSha=currentGame.hash;tasRecordingOrigin.romName=romBase;tasRecordingOrigin.region=ciphernes_get_timing_region(core);tasRecordingOrigin.initialState=captureState();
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
    tas::MovieDocument loaded;std::string error;
    if(!tas::loadMovie(savedPath,loaded,error)||loaded.branch().track.size()!=17||loaded.branch().track.at(16).port1!=0x01||loaded.origin.romName!=romBase)return 38;
    // Keep the test movie from being auto-exported by the App destructor.
    tasMode = TAS_IDLE;
    tasFrames.clear();
    std::cout << "TAS BRANCH TEST PASS: rewind/commit, slot 1, restored future slot 2, "
                 "exact state + input-prefix, clean native replay export.\n";
    return 0;
}

int App::runArcadeUiSelfTest(){
    int total=0,passed=0;auto check=[&](bool ok,const char* name){++total;passed+=ok;std::cout<<(ok?"PASS ":"FAIL ")<<name<<"\n";};
    auto fixture=[](bool vs,int marker){std::vector<uint8_t> b(16+32768+8192,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=1;b[6]=0x30;b[7]=vs?0x61:0x60;b[16]=0x4c;b[17]=0;b[18]=0x80;b[19]=uint8_t(marker);for(int i=0;i<3;++i){b[16+32762+i*2]=0;b[16+32763+i*2]=0x80;}return b;};
    auto vs=fixture(true,0),other=fixture(true,1),home=fixture(false,0);
    auto countMenu=[&](){return std::count_if(menus.begin(),menus.end(),[](const auto& r){return r.text=="Arcade";});};
    auto load=[&](const auto& b,const char* name){return loadRomImage(b.data(),uint32_t(b.size()),name,name);};
    auto press=[&](SDL_Scancode key){SDL_KeyboardEvent e{};e.keysym.scancode=key;handleKey(e);};
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=SIDEBAR_W;auto click=[&](SDL_Rect r){handleMouseDown(r.x+r.w/2+reservedSidebar(),r.y+r.h/2);};
    check(countMenu()==0,"Arcade hidden without ROM");
    check(load(home,"home.nes")&&countMenu()==0&&!hasArcade(),"ordinary home mapper 99 not detected as Vs");
    check(load(vs,"vs.nes")&&countMenu()==1&&hasArcade()&&vs_arcade::validHash(arcadeHash),"recognized Vs shows Arcade menu");
    const auto hash=arcadeHash;
    auto nr=sidebar_ui::nav(13);handleMouseDown(nr.x+8,nr.y+8);check(activeMenu<0,"Arcade destination uses no drawer");check(screenMode==SCREEN_ARCADE,"Arcade settings opened directly");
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

int App::runVirtualSwapSelfTest(const std::string& source,const std::string& target){
    int pass=0,total=0;auto check=[&](bool ok,const char* msg){++total;pass+=ok;std::cout<<(ok?"PASS ":"FAIL ")<<msg<<"\n";return ok;};
    if(!check(loadRom(source),"load exact supplied RAM-resident diagnostic through real frontend"))return 1;
    muted=true;ciphernes_set_audio_enabled(core,0);
    int frames=0;while(frames<60){runOneFrame(true);++frames;}
    // ROM is allowed to execute normally; no forced PC or guest memory changes.
    while(frames<180){
        const int st=ciphernes_virtual_swap_status(core);if(st==CIPHERNES_SWAP_READY||st==CIPHERNES_SWAP_FINISH_INSTRUCTION)break;
        runOneFrame(true);++frames;
    }
    auto nav=sidebar_ui::nav(4);handleMouseDown(nav.x+3,nav.y+3);
    if(!check(screenMode==SCREEN_SYSTEM&&pageActions().size()==9&&pageActions()[7].enabled&&virtualSwapCanOpen(),"actual System sidebar exposes operation only during suspended RAM execution"))return 1;
    const auto before=captureState();const auto oldHash=currentGame.hash;
    auto dlg=[&](int button){int w=0,h=0;uiDimensions(w,h);auto r=media_ui::modalButton(media_ui::dialog(w,h),button,2);handleMouseDown(r.x+r.w/2,r.y+r.h/2);};
    // Native file dialogs are not programmatically populated by this test;
    // stageVirtualSwap is the exact handler receiving the user's chosen path.
    const auto targetHash=desktop::inspectGame(target,false,true).hash;
    check(stageVirtualSwap(target)&&mediaMode==5&&mediaSwapHash==targetHash,"actual confirmation contains exact selected target identity");
    dlg(0);check(!virtualSwapActive()&&mediaMode==0&&captureState()==before&&currentGame.hash==oldHash,"cancel preserves exact machine and identity");
    if(!check(stageVirtualSwap(target)&&mediaMode==5,"restage exact target for explicit consent"))return 1;
    dlg(1);
    if(!check(virtualSwapActive()&&paused&&screenMode==SCREEN_GAME&&currentGame.hash==targetHash,"actual confirmation switches visible cartridge and keeps session paused"))return 1;
    check(captureState().empty()&&ciphernes_get_state_size(core)==0&&!restoreState(before),"cross-swap state operations rejected");
    check(!rewindOneFrame()&&!actionHeld(REWIND_SPECIAL)&&rewindHistory.size()==0,"prior rewind discarded and disabled");
    startTasRecording();startTasPlayback("unavailable.ci");check(tasMode==TAS_IDLE&&!submenuItemsFor(12)[0].enabled,"TAS schema unavailable in virtual session");
    dispatchCommand(CMD_SOFT_RESET);dispatchCommand(CMD_HARD_RESET);check(virtualSwapActive()&&currentGame.hash==targetHash,"reset cannot masquerade as cold reload");
    toggleCheats();check(!cheatsEnabled,"cheats not applied to replacement timeline");
    dispatchCommand(CMD_PAUSE);
    Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;matFocus=true;updateUiInputGuard();
    keys[controllerKeys[0][4]]=1;for(int i=0;i<3;++i)runOneFrame(true);
    keys[controllerKeys[0][4]]=0;for(int i=0;i<30;++i)runOneFrame(true);
    check(!paused&&virtualSwapActive(),"ordinary controller and resumed execution after confirmed replacement");
    keyboardState=nullptr;keyboardStateCount=0;
    check(loadRom(source)&&!virtualSwapActive()&&ciphernes_get_state_size(core)>0&&currentGame.hash==oldHash,"ordinary cold reload restores state-capable original machine");
    unloadRom();
    std::cout<<"VIRTUAL REPLACEMENT UI "<<pass<<"/"<<total<<" "<<(pass==total?"PASS":"FAIL")<<"\n";return pass==total?0:1;
}
int App::runClockAlignmentSelfTest(const std::string& path){
    int pass=0,total=0;
    auto check=[&](bool value,const char* name){++total;if(value)++pass;std::cout<<(value?"PASS ":"FAIL ")<<name<<"\n";return value;};
    auto click=[&](int i){int w=0,h=0;uiDimensions(w,h);auto r=workspace_ui::pageAction(w,h,i);handleMouseDown(r.x+2,r.y+2);};
    auto open=[&](){auto nav=sidebar_ui::nav(4);handleMouseDown(nav.x+3,nav.y+3);if(screenMode!=SCREEN_SYSTEM||pageActions().size()!=9||!pageActions()[8].enabled)return false;click(8);return screenMode==SCREEN_CLOCK_ALIGNMENT&&pageActions().size()==5;};
    Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;muted=true;ciphernes_set_audio_enabled(core,0);
    check(!romLoaded&&clockAlignment()==0&&open(),"actual unloaded sidebar System clock-alignment page");
    for(int mode=1;mode<=4;++mode){
        if(screenMode!=SCREEN_CLOCK_ALIGNMENT)check(open(),"reopen clock chooser");
        check(pageActions()[mode].enabled,"measured cold choice enabled");click(mode);
        check(clockAlignment()==mode&&menuChecked(CMD_CLOCK_LEGACY+mode)&&!clockActive(),"actual clicked cold selection and checked status");
        check(loadInputBindings()&&clockAlignment()==mode,"actual saved config reload restores exact selection");
        check(loadRom(path)&&clockActive()&&ciphernes_active_ntsc_clock_alignment(core)==mode,"actual desktop cartridge cold load activates requested alignment");
        ciphernes_set_audio_enabled(core,0);for(int i=0;i<6;++i)runOneFrame(true);
        check(!ciphernes_ntsc_clock_fault(core)&&clockActive()&&!paused,"normal frontend frame execution without guard fault");
        check(open(),"clock status page accessible when loaded");
        for(int i:{6,10}){auto n=sidebar_ui::nav(i);handleMouseDown(n.x+3,n.y+3);}
        check(screenMode==SCREEN_CLOCK_ALIGNMENT&&clockCommandUnavailable(CMD_SAVE_MANAGER)&&clockCommandUnavailable(CMD_CONFIG_CHEATS),"actual measured sidebar rejects disabled state and cheat pages");
        dispatchCommand(CMD_UI_COMPATIBILITY);check(!ciphernes_get_compatibility_mode(core)&&clockActive(),"compatibility preference cannot conflict with measured session");
        bool disabled=true;for(const auto& item:pageActions())disabled&=!item.enabled;
        check(disabled,"loaded machine disables all five cold choices");click(0);check(clockAlignment()==mode,"disabled choice did not switch or fall back");
        dispatchCommand(CMD_CLOCK_LEGACY);check(clockAlignment()==mode,"direct handler rejects loaded switch");
        dispatchCommand(CMD_HARD_RESET);dispatchCommand(CMD_SOFT_RESET);dispatchCommand(CMD_PORT1_NONE);
        check(clockActive()&&portConnected[0]&&ciphernes_get_standard_pad_connected(core,0),"reset and live controller topology guarded");
        check(captureState().empty()&&clockCommandUnavailable(CMD_SAVE_STATE)&&clockCommandUnavailable(CMD_LOAD_STATE)&&clockCommandUnavailable(CMD_LOAD_RECOVERY),"no measured save/load/recovery state");
        startTasRecording();check(tasMode==TAS_IDLE&&clockCommandUnavailable(CMD_TAS_VIEW_RECORDED_INPUTS)&&clockCommandUnavailable(CMD_RECORD)&&!virtualSwapCanOpen(),"TAS, recording and virtual replacement disabled");
        dispatchCommand(CMD_CLOSE_ROM);check(!romLoaded&&clockAlignment()==mode&&!clockActive(),"close retains selected profile but no running profile");
    }
    check(open(),"return to clock alignment after last close");click(0);
    check(!clockSelected()&&loadInputBindings()&&!clockSelected(),"Legacy selection persisted");
    check(loadRom(path)&&!clockActive(),"ordinary desktop cold load restores Legacy");ciphernes_set_audio_enabled(core,0);runOneFrame(true);
    auto legacy=captureState();check(!legacy.empty()&&restoreState(legacy)&&captureState()==legacy,"ordinary state roundtrip restored");
    unloadRom();keyboardState=nullptr;keyboardStateCount=0;
    std::cout<<"CLOCK ALIGNMENT DESKTOP "<<pass<<"/"<<total<<"\n";return pass==total?0:1;
}

int App::runControllerHardwareSelfTest(const std::string& path){
    // This private entrypoint regression uses the authored allpads ROM.
    // The standard public snapshot format exposes the guest's 2 KiB RAM.
    int pass=0,total=0;
    auto check=[&](bool b,const char* msg){++total;if(b)++pass;std::cout<<(b?"PASS ":"FAIL ")<<msg<<"\n";return b;};
    auto ram=[&](int a)->int{const auto v=captureState();if(v.size()<23||readU32LE(v.data()+4)!=34)return -1;
        size_t off=22u+readU32LE(v.data()+18);if(off+5+2048>v.size())return -1;return v[off+5+a];};
    auto click=[&](int id){int w=0,h=0;uiDimensions(w,h);w-=reservedSidebar();auto box=inputControlRect(w,h,id);if(box.w<=0)return false;handleMouseDown(box.x+box.w/2+reservedSidebar(),box.y+box.h/2);return true;};
    auto choose=[&](int index){auto nav=sidebar_ui::nav(4);handleMouseDown(nav.x+3,nav.y+3);if(screenMode!=SCREEN_SYSTEM)return false;int w=0,h=0;uiDimensions(w,h);auto box=workspace_ui::pageAction(w,h,index);handleMouseDown(box.x+2,box.y+2);return screenMode==SCREEN_SYSTEM;};
    Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;matFocus=true;muted=true;
    auto frame=[&](int n){while(n--)runOneFrame(true);};
    auto clear=[&](){std::memset(keys,0,sizeof(keys));updateUiInputGuard();};
    auto bind=[&](int p,int i,SDL_Scancode k){controllerKeys[p][i]=k;};
    check(choose(5)&&consoleModel()==1,"System actual NES-101 I/O choice");
    check(loadRom(path),"cold boot actual allpads using NES-101");ciphernes_set_audio_enabled(core,0);clear();frame(310);
    check(ram(0x314)==2&&ram(0x315)==1&&ram(0x316)==1,"actual guest detects two NES-101 dogbone pads");
    check(choose(6)&&consoleModel()==1,"loaded machine prevents console model change");returnToGame();clear();
    startTasRecording();check(tasMode==TAS_IDLE,"nondefault model blocks legacy TAS");
    unloadRom();check(choose(6)&&consoleModel()==2,"System actual HVC-001 I/O choice");
    dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);check(click(21)&&click(39),"Famicom pad 2 microphone remap available");
    SDL_KeyboardEvent e{};e.keysym.scancode=SDL_SCANCODE_V;handleKey(e);check(microphoneKey==SDL_SCANCODE_V&&!microphoneCapture,"microphone host key capture");click(72);click(73);
    check(loadRom(path),"cold boot actual allpads using HVC-001");ciphernes_set_audio_enabled(core,0);
    for(int p=0;p<2;++p)for(int i=0;i<8;++i)bind(p,i,SDL_SCANCODE_UNKNOWN);
    bind(1,4,SDL_SCANCODE_A);bind(1,0,SDL_SCANCODE_S);bind(1,6,SDL_SCANCODE_D);bind(1,7,SDL_SCANCODE_F);
    clear();frame(310);check(ram(0x314)==2&&ram(0x315)==2&&ram(0x316)==3,"actual guest identifies Famicom controllers");
    keys[SDL_SCANCODE_A]=1;frame(40);clear();frame(20);keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_S]=keys[SDL_SCANCODE_D]=keys[SDL_SCANCODE_F]=keys[microphoneKey]=1;frame(30);
    check(ram(0x320)==0x88&&(ram(0x321)&0x80),"normal frontend input path delivers pad2 buttons and microphone, absent Start/Select");
    clear();frame(30);check(ram(0x320)==0&&!(ram(0x321)&0x80),"microphone and pad release");
    auto snapshot=captureState();check(!snapshot.empty()&&snapshot[4]==34&&restoreState(snapshot)&&captureState()==snapshot,"profile-specific state roundtrip");
    dispatchCommand(CMD_PORT2_NONE);check(portConnected[1]&&ciphernes_get_standard_pad_connected(core,1),"hardwired controller cannot unplug");
    unloadRom();check(choose(4)&&consoleModel()==0,"restore NES-001 model");
    dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);check(click(38)&&fourScore(),"actual input page connects Four Score");
    check(click(202)&&fourScorePlayer==2&&click(100),"third player binding surface");e.keysym.scancode=SDL_SCANCODE_G;handleKey(e);
    check(controllerKeys[2][0]==SDL_SCANCODE_G,"third player host binding isolated");click(72);click(73);
    check(fourScore()&&controllerKeys[2][0]==SDL_SCANCODE_G,"Four Score and third mapping survive saved config/reload");
    check(loadRom(path),"cold boot actual allpads using Four Score");ciphernes_set_audio_enabled(core,0);
    for(int p=0;p<4;++p)for(int i=0;i<8;++i)bind(p,i,SDL_SCANCODE_UNKNOWN);
    bind(0,4,SDL_SCANCODE_A);bind(0,2,SDL_SCANCODE_S);bind(0,3,SDL_SCANCODE_D);
    bind(1,5,SDL_SCANCODE_F);bind(1,0,SDL_SCANCODE_G);bind(2,7,SDL_SCANCODE_H);bind(3,1,SDL_SCANCODE_J);
    clear();frame(310);check(ram(0x314)==1&&ram(0x315)==4,"actual guest identifies Four Score");
    keys[SDL_SCANCODE_A]=1;frame(40);clear();frame(20);
    keys[SDL_SCANCODE_A]=keys[SDL_SCANCODE_D]=keys[SDL_SCANCODE_F]=keys[SDL_SCANCODE_G]=keys[SDL_SCANCODE_H]=keys[SDL_SCANCODE_J]=1;frame(30);
    check(ram(0x320)==0x81&&ram(0x321)==0x20&&ram(0x322)==0x10&&ram(0x323)==0x48&&ram(0x324)==4&&ram(0x325)==0x20,"actual frontend four independent player packets and signatures");
    clear();frame(30);check(ram(0x320)==0&&ram(0x321)==0&&ram(0x323)==0&&ram(0x324)==0,"all four frontend pads release");
    // Exercise the real host controller enumeration and AUTO hot-plug path,
    // independently of the keyboard route above. The guest remains allpads.
    auto attach=reinterpret_cast<int(*)(int,int,int,int)>(dlsym(sdl.library,"SDL_JoystickAttachVirtual"));
    auto detach=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_JoystickDetachVirtual"));
    auto setButton=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualButton"));
    auto update=reinterpret_cast<void(*)()>(dlsym(sdl.library,"SDL_JoystickUpdate"));
    const int initialDevices=sdl.NumJoysticks();int virtualIds[4]={-1,-1,-1,-1};
    bool attached=attach&&detach&&setButton&&update&&initialDevices==0;
    if(attached)for(int p=0;p<4;++p){virtualIds[p]=attach(0,4,12,1);attached&=virtualIds[p]>=0;}
    if(check(attached,"four independent SDL virtual pad attachments")){
        openControllers();for(auto& choice:portDeviceChoice)choice="AUTO";
        std::set<int> assigned;bool distinct=controllers.size()==4;
        for(int p=0;p<4;++p){int idx=assignedControllerIndex(p);distinct&=idx>=0&&assigned.insert(idx).second;}
        if(check(distinct,"AUTO assigns four distinct host pads")){
            const int buttonIndex[]={4,5,7,1};
            for(int p=0;p<4;++p){for(int i=0;i<8;++i)controllerPadBindings[p][i]=PadBinding();controllerPadBindings[p][buttonIndex[p]]=PadBinding(PAD_BIND_JOYSTICK_BUTTON,3,0);}
            bool setAll=true;for(int p=0;p<4;++p)setAll&=setButton(controllers[assignedControllerIndex(p)].joystick,3,1)==0;
            update();frame(30);
            check(setAll&&ram(0x320)==0x80&&ram(0x321)==0x20&&ram(0x323)==0x40&&ram(0x324)==4,"four actual SDL pad events reach independent guest packet positions");
            closeControllers();check(detach(virtualIds[3])==0,"fourth host pad hot-unplug");virtualIds[3]=-1;openControllers();update();frame(30);
            check(assignedControllerIndex(3)<0&&ram(0x324)==0&&ram(0x322)==0x10&&ram(0x325)==0x20,"missing host pad neutral, Four Score hardware remains connected");
        }
    }
    closeControllers();if(detach)for(int p=3;p>=0;--p)if(virtualIds[p]>=0)detach(virtualIds[p]);
    openControllers();clear();frame(30);check(ram(0x320)==0&&ram(0x321)==0&&ram(0x323)==0&&ram(0x324)==0,"all hot-unplugged host pads neutral");
    auto fourState=captureState();check(restoreState(fourState)&&captureState()==fourState,"Four Score state exact restore");
    dispatchCommand(CMD_CONFIG_CONTROLLER_INPUT);check(click(38)&&!fourScore(),"Four Score disconnect via UI");returnToGame();clear();
    check(!restoreState(fourState),"state topology mismatch rejected without restoring incompatible packet");
    unloadRom();dispatchCommand(CMD_PORT2_NONE);check(!portConnected[1]&&!ciphernes_get_standard_pad_connected(core,1),"unplugged physical port");
    check(loadRom(path),"cold boot allpads with empty port");ciphernes_set_audio_enabled(core,0);clear();frame(310);
    check(ram(0x314)==1&&ram(0x315)==0,"actual guest detects one pad, not neutral phantom");
    unloadRom();dispatchCommand(CMD_PORT2_CONTROLLER);check(!ciphernes_has_nondefault_controller_hardware(core),"default restored");
    keyboardState=nullptr;keyboardStateCount=0;
    std::cout<<"CONTROLLER HARDWARE UI "<<pass<<"/"<<total<<" "<<(pass==total?"PASS":"FAIL")<<"\n";return pass==total?0:1;
}
int App::runDemoBoySelfTest(const std::string& firmware,const std::string& gb,const std::string& output){
    unsigned checks=0,failed=0;
    auto check=[&](bool ok,const char* label){++checks;if(!ok)++failed;std::cout<<(ok?"PASS ":"FAIL ")<<label<<"\n";};
    auto click=[&](SDL_Rect r){handleMouseDown(r.x+r.w/2,r.y+r.h/2);};
    auto rail=[&](int i){sidebarScroll=0;click(sidebar_ui::nav(i));};
    auto choose=[&](const std::string& path){selfTestRomChoiceReady=true;selfTestRomChoice={nesui::NativeChoice::Selected,path};};
    auto cancel=[&](){selfTestRomChoiceReady=true;selfTestRomChoice={nesui::NativeChoice::Cancelled,{}};};
    int w=0,h=0;uiDimensions(w,h);
    auto snap=[&](const char* suffix){
        render(false);int pw=0,ph=0;sdl.GetRendererOutputSize(renderer,&pw,&ph);std::vector<uint32_t> pixels(size_t(pw)*ph);
        return pw>0&&ph>0&&sdl.RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,pixels.data(),pw*4)==0&&writePng(output+suffix+".png",pixels.data(),pw,ph);
    };
    auto homeOpen=[&](const std::string& path){rail(0);choose(path);click(workspace_ui::action(w,h,0));};
    auto ordinaryFirmware=[&](){
        bool normal=romLoaded&&!kioskActive()&&currentGame.mapper==0&&currentGame.format=="iNES"&&currentGame.hash==readDemoFirmware(firmware).hash;
        if(!normal)return false;
        const bool tools=!kioskCommandUnavailable(CMD_SAVE_MANAGER)&&!kioskCommandUnavailable(CMD_TAS_RECORD_INPUTS)&&!kioskCommandUnavailable(CMD_CONFIG_CHEATS)&&ciphernes_get_state_size(core)>0;
        for(unsigned i=0;i<4;++i)runOneFrame(true);
        auto state=captureState();runOneFrame(true);
        return tools&&!state.empty()&&restoreState(state)&&captureState()==state;
    };
    auto openDemo=[&](const std::string& path){rail(18);choose(path);click(workspace_ui::demoAction(w,h,0));};
    auto importThroughPrefs=[&](const std::string& path){
        rail(16);auto tab=preferencesNav(w-SIDEBAR_W,h,9);tab.x+=SIDEBAR_W;click(tab);
        choose(path);auto items=preferenceItems();
        for(size_t i=0;i<items.size();++i)if(items[i].command==CMD_DEMOBOY_IMPORT){auto row=preferencesRow(w-SIDEBAR_W,h,int(i));row.x+=SIDEBAR_W;click(row);return;}
    };
    check(!gameGenieSelected()&&!demoFirmwareInstalled()&&!romLoaded,"Fresh ordinary NES startup, no imported firmware");
    rail(18);check(screenMode==SCREEN_HOME&&!demoFirmwareInstalled(),"Missing firmware sidebar destination disabled");
    check(snap("-disabled"),"Actual disabled-tab Home screenshot");
    homeOpen(firmware);check(ordinaryFirmware(),"Manually opened original firmware before import: ordinary Mapper 0, NES states and tools");
    check(snap("-manual-nes"),"Actual manual firmware NES screenshot");
    rail(6);check(screenMode==SCREEN_SAVE_MANAGER,"Manual firmware opens real NES save manager");
    homeOpen(gb);check(!kioskActive()&&currentGame.mapper==0,"Normal NES Open cannot launch GB");
    auto gbZip=(std::filesystem::path(gb).parent_path()/"multi.zip").string();
    if(fileExists(gbZip)){auto beforeZip=captureState();homeOpen(gbZip);check(!kioskActive()&&captureState()==beforeZip,"Ordinary NES chooser rejects a GB-only ZIP without state change");}
    importThroughPrefs(gb);check(!demoFirmwareInstalled(),"Invalid firmware import remains disabled");
    rail(18);check(screenMode!=SCREEN_DEMOBOY,"Invalid firmware cannot enable destination");
    importThroughPrefs(firmware);check(demoFirmwareInstalled()&&demoBoyAvailable(),"Actual Preferences firmware import enables dedicated destination");
    auto hash=demoFirmware.hash;importThroughPrefs(gb);check(demoFirmware.hash==hash,"Invalid replacement retains installed firmware");
    rail(1);check(screenMode==SCREEN_LIBRARY&&&viewLibrary()==&library&&!demoWorkspaceView(),"NES library has only ordinary NES destination");
    check(snap("-nes-library"),"Actual separate NES library screenshot");
    {SDL_KeyboardEvent key{};key.keysym.scancode=SDL_SCANCODE_F1;key.keysym.mod=KMOD_CTRL;handleKey(key);key.keysym.mod=0;key.keysym.scancode=SDL_SCANCODE_DOWN;for(int i=0;i<sidebar_ui::visualOf(18);++i)handleKey(key);key.keysym.scancode=SDL_SCANCODE_RETURN;handleKey(key);}
    check(screenMode==SCREEN_DEMOBOY&&&viewLibrary()==&gbLibrary&&gbLibrary.entries.empty(),"Keyboard opens dedicated Demo Boy workspace; no mode toggle");
    click(workspace_ui::demoAction(w,h,3));
    check(screenMode==SCREEN_DEMOBOY&&&viewLibrary()==&gbLibrary,"Former GB Folders button has no click target");
    auto emptyBody=workspace_ui::body(w,h);click({emptyBody.x,emptyBody.y+236+workspace_ui::libraryShift(w),225,34});
    check(screenMode==SCREEN_DEMOBOY,"No duplicate empty-library folder button in Demo Boy workspace");
    rail(16);auto gbPref=preferencesNav(w-SIDEBAR_W,h,14);gbPref.x+=SIDEBAR_W;click(gbPref);
    auto folderActions=preferenceItems();
    check(screenMode==SCREEN_PREFERENCES&&preferencesTab==14&&&viewLibrary()==&gbLibrary&&std::any_of(folderActions.begin(),folderActions.end(),[](const auto& item){return item.command==CMD_LIBRARY_ADD&&item.enabled;}),"GB folder management remains available in Preferences");
    check(snap("-gb-preferences"),"Actual GB Library preferences screenshot");
    rail(18);
    cancel();click(workspace_ui::demoAction(w,h,0));check(!kioskActive()&&currentGame.mapper==0&&!selfTestRomChoiceReady,"Cancel Open GB chooser preserves NES machine");
    auto oldState=captureState();choose(firmware);click(workspace_ui::demoAction(w,h,0));check(!kioskActive()&&captureState()==oldState,"Invalid GB cartridge does not replace NES session");
    openDemo(gb);check(kioskActive()&&currentGame.format=="GB: DMG candidate"&&screenMode==SCREEN_GAME,"Actual GB button implicitly boots paired kiosk");
    if(!kioskActive())return 2;
    check(gbLibrary.roots.empty()&&!gbLibrary.imported.empty()&&!gbLibrary.entries.empty(),"Manually opened GB persisted without any scan folder");
    {desktop::GameLibrary restored(desktop::LibraryMediaKind::GameBoy);restored.load();check(!restored.imported.empty()&&!restored.entries.empty()&&restored.entries.front().hash==currentGame.hash,"Imported GB record reloads from persisted index");}
    check(gbLibrary.addRoot(std::filesystem::path(gb).parent_path())&&gbLibrary.start(),"Separate GB folder scan starts");
    for(unsigned i=0;i<500&&gbLibrary.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(gbLibrary.poll()&&!gbLibrary.entries.empty()&&!gbLibrary.imported.empty(),"Scan publication preserves explicit imported records");
    check(ciphernes_get_state_size(core)==0&&captureState().empty()&&kioskCommandUnavailable(CMD_TAS_RECORD_INPUTS)&&kioskCommandUnavailable(CMD_SAVE_MANAGER),"Unsupported paired states/TAS disabled only in kiosk");
    for(unsigned i=0;i<90;++i)runOneFrame(true);
    auto frame=ciphernes_get_framebuffer(core);std::vector<uint32_t> before(frame,frame+NES_W*NES_H);
    std::array<Uint8,512> keys{};keyboardState=keys.data();keyboardStateCount=keys.size();resumeInputGuard=false;
    auto a=controllerKeys[0][4];if(a>=0&&a<int(keys.size()))keys[a]=1;
    for(unsigned i=0;i<90;++i)runOneFrame(true);
    frame=ciphernes_get_framebuffer(core);check(!std::equal(before.begin(),before.end(),frame),"Mapped A input changes actual TV pixels");keys.fill(0);
    check(writePng(output+"-raw.png",frame,NES_W,NES_H),"Actual native PPU screenshot");
    check(snap("-desktop"),"Actual paired TV desktop screenshot");
    // Compare the full cached SDL target, not merely the guest rectangle.
    // Keep the target's last valid contents across the deliberately uncached
    // reference draw; real event/fallback paths still invalidate as usual.
    toastUntil=0;uiDirty=true;int sw=0,sh=0;sdl.GetRendererOutputSize(renderer,&sw,&sh);
    std::vector<uint32_t> fastPixels(size_t(sw)*sh),referencePixels(fastPixels.size());
    bool cacheExact=true;unsigned cachedHits=kioskChromeHits,cachedBuilds=kioskChromeBuilds;
    auto readPixels=[&](std::vector<uint32_t>& pixels){return sdl.RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,pixels.data(),sw*4)==0;};
    for(int i=0;i<12;++i){
        if(i==4){handleMouseMotion(45,100);uiDirty=true;}
        if(i==8){muted=!muted;uiDirty=true;}
        runOneFrame(true);const bool good=kioskRenderPlaying(sw,sh);const bool saved=kioskChromeValid;
        cacheExact&=good&&readPixels(fastPixels);
        render(false);cacheExact&=readPixels(referencePixels)&&fastPixels==referencePixels;
        kioskChromeValid=saved;uiDirty=false;
    }
    muted=!muted;uiDirty=true;
    check(cacheExact&&kioskChromeBuilds-cachedBuilds==3&&kioskChromeHits-cachedHits==9,"12 exact full SDL kiosk chrome images; hover/mute rebuild and nine cache hits");
    paused=true;check(!kioskRenderPlaying(sw,sh)&&!kioskChromeValid,"Paused kiosk bypasses cached renderer");paused=false;
    perfOverlay=true;check(!kioskRenderPlaying(sw,sh),"Live performance overlay bypasses cache");perfOverlay=false;
    toast("test",1000);check(!kioskRenderPlaying(sw,sh),"Transient toast bypasses cache");toastUntil=0;
    kioskTargetUnavailable=true;check(!kioskRenderPlaying(sw,sh),"Unavailable target uses ordinary renderer");kioskTargetUnavailable=false;
    check(!actionHeld(REWIND_SPECIAL),"Kiosk cannot enter NES rewind transport");

    keyboardState=nullptr;keyboardStateCount=0;
    rail(0);check(screenMode==SCREEN_HOME&&kioskActive(),"Home does not replace or resume kiosk");
    click(workspace_ui::action(w,h,1));check(screenMode==SCREEN_HOME&&kioskActive(),"NES Home Return cannot resume GB guest");
    rail(18);check(screenMode==SCREEN_DEMOBOY&&!libraryFiltered.empty(),"Dedicated page contains only GB library");
    check(snap("-workspace"),"Actual populated Demo Boy workspace screenshot");
    click(workspace_ui::libraryAction(w,h,3));check(!gbGrid&&libraryGrid,"GB list view leaves NES grid preference unchanged");
    click(workspace_ui::libraryAction(w,h,2));check(gbGrid&&libraryGrid,"GB grid preference independent");
    click(workspace_ui::libraryAction(w,h,1));check(gbFavourites&&!libraryFavourites,"GB favourite filter does not modify NES filter");
    click(workspace_ui::libraryAction(w,h,0));check(!gbFavourites&&!libraryFavourites,"GB All Games filter restored");
    click(workspace_ui::demoAction(w,h,1));check(screenMode==SCREEN_GAME&&kioskActive(),"Dedicated Return resumes mounted kiosk");
    auto current=currentGame.hash;std::filesystem::remove(demoPath);
    rail(0);rail(18);check(screenMode==SCREEN_DEMOBOY&&kioskActive()&&!demoFirmwareInstalled(),"Removed firmware: mounted kiosk management remains reachable");
    choose(gb);click(workspace_ui::demoAction(w,h,0));
    check(selfTestRomChoiceReady&&currentGame.hash==current&&kioskActive(),"Removed firmware blocks actual Open GB button before native chooser");selfTestRomChoiceReady=false;
    check(!loadGb(gb)&&currentGame.hash==current,"Removed firmware blocks any replacement; mounted identity retained");
    click(workspace_ui::demoAction(w,h,2));check(!romLoaded&&!kioskActive()&&screenMode==SCREEN_HOME,"Close mounted kiosk with firmware absent");
    rail(18);check(screenMode==SCREEN_HOME&&!demoFirmwareInstalled(),"Removed firmware tab disables after closing");
    // An externally invalid installed file is not trusted, even if its bytes have the expected size.
    auto invalid=readBinary(firmware);invalid[32]^=1;check(writeBinary(demoPath,invalid),"Synthetic invalid installed-copy fixture");
    rail(18);check(screenMode==SCREEN_HOME&&!demoFirmwareInstalled(),"Corrupt installed firmware cannot enable destination");
    importThroughPrefs(firmware);rail(18);check(screenMode==SCREEN_DEMOBOY&&demoBoyAvailable(),"Reimport restores dedicated launch");
    dispatchCommand(CMD_UI_PAL);rail(0);rail(18);
    check(screenMode==SCREEN_DEMOBOY&&demoFirmwareInstalled()&&!demoBoyAvailable(),"Verified firmware permits browsing with incompatible PAL setting but not launch");
    choose(gb);click(workspace_ui::demoAction(w,h,0));check(selfTestRomChoiceReady&&!romLoaded,"Incompatible PAL launch refuses before native chooser");selfTestRomChoiceReady=false;
    dispatchCommand(CMD_UI_NTSC);check(demoBoyAvailable(),"Restoring NTSC Legacy RGB re-enables launch");
    rail(18);choose(gb);SDL_KeyboardEvent openKey{};openKey.keysym.scancode=SDL_SCANCODE_O;openKey.keysym.mod=KMOD_CTRL;handleKey(openKey);
    check(kioskActive()&&!selfTestRomChoiceReady,"Dedicated Ctrl+O opens GB via ordinary chooser route after reimport");
    const auto multi=(std::filesystem::path(gb).parent_path()/"multi.zip").string();
    if(fileExists(multi)){
        auto oldHash=currentGame.hash;rail(18);
        choose(multi);click(workspace_ui::demoAction(w,h,0));
        check(mediaMode==6&&gbArchiveMembers.size()==2&&currentGame.hash==oldHash,"GB ZIP button opens selection without replacing guest");
        SDL_KeyboardEvent key{};key.keysym.scancode=SDL_SCANCODE_ESCAPE;handleKey(key);
        check(mediaMode==0&&currentGame.hash==oldHash&&kioskActive(),"ZIP cancel preserves guest");
        choose(multi);click(workspace_ui::demoAction(w,h,0));check(mediaMode==6,"Multiple member chooser restaged");
        check(snap("-zip"),"Actual ZIP selection screenshot");
        auto chosen=std::find_if(gbArchiveMembers.begin(),gbArchiveMembers.end(),[&](const auto& m){return m.hash!=oldHash;});bool different=chosen!=gbArchiveMembers.end();
        if(different)mediaFocus=int(chosen-gbArchiveMembers.begin());auto selected=different?chosen->hash:std::string();
        key.keysym.scancode=SDL_SCANCODE_RETURN;handleKey(key);
        check(different&&mediaMode==0&&currentGame.hash==selected&&kioskActive()&&!currentGame.member.empty(),"Exact selected ZIP member boots automatically");
        rail(18);check(!loadGb(multi,std::string(64,'0'))&&kioskActive()&&currentGame.hash==selected,"Stale ZIP identity retains mounted kiosk");
        librarySearch=selected;refreshLibraryFilter();check(!libraryFiltered.empty(),"GB ZIP member individually indexed");
        if(!libraryFiltered.empty()){
            libraryFocus=0;selectedLibrary=int(libraryFiltered[0]);auto e=gbLibrary.entries[selectedLibrary];
            auto card=workspace_ui::entry(w,h,gbGrid,0);libraryContext(card.x+6,card.y+6,w,h);
            check(mediaMode==1&&mediaHash=="gb:"+selected,"Right-click GB card targets exact media namespace");
            mediaMode=0;auto body=workspace_ui::body(w,h);click({body.x+92,body.y+body.h-38,138,34});
            check(screenMode==SCREEN_DEMOBOY_DETAIL&&viewLibrary().entries[selectedLibrary].hash==selected,"Dedicated detail retains exact selected member");
            auto keyHash=desktop::mediaKey(e);check(importMediaPath(keyHash,desktop::Box,output+"-raw.png",false),"Import actual local image in GB artwork");
            auto files=desktop::mediaFiles(keyHash,desktop::Box);
            check(files.size()==1&&files[0].rfind("GBArtwork/",0)==0&&desktop::mediaFiles(e.hash,desktop::Box).empty(),"GB artwork independent of NES namespace");
            check(!libraryCover(e,0).empty()&&cachedArt(libraryCover(e,0)).texture,"GB card resolves and decodes imported artwork");
            click({body.x+162,body.y+272,150,36});check(gbLibrary.favourites.count(selected)&&!library.favourites.count(selected),"GB favourites stay separated");
            {desktop::GameLibrary saved(desktop::LibraryMediaKind::GameBoy);saved.load();check(saved.favourites.count(selected)&&!saved.imported.empty()&&!desktop::mediaFiles(keyHash,desktop::Box).empty(),"Favourite/import/artwork persists on reload");}
            check(snap("-artwork"),"Actual dedicated GB details screenshot");
            click({body.x,body.y+272,150,36});check(kioskActive()&&currentGame.hash==selected&&mediaMode==0,"Detail Play launches exact ZIP member");
            check(desktop::removeMedia(keyHash,desktop::Box,0)&&desktop::mediaFiles(keyHash,desktop::Box).empty(),"GB artwork removal isolated");
        }
    }
    homeOpen(firmware);check(ordinaryFirmware(),"GB-to-manual firmware transition restores ordinary NES tools and exact state roundtrip");
    rail(1);check(screenMode==SCREEN_LIBRARY&&&viewLibrary()==&library&&std::none_of(library.entries.begin(),library.entries.end(),desktop::isGameBoy),"NES library never shows GB records");
    const auto music=(std::filesystem::path(gb).parent_path()/"many.nsf").string();
    if(fileExists(music)){
        rail(0);choose(music);click({workspace_ui::body(w,h).x+206,workspace_ui::body(w,h).y+165,130,34});
        check(isNsf()&&!kioskActive(),"NES-to-NSF route remains ordinary");
        openDemo(gb);check(!isNsf()&&kioskActive(),"NSF-to-GB transition auto-mounts kiosk");
        rail(0);choose(music);click({workspace_ui::body(w,h).x+206,workspace_ui::body(w,h).y+165,130,34});
        check(isNsf()&&!kioskActive(),"GB-to-NSF route replaces paired machine");
    }
    openDemo(gb);check(kioskActive(),"Final dedicated GB launch");
    rail(18);click(workspace_ui::demoAction(w,h,2));check(!romLoaded&&!kioskActive()&&screenMode==SCREEN_DEMOBOY,"Dedicated Close returns to mini library");
    // Folder removal and empty rescan preserve explicitly opened identities.
    if(!gbLibrary.roots.empty()){check(gbLibrary.removeRoot(0)&&gbLibrary.start(),"Remove scanned folder without deleting imported games");while(gbLibrary.scanning())std::this_thread::sleep_for(std::chrono::milliseconds(5));check(gbLibrary.poll()&&!gbLibrary.imported.empty()&&!gbLibrary.entries.empty(),"Empty rescan retains explicit opened GB entries");}
    check(!gameGenieSelected()&&bootSelection.allowsNes(),"No persistent kiosk boot selection");
    std::cout<<"Demo Boy II workspace UI "<<checks-failed<<"/"<<checks<<"\n";return failed?1:0;
}
int App::runWorkspaceSelfTest(const std::string& path){
    int passed=0,total=0;bool ok=true;
    auto check=[&](bool value,const char* label){++total;passed+=value;ok&=value;std::cout<<(value?"PASS ":"FAIL ")<<label<<"\n";};
    auto click=[&](SDL_Rect r){handleMouseDown(r.x+r.w/2,r.y+r.h/2);};
    auto key=[&](int sc,int mods=0){SDL_KeyboardEvent e{};e.keysym.scancode=sc;e.keysym.mod=mods;handleKey(e);};
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);
    navigateWorkspace(SCREEN_HOME);check(screenMode==SCREEN_HOME,"Home navigation");
    click(workspace_ui::nav(1));check(screenMode==SCREEN_LIBRARY,"Library navigation");
    check(library.addRoot(std::filesystem::path(path).parent_path())&&library.start(),"Background library start");
    for(int i=0;i<1000&&library.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(5));
    check(library.poll(),"Background publication");
    refreshLibraryFilter();check(!libraryFiltered.empty(),"Indexed entries visible");
    auto hash=desktop::inspectGame(path).hash;
    librarySearch=hash;refreshLibraryFilter();check(!libraryFiltered.empty(),"Content hash filtering");
    libraryFocus=0;key(SDL_SCANCODE_RETURN);check(romLoaded&&screenMode==SCREEN_GAME&&currentGame.hash==hash,"Library launches via normal loader");
    check(!library.recent.empty()&&library.recent.front().hash==hash,"Recent content identity");
    dispatchCommand(CMD_PAUSE);auto before=captureState(false);dispatchCommand(CMD_FRAME_STEP);check(paused&&captureState(false)!=before,"Single frame advances and remains paused");
    dispatchCommand(CMD_SAVE_MANAGER);check(screenMode==SCREEN_SAVE_MANAGER&&!slotPresent[0],"Empty save manager");
    auto save=workspace_ui::slotSave(w,h);click(save);check(slotPresent[0]&&slotTexture[0],"Save creates decoded thumbnail");
    auto statePath=workspace_ui::statePath(romBase,1);auto bytes=readBinary(statePath);
    click(save);check(confirmOverwrite&&readBinary(statePath)==bytes,"Overwrite confirmation leaves existing state untouched");
    click(save);check(!confirmOverwrite&&slotPresent[0],"Confirmed overwrite");
    dispatchCommand(CMD_FRAME_STEP);loadState();check(restoredDisplayVisible,"Non-TAS saved framebuffer restored");
    check(checkStateIdentity(statePath,readBinary(statePath))==1,"New slot exact image and checksum identity");
    std::filesystem::create_directories("TestExport");check(exportStateFile("TestExport"),"State and identity export");
    check(!exportStateFile("TestExport"),"State export refuses overwrite");
    dispatchCommand(CMD_STATE_SLOT_2);check(importStateFile("TestExport/"+std::filesystem::path(statePath).filename().string())&&slotPresent[1],"State import into empty slot");
    check(!importStateFile("TestExport/"+std::filesystem::path(statePath).filename().string()),"Import refuses occupied slot");
    dispatchCommand(CMD_STATE_SLOT_1);auto originalHash=currentGame.hash;currentGame.hash=std::string(64,'0');check(checkStateIdentity(statePath,readBinary(statePath))<0,"Wrong image identity rejected");currentGame.hash=originalHash;
    auto altered=readBinary(statePath);altered.back()^=1;check(checkStateIdentity(statePath,altered)<0,"Altered state checksum rejected");
    dispatchCommand(CMD_SCREENSHOT_RAW);check(fileExists("Screenshots/"+romBase+"_raw.png"),"Raw screenshot");
    dispatchCommand(CMD_ASPECT_CORRECT);auto v=gameViewport(900,650);int gx=0,gy=0;check(v.w*3==v.h*4||std::abs(v.w*3-v.h*4)<=3,"Four-by-three viewport geometry");check(nesAim(v,v.x+v.w-1,v.y+v.h-1,gx,gy)&&gx==255&&gy==239,"Aspect-correct coordinate mapping");
    dispatchCommand(CMD_PIXEL_INTEGER);v=gameViewport(900,650);check(v.w%256==0&&v.h%240==0,"Integer viewport restored");
    dispatchCommand(CMD_VOLUME_DOWN);check(masterVolume==95,"Host master gain control");
    dispatchCommand(CMD_FILTER_LINEAR);check(!sdl.SetTextureScaleMode||linearFilter,"Presentation texture filter");
    dispatchCommand(CMD_REWIND_MEMORY);check(rewindMemory==128,"Rewind memory preset");
    dispatchCommand(CMD_PAUSE_FOCUS);check(pauseOnFocus,"Focus pause preference");
    saveInputBindings();masterVolume=100;rewindMemory=64;pauseOnFocus=false;loadInputBindings();check(masterVolume==95&&rewindMemory==128&&pauseOnFocus,"New options persisted");
    dispatchCommand(CMD_ROM_DETAILS);check(screenMode==SCREEN_ROM_DETAILS,"ROM metadata screen");render();
    check(std::string(desktop::compatibilityStatus(hash))=="Not tested / unknown","Unknown image has no fabricated compatibility verdict");
    dispatchCommand(CMD_PROFILE_SAVE);check(profileActive&&library.profiles.count(hash),"Exact image presentation profile created");
    dispatchCommand(CMD_VOLUME_DOWN);check(volumeNow()==90&&masterVolume==95,"Profile volume isolated from global defaults");
    check(loadRom(path)&&profileActive&&volumeNow()==90,"Exact image profile reapplied on reload");
    dispatchCommand(CMD_PROFILE_CLEAR);check(!profileActive&&volumeNow()==95&&!library.profiles.count(hash),"Remove profile restores global defaults");
    dispatchCommand(CMD_INPUT_DEADZONE);check(inputDeadzone==16000,"Adjustable stick deadzone");
    zapperOffsetX=4;zapperOffsetY=-4;gx=100;gy=100;adjustZapperAim(gx,gy);check(gx==104&&gy==96,"Zapper calibration uses NES pixel offsets");gx=255;gy=0;adjustZapperAim(gx,gy);check(gx==-1&&gy==-1,"Zapper calibration preserves off-screen detection");zapperOffsetX=zapperOffsetY=0;
    dispatchCommand(CMD_HIGH_CONTRAST);check(desktop::highContrast,"High contrast enabled");dispatchCommand(CMD_HIGH_CONTRAST);
    dispatchCommand(CMD_UI_SCALE);check(!sdl.RenderSetScale||uiScalePercent==125,"UI scale choice selectable");
    navigateWorkspace(SCREEN_HOME);if(sdl.RenderSetScale){check(uiScaleFor(1920,1080)==1.25f&&uiScaleFor(900,650)==1.f,"UI scale clamps to minimum geometry");render();int logicalW=0,logicalH=0;uiDimensions(logicalW,logicalH);check(logicalW>=900&&logicalH>=650&&renderUiScale>=1.f,"Scaled UI geometry remains usable");}
    screenMode=SCREEN_GAME;render();check(renderUiScale==1.f,"Gameplay restores physical-pixel render scale");uiScalePercent=100;saveInputBindings();
    auto previous=controllerKeys[0][0];controllerKeys[0][0]=controllerKeys[0][1];check(bindingConflict(0,0,false),"Shared-key warning detects duplicate");controllerKeys[0][0]=previous;
    dispatchCommand(CMD_INPUT_DIAGNOSTICS);check(screenMode==SCREEN_INPUT_DIAGNOSTICS,"Input diagnostics screen");render();
    dispatchCommand(CMD_PERFORMANCE);check(screenMode==SCREEN_PERFORMANCE,"Performance screen");render();
    dispatchCommand(CMD_LIBRARY);librarySearch.clear();refreshLibraryFilter();libraryFocus=0;auto b=workspace_ui::body(w,h);click({b.x+92,b.y+b.h-38,138,34});check(screenMode==SCREEN_LIBRARY_DETAIL&&selectedLibrary>=0,"Game detail management");
    if(selectedLibrary>=0){auto e=library.entries[selectedLibrary];collectionEditing=true;collectionEdit="Test collection";key(SDL_SCANCODE_RETURN);check(library.collections[e.hash]=="Test collection","Collection persisted");}
    dispatchCommand(CMD_AUTO_RECOVERY);auto rec=recoveryPath();auto manualState=readBinary(workspace_ui::statePath(romBase,1));
    dispatchCommand(CMD_CLOSE_ROM);check(!romLoaded&&screenMode==SCREEN_HOME,"Close ROM returns Home");
    check(fileExists(rec),"Opt-in clean-close recovery saved by exact hash");
    check(loadRom(path)&&fileExists(rec),"Recovery remains available after relaunch");
    dispatchCommand(CMD_LOAD_RECOVERY);check(restoredDisplayVisible,"Explicit recovery state load");
    check(readBinary(workspace_ui::statePath(romBase,1))==manualState,"Recovery never overwrites manual slot");
    dispatchCommand(CMD_SCREENSHOT_DISPLAY);check(fileExists("Screenshots/"+romBase+"_display.png"),"Displayed viewport capture");
    dispatchCommand(CMD_HOME);dispatchCommand(CMD_PREFERENCES);returnFromPreferences();check(screenMode==SCREEN_HOME,"Preferences returns to originating workspace");
    // UI021–032: navigation paths, Home and library controls, and history.
    check(menus[0].items.front().command==CMD_HOME&&std::none_of(menus[0].items.begin(),menus[0].items.end(),[](auto& m){return m.command==CMD_LIBRARY;}),"File Home first, no Library duplicate");
    dispatchCommand(CMD_HOME);auto historyCount=library.recent.size();paused=true;
    auto resume=workspace_ui::action(w,h,1);resume.w=174;click(resume);
    check(screenMode==SCREEN_GAME&&romLoaded&&paused&&historyCount==library.recent.size(),"Home Return preserves manual pause and history");
    Uint8 held[512]{};held[SDL_SCANCODE_RETURN]=1;keyboardState=held;keyboardStateCount=512;resumeKeys[SDL_SCANCODE_RETURN]=1;resumeInputGuard=true;
    check(readPad(0)==0,"Held UI activation cannot become a gameplay input");
    held[SDL_SCANCODE_RETURN]=0;updateUiInputGuard();check(!resumeInputGuard,"Gameplay input restored after activation release");keyboardState=nullptr;keyboardStateCount=0;

    dispatchCommand(CMD_HOME);dispatchCommand(CMD_PREFERENCES);preferencesTab=3;preferenceFocus=4;
    dispatchCommand(CMD_EXTENDED_INPUTS);check(screenMode==SCREEN_CONTROLLER&&inputExpansion,"Expansion reached through unified Input Configuration");
    key(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==3&&preferenceFocus==4,"Extended Escape restores exact preferences origin");
    dispatchCommand(CMD_EXTENDED_INPUTS);{auto r=inputControlRect(w-SIDEBAR_W,h,73);r.x+=SIDEBAR_W;click(r);}check(screenMode==SCREEN_PREFERENCES&&preferencesTab==3,"Extended Save and Return uses new UI");
    key(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_HOME,"Nested preferences return to Home");
    dispatchCommand(CMD_LIBRARY);librarySearch=hash;refreshLibraryFilter();libraryFocus=0;
    click(workspace_ui::libraryAction(w,h,3));check(!libraryGrid&&libraryFocus==0&&librarySearch==hash,"List view preserves game and search");
    click(workspace_ui::libraryAction(w,h,2));check(libraryGrid&&libraryFocus==0,"Grid view is independent button");
    library.favourites.insert(hash);click(workspace_ui::libraryAction(w,h,1));check(libraryFavourites&&!libraryFiltered.empty(),"Favourites filter separate button");
    libraryGrid=false;saveInputBindings();libraryGrid=true;libraryFavourites=false;loadInputBindings();check(!libraryGrid&&libraryFavourites,"Library view and filter persisted");
    click(workspace_ui::libraryAction(w,h,0));check(!libraryFavourites,"All Games filter separate button");
    dispatchCommand(CMD_LIBRARY_FOLDERS);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==8,"Folder management is inside Preferences");
    key(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_LIBRARY&&librarySearch==hash,"Library preferences returns to preserved search");
    key(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_HOME&&romLoaded,"Library Escape goes Home rather than resuming");
    auto alias=std::filesystem::absolute("history-alias.nes").string();std::filesystem::copy_file(path,alias,std::filesystem::copy_options::overwrite_existing);
    check(loadRom(alias)&&loadRom(path),"Replay same payload through different paths");
    check(std::count_if(library.recent.begin(),library.recent.end(),[&](auto& e){return e.hash==hash;})==1&&library.recent.front().hash==hash,"History deduplicates replay by content hash");
    dispatchCommand(CMD_CLOSE_ROM);click(resume);key(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_HOME&&!romLoaded,"Disabled Return and idle Escape stay on Home");
    click({workspace_ui::body(w,h).x,workspace_ui::body(w,h).y+129,24,24});check(!gameGenieSelected(),"Missing Game Genie Home toggle disabled");
    dispatchCommand(CMD_LIBRARY_FOLDERS);dispatchCommand(CMD_LIBRARY_CLEAR_HISTORY);check(confirmClearHistory&&!library.recent.empty(),"History clear requires confirmation");
    dispatchCommand(CMD_LIBRARY_CLEAR_HISTORY);check(library.recent.empty()&&library.favourites.count(hash),"History clear retains favourites");
    // Direct screen routes and host-only speed controls.
    check(loadRom(path),"Load neutral image for dedicated screen checks");
    int dw=0,dh=0;uiDimensions(dw,dh);
    auto railClick=[&](int i){sidebarScroll=0;auto r=sidebar_ui::nav(i);handleMouseDown(r.x+5,r.y+5);};
    auto actionClick=[&](int i){auto r=workspace_ui::pageAction(dw,dh,i);handleMouseDown(r.x+5,r.y+5);};
    railClick(4);check(screenMode==SCREEN_SYSTEM&&activeMenu<0,"System is a direct destination");
    check(pageActions().size()==9&&pageActions()[0].command==CMD_SOFT_RESET&&pageActions()[1].command==CMD_HARD_RESET&&pageActions()[2].command==CMD_FRAME_STEP&&pageActions()[8].command==CMD_CLOCK_ALIGN_PAGE,"System commands are explicit, include cold clock settings and omit pause");
    railClick(5);check(screenMode==SCREEN_SPEED&&activeMenu<0,"Speed is a direct destination");
    auto native=ciphernes_get_nominal_frame_rate(core);
    const auto speedActions=pageActions();const int speedCommands[]={CMD_SPEED_100,CMD_SPEED_50,CMD_SPEED_25,CMD_SPEED_RESET,CMD_SPEED_CUSTOM};
    check(speedActions.size()==5&&std::equal(speedActions.begin(),speedActions.end(),std::begin(speedCommands),[](const auto& a,int c){return a.command==c;}),"Speed exposes only percentage controls and reset");
    actionClick(1);check(speedPercent==50,"50% speed preset");
    actionClick(2);check(speedPercent==25,"25% speed preset");
    actionClick(0);check(speedPercent==100&&ciphernes_get_nominal_frame_rate(core)==native,"100% restores native regional cadence");
    actionClick(4);key(SDL_SCANCODE_1);key(SDL_SCANCODE_2);key(SDL_SCANCODE_5);key(SDL_SCANCODE_RETURN);check(speedPercent==125&&ciphernes_get_nominal_frame_rate(core)==native,"Custom speed changes host pacing only");
    actionClick(4);key(SDL_SCANCODE_9);key(SDL_SCANCODE_RETURN);check(speedPercent==125&&speedEdit,"Invalid custom percentage rejected");
    key(SDL_SCANCODE_ESCAPE);check(!speedEdit&&screenMode==SCREEN_SPEED&&speedPercent==125,"Escape cancels custom speed entry");
    actionClick(3);check(speedPercent==100,"Reset speed");
    railClick(7);check(screenMode==SCREEN_CAPTURE&&pageActions().size()==9,"Capture page retains screenshots and AVI actions");
    actionClick(2);check(fileExists("Screenshots/"+romBase+"_display.png")&&screenMode==SCREEN_CAPTURE,"Displayed screenshot from dedicated screen");
    railClick(8);check(screenMode==SCREEN_AUDIO,"Audio opens directly");actionClick(2);check(apuMask==0,"All APU channels off");actionClick(1);check(apuMask==31,"All APU channels on");
    railClick(9);check(screenMode==SCREEN_CONTROLLER,"Input Configuration opens directly");auto deviceTools=inputControlRect(dw-SIDEBAR_W,dh,32);handleMouseDown(deviceTools.x+SIDEBAR_W+3,deviceTools.y+3);check(screenMode==SCREEN_INPUT_SETUP,"Additional device tools reachable");returnPage();
    setPortKind(0,101);auto oldExtendedKey=extKeys[0][0];togglePortDisconnect(0);check(!portConnected[0]&&extChoice[0]==0&&disconnectedChoice[0]==101,"Disconnect preserves selected peripheral");
    togglePortDisconnect(0);check(portConnected[0]&&extChoice[0]==1&&extKeys[0][0]==oldExtendedKey,"Reconnect restores peripheral and binding");setPortKind(0,0);
    railClick(10);check(screenMode==SCREEN_CHEATS&&activeMenu<0,"Cheats opens manager directly");
    dispatchCommand(CMD_GAME_GENIE);check(screenMode==SCREEN_GAME_GENIE,"Encoder opens");returnPage();check(screenMode==SCREEN_CHEATS,"Encoder returns to cheat manager");
    railClick(11);check(screenMode==SCREEN_TAPE&&pageActions().size()==11&&!pageActions()[0].enabled,"Data Recorder retains commands, gates disconnected BASIC");
    railClick(12);check(screenMode==SCREEN_TAS&&pageActions().size()==5&&pageActions()[0].command==CMD_TAS_RECORD_INPUTS&&pageActions()[2].command==CMD_TAS_VIEW_RECORDED_INPUTS,"TAS page exposes recording and direct replay");
    railClick(17);check(screenMode==SCREEN_INFO,"About direct page");
    railClick(16);auto prefNavClick=[&](int tab){auto r=preferencesNav(dw-SIDEBAR_W,dh,tab);handleMouseDown(SIDEBAR_W+r.x+5,r.y+5);};
    prefNavClick(11);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==11&&preferenceItems().size()==1&&preferenceItems()[0].command==CMD_ART_PACK&&artworkPreferenceStatus().empty(),"Idle Artwork shows import only, no report label");
    artPackBusy=true;artPackProgress=42;check(artworkPreferenceStatus()==std::vector<std::string>{"Artwork import progress: 42%"}&&preferenceItems().size()==2,"Active artwork progress and cancellation retained");
    artPackConflicts=2;artPackChoice=0;check(artworkPreferenceStatus().size()==2&&preferenceItems().size()==4,"Artwork overwrite decisions and prompt retained");
    artPackConflicts=0;artPackBusy=false;artPackProgress=0;
    prefNavClick(12);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==12&&preferenceItems().empty(),"About is embedded directly in Preferences, not an action");
    key(SDL_SCANCODE_TAB);key(SDL_SCANCODE_RETURN);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==12,"Embedded About has no hidden launch action");
    auto blank=preferencesRow(dw-SIDEBAR_W,dh,0);handleMouseDown(SIDEBAR_W+blank.x+10,blank.y+10);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==12,"Clicking embedded About stays in Preferences");
    bool fits=true;for(auto size:{std::pair<int,int>{900-SIDEBAR_W,650},{1108-SIDEBAR_W,650},{1440-SIDEBAR_W,900}}){
        const auto bounds=preferencesAboutBounds(size.first,size.second);const auto compact=aboutCardLayout(bounds,true);const auto full=aboutCardLayout(infoAboutBounds(size.first,size.second));
        fits&=aboutLayoutFits(compact,bounds)&&aboutLayoutFits(full,infoAboutBounds(size.first,size.second))&&compact.card.w<full.card.w&&compact.logo.w<full.logo.w;
    }check(fits,"Shared About layout fits both views at compact and large sizes");
    key(SDL_SCANCODE_LEFT);check(screenMode==SCREEN_PREFERENCES&&preferencesTab==11,"About keyboard navigation remains in Preferences");
    dispatchCommand(CMD_CLOSE_ROM);railClick(4);check(screenMode==SCREEN_SYSTEM&&pageActions()[4].enabled&&!pageActions()[0].enabled,"System hardware selection available without ROM; reset disabled");
    // UI033–045: real sidebar routing and synthetic local artwork (no commercial assets).
    check(loadRom(path),"Load neutral image for sidebar checks");
    paused=false;int ww=0,hh=0;uiDimensions(ww,hh);
    auto oldView=nesViewport(ww-SIDEBAR_W,hh,28,desktop::statusBar?STATUS_BAR_H:0,false);
    auto newView=gameViewport(ww,hh);
    check(newView.x==oldView.x+SIDEBAR_W&&newView.w==oldView.w&&newView.h==oldView.h,"Windowed rail preserves previous gameplay viewport");
    for(bool stretch:{false,true}){
        setFullscreenMode(true,stretch);uiDimensions(ww,hh);
        lastMenuHover=sdl.GetTicks();auto mb=sidebar_ui::menuButton(ww),hb=sidebar_ui::homeButton(ww);
        auto snapshot=captureState(false);handleMouseDown(mb.x+5,mb.y+5);
        check(activeMenu>=0&&!paused&&screenMode==SCREEN_GAME&&captureState(false)==snapshot,"Fullscreen Menu suspends without changing manual pause or state");
        handleMouseDown(ww/2,hh/2);
        check(activeMenu<0&&!paused&&screenMode==SCREEN_GAME&&captureState(false)==snapshot,"Outside click closes overlay and restores gameplay");
        handleMouseDown(mb.x+5,mb.y+5);handleMouseDown(mb.x+5,mb.y+5);
        check(activeMenu<0&&!paused,"Same fullscreen button resumes");
        paused=true;handleMouseDown(mb.x+5,mb.y+5);handleMouseDown(ww/2,hh/2);
        check(paused&&activeMenu<0,"Overlay close preserves explicit manual pause");paused=false;
        handleMouseDown(hb.x+5,hb.y+5);
        check(screenMode==SCREEN_HOME&&romLoaded&&captureState(false)==snapshot,"Fullscreen Home suspends loaded ROM without reload");
        returnToGame();check(screenMode==SCREEN_GAME&&romLoaded&&!paused,"Return to ROM restores previous session");
    }
    setFullscreenMode(false,false);uiDimensions(ww,hh);navigateWorkspace(SCREEN_HOME);
    auto close=workspace_ui::closeRom(ww,hh);handleMouseDown(close.x+5,close.y+5);
    check(!romLoaded&&screenMode==SCREEN_HOME,"Home Close ROM button unloads");
    auto libraryHash=desktop::inspectGame(path).hash;const auto otherHash=std::string(64,'a');
    std::vector<uint32_t> synthetic(48*32,0xff324f72);std::vector<std::string> media;
    for(int i=0;i<7;++i){synthetic[i]=0xff112200u+unsigned(i);auto image="synthetic-media-"+std::to_string(i)+".png";writePng(image,synthetic.data(),48,32);media.push_back(image);}
    auto source=readBinary(media[0]);
    for(const char* variable:{"CIPHERNES_MEDIA_TEST_JPEG","CIPHERNES_MEDIA_TEST_WEBP"})if(const char* filename=std::getenv(variable)){
        auto art=desktop::decodeArt(sdl,renderer,filename);check(art.texture!=nullptr,variable);if(art.texture)sdl.DestroyTexture(art.texture);
    }
    auto multi=nesui::decodeChooserReply(std::string("Mfirst.png\0second.png\0",22),true);
    check(multi.result==nesui::NativeChoice::Selected&&multi.paths.size()==2,"Native chooser multiple-path protocol");

    check(importMediaPath(libraryHash,desktop::Box,media[0],false),"Import synthetic game box");
    check(desktop::mediaFiles(libraryHash,desktop::Box).size()==1&&desktop::mediaFiles(otherHash,desktop::Box).empty(),"Box associated with exact ROM hash only");
    auto storedBox=desktop::mediaFiles(libraryHash,desktop::Box)[0];
    check(!importMediaPath(libraryHash,desktop::Box,media[1],false)&&readBinary(storedBox)==source,"Replacement refused without confirmation");
    mediaHash=libraryHash;mediaKind=desktop::Box;mediaPendingPath=media[1];mediaMode=2;
    auto modal=media_ui::dialog(ww,hh);auto cancel=media_ui::modalButton(modal,0,2);mediaDialogClick(cancel.x+4,cancel.y+4,ww,hh);
    check(readBinary(storedBox)==source&&mediaMode==0,"Cancel replacement leaves previous image untouched");
    mediaPendingPath=media[1];mediaMode=2;auto replace=media_ui::modalButton(modal,1,2);mediaDialogClick(replace.x+4,replace.y+4,ww,hh);
    check(readBinary(storedBox)==readBinary(media[1])&&desktop::mediaFiles(libraryHash,desktop::Box).size()==1,"Confirm replaces exactly one box art");
    check(importMediaPath(libraryHash,desktop::Cartridge,media[0],false)&&importMediaPath(libraryHash,desktop::Title,media[2],false),"Cartridge and title imported separately");
    check(!importMediaPath(libraryHash,desktop::Title,media[3],false)&&!importMediaPath(libraryHash,desktop::Cartridge,media[3],false),"Singleton media cannot silently overwrite");
    bool all=true;for(int i=0;i<7;++i)all&=importMediaPath(libraryHash,desktop::Screenshot,media[i],false);
    check(all&&desktop::mediaFiles(libraryHash,desktop::Screenshot).size()==7,"Seven unlimited screenshot entries stored");
    check(importMediaPath(libraryHash,desktop::Screenshot,media[0],false)&&desktop::mediaFiles(libraryHash,desktop::Screenshot).size()==7,"Identical screenshot bytes deduplicated");
    check(!importMediaPath("../escape",desktop::Box,media[0],true)&&!importMediaPath(libraryHash,desktop::Box,path,true),"Reject invalid hash and non-image payload");
    auto strip=media_ui::strip(libraryHash,{400,20,540,100},false,5,0), rotated=media_ui::strip(libraryHash,{400,20,540,100},false,5,5000);
    check(strip.size()==6&&rotated.size()==6&&strip[2].path!=rotated[2].path,"Four fixed screenshot slots rotate across additional images");
    auto cartridgeSlot=strip[0].rect,titleSlot=strip[1].rect;
    check(desktop::removeMedia(libraryHash,desktop::Title,0),"Remove imported title art");
    auto noTitle=media_ui::strip(libraryHash,{400,20,540,100},false,5,0);
    check(noTitle.size()==5&&noTitle[0].k==desktop::Cartridge&&noTitle[0].rect.x==titleSlot.x&&cartridgeSlot.x<titleSlot.x&&noTitle[1].rect.x==strip[2].rect.x,"Cartridge shifts into absent title slot; screenshot positions unchanged");
    check(importMediaPath(libraryHash,desktop::Title,media[2],false),"Restore title art");
    auto ordered=desktop::mediaFiles(libraryHash,desktop::Screenshot);std::swap(ordered[0],ordered[1]);
    check(desktop::saveMediaOrder(libraryHash,ordered)&&desktop::mediaFiles(libraryHash,desktop::Screenshot)==ordered,"Screenshot reorder persists");
    check(desktop::removeMedia(libraryHash,desktop::Screenshot,6)&&desktop::mediaFiles(libraryHash,desktop::Screenshot).size()==6,"Screenshot removal only affects selected image");
    check(readBinary(media[0])==source,"Imported originals remain unchanged");
    navigateWorkspace(SCREEN_LIBRARY);libraryFavourites=false;libraryGrid=true;librarySearch=libraryHash;refreshLibraryFilter();
    if(!libraryFiltered.empty()){
        auto card=workspace_ui::entry(ww,hh,true,0);handleMouseDown(card.x+8,card.y+8);
        check(screenMode==SCREEN_LIBRARY&&libraryFocus==0,"Single click selects but does not launch");
        lastLibraryClick=sdl.GetTicks()-1000u;handleMouseDown(card.x+8,card.y+8);
        check(screenMode==SCREEN_LIBRARY,"Slow repeated click does not launch");
        handleMouseDown(card.x+8,card.y+8);check(screenMode==SCREEN_GAME&&romLoaded&&currentGame.hash==libraryHash,"Timed double click launches the selected ROM");
        navigateWorkspace(SCREEN_LIBRARY);librarySearch=libraryHash;refreshLibraryFilter();libraryFocus=0;
        render();libraryContext(card.x+8,card.y+8,ww,hh);check(mediaMode==1&&mediaHash==libraryHash,"Right click captures exact selected ROM hash");mediaMode=0;
        selectedLibrary=int(libraryFiltered[0]);navigateWorkspace(SCREEN_LIBRARY_DETAIL);auto body=workspace_ui::body(ww,hh);
        bool fav=library.favourites.count(libraryHash);handleMouseDown(body.x+170,body.y+280);
        check(bool(library.favourites.count(libraryHash))!=fav,"Game Details favourite button toggles persistent identity");
        handleMouseDown(body.x+170,body.y+280);check(bool(library.favourites.count(libraryHash))==fav,"Second favourite click restores previous state");
        render();check(artBytes<=64ull*1024*1024,"Artwork texture cache within memory budget");
    }else check(false,"Library synthetic image available for media checks");
    rotationSeconds=10;saveInputBindings();rotationSeconds=0;loadInputBindings();check(rotationSeconds==10,"Screenshot rotation preference persists");
    // Verify actual card source resolution, rotation and persisted preference.
    desktop::GameEntry coverEntry;coverEntry.hash=libraryHash;coverEntry.format="iNES";
    const desktop::MediaKind expectedKinds[]={desktop::Box,desktop::Cartridge,desktop::Title,desktop::Screenshot};
    for(int i=0;i<4;++i){libraryImage=i;clearArtwork();auto candidates=desktop::mediaFiles(libraryHash,expectedKinds[i]);
        check(!candidates.empty()&&libraryCover(coverEntry,0)==candidates.front(),"Library image type selects matching hash-associated media");}
    auto screenshots=desktop::mediaFiles(libraryHash,desktop::Screenshot);
    rotationSeconds=5;check(screenshots.size()>1&&libraryCover(coverEntry,5000)==screenshots[1],"Library screenshot rotation advances visible card");
    rotationSeconds=0;check(libraryCover(coverEntry,5000)==screenshots.front(),"Disabled rotation stays on first screenshot");
    saveInputBindings();libraryImage=0;loadInputBindings();check(libraryImage==3,"Library image preference persists");
    coverEntry.hash=std::string(64,'e');check(libraryCover(coverEntry,5000).empty(),"Missing artwork uses placeholder");
    preferencesTab=11;check(preferenceItems().size()==1&&preferenceItems()[0].command==CMD_ART_PACK,"Artwork preferences expose one idle action");
    libraryImage=0;saveInputBindings();clearArtwork();
    // Legacy UI032 standalone cover remains readable by hash.
    auto legacyHash=std::string(64,'b');std::filesystem::create_directories("Artwork");writeBinary(desktop::artworkPath(legacyHash),source);
    check(desktop::mediaFiles(legacyHash,desktop::Box)==std::vector<std::string>{desktop::artworkPath(legacyHash)},"Legacy cover path backward compatible");
    check(importMediaPath(legacyHash,desktop::Box,media[1],true)&&!fileExists(desktop::artworkPath(legacyHash)),"Legacy cover replaced only after new atomic write");
    // The GUI worker holds validated bytes until the post-selection decision.
    auto approvalPack=(std::filesystem::path(path).parent_path()/"approval.zip").string();
    if(fileExists(approvalPack)){
        auto before=readBinary(desktop::mediaFiles(libraryHash,desktop::Box).front());
        auto shotsBefore=desktop::mediaFiles(libraryHash,desktop::Screenshot).size();
        for(int approval:{0,1,2}){
            std::atomic<int> choice{0},conflicts{0},progress{0};std::atomic<bool> cancel{false},done{false};
            desktop::artwork_pack::Result result;
            std::thread worker([&]{result=desktop::artwork_pack::run(approvalPack,false,false,&cancel,&progress,&choice,&conflicts);done=true;});
            for(int attempt=0;attempt<400&&!conflicts&&!done;++attempt)std::this_thread::sleep_for(std::chrono::milliseconds(5));
            check(conflicts==1&&readBinary(desktop::mediaFiles(libraryHash,desktop::Box).front())==before,"Artwork worker waits before writing conflicting image");
            if(!conflicts||approval==0)cancel=true;else choice=approval;worker.join();
            auto after=readBinary(desktop::mediaFiles(libraryHash,desktop::Box).front());
            auto shots=desktop::mediaFiles(libraryHash,desktop::Screenshot).size();
            check(approval==0?!result.ok&&after==before&&shots==shotsBefore:approval==1?result.ok&&after==before&&shots==shotsBefore+1:result.ok&&after!=before&&shots==shotsBefore+1,"Artwork authorization: cancel, skip or replace obeys explicit choice");
        }
    }
    std::cout<<"WORKSPACE UI "<<passed<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:32;
}

int App::runDesktopUiSelfTest(){
    int passed=0,total=0; bool ok=true;
    auto check=[&](bool pass,const char* msg){++total;passed+=pass;ok&=pass;std::cout<<(pass?"PASS ":"FAIL ")<<msg<<"\n";};
    auto press=[&](SDL_Scancode key,bool ctrl=false){SDL_KeyboardEvent e{};e.keysym.scancode=key;e.keysym.mod=ctrl?KMOD_LCTRL:0;handleKey(e);};
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=SIDEBAR_W;auto click=[&](SDL_Rect b){handleMouseDown(b.x+b.w/2+reservedSidebar(),b.y+b.h/2);};
    auto reachable=[&](int cmd){for(size_t group=0;group<menus.size();++group){sidebarGroup=int(group);for(auto& action:sidebarActions())if(action.command==cmd){sidebarGroup=-1;return true;}}sidebarGroup=-1;return false;};
    bool coverage=true;for(int cmd:{CMD_APU_DMC,CMD_APU_NOISE,CMD_APU_PULSE1,CMD_APU_PULSE2,CMD_APU_TRIANGLE,CMD_BASIC_AUTO,CMD_BASIC_CAPTURE,CMD_BASIC_DEFAULTS,CMD_BASIC_KEYS,CMD_BASIC_OFF,CMD_BASIC_ON,CMD_BASIC_REMAP,CMD_BOOT_GG,CMD_CONFIG_CHEATS,CMD_CONFIG_CONTROLLER_INPUT,CMD_CUSTOM_AVI,CMD_DEFAULT_AVI,CMD_ENABLE_CHEATS,CMD_FDS_BIOS,CMD_FDS_EJECT,CMD_FDS_NEXT_SIDE,CMD_FULLSCREEN,CMD_FULLSCREEN_STRETCHED,CMD_GAME_GENIE,CMD_HARD_RESET,CMD_IMPORT_GG,CMD_INFO,CMD_LOAD_NSF,CMD_LOAD_ROM,CMD_LOAD_STATE,CMD_MUTE,CMD_PAUSE,CMD_PORT1_CONTROLLER,CMD_PORT1_MAT_A,CMD_PORT1_MAT_B,CMD_PORT1_NONE,CMD_PORT1_ZAPPER,CMD_PORT2_CONTROLLER,CMD_PORT2_MAT_A,CMD_PORT2_MAT_B,CMD_PORT2_NONE,CMD_PORT2_ZAPPER,CMD_QUIT,CMD_RECORD,CMD_RECORD_WITH_TIMER,CMD_RECORD_WITH_TOAST,CMD_SAVE_STATE,CMD_SCREENSHOT,CMD_SOFT_RESET,CMD_SPEED_100,CMD_SPEED_25,CMD_SPEED_50,CMD_STATE_SLOT_1,CMD_STATE_SLOT_2,CMD_STATE_SLOT_3,CMD_STATE_SLOT_4,CMD_STATE_SLOT_5,CMD_STOP_RECORDING,CMD_TAPE_EJECT,CMD_TAPE_END,CMD_TAPE_NEW,CMD_TAPE_OPEN,CMD_TAPE_PANEL,CMD_TAPE_PLAY,CMD_TAPE_RECORD,CMD_TAPE_REWIND,CMD_TAPE_SAVE,CMD_TAPE_STOP,CMD_TAPE_WAV,CMD_TAS_RECORD_INPUTS,CMD_TAS_RESET_BEFORE_INPUT_RECORDING,CMD_TAS_STOP_RECORDING_INPUTS,CMD_TAS_STOP_VIEWING_INPUTS,CMD_TAS_VIEW_RECORDED_INPUTS,CMD_TRAINER_A,CMD_TRAINER_B,CMD_WINDOWED})if(!reachable(cmd)){coverage=false;std::cout<<"Missing menu command "<<cmd<<"\n";}
    check(coverage,"all prior commands retained in command inventory");check(menus.size()==6&&menus[0].text=="File"&&menus[5].text=="Help","six internal command groups (not UI menus)");
    press(SDL_SCANCODE_F1,true);for(int i=0;i<sidebar_ui::visualOf(16);++i)press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_RETURN);
    check(screenMode==SCREEN_PREFERENCES,"keyboard opens preferences");press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_DOWN);press(SDL_SCANCODE_RETURN);check(desktop::appearance==1,"keyboard preference activation");press(SDL_SCANCODE_RIGHT);check(preferencesTab==8&&preferenceFocus==-1,"keyboard category navigation");
    click(preferencesNav(w,h,0));click(preferencesRow(w,h,2));check(desktop::appearance==2&&menuChecked(CMD_UI_DARK),"dark theme selected");
    click(preferencesRow(w,h,3));check(!desktop::statusBar,"status bar disabled");desktop::appearance=0;desktop::statusBar=true;loadInputBindings();check(desktop::appearance==2&&!desktop::statusBar,"theme and status bar persisted");
    click(preferencesRow(w,h,1));click(preferencesRow(w,h,3));check(desktop::appearance==1&&desktop::statusBar,"light theme and status bar restored");
    click(preferencesNav(w,h,6));check(!menuChecked(CMD_UI_COMPATIBILITY),"compatibility starts strict");
    click(preferencesRow(w,h,0));check(menuChecked(CMD_UI_COMPATIBILITY),"advanced toggle is checked after click");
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
        check(per>0 && (per==n?compatibilityPage==0:compatibilityPage==1),"compact preferences: all profiles fit or next page is accessible");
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
    click(preferencesRow(w,h,0));ciphernes_set_compatibility_mode(core,1);loadInputBindings();check(!menuChecked(CMD_UI_COMPATIBILITY),"compatibility disabled persists");
    click(preferencesNav(w,h,4));click(preferencesRow(w,h,1));check(requestedTimingRegion==1,"PAL selected before load");click(preferencesRow(w,h,0));check(requestedTimingRegion==0,"NTSC restored");
    click(preferencesNav(w,h,1));click(preferencesRow(w,h,4));check(requestedCompositeVideo,"composite selected before load");click(preferencesRow(w,h,3));check(!requestedCompositeVideo,"RGB restored");
    click(preferencesNav(w,h,13));
    check(preferencesTab==13&&preferenceItems().size()==2&&!preferenceItems()[0].enabled,"palette tab starts with built-in colors and disabled custom toggle");
    std::vector<uint8_t> paletteFixture(192,0x57);
    check(writeBinary("test-palette.pal",paletteFixture)&&importCustomPalette("test-palette.pal")&&menuChecked(CMD_CUSTOM_PALETTE_TOGGLE)&&readBinary("CustomPalette.pal")==paletteFixture,"valid palette copied and enabled");
    check(writeBinary("invalid-palette.pal",{1,2,3})&&!importCustomPalette("invalid-palette.pal")&&readBinary("CustomPalette.pal")==paletteFixture,"invalid palette preserves installed copy");
    click(preferencesRow(w,h,0));check(!useCustomPalette&&!menuChecked(CMD_CUSTOM_PALETTE_TOGGLE),"palette toggle restores built-in RGB");
    click(preferencesRow(w,h,0));check(useCustomPalette&&loadInputBindings()&&useCustomPalette&&customPaletteBytes==paletteFixture,"palette setting and bytes reload");
    click(preferencesNav(w,h,1));click(preferencesRow(w,h,4));click(preferencesNav(w,h,13));check(!preferenceItems()[0].enabled&&useCustomPalette,"composite suspends custom palette without forgetting selection");
    click(preferencesNav(w,h,1));click(preferencesRow(w,h,3));click(preferencesNav(w,h,13));click(preferencesRow(w,h,0));check(!useCustomPalette,"RGB restores custom toggle access");
    click(preferencesNav(w,h,1));
    check(preferenceItems()[5].command==CMD_SPRITE_LIMIT_REMOVAL&&preferenceItems()[5].enabled&&!removeSpriteLimit,"sprite limit removal defaults off under Video");
    click(preferencesRow(w,h,5));check(removeSpriteLimit&&menuChecked(CMD_SPRITE_LIMIT_REMOVAL)&&loadInputBindings()&&removeSpriteLimit,"sprite limit selection saves and reloads");
    click(preferencesRow(w,h,4));check(requestedCompositeVideo&&!preferenceItems()[5].enabled&&removeSpriteLimit,"composite suspends extra sprites without forgetting selection");
    click(preferencesRow(w,h,3));click(preferencesRow(w,h,5));check(!removeSpriteLimit,"RGB sprite limit toggle restores original hardware display");
    click(preferencesNav(w,h,3));click(preferencesRow(w,h,0));check(screenMode==SCREEN_CONTROLLER,"controller configuration opens");
    const auto old=controllerKeys[0][0];click(inputControlRect(w,h,21));click(inputControlRect(w,h,100));press(SDL_SCANCODE_B);check(controllerKeys[1][0]==SDL_SCANCODE_B&&controllerKeys[0][0]==old,"port 2 remap isolated from port 1");
    click(inputControlRect(w,h,72));click(inputControlRect(w,h,100));press(SDL_SCANCODE_C);click(inputControlRect(w,h,73));check(controllerKeys[1][0]==SDL_SCANCODE_B&&screenMode==SCREEN_PREFERENCES,"Save persists; Return discards unsaved change");
    dispatchCommand(CMD_SHORTCUTS);check(screenMode==SCREEN_SHORTCUTS,"shortcut reference opens");press(SDL_SCANCODE_ESCAPE);check(screenMode==SCREEN_PREFERENCES,"Escape closes shortcut reference");
    render();std::cout<<"DESKTOP UI "<<passed<<"/"<<total<<" "<<(ok?"PASS":"FAIL")<<"\n";return ok?0:31;
}

int App::runNsfUiSelfTest(const std::string& path){
    auto check=[&](bool pass,const char* name){std::cout<<(pass?"PASS ":"FAIL ")<<name<<"\n";return pass;};
    bool ok=true;nsfAutoplay=nsfDefaultStart=nsfWrap=nsfActivity=true;nsfAutoNext=false;nsfMuted=false;nsfMask=31;nsfVolume=100;nsfAudioFolder="NSF_UI_TEST";nsfCustomTiming=nsfLinkedTiming=false;nsfClockHz=1789773;nsfPlayCentiHz=nsfSampleRequest=0;muted=true;apuMask=27;
    ok&=check(loadRom(path,true)&&isNsf(),"NSF direct or ZIP load");if(!isNsf())return 30;
    const int count=ciphernes_nsf_get_track_count(core),def=ciphernes_nsf_get_default_track(core);
    ok&=check(count>1&&ciphernes_nsf_get_track(core)==def&&!paused,"header default/autoplay");
    ok&=check(musicLibrary.recent.size()==1&&library.recent.empty(),"NSF recent history independent from game history");
    ok&=check(musicLibrary.addRoot(std::filesystem::path(path).parent_path())&&musicLibrary.start(),"NSF library folder scan starts");
    for(int i=0;i<500&&musicLibrary.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ok&=check(musicLibrary.poll()&&!musicLibrary.entries.empty()&&std::all_of(musicLibrary.entries.begin(),musicLibrary.entries.end(),[](const auto&e){return e.format=="NSF"&&e.tracks>0;}),"NSF index metadata and filtering");
    ok&=check(library.addRoot(std::filesystem::path(path).parent_path())&&library.start(),"Game library separate roots and scan");
    for(int i=0;i<500&&library.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ok&=check(library.poll()&&std::none_of(library.entries.begin(),library.entries.end(),[](const auto&e){return e.format=="NSF";}),"Game library excludes music");
    navigateWorkspace(SCREEN_HOME);int sw=0,sh=0;uiDimensions(sw,sh);auto nsfNav=sidebar_ui::nav(3);handleMouseDown(nsfNav.x+6,nsfNav.y+6);
    ok&=check(screenMode==SCREEN_GAME&&isNsf()&&ciphernes_nsf_get_track(core)==def,"NSF Player sidebar resumes loaded session");
    navigateWorkspace(SCREEN_NSF_LIBRARY);ok&=check(!libraryFiltered.empty(),"NSF library has its own visible index");
    int pick=0;for(size_t i=0;i<libraryFiltered.size();++i)if(musicLibrary.entries[libraryFiltered[i]].hash==currentGame.hash){pick=int(i);break;}int per=workspace_ui::pageSize(sw,sh,musicGrid);libraryPage=pick/per;auto card=workspace_ui::entry(sw,sh,musicGrid,pick%per);handleMouseDown(card.x+6,card.y+6);
    ok&=check(screenMode==SCREEN_GAME&&isNsf(),"Single click NSF card launches player");
    bool menuClean=menus.size()==6,loadEntry=false;for(auto& m:menus){menuClean&=m.text!="NSF";for(auto& i:m.items){if(i.command==CMD_LOAD_NSF)loadEntry=m.text=="File";else menuClean&=i.command<CMD_LOAD_NSF||i.command>=CMD_PREFERENCES;for(auto& sub:submenuItems(i.submenu))menuClean&=sub.command<CMD_LOAD_NSF;}}ok&=check(menuClean&&loadEntry,"six roots; only NSF-specific menu item File Open NSF");
    bool basicDisabled=true;for(int sub:{9,10})for(auto& i:submenuItemsFor(sub))basicDisabled&=!i.enabled;ok&=check(basicDisabled,"BASIC and cassette disabled in NSF mode");
    int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);w-=reservedSidebar();auto l=NsfLayout(w,h,fullscreen,stretched);
    auto click=[&](SDL_Rect b){handleMouseDown(b.x+b.w/2+reservedSidebar(),b.y+b.h/2);};auto tab=[&](int i){click(l.tab(i));};auto tr=[&](){return ciphernes_nsf_get_track(core);};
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
    for(bool stretch:{false,true}){setFullscreenMode(true,stretch);sdl.GetRendererOutputSize(renderer,&w,&h);w-=reservedSidebar();l=NsfLayout(w,h,fullscreen,stretched);tab(3);ok&=check(nsfTab==3&&l.tab(3).y>=MENU_BAR_H,"fullscreen settings reachable");tab(4);ok&=check(nsfTab==4&&l.tab(4).y>=MENU_BAR_H,"fullscreen timing reachable");tab(0);render();}setFullscreenMode(false,false);
    sdl.GetRendererOutputSize(renderer,&w,&h);w-=reservedSidebar();l=NsfLayout(w,h,fullscreen,stretched);tab(5);ok&=check(nsfTab==5,"mixer tab reachable");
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
                 const std::string& captureOutput=std::string(), bool captureAccessory=false) {
    std::cout << ciphernes_get_core_version_string() << "\nAPI version: " << ciphernes_get_api_version() << "\n";
    if (ciphernes_get_api_version() != CIPHERNES_API_VERSION) { std::cerr << "Core/header API mismatch\n"; return 2; }
    CIPHERNES_Handle* core = ciphernes_create(); if (!core) return 3;
    // Explicit isolated diagnostic for the previously qualified original
    // AccuracyCoin fixture. It changes only test-controller input and
    // exposes a hash of the ordinary serialized RAM, never guest behavior.
    bool coinGate=false;
    if(const char* mode=std::getenv("CIPHERNES_ACCURACYCOIN_GATE")){
        const std::string selection(mode);
        const auto image=readBinary(rom);
        if(!std::getenv("CIPHERNES_RUNTIME_DIR")||frames!=6000||requestedTimingRegion!=0||requestedClockAlignment>0||
            requestedCompositeVideo||mmc3Profile>=0||std::getenv("CIPHERNES_FRAME_IDENTITY")||
            (selection!="strict"&&selection!="enabled-unlisted")||
            ciphernes_image::sha256(image.data(),image.size())!="76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622"){
            ciphernes_destroy(core);return 2;
        }
        coinGate=true;
        if(!ciphernes_set_compatibility_mode(core,selection=="enabled-unlisted")){
            ciphernes_destroy(core);return 2;
        }
    }
    if(!ciphernes_set_timing_region(core,requestedTimingRegion)||
       !ciphernes_set_ntsc_clock_alignment(core,std::max(0,requestedClockAlignment))){
        std::cerr<<"Unsupported clock alignment or timing configuration\n";ciphernes_destroy(core);return 2;
    }
    if(requestedClockAlignment>0)std::cout<<"Clock alignment: "<<ciphernes_ntsc_clock_alignment_name(requestedClockAlignment)<<"\n";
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
    // Explicit isolated test of the *actual* built executable, rather than
    // relinking a separate program with a potentially different optimizer.
    const bool identityFrames=std::getenv("CIPHERNES_FRAME_IDENTITY")&&std::getenv("CIPHERNES_RUNTIME_DIR")&&!ciphernes_is_nsf(core);
    std::vector<uint8_t> identityState;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int i = 0; i < frames; ++i) {
        if (!barcode.empty() && i == barcodeFrame) {
            if (!ciphernes_queue_datach_barcode(core,barcode.c_str())) {
                std::cerr << "Datach barcode rejected (requires mapper 157 and valid EAN/UPC digits).\n";
                ciphernes_destroy(core); return 6;
            }
            std::cout << "Datach barcode accepted at frame " << i << ": " << barcode << "\n";
        }
        const auto frameClocks=coinGate?
            ciphernes_run_frame_with_input(core,(i>=300&&i<=304)?CIPHERNES_BTN_START:0,0):
            ciphernes_run_frame(core);
        if(requestedClockAlignment>0&&(!frameClocks||ciphernes_ntsc_clock_fault(core))){std::cerr<<"Measured clock scheduler fault at frame "<<i<<"\n";ciphernes_destroy(core);return 4;}
        clocks += frameClocks;
        const int n = ciphernes_take_audio_samples_i16(core, &audio[0], audio.size());
        if (n > 0) {
            emittedAudioSamples += unsigned(n);
            for (int j=0;j<n;++j) {
                const int magnitude = std::abs(int(audio[j]));
                if (magnitude) ++nonzeroAudioSamples;
                if (magnitude > maxAbsAudio) maxAbsAudio = magnitude;
            }
        }
        if(identityFrames){
            const auto* pixels=presentationFrame(core);
            identityState.resize(ciphernes_get_state_size(core));
            if(!pixels||identityState.empty()||ciphernes_save_state_transient(core,identityState.data(),identityState.size())!=identityState.size()){
                ciphernes_destroy(core);return 7;
            }
            std::cout<<"FRAME_IDENTITY "<<i+1<<" "<<frameClocks<<" "<<std::max(0,n)<<" "
                <<ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pixels),NES_W*NES_H*4u)<<" "
                <<ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(audio.data()),size_t(std::max(0,n))*2u)<<" "
                <<ciphernes_image::sha256(identityState.data(),identityState.size())<<"\n";
        }
    }
    if(coinGate){
        // The ordinary state v28-31 body begins with exactly 2 KiB CPU
        // RAM, after its documented header. Reject any unexpected state
        // variant instead of assuming a different layout or compatibility
        // profile. The independent core gate checks these same locations.
        std::vector<uint8_t> state(ciphernes_get_state_size(core));
        if(state.empty()||ciphernes_save_state_transient(core,state.data(),state.size())!=state.size()){
            ciphernes_destroy(core);return 7;
        }
        const uint8_t* p=state.data();const uint8_t* end=p+state.size();
        uint32_t magic=0,version=0;uint8_t region=255;bool turbo=false;uint64_t until=0;std::string message;
        using namespace ciphernes_state;
        if(!read_u32(p,end,magic)||!read_u32(p,end,version)||magic!=0x53545047u||
           version<28||version>31||!read_u8(p,end,region)||region!=0||
           !read_bool(p,end,turbo)||!read_u64(p,end,until)||!read_string(p,end,message)||size_t(end-p)<2048u){
            ciphernes_destroy(core);return 7;
        }
        unsigned total=0,pass=0,skip=0;
        for(unsigned i=0x403;i<=0x498;++i){
            if(i==0x418||i==0x421||i==0x464)continue;
            ++total;if(p[i]==255)++skip;else if(p[i]&1u)++pass;
        }
        const auto* pixels=ciphernes_get_framebuffer(core);
        std::cout<<"COIN\t"<<total<<"\t"<<pass<<"\t"<<skip
            <<"\nRAM\t"<<ciphernes_image::sha256(p,2048u)
            <<"\nRGB\t"<<ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pixels),NES_W*NES_H*4u)<<"\n";
        ciphernes_destroy(core);return total==147&&pass==147&&skip==0?0:8;
    }
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    if(ciphernes_is_nsf(core)){
        std::cout<<"NSF: "<<ciphernes_nsf_get_metadata(core,0)<<"\nTrack: "<<ciphernes_nsf_get_track(core)<<"/"<<ciphernes_nsf_get_track_count(core)<<"\nEmulated seconds: "<<ciphernes_nsf_elapsed(core)<<"\nPLAY calls: "<<ciphernes_nsf_play_calls(core)<<"; completed INIT/PLAY: "<<ciphernes_nsf_completed_calls(core)<<"\nPCM samples: "<<emittedAudioSamples<<"; nonzero: "<<nonzeroAudioSamples<<"; peak: "<<maxAbsAudio<<"\nExecution-only check; NSF cartridge state and framebuffer validation not applicable.\n";
        ciphernes_destroy(core);return captureOutput.empty()&&clocks>0&&emittedAudioSamples>0?0:5;
    }
    const uint32_t* frame = ciphernes_get_framebuffer(core); uint32_t frameCrc = crc32(frame, NES_W * NES_H * 4u);
    bool captureOk=captureOutput.empty();
    if(!captureOutput.empty()&&!captureAccessory)captureOk=writePng(captureOutput,presentationFrame(core),NES_W,NES_H);
    if(!captureOutput.empty()&&captureAccessory){
        uint16_t w=0,h=0;uint8_t ledMask=0;
        const uint32_t n=ciphernes_copy_accessory_lcd(core,nullptr,0,&w,&h,&ledMask);
        if(n&&n==uint32_t(w)*h){
            std::vector<uint16_t> rgb(n);std::vector<uint32_t> argb(n);
            if(ciphernes_copy_accessory_lcd(core,rgb.data(),n,&w,&h,&ledMask)==n){
                for(uint32_t i=0;i<n;++i){const unsigned r=(rgb[i]>>11)&31u,g=(rgb[i]>>5)&63u,b=rgb[i]&31u;
                    argb[i]=0xff000000u|(((r<<3)|(r>>2))<<16)|(((g<<2)|(g>>4))<<8)|((b<<3)|(b>>2));}
                captureOk=writePng(captureOutput,argb.data(),w,h);
            }
            std::cout<<"Accessory LCD: "<<w<<"x"<<h<<", active LED mask "<<unsigned(ledMask)<<"\n";
        }else std::cerr<<"No cartridge-mounted LCD is available.\n";
    }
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
    std::cout << "State bytes: " << written << "\nState round-trip: " << (requestedClockAlignment>0 ? "UNAVAILABLE IN MEASURED ALIGNMENT" : reload ? "PASS" : "FAIL") << "\n";
    std::cout << "Elapsed: " << seconds << " s, emulated FPS: " << (seconds > 0 ? frames / seconds : 0) << "\n";
    ciphernes_destroy(core);
    if ((requestedClockAlignment<=0&&!reload) || (requestedClockAlignment>0&&written!=0) || frameCrc == 0 || !captureOk) return 5;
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
              << "       CipherNES --validate [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip] [frames] [--mmc3-irq=auto|nec|sharp] [--clock-alignment=legacy|0|1|2|3]\n"
              << "       CipherNES --capture-image game.nes screenshot.png [frames]  (headless)\n"
              << "       CipherNES --capture-cartridge-display game.nes lcd.png [frames]  (separate accessory output)\n"
              << "       CipherNES --benchmark [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip] [frames] [--mmc3-irq=auto|nec|sharp]\n"
              << "       CipherNES --barcode UPC_OR_EAN_DIGITS game.nes [frames] [scan-frame]  (headless)\n"
              << "       CipherNES --nsf-ui-test multitrack.nsf\n"
              << "       CipherNES --controller-test\n"
              << "       CipherNES --game-genie-test owned-game-genie.nes (isolated test runtime)\n"
              << "       CipherNES --tas-branch-test owned-rom.nes\n"
              << "       CipherNES --tas-external-test movie.nes (generated test fixtures)\n"
              << "       CipherNES --power-pad-test owned-rom.nes\n"
              << "       CipherNES --family-basic-test synthetic-keyboard-tape.nes\n"
              << "       CipherNES --ui-preview output.png [game.nes|game.unf|disk.fds|disk.qd|music.nsf|archive.zip]\n"
              << "       CipherNES --vs-dual first.nes second.nes\n"
              << "       CipherNES --vs-dual-combined combined.nes\n"
              << "       CipherNES --arcade-ui-test (isolated runtime directory)\n"
              << "       CipherNES --desktop-ui-test (isolated runtime directory)\n"
              << "       CipherNES --sdl-runtime-test\n";
    std::cout << "       CipherNES --validate-artwork-pack archive.zip [--artwork-report=path]\n       CipherNES --import-artwork-pack archive.zip [--dry-run] [--artwork-conflict=skip|replace] [--artwork-report=path]\n";
    std::cout << "Use --region=pal, --region=dendy or --region=ntsc with GUI or headless commands (default NTSC).\n";
    std::cout << "Use --video=composite for experimental NTSC composite display/capture (RGB default).\n";
    std::cout << "Use --mmc3-irq=auto (default), nec or sharp for GUI and headless ROM loads.\n";
    std::cout << "The GUI needs libsdl2-2.0-0. Validation and benchmarks are headless.\n";
}

} // namespace

int main(int argc, char** argv) {
    if(argc==2&&std::string(argv[1])=="--milogb-version"){std::cout<<ciphernes_demoboy::embeddedCoreVersion()<<"\n";return 0;}
    if(argc==5&&std::string(argv[1])=="--demoboy-ui-test"&&std::getenv("CIPHERNES_RUNTIME_DIR")){
        auto fw=absoluteBeforeChdir(argv[2]),gb=absoluteBeforeChdir(argv[3]),out=absoluteBeforeChdir(argv[4]);
        if(!enterRuntimeDirectory())return 2;App app;if(!app.initialize())return 1;return app.runDemoBoySelfTest(fw,gb,out);
    }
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
        else if(arg.rfind("--clock-alignment=",0)==0){
            const auto value=arg.substr(std::string("--clock-alignment=").size());if(value=="legacy")requestedClockAlignment=0;
            else if(value.size()==1&&value[0]>='0'&&value[0]<='3')requestedClockAlignment=1+value[0]-'0';
            else{std::cerr<<"Clock alignment must be legacy or measured position 0..3\n";return 2;}
        }
        else if (arg.compare(0, 9, "--region=") == 0) { std::cerr << "Unsupported region: " << arg << "\n"; return 2; }
        else argv[kept++] = argv[i];
    }
    argc = kept; argv[argc] = nullptr;
    if(requestedClockAlignment>0&&requestedTimingRegion!=0){std::cerr<<"Measured alignment requires NTSC\n";return 2;}
    std::string command = argc > 1 ? argv[1] : "";
    std::string suppliedPath, previewOutput, previewRom, virtualSwapTarget;
    if (!command.empty() && command[0] != '-') suppliedPath = absoluteBeforeChdir(command);
    else if ((command == "--validate" || command == "--benchmark" || command == "--tas-branch-test" || command == "--tas-external-test" || command == "--game-genie-test" || command == "--power-pad-test" || command == "--extended-input-test" || command == "--workspace-ui-test" || command == "--controller-hardware-ui-test" || command == "--clock-alignment-ui-test" || command == "--family-basic-test" || command == "--nsf-ui-test" || command == "--capture-image" || command == "--capture-cartridge-display") && argc > 2) suppliedPath = absoluteBeforeChdir(argv[2]);
    if ((command == "--capture-image" || command == "--capture-cartridge-display") && argc > 3) previewOutput = absoluteBeforeChdir(argv[3]);
    else if (command == "--barcode" && argc > 3) suppliedPath = absoluteBeforeChdir(argv[3]);
    else if(command=="--ui-preview"&&argc>2){previewOutput=absoluteBeforeChdir(argv[2]);if(argc>3)previewRom=absoluteBeforeChdir(argv[3]);}
    if(command=="--virtual-swap-ui-test"){if(argc!=4)return 2;suppliedPath=absoluteBeforeChdir(argv[2]);virtualSwapTarget=absoluteBeforeChdir(argv[3]);}
    std::string dualA,dualB;
    if(command=="--vs-dual-auto-ui-test"){if(argc!=4)return 2;dualA=absoluteBeforeChdir(argv[2]);}
    if(command=="--vs-dual"||command=="--vs-dual-ui-test"){if(argc<4)return 2;dualA=absoluteBeforeChdir(argv[2]);dualB=absoluteBeforeChdir(argv[3]);}
    if(command=="--vs-dual-combined"||command=="--vs-dual-combined-ui-test"){if(argc<3)return 2;dualA=absoluteBeforeChdir(argv[2]);}
    if(command=="--validate-artwork-pack"||command=="--import-artwork-pack"){
        if(argc<3)return 2;auto zip=absoluteBeforeChdir(argv[2]);bool dry=command=="--validate-artwork-pack",replace=false;std::string report;
        for(int i=3;i<argc;++i){std::string arg=argv[i];if(arg=="--dry-run")dry=true;else if(arg=="--artwork-conflict=replace")replace=true;else if(arg=="--artwork-conflict=skip")replace=false;else if(arg.rfind("--artwork-report=",0)==0)report=absoluteBeforeChdir(arg.substr(17));else return 2;}
        if(!enterRuntimeDirectory())return 1;auto r=desktop::artwork_pack::run(zip,dry,replace);std::cout<<r.report;if(!report.empty()&&!writeTextFile(report,r.report))return 1;return r.ok?0:3;
    }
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
    if (command == "--capture-image" || command == "--capture-cartridge-display") {
        if (argc < 4) { printUsage(); return 2; }
        const std::string capturePath = previewOutput;
        const int frames = (argc > 4) ? std::max(1, std::atoi(argv[4])) : 240;
        return validateCore(suppliedPath, frames, false, std::string(), 0, requestedMmc3IrqProfile, capturePath, command=="--capture-cartridge-display");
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
    if(command=="--virtual-swap-ui-test"){if(suppliedPath.empty()||virtualSwapTarget.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runVirtualSwapSelfTest(suppliedPath,virtualSwapTarget);}
    if(command=="--clock-alignment-ui-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runClockAlignmentSelfTest(suppliedPath);}
    if(command=="--controller-hardware-ui-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runControllerHardwareSelfTest(suppliedPath);}
    if(command=="--workspace-ui-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runWorkspaceSelfTest(suppliedPath);}
    if(command=="--extended-input-test"){if(suppliedPath.empty()||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;App app;if(!app.initialize())return 1;return app.runExtendedInputSelfTest(suppliedPath);}
    if(command=="--power-pad-test"){if(suppliedPath.empty())return 2;App app;if(!app.initialize())return 1;return app.runPowerPadSelfTest(suppliedPath);}
    if (command == "--tas-external-test") {
        if (suppliedPath.empty() || !std::getenv("CIPHERNES_RUNTIME_DIR")) return 2;
        App app; if (!app.initialize()) return 1; return app.runExternalTasSelfTest(suppliedPath);
    }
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
