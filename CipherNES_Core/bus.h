#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

#include "ppu2C02.h"
#include "apu2A03.h"
#include "FamilyBasicKeyboard.h"
#include "FamilyBasicTape.h"
#include "Zapper.h"
#include "Vaus.h"
#include "ExtendedInput.h"
#include "ControllerHardware.h"
#include "PowerPad.h"
#include "vs_dual_link.h"
#ifdef CIPHERNES_LAB_NTSC_CLOCK
#include "ntsc_crystal_clock.h"
#endif

class Cartridge;
struct NsfMemory;
struct CPU6502;

// NES CPU bus (early stage)
//
// Implements:
//  - 2KB internal RAM mirrored across $0000-$1FFF
//  - Cartridge mapping for CPU address space (Mapper 0)
//  - PPU register mapping ($2000-$2007 mirrored)
//  - Controller strobe + shift ($4016/$4017)
//  - OAM DMA ($4014)
//  - Master clock (PPU every tick, CPU every 3 ticks) + vblank NMI wiring
struct Bus {
    std::array<uint8_t, 2048> ram{}; // $0000-$07FF

    std::shared_ptr<Cartridge> cartridge;
    NsfMemory* nsfMemory = nullptr; // owned by an independent NSF playback machine
    // Immutable mapper feature flags cached at cartridge insertion. These avoid
    // virtual feature-query calls on every CPU/PPU master cycle.
    bool cartridgeUsesCpuClock = false;
    bool cartridgeRamReadPassive = false;
    bool cartridgeUsesPpuClock = false;
    bool cartridgeCanAssertIrq = false;
    // Terminal M2 write, only for measured home MMC1 / Color Dreams hardware.
    // Kept in the existing alignment gap; never shared by different machines.
    bool boardWriteClockWindow = false;
    uint8_t pendingBoardData = 0;
    bool pendingBoardWrite = false;
    uint16_t pendingBoardAddress = 0;


    // PPU (register-level + simple software frame renderer)
    PPU2C02 ppu;

    // APU (audio)
    APU2A03 apu;

    // CPU is owned elsewhere but bus drives it via clock().
    CPU6502* cpu = nullptr;

    // Controller state (latched on write to $4016)
    std::array<uint8_t, 2> controller{};
    std::array<uint8_t, 2> controllerState{};
    std::array<uint8_t, 2> controllerShiftDelay{};
    bool controllerStrobe = false;
    bool controllerStrobed = false;
    ciphernes_controller::Hardware controllerHardware;
    // External Vs. cabinet input levels, supplied by the host. Like physical
    // switches, they survive console reset/state restoration, but a new
    // cartridge session starts with all lines inactive.
    uint8_t vsDipSwitches = 0;
    uint8_t vsCoinContacts = 0; // bit 0 = coin 1, bit 1 = coin 2
    bool vsServiceContact = false;
    // Motherboard coin output latch, distinct from host coin insert counts.
    bool vsUniCoinOutput = false;
    bool vsCoinOutputLine() const { return vsDualLink ? vsDualLink->coinLine(vsDualSide) : vsUniCoinOutput; }
    bool ffe4mTrainerPending = false;
    // Experimental paired-bus foundation only. No public loader attaches it;
    // the existing single-machine state format does not serialize the link.
    bool attachVsDualLink(std::shared_ptr<VsDualLink> link, VsDualLink::Side side);
    void detachVsDualLink() { vsDualLink.reset(); }
private:
    std::shared_ptr<VsDualLink> vsDualLink;
    VsDualLink::Side vsDualSide = VsDualLink::Side::Primary;
public:
    bool lastControllerRead = false;
    uint8_t lastControllerReadIndex = 0;

    // Master clock state
    uint64_t systemClockCounter = 0; // one tick = one PPU cycle
    // Faster CPU/PPU divider than systemClockCounter % 3 on every master tick.
    // Kept derived from systemClockCounter for save-state compatibility.
    uint8_t cpuClockDivider = 0;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    // Engineering-only cold timing experiment. Not exposed by the desktop or
    // public C API until phase behavior and matching state formats qualify.
    ciphernes_clock::ColdPhase laboratoryColdPhase;
    bool laboratoryClockActive = false;
    bool laboratoryPpuStatusReadPending = false;
    bool laboratoryPpuOamReadPending = false;
    uint16_t laboratoryPpuOamAddress=0;
    uint8_t laboratoryPpuOamByte=0;
    void laboratoryStageOamRead();
    bool laboratoryPpuDataSelectPending = false;
    bool laboratoryCtrlWritePending=false;
    uint16_t laboratoryCtrlWriteAddress=0;
    uint8_t laboratoryCtrlWriteValue=0;
    void laboratoryStageCtrlWrite(uint64_t upcomingCycle);
    uint16_t laboratoryPpuDataAddress=0;
    bool laboratoryPpuDataWrite=false;
    void laboratoryStageDataSelect();
    void laboratoryConfirmDataSelect(uint16_t address,bool write);
    bool laboratoryClockFault = false;
    uint16_t laboratoryPpuStatusAddress = 0;
    uint8_t laboratoryPpuStatusByte = 0;
#endif
    bool palTiming = false;
    bool dendyTiming = false;
    uint8_t timingRegion() const { return dendyTiming ? 2 : palTiming ? 1 : 0; }
    void setTimingRegion(uint8_t region) {
        palTiming = region == 1; dendyTiming = region == 2;
        ppu.setTimingRegion(region); apu.setTimingRegion(region); refreshAudioBoard();
    }
    void setPalTiming(bool enabled) { setTimingRegion(enabled ? 1 : 0); }
    int cpuCyclesRemaining = 0;
    bool nmiPending = false; // edge-latched NMI pending for CPU
    uint8_t ppuCtrlNmiDelay = 0;
    uint8_t ppuCtrlNmiWritesThisCpuClock = 0;

    // OAM DMA
    bool dmaTransfer = false;
    bool dmaHalt = false;
    bool dmaAligned = false;
    bool dmaFirstCycle = false;
    uint8_t dmaPage = 0x00;
    uint8_t dmaAddr = 0x00;
    uint8_t dmaData = 0x00;
    uint8_t cpuOpenBus = 0x00;
    uint8_t cpuInternalBus = 0x00;
    uint16_t cpuAddressBus = 0x0000;
    bool cpuBusGetCycle = true;

    // DMC sample DMA
    bool dmcDmaTransfer = false;
    bool dmcDmaHalt = false;
    bool dmcDmaAbort = false;
    uint8_t dmcDmaCooldown = 0;
    bool dmcDmaHaltedLastRead = false;
    uint16_t dmaPreviousReadAddress = 0x0000;

    // Cheats: Game Genie style patches (applied on CPU reads in $8000-$FFFF)
    struct Patch {
        uint16_t addr = 0;
        uint8_t  value = 0;
        bool     hasCompare = false;
        uint8_t  compare = 0;
    };
    std::vector<Patch> patches;
    bool hasPatches = false;
    // Fast O(1) Game Genie lookup for PRG-ROM reads.  patchFlags bit 0 = present, bit 1 = compare enabled.
    std::array<uint8_t, 0x8000> patchValue{};
    std::array<uint8_t, 0x8000> patchCompare{};
    std::array<uint8_t, 0x8000> patchFlags{};


    // Game Genie boot device: temporary session state, never serialized.
    // The target cart is disconnected until the firmware's master-control write.
    std::shared_ptr<Cartridge> genieTarget;
    std::array<uint8_t,4096> genieFirmware{};
    std::array<uint8_t,12> genieRegisters{};
    std::array<Patch,3> geniePatches{};
    unsigned geniePatchCount = 0;
    bool genieMenu = false;
    bool genieSession = false;
    void connectBusCartridge(const std::shared_ptr<Cartridge>& cart);
    void refreshAudioBoard();
    bool beginGenieBoot(const uint8_t* prg);
    void genieWrite(uint16_t addr, uint8_t data);
    void clearGenieBoot();

    void insertCartridge(const std::shared_ptr<Cartridge>& cart);
    void reset(bool hardReset = true);
    void rebuildPatchLookup();
    void clearPatches();

    FamilyBasicKeyboard familyKeyboard;
    FamilyBasicTape familyTape;
    std::array<Zapper, 2> zappers{};
    // Ports 0/1: NES Vaus, 2: Famicom expansion Vaus (D1).
    std::array<Vaus,3> vaus{};
    std::array<PowerPad,2> powerPads{};
    FamilyTrainer familyTrainer;
    ciphernes_peripheral::Group extendedInputs;
    bool extendedExpansionConnected() const {return extendedInputs.device[2].kind!=ciphernes_peripheral::None || extendedInputs.device[3].kind!=ciphernes_peripheral::None;}
    bool extendedFrontConnected(unsigned port) const {return extendedInputs.device[port].kind!=ciphernes_peripheral::None;}
    bool extendedDeviceAllowed(unsigned slot, ciphernes_peripheral::Kind kind) const;
    bool extendedConnectionsValid() const;
    bool controllerHardwareAllowed(const ciphernes_controller::Hardware&) const;
    bool hasVaus(unsigned port) const { return !genieMenu && (vaus[port].connected || (vaus[2].connected && (port==1 || extendedInputs.chainMode==2))); }
    uint8_t controllerPortValue(unsigned port, uint8_t openBus) const;
    uint8_t controllerPins(unsigned port) const {
        if (genieMenu) return ((controllerStrobe ? controller[port] : controllerState[port]) >> 7) & 1;
        if(controllerHardware.fourScore) return controllerHardware.serial(port,controllerStrobe,controller[port]);
        uint8_t result;
        if (powerPads[port].connected) result=powerPads[port].read(controllerStrobe);
        else if (vaus[port].connected) result=uint8_t((vaus[port].trigger?8:0)|(vaus[port].serial()?16:0));
        else if (zappers[port].connected) result=zappers[port].read(systemClockCounter);
        else if (extendedFrontConnected(port)) result=uint8_t(extendedInputs.front(port) | (port==1 ? familyKeyboard.read() : 0));
        else result=uint8_t((controllerHardware.padConnected(port) && ((controllerStrobe ? controller[port] : controllerState[port]) & 0x80) ? 1 : 0)
            | (port == 1 ? familyKeyboard.read() : 0));
        if (port==0 && familyKeyboard.connected) result|=familyTape.read((familyKeyboard.output&4)!=0);
        if (port==1 && familyTrainer.connected) result|=familyTrainer.read();
        if (vaus[2].connected) {
            if (extendedInputs.chainMode==2) {
                const auto& p=port==0?vaus[2]:extendedInputs.chainSecond;
                if(!p.bits || p.serial())result|=2;
                if(port==1)result|=uint8_t((vaus[2].trigger?8:0)|(extendedInputs.chainSecond.trigger?16:0));
            } else {
                if(port==0?vaus[2].trigger:vaus[2].serial())result|=2;
                if(port==1&&extendedInputs.chainMode==1)result|=uint8_t((extendedInputs.chainSecond.trigger?8:0)|(extendedInputs.chainSecond.serial()?16:0));
            }
        }
        if(extendedInputs.active())result|=extendedInputs.expansion(port);
        return result;
    }

    // Save-state support
    void saveState(std::vector<uint8_t>& out,uint32_t stateVersion=0) const;
    bool loadState(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion = 11);

    // Run one master clock tick (PPU ticks every call; CPU ticks every 3 calls)
    void clock();
    void clockDmaCycle(uint16_t haltedAddress);
    uint8_t dmaFetch(uint16_t addr, uint16_t haltedAddress);
    void advanceCpuBusPhase();

    // readOnly is useful later for disassembly/debug
    uint8_t cpuRead(uint16_t addr, bool readOnly = false);
    void cpuWrite(uint16_t addr, uint8_t data);
    // Out-of-band diagnostics. Never serialized; normal game execution leaves this disabled.
    uint64_t moviePollCount=0; bool movieObserve=false;
};
