#include "ciphernes_core.h"
#include "demoboy_session.h"
#include "rewind_state_view.h"

#include <memory>
#include <vector>
#include <cstring>
#include <string>
#include <fstream>

#include <cerrno>
#include <cstdio>
#include "platform_compat.h"

#include <fcntl.h>
#include <sys/syscall.h>
#include <unistd.h>
#ifndef MFD_CLOEXEC
#define MFD_CLOEXEC 0x0001U
#endif

#include "bus.h"
#include "cpu6502.h"
#include "cartridge.h"

#include "state_io.h"
#include "game_genie.h"
#include "nsf_player.h"
#include "ntsc_composite.h"
#include <iterator>

#include "compatibility_profiles.h"

struct CIPHERNES_Handle {
    Bus bus;
    CPU6502 cpu;
#ifdef CIPHERNES_EMBED_MILOGB
    std::unique_ptr<ciphernes_demoboy::KioskSession> kiosk;
#endif
    std::shared_ptr<Cartridge> cart;
    bool romLoaded = false;
    bool privateMovie = false;
    bool virtualSwapSession = false;
    bool compatibilityMode = false;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    int selectedClockMode = CIPHERNES_CLOCK_LEGACY;
#endif
    uint8_t activeProfile() const {
        if (!compatibilityMode || !romLoaded || !cart || nsf || bus.genieMenu) return ciphernes_compat::None;
        const auto id=cart->compatibilityImageId();
        if (ciphernes_compat::alternateHeader(id) && (!cart->metadataAssisted() || bus.genieSession)) return ciphernes_compat::None;
        // No profile initialization inside a cartridge passthrough session.
        if ((ciphernes_compat::usesShenLongConversion(id) || ciphernes_compat::isFighters97(id) || ciphernes_compat::usesLegacyInitialFrameIrqInhibit(id) || id==ciphernes_compat::BitmasterTesting2DecA || ciphernes_compat::usesLegacyWriter(id) || ciphernes_compat::usesLegacyPongOam(id) || ciphernes_compat::usesLegacyRightEdgeSpriteHit(id) || ciphernes_compat::usesLegacyIgnoreMonochrome(id) || id==ciphernes_compat::RockmanMinusInfinityCold || id==ciphernes_compat::KidDraculaLauncherGate || (ciphernes_compat::usesLogicalLast(id) || id==ciphernes_compat::BioSenshiM34 || ciphernes_compat::usesBoard15(id))) && bus.genieSession) return ciphernes_compat::None;
        return id;
    }
    uint32_t stateMarker() const {
        const auto id=activeProfile();
        return id ? 0x43500000u | id : 0x53545047u;
    }
    void initializeLegacyChess() {
        // The demo initializes selected banks only; emulate its expected
        // identity power-up mapping while honoring every later guest bank write.
        bus.ppu.enableLegacyVideoWriter();
        // This demo leaves stale primary sprite RAM visible after a cart swap.
        // Only its opted-in boot/reset path supplies a fresh sprite page.
        bus.ppu.oam.fill(0);
        for (uint8_t i=0; i<8; ++i) cart->cpuWrite(uint16_t(0x8000+i),i);
    }
    void configureBootBanks() {
        if (cart && ciphernes_compat::usesShenLongConversion(cart->compatibilityImageId()))
            cart->selectShenLongConversion(ciphernes_compat::usesShenLongConversion(activeProfile()));
        if (cart && ciphernes_compat::usesBoard15(cart->compatibilityImageId()))
            cart->selectAssistedMapper15(ciphernes_compat::usesBoard15(activeProfile()));
        if (cart && cart->compatibilityImageId()==ciphernes_compat::BioSenshiM34)
            cart->selectHybridConversion(activeProfile()==ciphernes_compat::BioSenshiM34);
        if (cart && cart->compatibilityImageId()==ciphernes_compat::FammyEmptyStartup)
            cart->selectEmptyFammy(activeProfile()==ciphernes_compat::FammyEmptyStartup);
        if (cart && cart->compatibilityImageId()==ciphernes_compat::KidDraculaLauncherGate)
            cart->selectLegacyVrc4HostGate(activeProfile()==ciphernes_compat::KidDraculaLauncherGate);
        if (cart && ciphernes_compat::usesLogicalLast(cart->compatibilityImageId()))
            cart->selectLogicalLastBank(ciphernes_compat::usesLogicalLast(activeProfile()));
    }
    void applyPowerOnCompatibility() {
        // These exact originals do not service APU frame IRQs.
        // Stars uses RTI; the fighters acknowledge only their cartridge IRQ. This
        // single pre-boot write inhibits only the APU frame IRQ;
        // the guest remains free to reconfigure it. No ROM bytes change.
        const auto id = activeProfile();
        cpu.setLegacyBitmasterDecA(id==ciphernes_compat::BitmasterTesting2DecA);
        bus.ppu.setLegacyPreRenderOam(ciphernes_compat::usesLegacyPongOam(id));
        bus.ppu.setLegacyRightEdgeSpriteHit(ciphernes_compat::usesLegacyRightEdgeSpriteHit(id));
        bus.ppu.setLegacyIgnoreMonochrome(ciphernes_compat::usesLegacyIgnoreMonochrome(id));
        bus.ppu.setLegacyCpuOamWriter(id==ciphernes_compat::JandarLegacyWriter);
        if (id==ciphernes_compat::MatrixzChess) initializeLegacyChess();
        else if (ciphernes_compat::usesLegacyWriter(id)) bus.ppu.enableLegacyVideoWriter();
        if (id == ciphernes_compat::StarsSE || ciphernes_compat::isFighters97(id) || ciphernes_compat::usesLegacyInitialFrameIrqInhibit(id)) bus.cpuWrite(0x4017,0x40);
        if (cart) cart->selectLegacyDemoRendering(ciphernes_compat::usesFolly(id));
    }
    bool measuredClockSelected() const {
#ifdef CIPHERNES_LAB_NTSC_CLOCK
        return bus.laboratoryColdPhase.enabled;
#else
        return false;
#endif
    }
    bool measuredClockHardwareAllowed() const {
        if(compatibilityMode||bus.timingRegion()!=0||bus.genieSession||
           bus.controllerHardware.model!=ciphernes_controller::Nes001||bus.controllerHardware.fourScore||
           bus.familyKeyboard.connected||bus.familyTrainer.connected||bus.extendedInputs.active()||
           bus.extendedInputs.chainMode||!bus.patches.empty())return false;
        for(const auto& x:bus.zappers)if(x.connected)return false;
        for(const auto& x:bus.vaus)if(x.connected)return false;
        for(const auto& x:bus.powerPads)if(x.connected)return false;
        return true;
    }
    CIPHERNES_RomLoadDiagnostic lastLoadDiagnostic{};
    std::unique_ptr<NsfPlayer> nsf;

    double audioSampleRate = 44100.0;

    std::string toastText;
    uint64_t toastUntilUtcMs = 0;
    std::vector<uint8_t> saveScratch;
    std::vector<uint32_t> compositeOutput;
    std::vector<uint16_t> compositeInputCache; // exact input identity, not serialized
    uint64_t frameCounter = 0;
    int powerOnRamProfile = CIPHERNES_RAM_POWER_AUTO;

    void initializePowerOnRam() {
        // An archival oversized-MMC3 conversion assumes the reference
        // emulator's cold CPU RAM fill. Preserve default strict and explicit
        // RAM selections, and allow the guest to update RAM normally.
        if (powerOnRamProfile == CIPHERNES_RAM_POWER_AUTO &&
            activeProfile() == ciphernes_compat::RockmanMinusInfinityCold) {
            bus.ram.fill(0xFFu);
            return;
        }
        if (powerOnRamProfile == CIPHERNES_RAM_POWER_ZERO ||
            (powerOnRamProfile == CIPHERNES_RAM_POWER_AUTO && cart &&
             cart->defaultsToZeroPowerOnRam())) {
            bus.ram.fill(0);
            return;
        }
        // Repeat one observed Famicom SRAM cold-start pattern. Actual chips
        // vary; deterministic default for all unknown images.
        // 00 FF 00 FF 00 FF 00 FF FF 00 FF 00 FF 00 FF 00
        for (size_t i = 0; i < bus.ram.size(); ++i)
            bus.ram[i] = ((i ^ (i >> 3)) & 1u) ? 0xFFu : 0x00u;
    }

    CIPHERNES_Handle() {
        cpu.connect(&bus);
        bus.cpu = &cpu;
        bus.apu.setSampleRate(audioSampleRate);
        initializePowerOnRam();
        bus.reset(true);
    }
};

static inline void safe_set_controller(Bus& bus, int port, uint8_t buttons) {
    if (port < 0) return;
    if (port > 3) return;
    if(port>=2){if(bus.controllerHardware.fourScore)bus.controllerHardware.extra[port-2]=buttons;return;}
    bus.controller[port] = buttons;
}

CIPHERNES_API CIPHERNES_Handle* ciphernes_create() {
    return new CIPHERNES_Handle();
}

CIPHERNES_API void ciphernes_destroy(CIPHERNES_Handle* h) {
    delete h;
}

CIPHERNES_API int ciphernes_get_api_version() {
    return CIPHERNES_API_VERSION;
}

CIPHERNES_API const char* ciphernes_get_core_version_string() {
    // Keep stable for UI display and debugging.
    return "CipherNES Core 0.4.2 (Ubuntu, NTSC/PAL/Dendy timing, NSF/NSFe)";
}

CIPHERNES_API const char* ciphernes_ntsc_clock_alignment_name(int mode){
    switch(mode){case 0:return "Legacy deterministic (default)";case 1:return "Measured position 0";
    case 2:return "Measured position 1";case 3:return "Measured position 2";case 4:return "Measured position 3";case 5:return "Cold reference configuration";default:return "Invalid clock alignment";}
}
CIPHERNES_API int ciphernes_get_ntsc_clock_alignment(const CIPHERNES_Handle* h){
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryColdPhase.enabled)return h->selectedClockMode;
#endif
    return CIPHERNES_CLOCK_LEGACY;
}
CIPHERNES_API int ciphernes_get_ntsc_clock_config(const CIPHERNES_Handle*h,CIPHERNES_NtscClockConfig*out){
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&out&&h->bus.laboratoryColdPhase.enabled){const auto& p=h->bus.laboratoryColdPhase;
        *out={p.alignment,p.dotOffset,uint8_t(p.getFirst),uint8_t(p.oamRowCopies)};return 1;}
#endif
    return 0;
}
CIPHERNES_API int ciphernes_set_ntsc_clock_reference(CIPHERNES_Handle*h,const CIPHERNES_NtscClockConfig* cfg){
    if(!h||!cfg||h->romLoaded||h->nsf||!h->measuredClockHardwareAllowed()||cfg->subdot>3||cfg->extra_lead_dots>2||cfg->first_get>1||cfg->oam_row_copies>1)return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    h->bus.laboratoryColdPhase={true,cfg->subdot,cfg->extra_lead_dots,bool(cfg->first_get),bool(cfg->oam_row_copies)};
    h->selectedClockMode=CIPHERNES_CLOCK_REFERENCE;h->bus.laboratoryClockFault=false;return 1;
#else
    return 0;
#endif
}
CIPHERNES_API int ciphernes_set_ntsc_clock_alignment(CIPHERNES_Handle* h,int mode){
    if(!h||h->romLoaded||h->nsf||mode<0||mode>4)return 0;
    if(mode&&!h->measuredClockHardwareAllowed())return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    constexpr ciphernes_clock::ColdPhase phases[5]={{false,0,0,true,false},
        {true,0,0,false,true},{true,3,0,false,true},{true,2,2,true,true},{true,1,1,true,true}};
    h->bus.laboratoryColdPhase=phases[mode];h->selectedClockMode=mode;h->bus.laboratoryClockFault=false;
    return 1;
#else
    return mode==0;
#endif
}
CIPHERNES_API int ciphernes_active_ntsc_clock_alignment(const CIPHERNES_Handle* h){
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->romLoaded&&h->bus.laboratoryClockActive)return ciphernes_get_ntsc_clock_alignment(h);
#endif
    return 0;
}
CIPHERNES_API int ciphernes_ntsc_clock_fault(const CIPHERNES_Handle* h){
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    return h&&h->bus.laboratoryClockActive&&h->bus.laboratoryClockFault;
#else
    return 0;
#endif
}
CIPHERNES_API int ciphernes_demoboy_supported(){
#ifdef CIPHERNES_EMBED_MILOGB
    return 1;
#else
    return 0;
#endif
}
CIPHERNES_API int ciphernes_demoboy_active(const CIPHERNES_Handle* h){
#ifdef CIPHERNES_EMBED_MILOGB
    return h&&h->kiosk;
#else
    return 0;
#endif
}
CIPHERNES_API int ciphernes_demoboy_flush(CIPHERNES_Handle* h){
#ifdef CIPHERNES_EMBED_MILOGB
    return !h||!h->kiosk||h->kiosk->flushBattery();
#else
    (void)h;return 1;
#endif
}
CIPHERNES_API void ciphernes_demoboy_set_dip(CIPHERNES_Handle* h,uint8_t dip){
#ifdef CIPHERNES_EMBED_MILOGB
    if(h&&h->kiosk)h->kiosk->setDip(dip);
#else
    (void)h;(void)dip;
#endif
}
CIPHERNES_API int ciphernes_load_demoboy(CIPHERNES_Handle* h,const uint8_t* firmware,uint32_t firmwareBytes,const uint8_t* gb,uint32_t gbBytes,const char* saveDirectory){
#ifdef CIPHERNES_EMBED_MILOGB
    if(!h||!firmware||firmwareBytes!=24592||!gb||gbBytes<32768||gbBytes>8u*1024u*1024u||h->measuredClockSelected()||h->bus.timingRegion()!=0)return 0;
    if(h->kiosk&&!h->kiosk->flushBattery())return 0;
    ciphernes_demoboy::Firmware f;
    if(!f.load(std::vector<uint8_t>(firmware,firmware+firmwareBytes)))return 0;
    auto candidate=std::make_unique<ciphernes_demoboy::KioskSession>(std::move(f),std::vector<uint8_t>(gb,gb+gbBytes),saveDirectory?saveDirectory:"");
    if(!candidate->valid())return 0;
    ciphernes_unload_rom(h);candidate->setSampleRate(h->audioSampleRate);
    h->kiosk=std::move(candidate);h->romLoaded=true;return 1;
#else
    (void)h;(void)firmware;(void)firmwareBytes;(void)gb;(void)gbBytes;(void)saveDirectory;return 0;
#endif
}
static int ciphernes_install_cartridge(CIPHERNES_Handle* h, const std::shared_ptr<Cartridge>& c) {
    if (!h || !c) return 0;
    h->lastLoadDiagnostic = c->loadDiagnostic();
    if (!c->imageValid()) return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h->measuredClockSelected()&&(!h->measuredClockHardwareAllowed()||!c->ntscClockProfileEligible())){
        h->lastLoadDiagnostic.code=CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED;return 0;
    }
#endif
    const auto& hw=h->bus.controllerHardware;
    if (hw.active() && (c->isVsUniSystem()||c->usesVsZapper()||c->vt03Enabled()||
        ((hw.fourScore||hw.model==ciphernes_controller::Nes101)&&c->defaultsToFamilyKeyboard()))) {
        h->lastLoadDiagnostic.code=CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY;return 0;
    }
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk&&!h->kiosk->flushBattery())return 0;
    h->kiosk.reset();
#endif
    c->setExpansionAudioSampleRate(h->audioSampleRate);
    h->nsf.reset();
    if (ciphernes_compat::usesShenLongConversion(h->activeProfile()) || ciphernes_compat::isFighters97(h->activeProfile()) || ciphernes_compat::usesBoard15(h->activeProfile()) || h->activeProfile()==ciphernes_compat::BioSenshiM34 || (h->activeProfile()==ciphernes_compat::JumpyDemo || h->activeProfile()==ciphernes_compat::LunarYearEarly || h->activeProfile()==ciphernes_compat::AudioTester13LegacyWriter) || ciphernes_compat::usesLogicalLast(h->activeProfile()) || ciphernes_compat::usesLegacyPongOam(h->activeProfile()) || ciphernes_compat::usesLegacyIgnoreMonochrome(h->activeProfile()) || ciphernes_compat::usesLegacyInitialFrameIrqInhibit(h->activeProfile())) h->bus.ppu.clearAssistedDisplayMemory();
    h->virtualSwapSession = false;
    h->privateMovie=false;h->bus.movieObserve=false;
    h->cart = c;
    h->bus.insertCartridge(h->cart);
    // A new image must not read the replaced cartridge's cheat patches,
    // including during the initial reset-vector read. Hosts apply its own list after load.
    h->bus.clearPatches();
    h->romLoaded = true;
    if (h->activeProfile()==ciphernes_compat::LunarYearEarly || h->activeProfile()==ciphernes_compat::JandarLegacyWriter || h->activeProfile()==ciphernes_compat::HBlankDiagnosticFrameIrq) h->bus.ppu.clearAssistedDisplayMemory();
    if (h->activeProfile()==ciphernes_compat::AudioTester13LegacyWriter) {h->bus.ppu.clearAssistedDisplayMemory(); if(h->cart)h->cart->clearAudioTesterAssistedChrRam();}
    h->initializePowerOnRam();
    h->configureBootBanks();
    h->bus.reset(true);
    h->applyPowerOnCompatibility();
    return 1;
}

static void ciphernes_flush_replaced_cartridge(CIPHERNES_Handle* h) {
    if (h && h->cart) h->cart->flushSave();
}

static int load_nsf_image(CIPHERNES_Handle* h,const uint8_t* p,size_t n){
    if(!ciphernes_demoboy_flush(h))return 0;
    if(h->measuredClockSelected()){h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED};return 0;}
    auto player=std::make_unique<NsfPlayer>();
    player->sampleRate(h->audioSampleRate);
    if(!player->load(p,n)){h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_INVALID_MUSIC,0xffffffffu,n,0};return 0;}
    h->lastLoadDiagnostic={};
    player->bus.apu.setChannelMask(h->bus.apu.getChannelMask());
    player->bus.apu.setAudioEnabled(h->bus.apu.getAudioEnabled());
    ciphernes_unload_rom(h);h->nsf=std::move(player);return 1;
}
CIPHERNES_API int ciphernes_load_rom(CIPHERNES_Handle* h, const char* nes_file_path) {
    if (!h) return 0;
    h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_INVALID_ARGUMENT};
    if (!nes_file_path) return 0;
    { std::ifstream f(nes_file_path,std::ios::binary); char magic[5];
      if(f.read(magic,5) && NsfMemory::magic(reinterpret_cast<const uint8_t*>(magic),5)){f.seekg(0,std::ios::end);auto size=f.tellg();if(size<4||size>static_cast<std::streamoff>(NsfMemory::maxFile)){h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_INVALID_MUSIC};return 0;}f.seekg(0);std::vector<uint8_t> b(static_cast<size_t>(size));if(!f.read(reinterpret_cast<char*>(b.data()),size)){h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_IO};return 0;}return load_nsf_image(h,b.data(),b.size());} }
    // Flush the currently loaded battery SRAM before constructing/loading the
    // replacement cartridge. Without this, reloading the same ROM could read
    // the old .SAV before the old cartridge destructor had a chance to write it.
    ciphernes_flush_replaced_cartridge(h);
    return ciphernes_install_cartridge(h, std::make_shared<Cartridge>(std::string(nes_file_path),std::string(nes_file_path), h->compatibilityMode ? Cartridge::MetadataMode::Assisted : Cartridge::MetadataMode::Strict));
}

CIPHERNES_API int ciphernes_load_rom_image(CIPHERNES_Handle* h, const uint8_t* image_data, uint32_t image_bytes, const char* virtual_path) {
    if (!h) return 0;
    h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_INVALID_ARGUMENT,0xffffffffu,image_bytes,0};
    if (!image_data) return 0;
    if (image_bytes < 16u) {h->lastLoadDiagnostic.code=CIPHERNES_ROM_LOAD_INVALID_HEADER;return 0;}
    if(NsfMemory::magic(image_data,image_bytes))return load_nsf_image(h,image_data,image_bytes);
    const std::string identity = (virtual_path && *virtual_path) ? std::string(virtual_path) : std::string("InMemoryROM.nes");

#if defined(SYS_memfd_create)
    int fd = static_cast<int>(::syscall(SYS_memfd_create, "CipherNES_InMemory_ROM", MFD_CLOEXEC));
#else
    int fd = -1;
#endif
    h->lastLoadDiagnostic={CIPHERNES_ROM_LOAD_IO,0xffffffffu,image_bytes,0};
    if (fd < 0) return 0;
    uint32_t written = 0;
    while (written < image_bytes) {
        const ssize_t n = ::write(fd, image_data + written, static_cast<size_t>(image_bytes - written));
        if (n < 0) { if (errno == EINTR) continue; ::close(fd); return 0; }
        if (n == 0) { ::close(fd); return 0; }
        written += static_cast<uint32_t>(n);
    }
    if (::lseek(fd, 0, SEEK_SET) < 0) { ::close(fd); return 0; }
    char fdPath[64];
    std::snprintf(fdPath, sizeof(fdPath), "/proc/self/fd/%d", fd);
    ciphernes_flush_replaced_cartridge(h);
    std::shared_ptr<Cartridge> c = std::make_shared<Cartridge>(std::string(fdPath), identity, h->compatibilityMode ? Cartridge::MetadataMode::Assisted : Cartridge::MetadataMode::Strict);
    ::close(fd);
    return ciphernes_install_cartridge(h, c);
}

CIPHERNES_API int ciphernes_movie_load_private(CIPHERNES_Handle* h,const uint8_t* data,uint32_t bytes) {
    return ciphernes_movie_load_private_seeded(h,data,bytes,nullptr,0);
}
CIPHERNES_API int ciphernes_movie_load_private_seeded(CIPHERNES_Handle* h,const uint8_t* data,uint32_t bytes,const uint8_t* seed,uint32_t seedSize) {
    if(!h||h->romLoaded||h->nsf||h->compatibilityMode||h->measuredClockSelected()||
       !data||bytes<16||bytes>(64u<<20)) return 0;
    // Header-first gate also avoids resolving any disk bios, arcade or accessory paths.
    if(std::memcmp(data,"UNIF",4)&&(std::memcmp(data,"NES\x1a",4)||(data[7]&3)))return 0;
    auto c=std::make_shared<Cartridge>(std::vector<uint8_t>(data,data+bytes),"Movie.nes",true);
    if(!c->imageValid()||c->mapperId()==20||c->mapperId()==157||c->mapperId()==188||
       c->mapperId()==256||c->vt03Enabled()||c->defaultsToFamilyKeyboard()||c->isVsUniSystem()||c->usesVsZapper()||c->defaultInputDevice()>1) return 0;
    if(seedSize){
        if(!seed||seedSize>(8u<<20)||seedSize!=c->sessionBatterySize())return 0;
        std::vector<uint8_t> initial(seed,seed+seedSize);
        if(!c->sessionBattery(initial.data(),initial.size(),true))return 0;
    }
    if(!ciphernes_install_cartridge(h,c))return 0;
    h->privateMovie=true;h->bus.movieObserve=true;return 1;
}
CIPHERNES_API uint32_t ciphernes_movie_battery_size(CIPHERNES_Handle* h) {
    return h&&h->cart ? uint32_t(h->cart->sessionBatterySize()) : 0;
}
CIPHERNES_API int ciphernes_movie_battery(CIPHERNES_Handle* h,uint8_t* data,uint32_t bytes,int restore) {
    return h&&h->cart&&(!restore||h->privateMovie)&&h->cart->sessionBattery(data,bytes,restore!=0);
}
CIPHERNES_API uint64_t ciphernes_movie_poll_count(CIPHERNES_Handle* h) {return h?h->bus.moviePollCount:0;}
CIPHERNES_API int ciphernes_get_last_rom_load_diagnostic(const CIPHERNES_Handle* h, CIPHERNES_RomLoadDiagnostic* out) {
    if (!h || !out) return 0;
    *out=h->lastLoadDiagnostic;
    return 1;
}
CIPHERNES_API const char* ciphernes_rom_load_code_text(uint32_t code) {
    switch(code) {
    case CIPHERNES_ROM_LOAD_NONE: return "OK";
    case CIPHERNES_ROM_LOAD_IO: return "ROM READ FAILED";
    case CIPHERNES_ROM_LOAD_INVALID_HEADER: return "INVALID ROM HEADER";
    case CIPHERNES_ROM_LOAD_TRUNCATED_PAYLOAD: return "ROM DATA INCOMPLETE";
    case CIPHERNES_ROM_LOAD_TRAINER_OR_PAYLOAD_SHORT: return "TRAINER OR ROM DATA MISSING";
    case CIPHERNES_ROM_LOAD_UNSUPPORTED_MAPPER: return "UNSUPPORTED MAPPER";
    case CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY: return "UNSUPPORTED BOARD OR ROM SIZE";
    case CIPHERNES_ROM_LOAD_MISSING_PREREQUISITE: return "REQUIRED BIOS MISSING OR INVALID";
    case CIPHERNES_ROM_LOAD_UNSUPPORTED_CONTAINER: return "USE DEDICATED ROM LOADER";
    case CIPHERNES_ROM_LOAD_INVALID_MUSIC: return "INVALID MUSIC IMAGE";
    case CIPHERNES_ROM_LOAD_INVALID_ARGUMENT: return "INVALID ROM ARGUMENT";
    case CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED: return "CLOCK ALIGNMENT REQUIRES STRICT NTSC NROM/CNROM - SELECT LEGACY";
    default: return "ROM LOAD FAILED";
    }
}
static bool virtual_swap_home_cartridge(const Cartridge& c,bool allowFds){
    return c.imageValid() && !c.metadataAssisted() && !c.isVsUniSystem() &&
           !c.usesVsZapper() && c.mapperId()!=256u && c.mirroring()!=Cartridge::Mirror::FOUR_SCREEN &&
           (c.mapperId()!=218u || c.chrBanks()==0u) &&
           !c.trainerBootAddress() && !c.bungTrainerInit() &&
           !c.defaultsToFamilyKeyboard() && (allowFds || !c.isDiskSystem());
}
CIPHERNES_API int ciphernes_virtual_swap_active(const CIPHERNES_Handle* h){return h&&h->virtualSwapSession;}
CIPHERNES_API int ciphernes_virtual_swap_status(const CIPHERNES_Handle* h){
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return CIPHERNES_SWAP_UNSUPPORTED;
#endif
    if(!h||!h->romLoaded||h->nsf||!h->cart||h->virtualSwapSession||
       h->compatibilityMode||h->bus.genieSession||h->bus.nsfMemory||
       !virtual_swap_home_cartridge(*h->cart,false))return CIPHERNES_SWAP_UNSUPPORTED;
    const auto& b=h->bus;
    if(b.controllerHardware.active()||b.extendedInputs.active()||b.familyKeyboard.connected||
       b.familyTrainer.connected||b.vaus[0].connected||b.vaus[1].connected||b.vaus[2].connected||
       b.zappers[0].connected||b.zappers[1].connected||b.powerPads[0].connected||b.powerPads[1].connected)
        return CIPHERNES_SWAP_UNSUPPORTED;
    if(!h->cpu.virtualSwapRamExecution())return CIPHERNES_SWAP_NOT_RAM;
    if(b.dmaTransfer||b.dmaHalt||b.dmcDmaTransfer||b.dmcDmaHalt||b.apu.hasDmcDmaRequest()||
       b.apu.isDmcDmaBusActive()||b.pendingBoardWrite||b.boardWriteClockWindow||b.nmiPending||
       (!(h->cpu.P&CPU6502::I)&&(b.apu.irq||(b.cartridgeCanAssertIrq&&h->cart->irqState()))))
        return CIPHERNES_SWAP_BUS_BUSY;
    return h->cpu.complete()?CIPHERNES_SWAP_READY:CIPHERNES_SWAP_FINISH_INSTRUCTION;
}
CIPHERNES_API const char* ciphernes_virtual_swap_status_text(int s){
    switch(s){
      case CIPHERNES_SWAP_READY:return "Virtual replacement ready";
      case CIPHERNES_SWAP_FINISH_INSTRUCTION:return "Finish current RAM instruction";
      case CIPHERNES_SWAP_NOT_RAM:return "CPU not in ordinary internal RAM execution";
      case CIPHERNES_SWAP_BUS_BUSY:return "DMA, interrupt or bus transaction pending";
      case CIPHERNES_SWAP_INVALID_TARGET:return "Target image or required firmware is invalid";
      case CIPHERNES_SWAP_PERSISTENCE_FAILED:return "Previous persistent save could not be flushed";
      case CIPHERNES_SWAP_BACKING_CONFLICT:return "Images share the same persistent save backing";
      default:return "Virtual replacement unsupported in this session";
    }
}
CIPHERNES_API int ciphernes_virtual_swap_cartridge(CIPHERNES_Handle* h,const char* path,uint32_t* dots){
    if(dots)*dots=0;
    int status=ciphernes_virtual_swap_status(h);
    if(status!=CIPHERNES_SWAP_READY&&status!=CIPHERNES_SWAP_FINISH_INSTRUCTION)return status;
    if(!path||!*path)return CIPHERNES_SWAP_INVALID_TARGET;
    // Validate strict actual bytes and required BIOS before advancing any guest
    // cycle or changing the installed board. No compatibility metadata.
    auto target=std::make_shared<Cartridge>(std::string(path),std::string(path),Cartridge::MetadataMode::Strict);
    h->lastLoadDiagnostic=target->loadDiagnostic();
    if(!virtual_swap_home_cartridge(*target,true))return CIPHERNES_SWAP_INVALID_TARGET;
    if(h->cart->sharesSaveBacking(*target))return CIPHERNES_SWAP_BACKING_CONFLICT;
    // Finishing the already started ordinary RAM instruction is real guest
    // execution. It is bounded and any resulting bus/interrupt conflict stops.
    uint32_t advanced=0;
    while(status==CIPHERNES_SWAP_FINISH_INSTRUCTION&&advanced<24u){
        h->bus.clock();++advanced;status=ciphernes_virtual_swap_status(h);
    }
    if(dots)*dots=advanced;
    if(status!=CIPHERNES_SWAP_READY)return status;
    if(!h->cart->flushForVirtualSwap())return CIPHERNES_SWAP_PERSISTENCE_FAILED;
    target->setExpansionAudioSampleRate(h->audioSampleRate);
    // CIRAM belongs to the console. Some boards need direct CIRAM accesses
    // (e.g. pattern-table selection on N163 and mapper 218), and the existing
    // mapper representation therefore stores the same motherboard chip
    // internally. Transfer the actual two pages across those representations,
    // not the old cartridge's CHR/ExRAM or any synthetic guest data.
    std::array<uint8_t,2048> ciram{};
    if(!h->cart->exportMotherboardCiram(ciram.data()))h->bus.ppu.exportMotherboardCiram(ciram.data());
    h->bus.ppu.importMotherboardCiram(ciram.data());
    target->importMotherboardCiram(ciram.data());
    h->bus.clearPatches();
    // Unlike ordinary installation, do not reset motherboard CPU/PPU/APU or
    // recreate peripheral state. Only the target board and its bus wiring
    // change. Its mapper was initialized by the strict cartridge constructor.
    h->cart=std::move(target);
    h->bus.connectBusCartridge(h->cart);
    h->compositeInputCache.clear();
    h->virtualSwapSession=true;
    return CIPHERNES_SWAP_READY;
}

CIPHERNES_API void ciphernes_unload_rom(CIPHERNES_Handle* h) {
    if (!h) return;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk&&!h->kiosk->flushBattery())return;
    h->kiosk.reset();
#endif
    h->privateMovie=false;h->bus.movieObserve=false;h->virtualSwapSession=false;
    h->nsf.reset();
    if (h->cart) h->cart->flushSave();
    if (ciphernes_compat::usesShenLongConversion(h->activeProfile()) || ciphernes_compat::isFighters97(h->activeProfile()) || ciphernes_compat::usesBoard15(h->activeProfile()) || h->activeProfile()==ciphernes_compat::BioSenshiM34 || (h->activeProfile()==ciphernes_compat::JumpyDemo || h->activeProfile()==ciphernes_compat::LunarYearEarly || h->activeProfile()==ciphernes_compat::AudioTester13LegacyWriter) || ciphernes_compat::usesLogicalLast(h->activeProfile()) || ciphernes_compat::usesLegacyPongOam(h->activeProfile()) || ciphernes_compat::usesLegacyIgnoreMonochrome(h->activeProfile()) || ciphernes_compat::usesLegacyInitialFrameIrqInhibit(h->activeProfile())) h->bus.ppu.clearAssistedDisplayMemory();
    h->cart.reset();
    h->cpu.setLegacyBitmasterDecA(false);
    h->bus.insertCartridge(std::shared_ptr<Cartridge>());
    h->romLoaded = false;
    h->bus.clearPatches();
    h->bus.reset(true);
}

CIPHERNES_API void ciphernes_reset_soft(CIPHERNES_Handle* h) {
#ifdef CIPHERNES_EMBED_MILOGB
    if(h&&h->kiosk){h->kiosk->reset(false);return;}
#endif
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return;
#endif
    if (!h || h->virtualSwapSession) return;
    if(h->nsf){h->nsf->select(h->nsf->track);return;}
    // Preserve battery saves before resetting.
    if (h->cart) h->cart->flushSave();
    // Preserve APU register state that survives the physical RESET line.
    h->bus.reset(false);
    if(h->activeProfile()==ciphernes_compat::MatrixzChess) h->initializeLegacyChess();
    else if(ciphernes_compat::usesLegacyWriter(h->activeProfile())) h->bus.ppu.enableLegacyVideoWriter();
    h->bus.ppu.setLegacyPreRenderOam(ciphernes_compat::usesLegacyPongOam(h->activeProfile()));
    h->bus.ppu.setLegacyRightEdgeSpriteHit(ciphernes_compat::usesLegacyRightEdgeSpriteHit(h->activeProfile()));
    h->bus.ppu.setLegacyIgnoreMonochrome(ciphernes_compat::usesLegacyIgnoreMonochrome(h->activeProfile()));
    h->bus.ppu.setLegacyCpuOamWriter(h->activeProfile()==ciphernes_compat::JandarLegacyWriter);
    h->cpu.setLegacyBitmasterDecA(h->activeProfile()==ciphernes_compat::BitmasterTesting2DecA);
}

CIPHERNES_API void ciphernes_reset_hard(CIPHERNES_Handle* h) {
#ifdef CIPHERNES_EMBED_MILOGB
    if(h&&h->kiosk){h->kiosk->reset(true);return;}
#endif
    if (!h || h->virtualSwapSession || ciphernes_active_ntsc_clock_alignment(h)) return;
    if(h->nsf){h->nsf->select(h->nsf->track);return;}
    // Preserve battery saves before resetting.
    if (h->cart) h->cart->flushSave();
    // Power cycling the installed Game Genie opens its menu with empty slots.
    if(h->bus.genieSession && !h->bus.genieMenu) {
        const auto firmware=h->bus.genieFirmware;
        h->cart->resetMapper(true);
        h->bus.clearGenieBoot();
        h->bus.beginGenieBoot(firmware.data());
    }
    // Approximate power cycle: initialize CPU SRAM and reset all devices.
    // Opted-in early utility expects an initially blank logical display.
    if (h->activeProfile()==ciphernes_compat::LunarYearEarly || h->activeProfile()==ciphernes_compat::JandarLegacyWriter || h->activeProfile()==ciphernes_compat::HBlankDiagnosticFrameIrq) h->bus.ppu.clearAssistedDisplayMemory();
    if (h->activeProfile()==ciphernes_compat::AudioTester13LegacyWriter) {h->bus.ppu.clearAssistedDisplayMemory(); if(h->cart)h->cart->clearAudioTesterAssistedChrRam();}
    h->initializePowerOnRam();
    h->configureBootBanks();
    h->bus.reset(true);
    h->applyPowerOnCompatibility();
}

CIPHERNES_API int ciphernes_get_compatibility_mode(const CIPHERNES_Handle* h) { return h && h->compatibilityMode; }
CIPHERNES_API int ciphernes_active_compatibility_profile(const CIPHERNES_Handle* h) { return h ? h->activeProfile() : 0; }
CIPHERNES_API int ciphernes_set_compatibility_mode(CIPHERNES_Handle* h, int on) {
    if (!h || (on != 0 && on != 1) || (h->virtualSwapSession&&on) || (on&&h->measuredClockSelected())) return 0;
    const auto old=h->activeProfile();
    if (h->romLoaded && h->cart && !h->nsf && !h->cart->originalMetadataImage().empty()
            && (on!=0)!=h->cart->metadataAssisted()) {
        if (h->bus.genieSession) return 0;
        // Rebuild complete mapper/PPU topology from retained exact original bytes.
        // If the requested original topology cannot load, leave both mode and
        // active cartridge unchanged; callers can unload then change preference.
        h->cart->flushSave();
        auto replacement=std::make_shared<Cartridge>(h->cart->originalMetadataImage(),h->cart->originalMetadataIdentity(),
            on ? Cartridge::MetadataMode::Assisted : Cartridge::MetadataMode::Strict);
        if (!replacement->imageValid()) { h->lastLoadDiagnostic=replacement->loadDiagnostic(); return 0; }
        if (!on && old==ciphernes_compat::HBlankDiagnosticFrameIrq) h->bus.ppu.clearAssistedDisplayMemory();
        h->compatibilityMode=on!=0;
        return ciphernes_install_cartridge(h,replacement);
    }
    if (!on && (ciphernes_compat::usesShenLongConversion(old) || ciphernes_compat::isFighters97(old) || ciphernes_compat::usesBoard15(old) || old==ciphernes_compat::BioSenshiM34 || (old==ciphernes_compat::JumpyDemo || old==ciphernes_compat::LunarYearEarly) || ciphernes_compat::usesLogicalLast(old) || ciphernes_compat::usesLegacyPongOam(old) || old==ciphernes_compat::KidDraculaLauncherGate || old==ciphernes_compat::FammyEmptyStartup || ciphernes_compat::usesLegacyIgnoreMonochrome(old) || ciphernes_compat::usesLegacyInitialFrameIrqInhibit(old))) h->bus.ppu.clearAssistedDisplayMemory();
    if (!on && old==ciphernes_compat::AudioTester13LegacyWriter) {h->bus.ppu.clearAssistedDisplayMemory(); if(h->cart)h->cart->clearAudioTesterAssistedChrRam();}
    h->compatibilityMode = on != 0;
    if (old != h->activeProfile()) ciphernes_reset_hard(h);
    return 1;
}
CIPHERNES_API int ciphernes_compatibility_entry_count() { return int(std::size(ciphernes_compat::entries)); }
CIPHERNES_API const char* ciphernes_compatibility_entry_title(int i) {
    return i>=0 && i<ciphernes_compatibility_entry_count() ? ciphernes_compat::entries[i].title : nullptr;
}
CIPHERNES_API const char* ciphernes_compatibility_entry_description(int i) {
    return i>=0 && i<ciphernes_compatibility_entry_count() ? ciphernes_compat::entries[i].description : nullptr;
}

CIPHERNES_API int ciphernes_set_power_on_ram_profile(CIPHERNES_Handle* h, int profile) {
    if (!h || (profile != CIPHERNES_RAM_POWER_AUTO && profile != CIPHERNES_RAM_POWER_ZERO && profile != CIPHERNES_RAM_POWER_FAMICOM_PATTERN)) return 0;
    h->powerOnRamProfile = profile;
    return 1;
}

CIPHERNES_API int ciphernes_set_console_model(CIPHERNES_Handle* h,int model){
    if(h&&h->measuredClockSelected()&&model!=ciphernes_controller::Nes001)return 0;
    using namespace ciphernes_controller;
    if(!h||h->romLoaded||h->nsf||model<Nes001||model>Hvc001)return 0;
    auto next=h->bus.controllerHardware;next.model=Model(model);next.microphone=false;
    if(!h->bus.controllerHardwareAllowed(next))return 0;
    h->bus.controllerHardware=next;return 1;
}
CIPHERNES_API int ciphernes_get_console_model(const CIPHERNES_Handle* h){return h?h->bus.controllerHardware.model:0;}
CIPHERNES_API int ciphernes_set_four_score(CIPHERNES_Handle* h,int connected){
    if(h&&h->measuredClockSelected()&&connected)return 0;
    if(!h||h->nsf||(connected!=0&&connected!=1))return 0;
    auto& b=h->bus;auto next=b.controllerHardware;next.fourScore=connected!=0;
    if(!b.controllerHardwareAllowed(next))return 0;
    if(next.fourScore!=b.controllerHardware.fourScore){next.extra={};next.resetSerial();b.controllerShiftDelay={};b.controllerStrobed=false;}
    b.controllerHardware=next;return 1;
}
CIPHERNES_API int ciphernes_get_four_score(const CIPHERNES_Handle*h){return h&&h->bus.controllerHardware.fourScore;}
CIPHERNES_API int ciphernes_set_standard_pad_connected(CIPHERNES_Handle*h,int port,int connected){
    if(!h||h->nsf||port<0||port>1||(connected!=0&&connected!=1))return 0;
    auto next=h->bus.controllerHardware;
    if(connected)next.connected|=uint8_t(1u<<port);else next.connected&=uint8_t(~(1u<<port));
    if(!h->bus.controllerHardwareAllowed(next))return 0;
    if(h->measuredClockSelected()&&h->romLoaded&&next.connected!=h->bus.controllerHardware.connected)return 0;
    if(next.connected!=h->bus.controllerHardware.connected){h->bus.controllerState[port]=0;h->bus.controllerShiftDelay[port]=0;h->bus.controllerStrobed=false;}
    h->bus.controllerHardware=next;return 1;
}
CIPHERNES_API int ciphernes_get_standard_pad_connected(const CIPHERNES_Handle*h,int port){return h&&port>=0&&port<2&&h->bus.controllerHardware.padConnected(port);}
CIPHERNES_API int ciphernes_set_famicom_microphone(CIPHERNES_Handle*h,int pressed){
    if(!h||h->nsf||h->bus.controllerHardware.model!=ciphernes_controller::Hvc001||(pressed!=0&&pressed!=1))return 0;
    h->bus.controllerHardware.microphone=pressed!=0;return 1;
}
CIPHERNES_API int ciphernes_has_nondefault_controller_hardware(const CIPHERNES_Handle*h){return h&&h->bus.controllerHardware.active();}
CIPHERNES_API int ciphernes_set_extended_input_device(CIPHERNES_Handle*h,int slot,int kind){
    if(h&&h->measuredClockSelected()&&kind!=ciphernes_peripheral::None)return 0;
    using namespace ciphernes_peripheral;if(!h||slot<0||slot>3||kind<0||kind>Ps2Invert)return 0;
    if(!h->bus.extendedDeviceAllowed(unsigned(slot),Kind(kind)))return 0;
    h->bus.extendedInputs.attach(unsigned(slot),Kind(kind),h->bus.controllerStrobe);return 1;
}
CIPHERNES_API int ciphernes_get_extended_input_device(CIPHERNES_Handle*h,int slot){return h&&slot>=0&&slot<4?h->bus.extendedInputs.device[slot].kind:-1;}
CIPHERNES_API int ciphernes_set_extended_pad(CIPHERNES_Handle*h,int slot,uint16_t mask){
    if(!h||slot<0||slot>3||(mask&15))return 0;auto& d=h->bus.extendedInputs.device[slot];
    if(d.kind!=ciphernes_peripheral::SnesPad&&d.kind!=ciphernes_peripheral::HoriTrack)return 0;d.pad=mask;return 1;
}
CIPHERNES_API int ciphernes_add_pointer_motion(CIPHERNES_Handle*h,int slot,int x,int y,int b){if(!h||slot<0||slot>3||b<0||b>7)return 0;auto&d=h->bus.extendedInputs.device[slot];if(!ciphernes_peripheral::pointer(d.kind))return 0;if(ciphernes_peripheral::ps2Kind(d.kind)){h->bus.extendedInputs.ps2.motion(x,y,unsigned(b));return 1;}if(b>3)return 0;d.motion(x,y,uint8_t(b));return 1;}
CIPHERNES_API int ciphernes_set_pointer_options(CIPHERNES_Handle*h,int slot,int low,int left,int id){if(!h||slot<0||slot>3||low<0||low>1||left<0||left>1||id<1||id>2)return 0;auto&d=h->bus.extendedInputs.device[slot];if(d.kind!=ciphernes_peripheral::HoriTrack&&d.kind!=ciphernes_peripheral::HyperClick&&d.kind!=ciphernes_peripheral::SuborMouse)return 0;d.trackLow=low;d.trackLeft=left;d.trackId=uint8_t(id);return 1;}
CIPHERNES_API int ciphernes_get_pointer_options(CIPHERNES_Handle*h,int slot,int*low,int*left,int*id){if(!h||slot<0||slot>3)return 0;const auto&d=h->bus.extendedInputs.device[slot];if(d.kind!=ciphernes_peripheral::HoriTrack&&d.kind!=ciphernes_peripheral::HyperClick&&d.kind!=ciphernes_peripheral::SuborMouse)return 0;if(low)*low=d.trackLow;if(left)*left=d.trackLeft;if(id)*id=d.trackId;return 1;}
CIPHERNES_API int ciphernes_set_party_tap(CIPHERNES_Handle*h,uint8_t buttons){if(!h||buttons>63||h->bus.extendedInputs.device[3].kind!=ciphernes_peripheral::PartyTap)return 0;h->bus.extendedInputs.party.buttons=buttons;return 1;}
CIPHERNES_API int ciphernes_piano_write_midi(CIPHERNES_Handle*h,const uint8_t*data,uint32_t n){if(!h||!data||h->bus.extendedInputs.device[0].kind!=ciphernes_peripheral::MiraclePiano)return 0;return h->bus.extendedInputs.miracle.push(data,n);}
CIPHERNES_API uint32_t ciphernes_piano_read_midi(CIPHERNES_Handle*h,uint8_t*data,uint32_t limit){if(!h||!data||h->bus.extendedInputs.device[0].kind!=ciphernes_peripheral::MiraclePiano)return 0;auto&q=h->bus.extendedInputs.miracle.outgoing;uint32_t n=0;while(n<limit&&!q.empty()){data[n++]=q.front();q.pop_front();}return n;}
CIPHERNES_API int ciphernes_piano_note(CIPHERNES_Handle*h,int note,int velocity){if(!h||note<0||velocity<0||h->bus.extendedInputs.device[0].kind!=ciphernes_peripheral::MiraclePiano)return 0;return h->bus.extendedInputs.miracle.pushNote(unsigned(note),unsigned(velocity));}
CIPHERNES_API int ciphernes_piano_panel_button(CIPHERNES_Handle*h,int button,int pressed){if(!h||button<0||button>7||(pressed!=0&&pressed!=1)||h->bus.extendedInputs.device[0].kind!=ciphernes_peripheral::MiraclePiano)return 0;return h->bus.extendedInputs.miracle.panel(unsigned(button),pressed);}
CIPHERNES_API int ciphernes_piano_control(CIPHERNES_Handle*h,int c,int value){if(!h||c<0||c>127||value<0||value>127||h->bus.extendedInputs.device[0].kind!=ciphernes_peripheral::MiraclePiano)return 0;auto&m=h->bus.extendedInputs.miracle;const uint8_t b[]={uint8_t(0xb0|m.channel),uint8_t(c),uint8_t(value)};return m.push(b,3);}
CIPHERNES_API int ciphernes_default_input_device(CIPHERNES_Handle*h){return h&&h->bus.cartridge?h->bus.cartridge->defaultInputDevice():0;}
CIPHERNES_API int ciphernes_set_vaus_chain_mode(CIPHERNES_Handle*h,int mode){
    if(h&&h->measuredClockSelected()&&mode)return 0;if(!h||mode<0||mode>2)return 0;auto&b=h->bus;
    if(mode&&(b.controllerHardware.fourScore||b.controllerHardware.model==ciphernes_controller::Nes101))return 0;
    if(mode&&b.cartridge&&(b.cartridge->isVsUniSystem()||b.cartridge->usesVsZapper()))return 0;
    if(mode&&(b.extendedExpansionConnected()||b.familyKeyboard.connected||b.familyTrainer.connected||b.powerPads[1].connected||b.zappers[1].connected||b.vaus[1].connected))return 0;
    if(mode==b.extendedInputs.chainMode)return 1;
    if(mode)b.vaus[2].attach(true,b.controllerStrobe);
    b.extendedInputs.chainMode=uint8_t(mode);b.extendedInputs.chainSecond.attach(mode!=0,b.controllerStrobe);b.extendedInputs.refresh();return 1;
}
CIPHERNES_API int ciphernes_get_vaus_chain_mode(CIPHERNES_Handle*h){return h?h->bus.extendedInputs.chainMode:0;}
CIPHERNES_API int ciphernes_get_vaus_connected(CIPHERNES_Handle*h,int p){if(!h||p<0||p>3)return 0;return p==3?h->bus.extendedInputs.chainSecond.connected:h->bus.vaus[p].connected;}
CIPHERNES_API int ciphernes_set_vaus_connected(CIPHERNES_Handle* h, int port, int connected) {
    if(h&&h->measuredClockSelected()&&connected)return 0;
    if (!h || port<0 || port>2 || (connected!=0 && connected!=1)) return 0;
    if(connected&&(h->bus.controllerHardware.fourScore||(port<2&&h->bus.controllerHardware.model==ciphernes_controller::Hvc001)||(port==2&&h->bus.controllerHardware.model==ciphernes_controller::Nes101)))return 0;
    if (connected && (port<2 ? (h->bus.extendedFrontConnected(port)||h->bus.zappers[port].connected || h->bus.powerPads[port].connected || (port==1 && (h->bus.familyTrainer.connected||h->bus.familyKeyboard.connected||h->bus.extendedInputs.chainMode||h->bus.extendedInputs.device[3].kind==ciphernes_peripheral::PartyTap))) : (h->bus.familyKeyboard.connected || h->bus.familyTrainer.connected||h->bus.extendedExpansionConnected()))) return 0;
    if(port==2&&!connected)ciphernes_set_vaus_chain_mode(h,0);
    h->bus.vaus[port].attach(connected!=0,h->bus.controllerStrobe);
    return 1;
}
CIPHERNES_API int ciphernes_set_vaus_input(CIPHERNES_Handle* h,int port,int position,int trigger) {
    if (!h || port<0 || port>3 || position<0 || position>511 || (trigger!=0 && trigger!=1) || !ciphernes_get_vaus_connected(h,port)) return 0;
    auto& p=port==3?h->bus.extendedInputs.chainSecond:h->bus.vaus[port];p.position=uint16_t(position);p.trigger=trigger!=0;return 1;
}

CIPHERNES_API int ciphernes_set_power_pad_connected(CIPHERNES_Handle* h,int port,int connected) {
    if(h&&h->measuredClockSelected()&&connected)return 0;
    if(!h || port<0 || port>2 || (connected!=0 && connected!=1)) return 0;
    auto& b=h->bus;
    if(connected&&(b.controllerHardware.fourScore||(port<2&&b.controllerHardware.model==ciphernes_controller::Hvc001)||(port==2&&b.controllerHardware.model==ciphernes_controller::Nes101)))return 0;
    if(port==2) {
        if(connected && (b.familyKeyboard.connected||b.vaus[2].connected||b.extendedExpansionConnected()||b.powerPads[1].connected||b.zappers[1].connected||b.vaus[1].connected)) return 0;
        b.familyTrainer.attach(connected!=0);
    } else {
        if(connected && (b.zappers[port].connected||b.vaus[port].connected||b.extendedFrontConnected(port)||(port==1 && (b.familyTrainer.connected||b.familyKeyboard.connected||b.extendedInputs.chainMode||b.extendedInputs.device[3].kind==ciphernes_peripheral::PartyTap)))) return 0;
        b.powerPads[port].attach(connected!=0);
    }
    return 1;
}
CIPHERNES_API int ciphernes_set_power_pad_input(CIPHERNES_Handle* h,int port,uint16_t pressed) {
    if(!h || port<0 || port>2 || pressed>0xfff) return 0;
    if(port==2) {if(!h->bus.familyTrainer.connected)return 0;h->bus.familyTrainer.pressed=pressed;}
    else {if(!h->bus.powerPads[port].connected)return 0;h->bus.powerPads[port].pressed=pressed;}
    return 1;
}
CIPHERNES_API int ciphernes_get_power_pad_connected(CIPHERNES_Handle* h,int port) {
    return h && port>=0 && port<=2 && (port==2?h->bus.familyTrainer.connected:h->bus.powerPads[port].connected);
}

CIPHERNES_API const char* ciphernes_get_vs_cabinet_sha256(CIPHERNES_Handle* h) {
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || !h->bus.cartridge ||
        !(h->bus.cartridge->isVsUniSystem() || h->bus.cartridge->usesVsZapper())) return nullptr;
    const auto& hash=h->bus.cartridge->vsImageSha256();
    return hash.empty()?nullptr:hash.c_str();
}

CIPHERNES_API int ciphernes_set_vs_cabinet_inputs(CIPHERNES_Handle* h, uint8_t dips, int coins, int service) {
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || !h->bus.cartridge ||
        !(h->bus.cartridge->isVsUniSystem() || h->bus.cartridge->usesVsZapper()) ||
        coins < 0 || coins > 3 || (service != 0 && service != 1)) return 0;
    h->bus.vsDipSwitches=dips;
    h->bus.vsCoinContacts=uint8_t(coins);
    h->bus.vsServiceContact=service!=0;
    return 1;
}

CIPHERNES_API int ciphernes_get_vs_coin_line(CIPHERNES_Handle* h) {
    return ciphernes_get_vs_cabinet_sha256(h) ? int(h->bus.vsCoinOutputLine()) : -1;
}

CIPHERNES_API int ciphernes_set_zapper_connected(CIPHERNES_Handle* h, int port, int connected) {
    if(h&&h->measuredClockSelected()&&connected)return 0;
    if (!h || port < 0 || port > 1 || (connected != 0 && connected != 1)) return 0;
    if(connected&&(h->bus.controllerHardware.fourScore||h->bus.controllerHardware.model==ciphernes_controller::Hvc001))return 0;
    if (connected && (h->bus.vaus[port].connected || h->bus.powerPads[port].connected || h->bus.extendedFrontConnected(port) || (port==1 && (h->bus.familyTrainer.connected||h->bus.familyKeyboard.connected||h->bus.extendedInputs.chainMode||h->bus.extendedInputs.device[3].kind==ciphernes_peripheral::PartyTap)))) return 0;
    h->bus.zappers[port].attach(connected != 0);
    return 1;
}
CIPHERNES_API int ciphernes_set_zapper_input(CIPHERNES_Handle* h, int port, int x, int y, int trigger) {
    if (!h || port < 0 || port > 1 || (trigger != 0 && trigger != 1) || !h->bus.zappers[port].connected) return 0;
    h->bus.zappers[port].input(x,y,trigger != 0);
    return 1;
}

CIPHERNES_API int ciphernes_set_family_keyboard_connected(CIPHERNES_Handle* h, int connected) {
    if(h&&h->measuredClockSelected()&&connected)return 0;
    if (!h || (connected != 0 && connected != 1)) return 0;
    if(connected&&(h->bus.controllerHardware.fourScore||h->bus.controllerHardware.model==ciphernes_controller::Nes101))return 0;
    if (connected && (h->bus.vaus[2].connected || h->bus.extendedExpansionConnected() || h->bus.familyTrainer.connected || h->bus.powerPads[1].connected || h->bus.zappers[1].connected || h->bus.vaus[1].connected)) return 0;
    if(h->bus.familyKeyboard.connected != (connected!=0)) h->bus.familyKeyboard.attach(connected != 0);
    if(!connected)h->bus.familyTape.mode=FamilyBasicTape::Stopped;
    return 1;
}
CIPHERNES_API int ciphernes_get_family_keyboard_connected(CIPHERNES_Handle* h){return h&&h->bus.familyKeyboard.connected;}
CIPHERNES_API int ciphernes_tape_command(CIPHERNES_Handle* h,int cmd){
    if(!h||!h->romLoaded||!h->bus.familyKeyboard.connected)return 0;auto& t=h->bus.familyTape;
    switch(cmd){case 0:t.mode=0;return 1;case 1:return t.play();case 2:t.output=(h->bus.familyKeyboard.output&1)!=0;return t.record(h->bus.timingRegion());case 3:t.rewind();return t.mounted;case 4:t.end();return t.mounted;case 5:t.create(h->bus.timingRegion());return 1;case 6:t=FamilyBasicTape();return 1;default:return 0;}
}
CIPHERNES_API int ciphernes_tape_mode(CIPHERNES_Handle* h){return h&&h->bus.familyTape.mounted?h->bus.familyTape.mode:-1;}
CIPHERNES_API uint64_t ciphernes_tape_position(CIPHERNES_Handle* h){return h?h->bus.familyTape.position():0;}
CIPHERNES_API uint64_t ciphernes_tape_length(CIPHERNES_Handle* h){return h?h->bus.familyTape.length():0;}
CIPHERNES_API uint32_t ciphernes_tape_rate(CIPHERNES_Handle* h){return h?h->bus.familyTape.rate:0;}
CIPHERNES_API int ciphernes_tape_seek(CIPHERNES_Handle* h,uint64_t ticks){if(!h||!h->bus.familyTape.mounted)return 0;h->bus.familyTape.seek(ticks);return 1;}
CIPHERNES_API uint32_t ciphernes_tape_export(CIPHERNES_Handle* h,uint8_t* out,uint32_t cap){if(!h||!h->bus.familyTape.mounted)return 0;auto v=h->bus.familyTape.encode();if(!out)return uint32_t(v.size());if(cap<v.size())return 0;std::memcpy(out,v.data(),v.size());return uint32_t(v.size());}
CIPHERNES_API int ciphernes_tape_import(CIPHERNES_Handle* h,const uint8_t* in,uint32_t n){return h&&h->romLoaded&&h->bus.familyKeyboard.connected&&h->bus.familyTape.decode(in,n);}
CIPHERNES_API int ciphernes_set_family_keyboard_row(CIPHERNES_Handle* h, int row, uint8_t pressed) {
    if (!h || row < 0 || row >= 9 || !h->bus.familyKeyboard.connected) return 0;
    h->bus.familyKeyboard.keys[size_t(row)] = pressed;
    return 1;
}

CIPHERNES_API int ciphernes_is_fds(CIPHERNES_Handle* h) {
    return h && h->cart && h->cart->isDiskSystem() ? 1 : 0;
}

CIPHERNES_API int ciphernes_fds_get_side_count(CIPHERNES_Handle* h) {
    if (!h || !h->cart || !h->cart->isDiskSystem()) return 0;
    return int(h->cart->diskSideCount());
}

CIPHERNES_API int ciphernes_fds_get_current_side(CIPHERNES_Handle* h) {
    if (!h || !h->cart || !h->cart->isDiskSystem()) return -1;
    const uint32_t side = h->cart->currentDiskSide();
    return side == 0xFFFFFFFFu ? -1 : int(side);
}

CIPHERNES_API void ciphernes_fds_eject(CIPHERNES_Handle* h) {
    if (h && h->cart && h->cart->isDiskSystem()) h->cart->ejectDisk();
}

CIPHERNES_API int ciphernes_fds_insert_next_side(CIPHERNES_Handle* h) {
    if (!h || !h->cart || !h->cart->isDiskSystem()) return 0;
    const uint32_t count = h->cart->diskSideCount();
    if (count == 0) return 0;
    const uint32_t current = h->cart->currentDiskSide();
    const uint32_t next = current == 0xFFFFFFFFu ? 0u : ((current + 1u) % count);
    return h->cart->insertDiskSide(next) ? 1 : 0;
}

CIPHERNES_API int ciphernes_has_karaoke_input(CIPHERNES_Handle* h) {
    return h && h->romLoaded && h->cart && !h->bus.genieMenu && h->cart->mapperId()==188u ? 1 : 0;
}
CIPHERNES_API int ciphernes_set_karaoke_input(CIPHERNES_Handle* h, uint8_t pressed, int adc_level) {
    return ciphernes_has_karaoke_input(h) && pressed<=3u && (adc_level==0||adc_level==1) && h->cart->setKaraokeInput(pressed,adc_level!=0) ? 1 : 0;
}

CIPHERNES_API int ciphernes_queue_datach_barcode(CIPHERNES_Handle* h, const char* digits) {
    return h && h->cart && digits && h->cart->queueDatachBarcode(digits) ? 1 : 0;
}

CIPHERNES_API int ciphernes_set_pal_timing(CIPHERNES_Handle* h, int pal) {
    if (pal != 0 && pal != 1) return 0;
    return ciphernes_set_timing_region(h, pal);
}

CIPHERNES_API int ciphernes_set_timing_region(CIPHERNES_Handle* h, int region) {
    if(h&&h->measuredClockSelected()&&region!=0)return 0;
    if (!h || h->romLoaded || h->nsf || region < 0 || region > 2) return 0;
    if(region!=0&&h->bus.controllerHardware.model!=ciphernes_controller::Nes001)return 0;
    h->bus.setTimingRegion(uint8_t(region));
    h->bus.reset(true);
    return 1;
}

CIPHERNES_API int ciphernes_get_pal_timing(CIPHERNES_Handle* h) { return h && !h->nsf && h->bus.palTiming ? 1 : 0; }

CIPHERNES_API int ciphernes_get_timing_region(CIPHERNES_Handle* h) { return h && !h->nsf ? h->bus.timingRegion() : 0; }

CIPHERNES_API double ciphernes_get_nominal_frame_rate(CIPHERNES_Handle* h) {
    return ciphernes_get_timing_region(h) != 0 ? 5320342.5 / 106392.0 : 60.098813897440515;
}

CIPHERNES_API uint64_t ciphernes_run_frame(CIPHERNES_Handle* h) {
    if (!h) return 0;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk){auto before=h->kiosk->tvDots();return h->kiosk->runFrame()?h->kiosk->tvDots()-before:0;}
#endif

    if(h->nsf)return h->nsf->frame();
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    // Only measured sessions enter this guarded loop. Legacy retains its
    // original hot-path cadence and no per-dot optional-profile checks.
    if(h->bus.laboratoryClockActive){
        if(h->bus.laboratoryClockFault)return 0;
        h->bus.ppu.frame_complete=false;uint64_t measured=0;
        do{h->bus.clock();++measured;if(h->bus.laboratoryClockFault)return 0;
           if(measured>1000000u){h->bus.laboratoryClockFault=true;return 0;}
        }while(!h->bus.ppu.frame_complete);
        return measured;
    }
#endif
    uint64_t ticks = 0;
    // Clear any stale completion flag so callers can run exactly one frame.
    h->bus.ppu.frame_complete = false;

    // A loaded session cannot change its load status while the synchronous
    // frame executes. Keep the unloaded safety guard on its original path,
    // rather than re-reading that invariant on each master tick.
    if (h->romLoaded) {
        do {
            h->bus.clock();
            ++ticks;
        } while (!h->bus.ppu.frame_complete);
    } else {
        while (!h->bus.ppu.frame_complete) {
            h->bus.clock();
            ++ticks;
            if (ticks > 1000000ULL) break;
        }
    }
    // Caller can read framebuffer after this returns.
    return ticks;
}

CIPHERNES_API uint64_t ciphernes_run_frame_with_input(CIPHERNES_Handle* h, uint8_t port1_buttons, uint8_t port2_buttons) {
    if (!h) return 0;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk){uint8_t m=0xff;const uint8_t bits[]={0x80,0x40,0x20,0x10,1,2,8,4};
        for(unsigned i=0;i<8;++i)if(port1_buttons&bits[i])m=uint8_t(m&~(1u<<i));
        h->kiosk->input(m);return ciphernes_run_frame(h);}
#endif
    safe_set_controller(h->bus, 0, port1_buttons);
    safe_set_controller(h->bus, 1, port2_buttons);
    return ciphernes_run_frame(h);
}

CIPHERNES_API uint64_t ciphernes_run_vblank_frame_with_input(CIPHERNES_Handle* h, uint8_t port1_buttons, uint8_t port2_buttons) {
    if(h&&h->measuredClockSelected())return 0;
    if (!h || !h->romLoaded || !h->cart || h->nsf) return 0;
    safe_set_controller(h->bus, 0, port1_buttons);
    safe_set_controller(h->bus, 1, port2_buttons);
    auto& bus = h->bus;
    uint64_t ticks = 0;
    const int vblankLine = bus.ppu.vblankStartLine();
    // PAL can have two CPU boundaries in a four-dot window. If already
    // on the vblank line after the flag set, require leaving that line
    // before accepting another boundary.
    bool eligible = bus.ppu.currentScanline() != vblankLine || bus.ppu.currentCycle() < 2;
    // Advance at least one tick so a call at the boundary reaches the next
    // one. Vblank begins at dot 1; choose the first CPU-cycle boundary
    // afterwards (NTSC/Dendy 3 dots per CPU cycle, PAL 3/4 dots).
    // Use the existing clocks, including odd-frame skip and reset timing.
    // A saved state already includes the PPU position and CPU divider.
    do {
        bus.clock();
        ++ticks;
        const int dot = bus.ppu.currentCycle();
        if (bus.ppu.currentScanline() != vblankLine) eligible = true;
        else if (eligible && dot >= 2 && dot <= (bus.palTiming ? 5 : 4) &&
            (bus.palTiming ? bus.cpuClockDivider < 5 : bus.cpuClockDivider == 0))
            return ticks;
    } while (ticks < 200000);
    return 0; // A valid NES frame is well below this guard in every region.
}

CIPHERNES_API void ciphernes_set_controller(CIPHERNES_Handle* h, int controller_port, uint8_t buttons) {
    if (!h) return;
    safe_set_controller(h->bus, controller_port, buttons);
}

CIPHERNES_API const uint32_t* ciphernes_get_framebuffer(CIPHERNES_Handle* h) {
    if (!h) return nullptr;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk)return h->kiosk->framebuffer().data();
#endif
    return h->bus.ppu.getFrame().data();
}

CIPHERNES_API uint32_t ciphernes_copy_accessory_lcd(CIPHERNES_Handle* h,uint16_t* pixels,uint32_t capacity,
                                                   uint16_t* width,uint16_t* height,uint8_t* lit_led_mask) {
    if(h && h->cart && !h->nsf)return h->cart->copyAccessoryLcd(pixels,capacity,width,height,lit_led_mask);
    if(width)*width=0;if(height)*height=0;if(lit_led_mask)*lit_led_mask=0;return 0;
}

CIPHERNES_API int ciphernes_set_custom_palette(CIPHERNES_Handle* h, const uint8_t* rgb, uint32_t size) {
    return h && h->bus.ppu.setCustomPalette(rgb,size);
}
CIPHERNES_API const uint32_t* ciphernes_get_rgb_presentation_framebuffer(CIPHERNES_Handle* h) {
    if (!h) return nullptr;
    return (h->nsf||ciphernes_demoboy_active(h)) ? ciphernes_get_framebuffer(h) : h->bus.ppu.getPresentationFrame();
}
CIPHERNES_API void ciphernes_enable_sprite_limit_removal(CIPHERNES_Handle* h, int enabled) {
    if (h) h->bus.ppu.setSpriteLimitRemoval(enabled!=0);
}
CIPHERNES_API int ciphernes_sprite_limit_removal_supported(CIPHERNES_Handle* h) {
    return h && !h->nsf && h->bus.ppu.spriteLimitRemovalSupported();
}
CIPHERNES_API void ciphernes_enable_composite_video(CIPHERNES_Handle* h, int enabled) {
    if (h) {
        h->bus.ppu.setCompositeCapture(enabled != 0);
        h->bus.ppu.restoreCompositePhase(h->bus.systemClockCounter);
    }
}
CIPHERNES_API const uint32_t* ciphernes_get_composite_framebuffer(CIPHERNES_Handle* h) {
    if (!h || h->nsf || !h->bus.ppu.compositeAvailable()) return ciphernes_get_framebuffer(h);
    const auto& codes = h->bus.ppu.getCompositeCodes();
    // Pure decoder: exact input comparison also covers reset, restore and
    // phase changes without relying on a fragile frame counter.
    if (h->compositeInputCache.size() != codes.size() ||
        !std::equal(codes.begin(), codes.end(), h->compositeInputCache.begin())) {
        const bool reusable=h->compositeInputCache.size()==codes.size() &&
                            h->compositeOutput.size()==codes.size();
        h->compositeOutput.resize(codes.size());
        ciphernes_composite::decode(codes.data(), h->compositeOutput.data(),
                                    reusable ? h->compositeInputCache.data() : nullptr);
        h->compositeInputCache.assign(codes.begin(), codes.end());
    }
    return h->compositeOutput.data();
}

// Framebuffer interop helpers. These are constants for the current core.
CIPHERNES_API void ciphernes_set_audio_sample_rate(CIPHERNES_Handle* h, double sample_rate_hz) {
    if (!h) return;
    if (sample_rate_hz <= 0.0) return;
    h->audioSampleRate = sample_rate_hz;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk)h->kiosk->setSampleRate(sample_rate_hz);
#endif
    h->bus.apu.setSampleRate(sample_rate_hz);
    if(h->nsf)h->nsf->sampleRate(sample_rate_hz);
    if (h->cart) h->cart->setExpansionAudioSampleRate(sample_rate_hz);
}

CIPHERNES_API int ciphernes_take_audio_samples_i16(CIPHERNES_Handle* h, int16_t* out_samples, int max_samples) {
    if (!h || !out_samples || max_samples <= 0) return 0;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk)return h->kiosk->takeAudio(out_samples,max_samples);
#endif
    if(h->nsf)return h->nsf->bus.apu.copyAndClearSamplesI16(out_samples,max_samples);
    int n = h->bus.apu.copyAndClearSamplesI16(out_samples, max_samples);
    // Expansion audio is already combined at each APU sample tick. Mixing it
    // again here would double its volume and flatten the waveform per frame.
    return n;
}

CIPHERNES_API void ciphernes_set_audio_enabled(CIPHERNES_Handle* h, int enabled) {
    if (!h) return;
#ifdef CIPHERNES_EMBED_MILOGB
    if(h->kiosk)h->kiosk->enableAudio(enabled!=0);
#endif
    h->bus.apu.setAudioEnabled(enabled != 0);
    if(h->nsf)h->nsf->bus.apu.setAudioEnabled(enabled!=0);
}

CIPHERNES_API void ciphernes_set_apu_channel_mask(CIPHERNES_Handle* h, uint8_t mask) {
    if (!h) return;
    h->bus.apu.setChannelMask(mask);
    if(h->nsf)h->nsf->bus.apu.setChannelMask(mask);
}

static inline std::vector<uint8_t>& build_state_blob(CIPHERNES_Handle* h, bool flushBattery) {
    // Flush battery PRG-RAM before state capture so SRAM is persisted
    // before the user manually saves state.
    if (flushBattery && h && h->cart) h->cart->flushSave();
    std::vector<uint8_t>& tmp = h->saveScratch;
    tmp.clear();
    if (tmp.capacity() < 128u * 1024u)
        tmp.reserve(128u * 1024u);

    const uint32_t magic = h->stateMarker(); // Preserve strict snapshots unless an opt-in profile is active.
    ciphernes_state::write_u32(tmp, magic);
    // Only in-flight half-cycle decisions require newer state decoders.
    // Quiescent states retain the previous v28 body and format marker.
    const uint32_t baseVersion = h->bus.apu.hasNes001OutputHistory() ? 31u :
        h->bus.ppu.hasPendingOamHalfCopy() ? 30u : h->bus.pendingBoardWrite ? 29u : 28u;
    // RAMBO-1's measured M2 model adds board state. The v33 wrapper retains
    // the exact nested legacy digital/analog body version and optional
    // peripheral extension. All unrelated board formats stay byte-identical.
    const bool ramboState=h->cart && (h->cart->mapperId()==64u || h->cart->mapperId()==158u);
    const uint32_t version=h->bus.controllerHardware.active()?34u:ramboState?33u:h->bus.extendedInputs.active()?32u:baseVersion;
    ciphernes_state::write_u32(tmp, version);
    ciphernes_state::write_u8(tmp, h->bus.timingRegion());
    ciphernes_state::write_bool(tmp, false); // State v6 legacy turbo field
    ciphernes_state::write_u64(tmp, h->toastUntilUtcMs);
    ciphernes_state::write_string(tmp, h->toastText);
    if(ciphernes_compat::usesLegacyWriter(h->activeProfile())) {
        const auto& a=h->bus.ppu.legacyVideoWriter();
        ciphernes_state::write_u16(tmp,a.address);
        ciphernes_state::write_u16(tmp,a.high);
        ciphernes_state::write_bool(tmp,a.latched);
    }
    if(h->activeProfile()==ciphernes_compat::JandarLegacyWriter) ciphernes_state::write_u8(tmp,h->bus.ppu.legacyCpuOamLatch());
    if(version==32u || version==33u || version==34u){
        // Write the same length-prefixed base state directly into the
        // reusable scratch vector; avoid a second allocation and payload copy
        // on every extended-input rewind frame. Keep the existing native POD
        // u32 representation used by write_vec, not a new state layout.
        ciphernes_state::write_u8(tmp,uint8_t(baseVersion));
        const size_t lengthOffset=tmp.size();
        ciphernes_state::write_u32(tmp,0u);
        const size_t payloadOffset=tmp.size();
        h->bus.saveState(tmp,baseVersion);
        const uint32_t payloadLength=uint32_t(tmp.size()-payloadOffset);
        std::memcpy(tmp.data()+lengthOffset,&payloadLength,sizeof(payloadLength));
        if(version>=33u) ciphernes_state::write_bool(tmp,h->bus.extendedInputs.active());
        if(h->bus.extendedInputs.active()) h->bus.extendedInputs.save(tmp);
        if(version==34u){h->bus.controllerHardware.save(tmp);ciphernes_state::write_bool(tmp,h->bus.controllerStrobed);}
    } else h->bus.saveState(tmp,version);
    return tmp;
}

ciphernes_rewind_state::View ciphernes_rewind_state::borrow(CIPHERNES_Handle* h) {
    if(ciphernes_demoboy_active(h))return {};
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || h->measuredClockSelected()) return {};
    const auto& scratch=build_state_blob(h,false);
    if (scratch.empty() || scratch.size()>UINT32_MAX) return {};
    return {scratch.data(),static_cast<uint32_t>(scratch.size())};
}

CIPHERNES_API uint32_t ciphernes_get_state_size(CIPHERNES_Handle* h) {
    if(ciphernes_demoboy_active(h))return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return 0;
#endif
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession) return 0;
    std::vector<uint8_t>& tmp = build_state_blob(h, false);
    return (uint32_t)tmp.size();
}

CIPHERNES_API uint32_t ciphernes_save_state(CIPHERNES_Handle* h, uint8_t* out_state, uint32_t out_capacity) {
    if(ciphernes_demoboy_active(h))return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return 0;
#endif
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || !out_state || out_capacity == 0) return 0;
    std::vector<uint8_t>& tmp = build_state_blob(h, true);
    if (tmp.size() > out_capacity) return 0;
    std::memcpy(out_state, tmp.data(), tmp.size());
    return (uint32_t)tmp.size();
}

// Used for per-frame rewind snapshots; do not repeatedly persist battery RAM.
CIPHERNES_API uint32_t ciphernes_save_state_transient(CIPHERNES_Handle* h, uint8_t* out_state, uint32_t out_capacity) {
    if(ciphernes_demoboy_active(h))return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return 0;
#endif
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || !out_state || !out_capacity) return 0;
    std::vector<uint8_t>& tmp = build_state_blob(h, false);
    if (tmp.size() > out_capacity) return 0;
    std::memcpy(out_state, tmp.data(), tmp.size());
    return static_cast<uint32_t>(tmp.size());
}

CIPHERNES_API int ciphernes_load_state(CIPHERNES_Handle* h, const uint8_t* state, uint32_t state_size) {
    if(ciphernes_demoboy_active(h))return 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(h&&h->bus.laboratoryClockActive)return 0;
#endif
    if (!h || !h->romLoaded || h->bus.genieMenu || h->virtualSwapSession || !state || state_size < 8) return 0;
    const uint8_t* p = state;
    const uint8_t* end = state + state_size;

    uint32_t magic=0, ver=0;
    if (!ciphernes_state::read_u32(p,end,magic)) return 0;
    if (!ciphernes_state::read_u32(p,end,ver)) return 0;
    if (magic != h->stateMarker()) return 0;
    // Accept earlier formats; v13 records MMC1 consecutive-write latch flags.
    if (ver != 11u && ver != 12u && ver != 13u && ver != 14u && ver != 15u && ver != 16u && ver != 17u && ver != 18u && ver != 19u && ver != 20u && ver != 21u && ver != 22u && ver != 23u && ver != 24u && ver != 25u && ver != 26u && ver != 27u && ver != 28u && ver != 29u && ver != 30u && ver != 31u && ver != 32u && ver != 33u && ver != CIPHERNES_STATE_VERSION) return 0;

    uint8_t stateRegion = 0;
    if (ver >= 19u && !ciphernes_state::read_u8(p,end,stateRegion)) return 0;
    if (stateRegion > (ver >= 23u ? 2 : 1) || stateRegion != h->bus.timingRegion()) return 0;

    bool turbo=false;
    uint64_t toastUntil=0;
    std::string toast;
    if (!ciphernes_state::read_bool(p,end,turbo)) return 0;
    if (!ciphernes_state::read_u64(p,end,toastUntil)) return 0;
    if (!ciphernes_state::read_string(p,end,toast)) return 0;

    PPU2C02::LegacyVideoWriter legacy;
    if (ciphernes_compat::usesLegacyWriter(h->activeProfile())) {
        uint8_t flag=0;
        if (!ciphernes_state::read_u16(p,end,legacy.address) || legacy.address>0x3FFF ||
            !ciphernes_state::read_u16(p,end,legacy.high) || (legacy.high&~0x3F00u) ||
            !ciphernes_state::read_u8(p,end,flag) || flag>1) return 0;
        legacy.latched=flag!=0;
    }
    uint8_t legacyOam=0;
    if(h->activeProfile()==ciphernes_compat::JandarLegacyWriter && !ciphernes_state::read_u8(p,end,legacyOam))return 0;
    if((ver==34u)!=h->bus.controllerHardware.active())return 0;
    if(ver==32u || ver==33u || ver==34u){
        if(ver==33u && (!h->cart || (h->cart->mapperId()!=64u && h->cart->mapperId()!=158u))) return 0;
        uint8_t baseVersion=0;uint32_t baseSize=0;
        if(!ciphernes_state::read_u8(p,end,baseVersion)||baseVersion<28||baseVersion>31||!ciphernes_state::read_u32(p,end,baseSize)||!baseSize||size_t(end-p)<baseSize)return 0;
        const uint8_t* baseEnd=p+baseSize;auto* tail=baseEnd;ciphernes_peripheral::Group ext;
        bool hasExt=true;
        if(ver>=33u && !ciphernes_state::read_bool(tail,end,hasExt))return 0;
        if(hasExt && (!ext.load(tail,end,h->bus.palTiming)||!ext.active()))return 0;
        auto hardware=h->bus.controllerHardware;
        uint8_t strobeLatched=0;
        if(ver==34u&&(!hardware.load(tail,end)||!hardware.sameConfiguration(h->bus.controllerHardware)||!ciphernes_state::read_u8(tail,end,strobeLatched)||strobeLatched>1))return 0;
        if(tail!=end)return 0;
        // New-format snapshots validate the extension before mutating, and
        // preserve the prior complete bus state if an invalid nested body or
        // conflict is discovered only after parsing its legacy device fields.
        const unsigned previousVersion=h->bus.apu.hasNes001OutputHistory()?31u:
            h->bus.ppu.hasPendingOamHalfCopy()?30u:h->bus.pendingBoardWrite?29u:28u;
        std::vector<uint8_t> previous;h->bus.saveState(previous,previousVersion);
        auto old=h->bus.extendedInputs;auto oldHardware=h->bus.controllerHardware;const bool oldStrobed=h->bus.controllerStrobed;
        auto rollback=[&](){const uint8_t*oldp=previous.data();h->bus.loadState(oldp,oldp+previous.size(),previousVersion);h->bus.extendedInputs=std::move(old);h->bus.controllerHardware=oldHardware;h->bus.controllerStrobed=oldStrobed;};
        if(!h->bus.loadState(p,baseEnd,baseVersion)||p!=baseEnd){rollback();return 0;}
        h->bus.extendedInputs=std::move(ext);h->bus.controllerHardware=hardware;
        if(ver==34u){if(strobeLatched&&!h->bus.controllerStrobe){rollback();return 0;}h->bus.controllerStrobed=strobeLatched!=0;}
        if(!h->bus.extendedConnectionsValid()){rollback();return 0;}p=tail;
    } else {if(!h->bus.loadState(p,end,ver)||p!=end)return 0;h->bus.extendedInputs=ciphernes_peripheral::Group{};}
    if (p != end) return 0;

    if (ciphernes_compat::usesLegacyWriter(h->activeProfile())) {h->bus.ppu.enableLegacyVideoWriter();h->bus.ppu.restoreLegacyVideoWriter(legacy);}
    h->bus.ppu.setLegacyPreRenderOam(ciphernes_compat::usesLegacyPongOam(h->activeProfile()));
    h->bus.ppu.setLegacyRightEdgeSpriteHit(ciphernes_compat::usesLegacyRightEdgeSpriteHit(h->activeProfile()));
    h->bus.ppu.setLegacyIgnoreMonochrome(ciphernes_compat::usesLegacyIgnoreMonochrome(h->activeProfile()));
    h->bus.ppu.setLegacyCpuOamWriter(h->activeProfile()==ciphernes_compat::JandarLegacyWriter);
    h->cpu.setLegacyBitmasterDecA(h->activeProfile()==ciphernes_compat::BitmasterTesting2DecA);
    if(h->activeProfile()==ciphernes_compat::JandarLegacyWriter) h->bus.ppu.restoreLegacyCpuOamLatch(legacyOam);
    (void)turbo; // reserved legacy host-control bit
    h->toastUntilUtcMs = toastUntil;
    h->toastText = toast;
    return 1;
}

CIPHERNES_API int ciphernes_set_mmc3_alternate_irq_revision(CIPHERNES_Handle* h, int alternate) {
    if (!h || !h->cart) return 0;
    return h->cart->setMmc3AlternateIrqRevision(alternate != 0) ? 1 : 0;
}

CIPHERNES_API int ciphernes_set_game_genie_codes(CIPHERNES_Handle* h, const char** codes_utf8, int count) {
    if(h&&h->measuredClockSelected())return 0;
    if(h&&h->virtualSwapSession)return 0;
    if (!h || !codes_utf8 || count <= 0) return 0;
    int ok = 0;
    h->bus.clearPatches();
    for (int i = 0; i < count; i++) {
        if (!codes_utf8[i]) continue;
        GameGeniePatch gp;
        if (!parse_nes_game_genie(std::string(codes_utf8[i]), gp)) continue;
        Bus::Patch p;
        p.addr = gp.addr;
        p.value = gp.value;
        p.hasCompare = gp.hasCompare;
        p.compare = gp.compare;
        h->bus.patches.push_back(p);
        ok++;
    }
    h->bus.rebuildPatchLookup();
    return ok;
}

CIPHERNES_API void ciphernes_clear_game_genie(CIPHERNES_Handle* h) {
    if (!h) return;
    h->bus.clearPatches();
}

CIPHERNES_API int ciphernes_validate_game_genie_boot_rom(const uint8_t* image,uint32_t size){
    return validate_game_genie_boot_rom(image,size);
}
CIPHERNES_API int ciphernes_begin_game_genie_boot(CIPHERNES_Handle* h,const uint8_t* image,uint32_t size){
    if(h&&h->measuredClockSelected())return 0;
    if(!h||!h->romLoaded||h->nsf||h->bus.controllerHardware.active()||h->virtualSwapSession||!h->cart||h->cart->isDiskSystem()||h->cart->metadataAssisted()||h->cart->trainerBootAddress()||!validate_game_genie_boot_rom(image,size))return 0;
    const auto previousProfile=h->activeProfile();
    if(!h->bus.beginGenieBoot(image+16))return 0;
    h->cpu.setLegacyBitmasterDecA(false);
    if(previousProfile==ciphernes_compat::AudioTester13LegacyWriter){h->bus.ppu.clearAssistedDisplayMemory(); h->cart->clearAudioTesterAssistedChrRam();}
    if(previousProfile==ciphernes_compat::JandarLegacyWriter || previousProfile==ciphernes_compat::HBlankDiagnosticFrameIrq) h->bus.ppu.clearAssistedDisplayMemory();
    h->initializePowerOnRam();
    h->configureBootBanks();
    h->bus.reset(true);
    return 1;
}
CIPHERNES_API int ciphernes_game_genie_boot_stage(CIPHERNES_Handle* h){return !h?0:h->bus.genieMenu?1:h->bus.genieSession?2:0;}
CIPHERNES_API int ciphernes_game_genie_boot_code_count(CIPHERNES_Handle* h){return h?int(h->bus.geniePatchCount):0;}



CIPHERNES_API int ciphernes_is_nsf(CIPHERNES_Handle* h){return h&&h->nsf?1:0;}
CIPHERNES_API int ciphernes_nsf_get_track_count(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->memory.tracks:0;}
CIPHERNES_API int ciphernes_nsf_get_track(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->track:0;}
CIPHERNES_API int ciphernes_nsf_get_default_track(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->memory.first:0;}
CIPHERNES_API const char* ciphernes_nsf_get_metadata(CIPHERNES_Handle* h,int field){if(!ciphernes_is_nsf(h))return "";auto& m=h->nsf->memory;return field==0?m.title.c_str():field==1?m.artist.c_str():field==2?m.copyright.c_str():"";}
CIPHERNES_API int ciphernes_nsf_select_track(CIPHERNES_Handle* h,int n){return ciphernes_is_nsf(h)&&h->nsf->select(n);}
CIPHERNES_API void ciphernes_nsf_stop(CIPHERNES_Handle* h){if(ciphernes_is_nsf(h)){h->nsf->select(h->nsf->track);h->nsf->stopped=true;}}
CIPHERNES_API int ciphernes_nsf_is_stopped(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)&&h->nsf->stopped;}
CIPHERNES_API double ciphernes_nsf_elapsed(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->elapsed():0;}
CIPHERNES_API uint64_t ciphernes_nsf_play_calls(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->playCalls:0;}
CIPHERNES_API uint64_t ciphernes_nsf_completed_calls(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->completedCalls:0;}
CIPHERNES_API int ciphernes_nsf_peek(CIPHERNES_Handle* h,uint16_t a){return ciphernes_is_nsf(h)?h->nsf->bus.cpuRead(a,true):-1;}

CIPHERNES_API int ciphernes_nsf_channel_level(CIPHERNES_Handle* h,int ch){return ciphernes_is_nsf(h)&&ch>=0&&ch<5?h->nsf->peaks[ch]:0;}

CIPHERNES_API int ciphernes_nsf_set_timing(CIPHERNES_Handle* h,double hz,double rate){return ciphernes_is_nsf(h)&&h->nsf->timing(hz,rate);}
CIPHERNES_API double ciphernes_nsf_get_clock(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->cpuHz:0;}
CIPHERNES_API double ciphernes_nsf_get_play_rate(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->effectiveRate():0;}
CIPHERNES_API double ciphernes_nsf_get_original_play_rate(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->originalRate():0;}
CIPHERNES_API int ciphernes_nsf_set_sample_rate(CIPHERNES_Handle* h,double hz){if(!ciphernes_is_nsf(h)||!std::isfinite(hz)||hz<8000||hz>192000)return 0;h->nsf->sampleRate(hz);return 1;}

CIPHERNES_API int ciphernes_nsf_format(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->memory.format:0;}
CIPHERNES_API int ciphernes_nsf_expansion_mask(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?h->nsf->memory.expansionMask:0;}
CIPHERNES_API const char* ciphernes_nsf_track_label(CIPHERNES_Handle* h,int track){if(!ciphernes_is_nsf(h)||track<1||size_t(track)>h->nsf->memory.labels.size())return "";return h->nsf->memory.labels[track-1].c_str();}
CIPHERNES_API int ciphernes_nsf_track_duration(CIPHERNES_Handle* h,int track,int fade){if(!ciphernes_is_nsf(h)||track<1)return -1;const auto& v=fade?h->nsf->memory.fades:h->nsf->memory.times;return size_t(track)<=v.size()?v[track-1]:-1;}
CIPHERNES_API int ciphernes_nsf_seek_begin(CIPHERNES_Handle* h,double seconds){return ciphernes_is_nsf(h)&&h->nsf->seekBegin(seconds);}
CIPHERNES_API int ciphernes_nsf_seek_step(CIPHERNES_Handle* h,int frames){return ciphernes_is_nsf(h)?h->nsf->seekStep(frames):-1;}
CIPHERNES_API void ciphernes_nsf_seek_cancel(CIPHERNES_Handle* h){if(ciphernes_is_nsf(h))h->nsf->seekTarget=-1;}
CIPHERNES_API int ciphernes_nsf_mix_channel(CIPHERNES_Handle* h,int ch,float gain,float pan){return ciphernes_is_nsf(h)&&h->nsf->memory.mix.channel(ch,gain,pan);}
CIPHERNES_API int ciphernes_nsf_mix_solo(CIPHERNES_Handle* h,int ch){return ciphernes_is_nsf(h)&&h->nsf->memory.mix.setSolo(ch);}
CIPHERNES_API void ciphernes_nsf_mix_stereo(CIPHERNES_Handle* h,int enabled){if(ciphernes_is_nsf(h))h->nsf->memory.mix.setStereo(enabled!=0);}
CIPHERNES_API void ciphernes_nsf_mix_restore(CIPHERNES_Handle* h){if(ciphernes_is_nsf(h))h->nsf->memory.mix.restore();}
CIPHERNES_API int ciphernes_nsf_take_stereo(CIPHERNES_Handle* h,int16_t* out,int maxSamples){if(!ciphernes_is_nsf(h))return 0;return NsfMix::take(h->nsf->memory.mix.stereoPcm,out,maxSamples&~1);}
CIPHERNES_API int ciphernes_nsf_scope(CIPHERNES_Handle* h,int ch,float* out,int cap){return ciphernes_is_nsf(h)?h->nsf->memory.mix.scope(ch,out,cap):0;}
CIPHERNES_API void ciphernes_nsf_capture_stems(CIPHERNES_Handle* h,int enabled){if(ciphernes_is_nsf(h)){auto& m=h->nsf->memory.mix;m.captureStems=enabled!=0;m.clearQueues();}}
CIPHERNES_API int ciphernes_nsf_take_stem(CIPHERNES_Handle* h,int ch,int16_t* out,int cap){return ciphernes_is_nsf(h)&&ch>=0&&ch<NsfMix::channels?NsfMix::take(h->nsf->memory.mix.stems[ch],out,cap):0;}
CIPHERNES_API CIPHERNES_Handle* ciphernes_nsf_clone(CIPHERNES_Handle* h){if(!ciphernes_is_nsf(h))return nullptr;auto copy=std::make_unique<CIPHERNES_Handle>();copy->audioSampleRate=h->nsf->outputRate;if(!load_nsf_image(copy.get(),h->nsf->image.data(),h->nsf->image.size()))return nullptr;copy->nsf->timing(h->nsf->cpuHz,h->nsf->playHz);return copy.release();}
CIPHERNES_API int ciphernes_nsf_apu_register(CIPHERNES_Handle* h,int address){return ciphernes_is_nsf(h)&&address>=0x4000&&address<=0x4017?h->nsf->memory.apuRegisters[address-0x4000]:-1;}
CIPHERNES_API void ciphernes_nsf_log_writes(CIPHERNES_Handle* h,int enabled){if(ciphernes_is_nsf(h)){h->nsf->memory.logWrites=enabled!=0;h->nsf->memory.writes.clear();}}
CIPHERNES_API int ciphernes_nsf_write_count(CIPHERNES_Handle* h){return ciphernes_is_nsf(h)?int(h->nsf->memory.writes.size()):0;}
CIPHERNES_API int ciphernes_nsf_write_event(CIPHERNES_Handle* h,int i,uint64_t* tick,uint16_t* addr,uint8_t* val){if(!ciphernes_is_nsf(h)||i<0||size_t(i)>=h->nsf->memory.writes.size()||!tick||!addr||!val)return 0;auto e=h->nsf->memory.writes[i];*tick=e.tick;*addr=e.address;*val=e.data;return 1;}

#include "vs_dual_api.inl"
