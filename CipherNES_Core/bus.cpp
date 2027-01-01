#include "diagnostic_trace.h"
#include "nsf_memory.h"
#include "bus.h"

#include "cartridge.h"
#include "cpu6502.h"

#include "state_io.h"
#include <algorithm>

#ifdef CIPHERNES_DEBUG_DMC_SYNC
#include <cstdio>
#endif

#ifdef CIPHERNES_DEBUG_APU_DMA
#include <cstdio>
#endif
#ifdef CIPHERNES_DEBUG_ABORT_TABLES
#include <cstdio>
#endif

uint8_t Bus::controllerPortValue(unsigned port, uint8_t openBus) const {
    // Vs. motherboard drives the upper bits independently of the serial
    // controller or gun report. Primary UniSystem side, D1 held low.
    if (!genieMenu && cartridge && (cartridge->isVsUniSystem() || cartridge->usesVsZapper())) {
        const uint8_t serial = cartridge->usesVsZapper()
            ? (port == 0 && !controllerStrobe ? uint8_t(controllerState[0] >> 7) : 0u)
            : uint8_t(controllerPins(port) & 1u);
        const uint8_t protection=cartridge->vsControllerD3High()?8u:0u;
        if (port == 0) return uint8_t(protection | serial | (vsServiceContact ? 4u : 0u)
            | ((vsDipSwitches & 3u) << 3) | ((vsCoinContacts & 3u) << 5)
            | (vsDualLink && vsDualSide == VsDualLink::Side::Secondary ? 0x80u : 0u));
        return uint8_t(protection | serial | (vsDipSwitches & 0xFCu));
    }
    const uint8_t pins=controllerPins(port);
    switch(controllerHardware.model){
        case ciphernes_controller::Nes101:
            // Input D2 is disconnected on $4016, grounded on $4017.
            return port==0?uint8_t((openBus&0xe4u)|(pins&0x19u)):uint8_t((openBus&0xe0u)|(pins&0x19u));
        case ciphernes_controller::Hvc001:
            // HVC-001: D3/D4 are undriven on $4016; D2 is pad 2's
            // microphone. $4017 low five bits carry controller/expansion.
            return port==0?uint8_t((openBus&0xf8u)|(pins&3u)|(controllerHardware.microphone?4u:0u)):
                uint8_t((openBus&0xe0u)|(pins&0x1fu));
        default:
            // Preserve the verified historical accessory model.
            return uint8_t((openBus&0xe0u)|pins);
    }
}

bool Bus::extendedDeviceAllowed(unsigned slot,ciphernes_peripheral::Kind kind) const {
    using namespace ciphernes_peripheral;
    if(!slotAllows(slot,kind))return false;
    if(kind==None)return true;
    if(controllerHardware.fourScore ||
       (controllerHardware.model==ciphernes_controller::Hvc001 && slot<2) ||
       (controllerHardware.model==ciphernes_controller::Nes101 && slot>=2))return false;
    if((cartridge&&(cartridge->isVsUniSystem()||cartridge->usesVsZapper()))||genieMenu)return false;
    if(slot<2) {
        if(zappers[slot].connected||powerPads[slot].connected||vaus[slot].connected)return false;
        return true;
    }
    if(familyKeyboard.connected||familyTrainer.connected||vaus[2].connected||extendedInputs.chainMode)return false;
    if(kind==PartyTap&&(zappers[1].connected||powerPads[1].connected||vaus[1].connected))return false;
    return true;
}
bool Bus::controllerHardwareAllowed(const ciphernes_controller::Hardware& h) const {
    using namespace ciphernes_controller;
    if(!h.valid() || (h.model!=Nes001 && timingRegion()!=0) ||
       (h.active() && (genieSession || vsDualLink || (cartridge && (cartridge->isVsUniSystem()||cartridge->usesVsZapper()||cartridge->vt03Enabled())))))return false;
    if(h.fourScore){
        if(extendedInputs.active() || familyKeyboard.connected || familyTrainer.connected ||
           vaus[2].connected || zappers[0].connected || zappers[1].connected ||
           powerPads[0].connected || powerPads[1].connected || vaus[0].connected || vaus[1].connected)return false;
    }
    if(h.model==Hvc001 && (extendedFrontConnected(0)||extendedFrontConnected(1)||
        zappers[0].connected||zappers[1].connected||powerPads[0].connected||powerPads[1].connected||vaus[0].connected||vaus[1].connected))return false;
    if(h.model==Nes101 && (extendedExpansionConnected()||familyKeyboard.connected||familyTrainer.connected||vaus[2].connected))return false;
    return true;
}
bool Bus::extendedConnectionsValid() const {
    if(!controllerHardwareAllowed(controllerHardware))return false;
    using namespace ciphernes_peripheral;
    for(unsigned i=0;i<4;++i)if(!extendedDeviceAllowed(i,extendedInputs.device[i].kind))return false;
    return !extendedInputs.chainMode||(vaus[2].connected&&!familyKeyboard.connected&&!familyTrainer.connected&&!extendedExpansionConnected()&&!zappers[1].connected&&!powerPads[1].connected&&!vaus[1].connected);
}

void Bus::rebuildPatchLookup() {
    patchFlags.fill(0);
    patchValue.fill(0);
    patchCompare.fill(0);
    hasPatches = false;

    for (size_t i = 0; i < patches.size(); ++i) {
        const Patch& p = patches[i];
        if (p.addr < 0x8000) continue;
        const uint16_t idx = (uint16_t)(p.addr - 0x8000);
        patchValue[idx] = p.value;
        patchCompare[idx] = p.compare;
        patchFlags[idx] = (uint8_t)(0x01 | (p.hasCompare ? 0x02 : 0x00));
        hasPatches = true;
    }
}

void Bus::clearPatches() {
    patches.clear();
    hasPatches = false;
    patchFlags.fill(0);
    patchValue.fill(0);
    patchCompare.fill(0);
}

void Bus::connectBusCartridge(const std::shared_ptr<Cartridge>& cart) {
    boardWriteClockWindow = pendingBoardWrite = false;
    cartridge = cart;
    cartridgeUsesCpuClock = cart && cart->usesCpuClock();
    cartridgeRamReadPassive = cart && cart->motherboardRamReadPassive();
    cartridgeUsesPpuClock = cart && cart->usesPpuClock();
    cartridgeCanAssertIrq = cart && cart->canAssertIrq();
    ppu.connectCartridge(cart);
    apu.connectBus(this);
    refreshAudioBoard();
}

void Bus::refreshAudioBoard() {
    // NES-001 analog component values apply to the stock NTSC home console.
    // Different expansion-audio chains, arcade PPUs, FDS, and the separate
    // NSF machine retain their existing explicitly modeled output path.
    apu.selectNes001Output(timingRegion()==0 && cartridge && !nsfMemory &&
        !genieSession && !cartridge->isDiskSystem() && !cartridge->isVsUniSystem() &&
        !cartridge->usesVsZapper() && !cartridge->hasExpansionAudioHardware());
}

void Bus::clearGenieBoot() {
    genieMenu = genieSession = false;
    geniePatchCount = 0;
    genieRegisters.fill(0);
    geniePatches.fill(Patch{});
    genieFirmware.fill(0);
    genieTarget.reset();
    ppu.setGenieMenu(false);
}

bool Bus::attachVsDualLink(std::shared_ptr<VsDualLink> link, VsDualLink::Side side) {
    // Explicit laboratory attachment only, using the existing mapper-99 RGB
    // cartridge path. No automatic classification of legacy dual ROMs here.
    if (!link || !cartridge || !cartridge->isVsUniSystem() || cartridge->mapperId()!=99u ||
        genieSession || nsfMemory || palTiming || dendyTiming ||
        (side!=VsDualLink::Side::Primary && side!=VsDualLink::Side::Secondary)) return false;
    vsDualLink=std::move(link); vsDualSide=side; return true;
}

void Bus::insertCartridge(const std::shared_ptr<Cartridge>& cart) {
    detachVsDualLink();
    clearGenieBoot();
    vsDipSwitches=vsCoinContacts=0; vsServiceContact=false; vsUniCoinOutput=false;
    ffe4mTrainerPending=false;
    familyTape=FamilyBasicTape();
    if(cart && cart->defaultsToFamilyKeyboard()) {familyTrainer.attach(false);powerPads[1].attach(false);zappers[1].attach(false);vaus[1].attach(false,false);vaus[2].attach(false,false);extendedInputs.attach(2,ciphernes_peripheral::None,false);extendedInputs.attach(3,ciphernes_peripheral::None,false);extendedInputs.chainMode=0;extendedInputs.chainSecond.attach(false);extendedInputs.refresh();}
    familyKeyboard.attach(cart && cart->defaultsToFamilyKeyboard() && !vaus[2].connected && !familyTrainer.connected);
    if(cart&&(cart->isVsUniSystem()||cart->usesVsZapper())) {extendedInputs=ciphernes_peripheral::Group{};}
    connectBusCartridge(cart);
}

bool Bus::beginGenieBoot(const uint8_t* prg) {
    if (!prg || !cartridge || genieSession || vsDualLink) return false;
    genieTarget=cartridge;
    std::copy_n(prg,genieFirmware.size(),genieFirmware.begin());
    genieRegisters.fill(0xff);
    geniePatchCount=0;
    genieMenu=genieSession=true;
    connectBusCartridge(nullptr);
    ppu.setGenieMenu(true);
    return true;
}

void Bus::genieWrite(uint16_t addr, uint8_t data) {
    if (addr>=0x8001 && addr<=0x800c) { genieRegisters[addr-0x8001]=data; return; }
    if (addr!=0x8000 || !(data&1)) return;
    // Bit 0 switches the bus immediately. The subsequent firmware write to
    // $8000 reaches the target mapper, as on the physical passthrough device.
    for(unsigned i=0;i<3;++i){
        if(data & (0x10u<<i)) continue;
        const auto* r=genieRegisters.data()+4*i;
        Patch p{uint16_t(0x8000 | ((r[0]&0x7f)<<8) | r[1]),r[3],bool(data&(2u<<i)),r[2]};
        // Hardware prioritizes the first enabled slot for duplicate addresses.
        bool duplicate=false;
        for(unsigned j=0;j<geniePatchCount;++j) if(geniePatches[j].addr==p.addr) duplicate=true;
        if(!duplicate) geniePatches[geniePatchCount++]=p;
    }
    genieMenu=false;
    ppu.setGenieMenu(false);
    connectBusCartridge(genieTarget);
    genieTarget.reset();
    genieRegisters.fill(0);
}

void Bus::reset(bool hardReset) {
    boardWriteClockWindow = pendingBoardWrite = false;
    vsUniCoinOutput=false;
    if (genieMenu) genieRegisters.fill(0xff);
    ffe4mTrainerPending=false;
    // In a full NES, we'd also reset APU and other I/O.
    systemClockCounter = 0;
    cpuClockDivider = 0;
    cpuCyclesRemaining = 0;
    nmiPending = false;
    ppuCtrlNmiDelay = 0;
    ppuCtrlNmiWritesThisCpuClock = 0;

    familyKeyboard.reset();
    extendedInputs.reset();
    familyTape.output=false;
    for(auto& pad:powerPads) pad.reset();
    familyTrainer.reset();
    for (auto& paddle : vaus) paddle.reset();
    for (auto& gun : zappers) { gun.lightUntil = 0; gun.trigger = false; }
    controllerStrobe = false;
    controllerState[0] = 0x00;
    controllerState[1] = 0x00;
    controllerShiftDelay[0] = 0;
    controllerShiftDelay[1] = 0;
    controllerStrobed = false;
    controllerHardware.resetSerial();
    lastControllerRead = false;
    lastControllerReadIndex = 0;

    dmaTransfer = false;
    dmaHalt = false;
    dmaAligned = false;
    dmaFirstCycle = false;
    dmaPage = 0x00;
    dmaAddr = 0x00;
    dmaData = 0x00;
    cpuOpenBus = 0x00;
    cpuInternalBus = 0x00;
    cpuAddressBus = 0x0000;
    cpuBusGetCycle = true;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    // Initial engineering scope: ordinary strict home NTSC NROM only.
    // All ordinary production state, foreign regions and boards stay legacy.
    laboratoryClockActive = hardReset && laboratoryColdPhase.enabled && laboratoryColdPhase.valid()
        && !palTiming && !dendyTiming && !nsfMemory && !genieSession && cartridge
        // CNROM has a discrete CHR latch physically clocked at cartridge M2
        // falling, not the delayed PPU-side M2 edge; existing CPU sample
        // write occurs after the just-processed dot and before the next.
        // Keep laboratory-only scope and validate the real board fixture.
        && (cartridge->mapperId() == 0 || cartridge->mapperId() == 3)
        && !cartridge->isVsUniSystem() && !cartridge->usesVsZapper()
        && !cartridge->vt03Enabled() && !cartridge->isDiskSystem();
    laboratoryPpuStatusReadPending=false;
    laboratoryPpuOamReadPending=false;
    laboratoryPpuDataSelectPending=false;
    laboratoryCtrlWritePending=false;
    laboratoryClockFault=false;
    if (laboratoryClockActive) cpuBusGetCycle = laboratoryColdPhase.getFirst;
#endif
    dmcDmaTransfer = false;
    dmcDmaHalt = false;
    dmcDmaAbort = false;
    dmcDmaCooldown = 0;
    dmcDmaHaltedLastRead = false;
    dmaPreviousReadAddress = 0x0000;

    // Reset cartridge mapper state too so soft/hard
    // reset behaves like normal mappers instead of leaving coprocessor state stale.
    if (cartridge) {
        cartridge->resetMapper(hardReset);
    }

    ppu.reset();

    if (hardReset) apu.reset();
    else apu.softReset();
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    ppu.laboratoryConfigureTiming(laboratoryColdPhase,laboratoryClockActive);
    if (laboratoryClockActive) {
        // Real PPU dots during release lead, before the first CPU M2 cycle.
        // Beam position follows PPU hardware, not a forced coordinate.
        for (unsigned i=0;i<laboratoryColdPhase.releaseLeadDots();++i) ppu.clock();
        // Keep CPU/APU half-cycle relationship: a first PUT means the full
        // APU has traversed the preceding GET phase relative to our ordinary
        // initial GET path, not merely flipping DMA's bus-parity flag.
        if (!laboratoryColdPhase.getFirst) {
            apu.clock();
            apu.clockFrameIrqPulse();
            apu.clockDmcOutput();
            apu.clockDmcLoadDma(false);
        }
    }
#endif

    // Ensure the CPU is reset as part of a whole-machine reset so the
    // reset vector ($FFFC/$FFFD) is fetched from the cartridge.
    if (cpu) {
        if (hardReset && cartridge && cartridge->mapperId()==561u)
            cartridge->installBungCpuTrainer(ram.data(),ram.size());
        cpu->reset(hardReset);
        // The copier BIOS jumps to the trainer at hard boot, not the game vector.
        if (hardReset && cartridge && (cartridge->trainerBootAddress() || cartridge->bungTrainerInit())) {
            if (cartridge->mapperId() == 17u) {
                cpu->PC = cartridge->trainerBootAddress();
            } else if (cartridge->bungTrainerInit() || cartridge->isFfeMagicCard4m() || cartridge->mapperId() == 6u || cartridge->mapperId() == 8u) {
                // Magic Card firmware calls trainer+3 and then reads the reset
                // vector. All latch modes can be changed by the trainer, so
                // the vector must be read AFTER RTS, not before the call.
                // $5FF0 is a firmware-free return boundary (not BIOS timing).
                ram[0x100u | cpu->SP--] = 0x5F;
                ram[0x100u | cpu->SP--] = 0xEF;
                cpu->PC = cartridge->bungTrainerInit() ? cartridge->bungTrainerInit() : uint16_t(cartridge->trainerBootAddress()+3u);
                ffe4mTrainerPending=true;
            }
        }
        cpuCyclesRemaining = 0;
    }
}

void Bus::advanceCpuBusPhase() {
    apu.clockCpuBusAccess(cpuBusGetCycle);
    cpuBusGetCycle = !cpuBusGetCycle;
}

uint8_t Bus::dmaFetch(uint16_t addr, uint16_t haltedAddress) {
    const uint8_t savedInternalBus = cpuInternalBus;
    const uint16_t savedAddressBus = cpuAddressBus;
    const bool pinsDriven = addr < 0x4000 || addr >= 0x8000;
    uint8_t externalValue = cpuOpenBus;

    if (addr < 0x4000 || addr >= 0x4020) {
        externalValue = cpuRead(addr, false);
    } else {
        advanceCpuBusPhase();
        lastControllerRead = false;
    }

    cpuInternalBus = savedInternalBus;
    cpuAddressBus = savedAddressBus;
    uint8_t value = externalValue;

    if (haltedAddress >= 0x4000 && haltedAddress <= 0x401F) {
        const uint16_t internalAddr = uint16_t(0x4000 | (addr & 0x001F));
        if (internalAddr == 0x4015) {
            value = uint8_t((apu.cpuRead(0x4015, false) & 0xDF) | (externalValue & 0x20));
            cpuOpenBus = externalValue;
            dmaPreviousReadAddress = internalAddr;
            return value;
        } else if (internalAddr == 0x4016 || internalAddr == 0x4017) {
            const uint8_t index = uint8_t(internalAddr & 1);
            const uint8_t controllerValue = controllerPortValue(index, value);

            // The controller CLK line stays low for a continuous run of reads
            // from the same port.  Every DMA-side read therefore postpones the
            // single pending shift; it must not let the two-cycle delay expire
            // in the middle of the DMC halt/dummy/sample sequence.  This also
            // makes a DMC sample-address conflict with $4016/$4017 count as the
            // immediately preceding read for the CPU access that resumes next.
            // RP2A07 does not clock the opposite joypad when the low
            // five DMA-address bits alias its port during a halted read.
            // Preserve the existing data-bus approximation: only the
            // documented controller clock side effect is suppressed here.
            const bool palOppositePad = palTiming
                && (haltedAddress == 0x4016 || haltedAddress == 0x4017)
                && internalAddr != haltedAddress;
            if (!palOppositePad) {
                controllerShiftDelay[index] = 2;
                controllerStrobed = false;
            }

            if (!(dmaTransfer && pinsDriven)) {
                value = controllerValue;
            }
            dmaPreviousReadAddress = internalAddr;
            cpuOpenBus = value;
            return value;
        }
    }

    cpuOpenBus = value;
    dmaPreviousReadAddress = addr;
    return value;
}

void Bus::clockDmaCycle(uint16_t haltedAddress) {
    CN_TRACE("DMA_CYCLE", haltedAddress, cpuBusGetCycle, dmaTransfer, dmcDmaTransfer, dmaAddr, dmaPage);
    if (dmaFirstCycle && dmaTransfer) {
        dmaFirstCycle = false;
        if (cpuBusGetCycle) {
            dmaHalt = true;
        }
    }

    if (!cpuBusGetCycle) {
        // PUT cycle: OAM owns the bus. DMC burns a dummy read when OAM is idle.
        if (dmaTransfer && !dmaHalt) {
            if (dmaAligned) {
                advanceCpuBusPhase();
                ppu.dmaWriteOam(dmaData);
                cpuOpenBus = dmaData;
                dmaAddr++;
                if (dmaAddr == 0x00) {
                    dmaTransfer = false;
                    dmaAligned = false;
                }
            } else {
                dmaFetch(haltedAddress, haltedAddress);
            }
        } else if (dmcDmaTransfer || dmaTransfer) {
            dmaFetch(haltedAddress, haltedAddress);
        }
    } else {
        // GET cycle: DMC has priority over OAM.
        if (dmcDmaTransfer && !dmcDmaHalt) {
            const uint8_t sample = dmaFetch(apu.dmcDmaAddress(), haltedAddress);
            apu.completeDmcDma(sample);
            dmcDmaTransfer = false;
            dmcDmaAbort = false;
            dmcDmaCooldown = 2;
            dmaAligned = false;
            dmcDmaHaltedLastRead = true;
        } else if (dmaTransfer && !dmaHalt) {
            dmaData = dmaFetch(uint16_t(uint16_t(dmaPage) << 8) | dmaAddr, haltedAddress);
            dmaAligned = true;
        } else if (dmcDmaTransfer || dmaTransfer) {
            dmaFetch(haltedAddress, haltedAddress);
        }

        dmcDmaHalt = false;
        dmaHalt = false;
    }

    if (dmcDmaAbort) {
        dmcDmaAbort = false;
        if (!apu.hasDmcDmaRequest()) {
            dmcDmaTransfer = false;
            dmcDmaHalt = false;
        }
    }
}

#ifdef CIPHERNES_LAB_NTSC_CLOCK
void Bus::laboratoryStageCtrlWrite(uint64_t upcomingCycle){
    if(!laboratoryClockActive||!cpu||dmaTransfer||dmaHalt||dmcDmaTransfer||dmcDmaHalt||
        apu.hasDmcDmaRequest()||apu.isDmcDmaBusActive()||(apu.cpuRead(0x4015,true)&0x10u))return;
    uint16_t address=0;bool write=false;uint8_t value=0;
    if(cpu->upcomingBusAccess(address,write)&&write&&((address&0xe007u)==0x2000u||(address&0xe007u)==0x2001u||(address&0xe007u)==0x2003u||((address&0xe007u)==0x2006u&&ppu.laboratoryAddrHighNext()))&&
        cpu->laboratoryUpcomingStoreByte(value)){
        if(laboratoryCtrlWritePending)laboratoryClockFault=true;
        laboratoryCtrlWritePending=true;laboratoryCtrlWriteAddress=address;laboratoryCtrlWriteValue=value;
        if((address&7u)==3u)ppu.laboratoryStageOamRowWrite(upcomingCycle,cpuOpenBus,value);
        else if((address&7u)==1u)ppu.laboratoryStageMaskWrite(upcomingCycle,value);
        else if((address&7u)==6u)ppu.laboratoryStageAddrHighWrite(upcomingCycle,cpuOpenBus,value);
        else ppu.laboratoryStageCtrlWrite(upcomingCycle,cpuOpenBus,value);
    }
}
void Bus::laboratoryStageOamRead(){
    if(!laboratoryClockActive||!cpu||dmaTransfer||dmaHalt||dmcDmaTransfer||dmcDmaHalt||
       apu.hasDmcDmaRequest()||apu.isDmcDmaBusActive()||(apu.cpuRead(0x4015,true)&0x10u))return;
    uint16_t address=0;bool write=false;
    if(cpu->upcomingBusAccess(address,write)&&!write&&(address&0xe007u)==0x2004u){
        if(laboratoryPpuOamReadPending)laboratoryClockFault=true;
        laboratoryPpuOamReadPending=true;laboratoryPpuOamAddress=address;
        laboratoryPpuOamByte=ppu.cpuRead(0x2004,false);
    }
}
void Bus::laboratoryStageDataSelect(){
    if(!laboratoryClockActive||!cpu||dmaTransfer||dmaHalt||dmcDmaTransfer||dmcDmaHalt||
       apu.hasDmcDmaRequest()||apu.isDmcDmaBusActive()||(apu.cpuRead(0x4015,true)&0x10u))return;
    uint16_t address=0;bool write=false;
    if(cpu->upcomingBusAccess(address,write)&&(address&0xE007u)==0x2007u){
        if(laboratoryPpuDataSelectPending)laboratoryClockFault=true;
        laboratoryPpuDataSelectPending=true;laboratoryPpuDataAddress=address;laboratoryPpuDataWrite=write;
        ppu.laboratorySelectData(systemClockCounter/3,write);
    }
}
void Bus::laboratoryConfirmDataSelect(uint16_t address,bool write){
    if(!laboratoryClockActive)return;
    const uint64_t c=systemClockCounter/3;
    if(laboratoryPpuDataSelectPending){
        if(address!=laboratoryPpuDataAddress||write!=laboratoryPpuDataWrite||!ppu.laboratoryDataSelectionMatches(c,write))laboratoryClockFault=true;
        laboratoryPpuDataSelectPending=false;
    }else ppu.laboratorySelectData(c,write); // real DMA/dummy access, late if not pre-qualified
}
#endif
void Bus::clock() {
#ifdef CIPHERNES_DIAGNOSTIC_TRACE
    if (ciphernes_trace::active) {
        ciphernes_trace::tick = systemClockCounter;
        ciphernes_trace::scanline = ppu.currentScanline();
        ciphernes_trace::dot = ppu.currentCycle();
    }
#endif
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if(laboratoryClockActive){
        ppu.laboratorySetCpuDotIndex(systemClockCounter/3,cpuClockDivider);
        if(cpuClockDivider==0&&!laboratoryCtrlWritePending)laboratoryStageCtrlWrite(systemClockCounter/3);
    }
    if(laboratoryClockActive&&cpuClockDivider==0&&laboratoryColdPhase.moment().selectBeforeFirstDot())
        laboratoryStageDataSelect();
    // With the physical cold countdown, the CPU-visible OAMDATA byte
    // comes from the actual completed dot at CPU sampling, not an early
    // generic PPUSTATUS latch. The PPU's independent delayed-release
    // follow remains active through the actual OAMDATA register read.
#endif
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    // A noncoincident divider starts with the first PPU completion beyond
    // the first nominal slot of the CPU's cold-start period. Preserve the
    // measured initial release lead and all M2/APU events. Only this first
    // physical PPU event differs; steady divider cadence remains 3:1.
    const bool laboratoryInitialPpuSlotEmpty = laboratoryClockActive &&
        systemClockCounter == 0 && cpuClockDivider == 0 &&
        laboratoryColdPhase.alignment != 0;
    if (!laboratoryInitialPpuSlotEmpty) {
#endif
    // PPU always ticks
    if (zappers[0].connected || zappers[1].connected) {
        const int x = ppu.currentCycle() - 1 - PPU2C02::VideoOutputDelay, y = ppu.currentScanline();
        ppu.clock();
        if (x >= 0 && x < 256 && y >= 0 && y < 240) {
            const uint32_t pixel = ppu.getFrame()[y*256+x];
            for (auto& gun : zappers) gun.observe(x, y, pixel, systemClockCounter);
        }
    } else ppu.clock();
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    }
    if(laboratoryClockActive&&cpuClockDivider==0&&!laboratoryColdPhase.moment().selectBeforeFirstDot())
        laboratoryStageDataSelect();
#endif
    // Nominal home NTSC M2 is active 15 half-master clocks, starting one
    // half-master after the sampled PPU dot. At the next dot the old bank
    // still supplies PPU data; the M2-falling strobe precedes the following
    // dot's memory fetch. Preserve the CPU's registered data and address.
    if (pendingBoardWrite) {
        pendingBoardWrite = false;
        if (cartridge) cartridge->cpuWrite(pendingBoardAddress, pendingBoardData);
    }
    // RAMBO-1 samples PPU A12 on M2's falling edge, after the actual CPU
    // access and one following dot in this established NTSC timing model.
    // Leave other cycle-clocked mappers on their existing callback.
    const bool ramboM2 = cartridgeUsesCpuClock && (cartridge->mapperId()==64 || cartridge->mapperId()==158);
    if (ramboM2 && (!palTiming ? cpuClockDivider==1 : cpuClockDivider>=5 && cpuClockDivider<10))
        cartridge->cpuClockEx(systemClockCounter,cpuAddressBus,false,dmaTransfer||dmcDmaTransfer);
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    if (!laboratoryInitialPpuSlotEmpty)
#endif
    if (cartridgeUsesPpuClock) {
        cartridge->ppuClock(ppu.currentScanline(), ppu.currentCycle(), systemClockCounter);
    }

#ifdef CIPHERNES_LAB_NTSC_CLOCK
    // PPUSTATUS is selected and its read latch captures before the CPU samples
    // the byte at its later M2 edge. Keep CPU/APU/DMA on the normal CPU event;
    // stage only the PPU-side latch and its actual read side effects. This
    // first laboratory path deliberately refuses any speculative DMA read.
    if (laboratoryClockActive && cpu &&
        cpuClockDivider==laboratoryColdPhase.moment().ppuReadLatchDotIndex() &&
        cpuClockDivider!=laboratoryColdPhase.moment().cpuSampleDotIndex() &&
        !dmaTransfer && !dmaHalt && !dmcDmaTransfer && !dmcDmaHalt &&
        !apu.hasDmcDmaRequest() && !apu.isDmcDmaBusActive() && !(apu.cpuRead(0x4015,true)&0x10u)) {
        uint16_t address=0;bool write=false;
        if (cpu->upcomingBusAccess(address,write) && !write && (address&0xE007u)==0x2002u) {
            if(laboratoryPpuStatusReadPending)laboratoryClockFault=true;
            laboratoryPpuStatusReadPending=true;laboratoryPpuStatusAddress=address;
            laboratoryPpuStatusByte=ppu.cpuRead(0x2002,false);
            if (ppu.currentScanline()==ppu.vblankStartLine() && ppu.currentCycle()>=2 && ppu.currentCycle()<=4) {
                nmiPending=false;ppuCtrlNmiDelay=0;cpu->cancelPendingNmi();
            }
        }
    }
#endif
    // Edge-latch NMI requests from PPU (raised at vblank start when enabled)
    bool nmiLatchedThisMasterClock = false;
    if (ppu.nmi) {
        if(nsfMemory&&nsfMemory->vectors())ppu.nmi=false;
        else {
        nmiPending = true;
        nmiLatchedThisMasterClock = true;
        CN_TRACE("NMI_EDGE", cpu ? cpu->PC : 0);
        ppu.nmi = false;
        }
    }

    // CPU ticks every 3 PPU cycles.  Use an explicit divider instead of
    // systemClockCounter % 3 because this runs millions of times per second.
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    const bool cpuClockNow = laboratoryClockActive
        ? cpuClockDivider == laboratoryColdPhase.moment().cpuSampleDotIndex()
        : (palTiming ? cpuClockDivider < 5 : cpuClockDivider == 0);
    if (cpuClockNow) {
#else
    if (palTiming ? cpuClockDivider < 5 : cpuClockDivider == 0) {
#endif
        // Preserve this cycle's M2 phase for controller strobe processing,
        // which must observe writes made by the bus operation below.
        const bool cycleWasGet = cpuBusGetCycle;
        const bool dmcRequestBeforeApu = apu.hasDmcDmaRequest();

        if(nsfMemory && nsfMemory->expansionMask) nsfMemory->expansion.tick();
        if(nsfMemory && nsfMemory->irqFeatures())nsfMemory->tickTimer();
        apu.clock();
        // The verified timing model clocks the DMC output unit after the current CPU gate. If
        // CipherNES raises a reload request in its pre-gate APU step on a GET
        // cycle, leave it pending until the following PUT cycle. Requests
        // already pending before this step (including load DMA) are eligible.
        const bool dmcRequestAfterApu = apu.hasDmcDmaRequest();
        uint16_t haltedAddress = cpu ? cpu->PC : cpuAddressBus;
        bool upcomingCpuWrite = false;
        // The microcycle classifier is purely observational, but it is not
        // free. Ordinary CPU execution does not need the upcoming address or
        // direction at all. Decode it only when DMA arbitration or a mapper's
        // per-M2 callback can consume the result.
        const bool needUpcomingBusAccess = cartridgeUsesCpuClock
            || dmaTransfer || dmcDmaTransfer || dmcRequestAfterApu;
        if (cpu && needUpcomingBusAccess) {
            cpu->upcomingBusAccess(haltedAddress, upcomingCpuWrite);
        }
        const bool deferNewGetPhaseDmcRequest =
            cycleWasGet && !upcomingCpuWrite
            && !dmcRequestBeforeApu && dmcRequestAfterApu;

        // Mappers that use cycle IRQs need to see every CPU cycle (M2), even during DMA stalls.
        if (cartridgeUsesCpuClock && !ramboM2) {
            cartridge->cpuClockEx(systemClockCounter, cpuAddressBus, upcomingCpuWrite, dmaTransfer || dmcDmaTransfer || dmaHalt || dmcDmaHalt);
        }

        if (cycleWasGet && dmcDmaCooldown > 0) {
            if (apu.isDmcBoundaryFetchRequest()) {
                apu.rejectDmcBoundaryFetchForCooldown();
            }
            dmcDmaCooldown = uint8_t(dmcDmaCooldown >= 2 ? dmcDmaCooldown - 2 : 0);
        }

        // The verified timing model gates every pending DMC DMA cycle with the delayed $4015
        // enable state. A request copied into the bus arbiter must stop once
        // that delayed disable becomes effective.
        if (dmcDmaTransfer && !apu.isDmcDmaBusActive()
            && !apu.hasDmcDmaRequest()) {
            dmcDmaTransfer = false;
            dmcDmaHalt = false;
            dmcDmaAbort = false;
        }

        if (!dmcDmaTransfer
            && (dmcDmaCooldown == 0 || !apu.isDmcBoundaryFetchRequest())
            && apu.hasDmcDmaRequest() && !deferNewGetPhaseDmcRequest) {
            dmcDmaTransfer = true;
            dmcDmaHalt = true;
            dmcDmaAbort = false;
        }

        // CPU state has not changed since the combined address/direction
        // classification above. Reuse both results for DMA arbitration.
        // Reuse it instead of re-running the full microcycle classifier.
        const bool cpuReadCycle = !cpu || !upcomingCpuWrite;
        // Model the documented 2A07 read-conflict protection by waiting for
        // the next instruction boundary before halting for DMC. The exact
        // electrical address during PAL DMA dummy cycles remains unverified.
        // Once halted, complete the entire DMA; an ongoing OAM DMA already
        // owns the CPU bus and may be interrupted by DMC as usual.
        const bool dmcCanHalt = !palTiming || !cpu || cpu->complete() || dmaTransfer;
        const bool dmcBusActive = dmcDmaTransfer && apu.isDmcDmaBusActive() && dmcCanHalt;

        bool dmcDmaCycleRan = false;
        if (cpuReadCycle && (dmcBusActive || dmaTransfer)) {
            dmcDmaCycleRan = dmcBusActive;
            if (cpu) cpu->notifyDmaCycle();
            clockDmaCycle(haltedAddress);
        } else if (cpu) {
            // Cycle-accurate CPU ticking: one CPU clock every 3 PPU clocks.
            // Latch NMI requests and let the CPU service them between instructions.
            if (nmiPending && !nmiLatchedThisMasterClock) {
                CN_TRACE("NMI_REQUEST", cpu->PC);
                cpu->nmi();
                nmiPending = false;
            }

            // APU IRQ is level-sensitive
            if (apu.irq || (nsfMemory && nsfMemory->timerIrq)) {
                CN_TRACE("IRQ_APU_REQUEST", cpu->PC);
                cpu->irq();
            }
            // Cartridge IRQ (e.g., MMC3) is also level-sensitive
            if ((cartridgeCanAssertIrq && cartridge->irqState()) ||
                (vsDualLink && vsDualLink->irqAsserted(vsDualSide))) {
                CN_TRACE("IRQ_CART_REQUEST", cpu->PC);
                cpu->irq();
            }
            ppuCtrlNmiWritesThisCpuClock = 0;
            if (ffe4mTrainerPending && cpu->complete() && cpu->PC == 0x5FF0u && cpu->SP == 0xFDu) {
                // Firmware-free initialization boundary (not full BIOS timing).
                const uint8_t lo = cpuRead(0xFFFCu, true);
                const uint8_t hi = cpuRead(0xFFFDu, true);
                cpu->PC = uint16_t(lo | (uint16_t(hi) << 8));
                ffe4mTrainerPending=false;
            }
            // Direct untimed diagnostic Bus::cpuWrite calls represent a whole
            // access; only the clock-driven CPU has a live M2 aperture.
            boardWriteClockWindow = true;
            cpu->clock();
            boardWriteClockWindow = false;
            if (ppuCtrlNmiDelay > 0) {
                ppuCtrlNmiDelay--;
                if (ppuCtrlNmiDelay == 0) {
                    nmiPending = true;
                }
            }
        }

#ifdef CIPHERNES_LAB_NTSC_CLOCK
        if(laboratoryClockActive && (laboratoryPpuDataSelectPending||ppu.laboratoryAccessFaulted())){
            laboratoryClockFault=true;laboratoryPpuDataSelectPending=false;
        }
        if(laboratoryClockActive&&laboratoryCtrlWritePending){
            laboratoryClockFault=true;laboratoryCtrlWritePending=false;
        }
        if(laboratoryClockActive && laboratoryPpuOamReadPending){
            laboratoryClockFault=true;laboratoryPpuOamReadPending=false;
        }
        if(laboratoryClockActive && laboratoryPpuStatusReadPending){
            // A later DMA or bus-address discrepancy invalidates this trial;
            // never silently consume a speculative PPU side effect.
            laboratoryClockFault=true;laboratoryPpuStatusReadPending=false;
        }
#endif
        if (apu.finishDmcImplicitAbortCycle(dmcDmaCycleRan)) {
            dmcDmaTransfer = false;
            dmcDmaHalt = false;
            dmcDmaAbort = false;
        }

        apu.clockFrameIrqPulse();
        apu.clockDmcOutput();

        // Initial DMC sample loading starts after two APU PUT phases.
        apu.clockDmcLoadDma(!cycleWasGet);

        // Controller strobing observes writes from this bus cycle.
        if (controllerStrobe) {
            if (!hasVaus(0) && !extendedInputs.highClock(0)) controllerShiftDelay[0] = 0;
            if (!hasVaus(1) && !extendedInputs.highClock(1)) controllerShiftDelay[1] = 0;
            if (cycleWasGet && !controllerStrobed) {
                controllerStrobed = true;
                controllerState[0] = controller[0];
                controllerState[1] = controllerHardware.model==ciphernes_controller::Hvc001
                    ? uint8_t(controller[1]&0xcfu):controller[1];
                if(controllerHardware.fourScore)for(unsigned p=0;p<2;++p)
                    controllerHardware.latch(p,controller[p]);
            }
        } else controllerStrobed = false;
        for (uint8_t i=0;i<2;i++) {
            if (controllerShiftDelay[i] && --controllerShiftDelay[i]==0) {
                if (!controllerStrobe) {
                    if(controllerHardware.fourScore)controllerHardware.advance(i);
                    controllerState[i]<<=1;
                    if (genieMenu || !cartridge || !cartridge->usesVsZapper()) controllerState[i]|=1;
                    powerPads[i].advance();
                }
                vaus[i].advance();
                if ((i==1&&extendedInputs.chainMode!=2)||(i==0&&extendedInputs.chainMode==2)) vaus[2].advance();
                if(extendedInputs.active()&&!genieMenu)extendedInputs.advance(i);
            }
        }
        for (auto& paddle : vaus) if (paddle.busy) paddle.clock(palTiming);
        if(extendedInputs.active()&&!genieMenu)extendedInputs.tick(palTiming);
        if(familyKeyboard.connected && familyTape.mode) familyTape.tick(timingRegion());
#ifdef CIPHERNES_LAB_NTSC_CLOCK
        // CPU microstate has just advanced at the real sample; the next
        // cycle's decoded stable plain store is already known before its
        // M2 select, which can precede the next PPU leading boundary.
        if(laboratoryClockActive&&!laboratoryClockFault)
            laboratoryStageCtrlWrite(systemClockCounter/3+1);
#endif

    }

    if (palTiming) {
        cpuClockDivider += 5;
        if (cpuClockDivider >= 16) cpuClockDivider -= 16;
    } else {
        cpuClockDivider++;
        if (cpuClockDivider >= 3) cpuClockDivider = 0;
    }

    systemClockCounter++;
}

uint8_t Bus::cpuRead(uint16_t addr, bool readOnly) {
    if (!readOnly) {
        cpuAddressBus = addr;
        dmcDmaHaltedLastRead = false;
        advanceCpuBusPhase();
    }

    uint8_t data = 0x00;
    auto finishRead = [&](uint8_t v, bool controllerRead = false, uint8_t controllerIndex = 0,
                          bool updateInternalBus = true) -> uint8_t {
        if (!readOnly) {
            CN_TRACE("CPU_READ", addr, v, cpu ? cpu->PC : 0, ppu.currentScanline(), ppu.currentCycle());
            lastControllerRead = controllerRead;
            lastControllerReadIndex = controllerIndex;
            if (updateInternalBus) cpuInternalBus = v;
        }
        return v;
    };

    if (nsfMemory && (addr >= 0x4020 || (nsfMemory->irqFeatures()&&addr>=0x401b&&addr<=0x401d))) { data=nsfMemory->read(addr,cpuOpenBus,readOnly); if(!readOnly) cpuOpenBus=data; return finishRead(data); }
    if (genieMenu && addr >= 0x8000) {
        data = addr >= 0xc000 ? genieFirmware[addr & 0x0fff] : cpuOpenBus;
        if (!readOnly) cpuOpenBus=data;
        return finishRead(data);
    }
    // The motherboard latch is independent of cartridge decoding. Reads
    // clock in the previous open-bus bit, and debugger peeks never clock it.
    if (!readOnly && VsDualLink::coinAddress(addr)) {
        if (vsDualLink) vsDualLink->writeCoinLine(vsDualSide,cpuOpenBus);
        else if (!genieMenu && cartridge && (cartridge->isVsUniSystem() || cartridge->usesVsZapper()))
            vsUniCoinOutput=(cpuOpenBus&1u)!=0;
    }
    if (vsDualLink && addr >= 0x6000u && addr < 0x8000u) {
        data=vsDualLink->readRam(vsDualSide,addr,cpuOpenBus);
        if (!readOnly) cpuOpenBus=data;
        return finishRead(data);
    }
    // Cartridge address space (Mapper decides if it handles this address)
    if (cartridge && !(addr <= 0x1FFF && cartridgeRamReadPassive) && cartridge->cpuRead(addr, data, readOnly, cpuOpenBus)) {
        // Apply patches on PRG-ROM space reads
        if (hasPatches && addr >= 0x8000) {
            const uint16_t idx = (uint16_t)(addr - 0x8000);
            const uint8_t flags = patchFlags[idx];
            if (flags & 0x01) {
                if (!(flags & 0x02) || patchCompare[idx] == data) {
                    data = patchValue[idx];

                }
            }
        }
        // The temporary hardware layer compares against the value already
        // returned by the persistent Cheats menu layer, not the raw ROM.
        if (geniePatchCount && addr>=0x8000) {
            for (unsigned i=0;i<geniePatchCount;++i) {
                const auto& p=geniePatches[i];
                if (p.addr==addr && (!p.hasCompare || p.compare==data)) {data=p.value;break;}
            }
        }
        if (!readOnly) cpuOpenBus = data;
        return finishRead(data);
    }

    // 2KB internal RAM, mirrored across $0000-$1FFF
    if (addr <= 0x1FFF) {
        data = ram[addr & 0x07FF];
        if (!readOnly) cpuOpenBus = data;
        return finishRead(data);
    }

    // PPU registers $2000-$2007 mirrored up to $3FFF
    if (addr >= 0x2000 && addr <= 0x3FFF) {
        const uint16_t ppuRegister = addr & 0x2007;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
        if(laboratoryClockActive&&!readOnly&&ppuRegister==0x2007u)laboratoryConfirmDataSelect(addr,false);
        const bool stagedStatus = laboratoryClockActive && !readOnly && laboratoryPpuStatusReadPending
            && addr == laboratoryPpuStatusAddress;
        if (stagedStatus) {
            data=laboratoryPpuStatusByte;laboratoryPpuStatusReadPending=false;
        } else if(laboratoryClockActive&&!readOnly&&laboratoryPpuOamReadPending
            &&addr==laboratoryPpuOamAddress){
            data=laboratoryPpuOamByte;laboratoryPpuOamReadPending=false;
        } else
#endif
        data = ppu.cpuRead(ppuRegister, readOnly);
        if (!readOnly) {
            if (addr == 0x2002 && cartridge) cartridge->observeInternalCpuRead(addr, data);
            cpuOpenBus = data;
            // Reads at PPU dots 2-4 are the documented vblank/NMI suppression
            // window. Dot 4 can cancel an edge already sampled for the CPU's
            // next instruction, but not one whose interrupt entry has begun.
            if (ppuRegister == 0x2002
#ifdef CIPHERNES_LAB_NTSC_CLOCK
                && !stagedStatus
#endif
                && ppu.currentScanline() == ppu.vblankStartLine()
                && ppu.currentCycle() >= 2 && ppu.currentCycle() <= 4) {
                nmiPending = false;
                ppuCtrlNmiDelay = 0;
                if (cpu) cpu->cancelPendingNmi();
            }
        }
        return finishRead(data);
    }

    // APU and I/O
    if (addr >= 0x4000 && addr <= 0x4017) {
        // APU registers + a few I/O registers are in this range.
        // Let APU handle the registers it owns. Controllers are handled below.
        if (addr == 0x4015) {
            data = uint8_t((apu.cpuRead(addr, readOnly) & 0xDF) | (cpuInternalBus & 0x20));
            return finishRead(data, false, 0, false);
        }
        if (addr != 0x4016 && addr != 0x4017) {
#ifdef CIPHERNES_DEBUG_DMC_SYNC
            static int apuOpenReadLogCount = 0;
            if (!readOnly && addr == 0x4000 && ram[0x0010] >= 0x12 && apuOpenReadLogCount < 400) {
                std::fprintf(stderr, "READ4000 val=%02X delay=%u transfer=%d req=%d err=%02X pc=%04X cyc=%llu get=%d\n",
                             cpuOpenBus, dmcDmaHalt ? 1u : 0u, dmcDmaTransfer ? 1 : 0,
                             apu.hasDmcDmaRequest() ? 1 : 0, ram[0x0010], cpu ? cpu->PC : 0,
                             (unsigned long long)systemClockCounter, cpuBusGetCycle ? 1 : 0);
                apuOpenReadLogCount++;
            }
#endif
            return finishRead(cpuOpenBus);
        }
    }

    if (addr == 0x4016 || addr == 0x4017) {
        if (movieObserve && !readOnly) ++moviePollCount;
        if (vsDualLink && !readOnly) vsDualLink->controllerRead(vsDualSide,addr&1u);
        // NES controller reads:
        //  - While strobe is high, reads return the current state of the A button (no shifting)
        //  - While strobe is low, reads shift out latched button states in the order A,B,Select,Start,Up,Down,Left,Right
        const uint8_t idx = uint8_t(addr & 0x0001);

        if (controllerStrobe) {
            // Continuously reflect current A button (bit 7 in our MSB-first packing)
            data = controllerPortValue(idx, cpuOpenBus);
            if (!readOnly) {
                cpuOpenBus = data;
                if (hasVaus(idx)||extendedInputs.highClock(idx)) controllerShiftDelay[idx]=2;
            }
            return finishRead(data, true, idx);
        }

        data = controllerPortValue(idx, cpuOpenBus);
        if (!readOnly) {
            controllerShiftDelay[idx] = 2;
        }
        if (!readOnly) cpuOpenBus = data;
        return finishRead(data, true, idx);
    }

    return finishRead(cpuOpenBus);
}

void Bus::cpuWrite(uint16_t addr, uint8_t data) {
    CN_TRACE("CPU_WRITE", addr, data, cpu ? cpu->PC : 0,
             ppu.currentScanline(), ppu.currentCycle());
    if (apu.cancelDmcImplicitAbortOnWrite(dmcDmaHalt)) {
        dmcDmaTransfer = false;
        dmcDmaHalt = false;
        dmcDmaAbort = false;
    }
    cpuAddressBus = addr;
    apu.clockCpuBusAccess(cpuBusGetCycle);
    cpuBusGetCycle = !cpuBusGetCycle;
    cpuOpenBus = data;
    cpuInternalBus = data;
    lastControllerRead = false;
    if (addr == 0x4016) {
        if (vsDualLink) vsDualLink->write4016(vsDualSide,data);
        // Latch on the falling strobe. Existing serialized controllerState
        // stores the report MSB-first (inverse bit order of the cabinet byte).
        if (!genieMenu && cartridge && cartridge->usesVsZapper() && controllerStrobe && !(data&1u)) {
            const auto& gun = zappers[0];
            controllerState[0] = uint8_t(0x08u | (gun.connected && gun.x>=0 && systemClockCounter<gun.lightUntil ? 2u : 0u)
                | (gun.connected && gun.trigger ? 1u : 0u));
            controllerState[1] = 0;
        }
        familyKeyboard.write(data);
        if(familyKeyboard.connected) familyTape.output=(data&1)!=0;
        familyTrainer.write(data);
        for(auto& pad:powerPads) pad.write((data&1)!=0 || controllerStrobe);
        for (auto& paddle : vaus) paddle.write((data&1)!=0,palTiming);
        if(extendedInputs.active()&&!genieMenu)extendedInputs.writePort(data,palTiming);
    }
    if (nsfMemory && (addr >= 0x4020 || (nsfMemory->irqFeatures()&&addr>=0x401b&&addr<=0x401d))) { nsfMemory->recordWrite(systemClockCounter,addr,data); nsfMemory->write(addr,data); dmcDmaHaltedLastRead=false; return; }
    if (genieMenu && addr>=0x8000) { genieWrite(addr,data); dmcDmaHaltedLastRead=false; return; }
    if (VsDualLink::coinAddress(addr)) {
        if (vsDualLink) vsDualLink->writeCoinLine(vsDualSide,data);
        else if (!genieMenu && cartridge && (cartridge->isVsUniSystem() || cartridge->usesVsZapper()))
            vsUniCoinOutput=(data&1u)!=0;
    }
    if (vsDualLink && addr >= 0x6000u && addr < 0x8000u) {
        vsDualLink->writeRam(vsDualSide,addr,data);
        dmcDmaHaltedLastRead=false;
        return;
    }
    // MMC1 clocks serial data and the discrete Color Dreams register latches
    // the ROMSEL rising edge at the end of M2. Other console timings/boards
    // remain on their former access path until characterized separately.
    if (boardWriteClockWindow && addr >= 0x8000 && cartridge && !palTiming && !dendyTiming &&
        !cartridge->isVsUniSystem() && !cartridge->usesVsZapper() &&
        (cartridge->mapperId() == 1 || cartridge->mapperId() == 11)) {
        pendingBoardWrite = true;
        pendingBoardAddress = addr;
        pendingBoardData = data;
        dmcDmaHaltedLastRead = false;
        return;
    }
    // Cartridge address space
    if (cartridge && cartridge->cpuWrite(addr, data)) {
        CN_TRACE("CART_WRITE_ACCEPTED",addr,cartridge->mapperId());
        // Vs. System mapper 99 observes the $4016 write for CHR banking.
        // The controller strobe still receives the very same bus write.
        if (addr == 0x4016) {
            controllerStrobe = (data & 0x01) != 0;
            if (!controllerStrobe) controllerStrobed = false;
        }
        dmcDmaHaltedLastRead = false;
        return;
    }

    // 2KB internal RAM, mirrored across $0000-$1FFF
    if (addr <= 0x1FFF) {
        uint16_t a = addr & 0x07FF;
        ram[a] = data;
#ifdef CIPHERNES_DEBUG_ABORT_TABLES
        if ((a == 0x0478 || a == 0x0479) && data != 0) {
            std::fprintf(stderr, "RESULT %04X=%02X\n", a, data);
            for (uint16_t base : {uint16_t(0x0050), uint16_t(0x0500), uint16_t(0x0520), uint16_t(0x0540)}) {
                std::fprintf(stderr, "%04X:", base);
                for (uint16_t i = 0; i < 16; i++) {
                    std::fprintf(stderr, " %02X", ram[base + i]);
                }
                std::fprintf(stderr, "\n");
            }
        }
#endif
        dmcDmaHaltedLastRead = false;
        return;
    }

    // PPU registers $2000-$2007 mirrored up to $3FFF
    if (addr >= 0x2000 && addr <= 0x3FFF) {
        const bool ppuCtrlWrite = (addr & 0x2007) == 0x2000;
        const uint8_t ppuCtrlWriteIndex = ppuCtrlNmiWritesThisCpuClock;
        if (ppuCtrlWrite) {
            ppuCtrlNmiWritesThisCpuClock++;
        }
#ifdef CIPHERNES_LAB_NTSC_CLOCK
        if(laboratoryClockActive&&laboratoryCtrlWritePending){
            if(addr!=laboratoryCtrlWriteAddress||data!=laboratoryCtrlWriteValue)laboratoryClockFault=true;
            laboratoryCtrlWritePending=false;
        }
        if(laboratoryClockActive&&(addr&0x2007u)==0x2007u)laboratoryConfirmDataSelect(addr,true);
#endif
        ppu.cpuWrite(addr & 0x2007, data);
        if (ppuCtrlWrite && (data & 0x80) == 0
            && ppu.currentScanline() == ppu.vblankStartLine()
            && ppu.currentCycle() >= 2 && ppu.currentCycle() <= 4) {
            nmiPending = false;
            ppuCtrlNmiDelay = 0;
            if (cpu) cpu->cancelPendingNmi();
        }
        if (ppuCtrlWrite && ppu.nmi) {
            ppu.nmi = false;
            if (ppuCtrlWriteIndex == 0) {
                ppuCtrlNmiDelay = 1;
            } else {
                ppuCtrlNmiDelay = 1;
            }
        }
        dmcDmaHaltedLastRead = false;
        return;
    }

    // OAMDMA ($4014)
    if (addr == 0x4014) {
        // Initiate DMA transfer from CPU page "data" into PPU OAM.
        dmaPage = data;
        dmaAddr = 0x00;
        dmaTransfer = true;
        dmaHalt = false;
        dmaAligned = false;
        dmaFirstCycle = true;
        dmcDmaHaltedLastRead = false;
        return;
    }

    // Controller strobe ($4016)
    if (addr == 0x4016) {
        controllerStrobe = (data & 0x01) != 0;
        if (!controllerStrobe) controllerStrobed = false;
        dmcDmaHaltedLastRead = false;
        return;
    }

    // APU registers
    if (addr >= 0x4000 && addr <= 0x4017) {
        // Note: $4014 (DMA) and $4016 (controller) already handled above.
        if (addr != 0x4014 && addr != 0x4016) {
#ifdef CIPHERNES_DEBUG_ABORT_TABLES
            if (addr == 0x4015 && cpu) {
                std::fprintf(stderr,
                             "BUS_%s x=%02X transfer=%d halt=%d get=%d cooldown=%u\n",
                             (data & 0x10) ? "ENABLE" : "DISABLE",
                             cpu->X, dmcDmaTransfer ? 1 : 0, dmcDmaHalt ? 1 : 0,
                             cpuBusGetCycle ? 1 : 0, dmcDmaCooldown);
            }
#endif
            if(nsfMemory)nsfMemory->recordWrite(systemClockCounter,addr,data);
            apu.cpuWrite(addr, data);
        }
        dmcDmaHaltedLastRead = false;
        return;
    }
    dmcDmaHaltedLastRead = false;
}

// ------------------------------
// Save-state support
// ------------------------------
void Bus::saveState(std::vector<uint8_t>& out,uint32_t stateVersion) const {
    using namespace ciphernes_state;
    write_bytes(out, ram.data(), ram.size());

    write_u8(out, controller[0]);
    write_u8(out, controller[1]);
    write_u8(out, controllerState[0]);
    write_u8(out, controllerState[1]);
    write_u8(out, controllerShiftDelay[0]);
    write_u8(out, controllerShiftDelay[1]);
    write_bool(out, controllerStrobe);

    write_u64(out, systemClockCounter);
    write_pod(out, cpuCyclesRemaining);
    write_bool(out, nmiPending);

    write_bool(out, dmaTransfer);
    write_bool(out, dmaHalt);
    write_u8(out, dmaPage);
    write_u8(out, dmaAddr);
    write_u8(out, dmaData);
    write_bool(out, dmcDmaHaltedLastRead);

    // PPU/APU/CPU
    ppu.saveState(out);
    apu.saveState(out);
    if (cpu) {
        cpu->saveState(out);
    } else {
        // placeholder
        write_u8(out, 0);
    }

    // Cartridge
    if (cartridge) {
        write_bool(out, true);
        cartridge->saveState(out);
    } else {
        write_bool(out, false);
    }

    // Patches
    write_u32(out, (uint32_t)patches.size());
    for (const auto& pa : patches) {
        write_u16(out, pa.addr);
        write_u8(out, pa.value);
        write_bool(out, pa.hasCompare);
        write_u8(out, pa.compare);
    }

    // State v6 compatibility: obsolete RAM-lock count (always zero).
    write_u32(out, 0u);

    // State v12 appends two frame-boundary timing latches after v11 payload.
    write_bool(out, cpuBusGetCycle);
    write_bool(out, ppu.pendingOddFrameSkip());
    write_bool(out, familyKeyboard.connected);
    write_u8(out, familyKeyboard.row);
    write_u8(out, familyKeyboard.output);
    write_bytes(out, familyKeyboard.keys.data(), familyKeyboard.keys.size());
    for (const auto& gun : zappers) {
        write_bool(out, gun.connected); write_bool(out, gun.trigger);
        write_u32(out, uint32_t(gun.x+1)); write_u32(out, uint32_t(gun.y+1));
        write_u64(out, gun.lightUntil);
    }
    ppu.saveVideoPipeline(out);
    for (const auto& paddle : vaus) paddle.save(out);
    for(const auto& pad:powerPads) pad.save(out);
    familyTrainer.save(out);
    familyTape.save(out);
    if (cartridge && (cartridge->bungTrainerInit() || cartridge->isFfeMagicCard4m() ||
        ((cartridge->mapperId() == 6u || cartridge->mapperId() == 8u) && cartridge->trainerBootAddress())))
        write_bool(out, ffe4mTrainerPending);
    // v27 only for a standalone arcade board; paired VDS1 already stores
    // the two motherboard latches and retains its old nested payload.
    if (!vsDualLink && cartridge && (cartridge->isVsUniSystem() || cartridge->usesVsZapper()))
        write_bool(out,vsUniCoinOutput);
    // v29 sparse trailer: a save between the two sampled PPU dots must
    // retain the pending value. Quiescent v28 bodies are byte-identical.
    if (pendingBoardWrite) {
        write_u8(out, 0xB2u);
        write_u16(out, pendingBoardAddress);
        write_u8(out, pendingBoardData);
    }
    if(stateVersion==31u) {
        // Version 31 independently preserves simultaneous pending digital
        // half-cycle state and a live physical-board analog history.
        write_u8(out,0xB3u);
        write_u8(out,uint8_t(pendingBoardWrite)|(uint8_t(ppu.hasPendingOamHalfCopy())<<1));
        apu.saveNes001Output(out);
    }
}

bool Bus::loadState(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion) {
    // A single-machine state cannot restore a shared motherboard.
    if (vsDualLink) return false;
    using namespace ciphernes_state;
    if (!read_bytes(p,end,ram.data(),ram.size())) return false;

    if (!read_u8(p,end,controller[0])) return false;
    if (!read_u8(p,end,controller[1])) return false;
    if (!read_u8(p,end,controllerState[0])) return false;
    if (!read_u8(p,end,controllerState[1])) return false;
    if (p < end) {
        if (!read_u8(p,end,controllerShiftDelay[0])) return false;
        if (!read_u8(p,end,controllerShiftDelay[1])) return false;
    } else {
        controllerShiftDelay[0] = 0;
        controllerShiftDelay[1] = 0;
    }
    if (!read_bool(p,end,controllerStrobe)) return false;

    if (!read_u64(p,end,systemClockCounter)) return false;
    cpuClockDivider = palTiming ? uint8_t((systemClockCounter % 16ULL) * 5ULL % 16ULL) : uint8_t(systemClockCounter % 3ULL);
    if (!read_pod(p,end,cpuCyclesRemaining)) return false;
    if (!read_bool(p,end,nmiPending)) return false;
    ppuCtrlNmiDelay = 0;
    ppuCtrlNmiWritesThisCpuClock = 0;

    if (!read_bool(p,end,dmaTransfer)) return false;
    if (!read_bool(p,end,dmaHalt)) return false;
    if (!read_u8(p,end,dmaPage)) return false;
    if (!read_u8(p,end,dmaAddr)) return false;
    if (!read_u8(p,end,dmaData)) return false;
    if (p < end) {
        if (!read_bool(p,end,dmcDmaHaltedLastRead)) return false;
    } else {
        dmcDmaHaltedLastRead = false;
    }
    dmaAligned = false;
    dmaFirstCycle = dmaTransfer;
    dmcDmaTransfer = false;
    dmcDmaHalt = false;
    dmcDmaAbort = false;
    dmcDmaCooldown = 0;
    dmaPreviousReadAddress = cpuAddressBus;

    if (!ppu.loadState(p,end)) return false;
    if (stateVersion!=31u && ppu.hasPendingOamHalfCopy() != (stateVersion >= 30u)) return false;
    // Restore presentation-only subcarrier phase from the existing clock.
    ppu.restoreCompositePhase(systemClockCounter);
    if (!apu.loadState(p,end)) return false;
    if (cpu) {
        if (!cpu->loadState(p,end)) return false;
    } else {
        uint8_t dummy=0; if(!read_u8(p,end,dummy)) return false;
    }

    bool hasCart=false; if(!read_bool(p,end,hasCart)) return false;
    if (hasCart) {
        if (!cartridge) return false;
        if (!cartridge->loadState(p,end,stateVersion)) return false;
    }

    uint32_t patchCount=0; if(!read_u32(p,end,patchCount)) return false;
    patches.clear();
    if (patchCount > size_t(end-p)/5u) return false;
    patches.reserve(patchCount);
    for (uint32_t i=0;i<patchCount;i++) {
        Patch pa;
        if(!read_u16(p,end,pa.addr)) return false;
        if(!read_u8(p,end,pa.value)) return false;
        if(!read_bool(p,end,pa.hasCompare)) return false;
        if(!read_u8(p,end,pa.compare)) return false;
        patches.push_back(pa);
    }
    rebuildPatchLookup();

    uint32_t lockCount=0; if(!read_u32(p,end,lockCount)) return false;
    // Read and discard historical RAM locks; they are not exposed by the 1.0 UI.
    if (lockCount > 2048u) return false;
    for (uint32_t i=0;i<lockCount;i++) {
        uint16_t ignoredAddr=0; uint8_t ignoredValue=0;
        if(!read_u16(p,end,ignoredAddr) || !read_u8(p,end,ignoredValue)) return false;
    }

    if (stateVersion >= 12u) {
        bool oddSkip = false;
        if (!read_bool(p,end,cpuBusGetCycle)) return false;
        if (!read_bool(p,end,oddSkip)) return false;
        ppu.restorePendingOddFrameSkip(oddSkip);
    } else {
        // Legacy format omitted both timing latches.
        cpuBusGetCycle = true;
        ppu.restorePendingOddFrameSkip(false);
    }

    if (stateVersion >= 14u) {
        if (!read_bool(p,end,familyKeyboard.connected) || !read_u8(p,end,familyKeyboard.row) ||
            !read_u8(p,end,familyKeyboard.output) ||
            !read_bytes(p,end,familyKeyboard.keys.data(),familyKeyboard.keys.size()) ||
            familyKeyboard.row >= 10u || familyKeyboard.output > 7u) return false;
    } else {
        familyKeyboard.attach(cartridge && cartridge->defaultsToFamilyKeyboard());
    }

    if (stateVersion >= 17u) {
        for (auto& gun : zappers) {
            uint32_t x=0, y=0;
            if (!read_bool(p,end,gun.connected) || !read_bool(p,end,gun.trigger) ||
                !read_u32(p,end,x) || !read_u32(p,end,y) || !read_u64(p,end,gun.lightUntil) ||
                x > 256 || y > 240 || ((x == 0) != (y == 0))) return false;
            gun.x = int(x)-1; gun.y = int(y)-1;
        }
    } else for (auto& gun : zappers) gun = Zapper();

    if (!ppu.loadVideoPipeline(p, end, stateVersion >= 18u)) return false;
    if (stateVersion>=20u) {
        for (auto& paddle : vaus) if (!paddle.load(p,end,palTiming)) return false;
        if ((vaus[0].connected && zappers[0].connected)||(vaus[1].connected && zappers[1].connected)||
            (vaus[2].connected && familyKeyboard.connected)) return false;
    } else vaus={};
    if(stateVersion>=21u) {
        for(auto& pad:powerPads) if(!pad.load(p,end)) return false;
        if(!familyTrainer.load(p,end)) return false;
        for(unsigned i=0;i<2;++i) if(powerPads[i].connected && (zappers[i].connected||vaus[i].connected||(i==1 && familyKeyboard.connected))) return false;
        if(familyTrainer.connected && (familyKeyboard.connected||vaus[2].connected||powerPads[1].connected||zappers[1].connected||vaus[1].connected)) return false;
    } else {powerPads={};familyTrainer={};}
    if(stateVersion>=22u){if(!familyTape.load(p,end,timingRegion()))return false;}else familyTape=FamilyBasicTape();
    ffe4mTrainerPending=false;
    if (cartridge && (cartridge->bungTrainerInit() || cartridge->isFfeMagicCard4m() ||
        (stateVersion >= 24u && (cartridge->mapperId() == 6u || cartridge->mapperId() == 8u) && cartridge->trainerBootAddress())) &&
        !read_bool(p,end,ffe4mTrainerPending)) return false;
    vsUniCoinOutput=false;
    if (stateVersion>=27u && cartridge && (cartridge->isVsUniSystem() || cartridge->usesVsZapper())) {
        uint8_t level=0; if(!read_u8(p,end,level)||level>1) return false;
        vsUniCoinOutput=level!=0;
    }
    boardWriteClockWindow = pendingBoardWrite = false;
    if (stateVersion == 29u || (stateVersion == 30u && p != end) ||
        (stateVersion == 31u && p!=end && *p==0xB2u)) {
        uint8_t tag=0;
        if (!cartridge || cartridge->isVsUniSystem() || cartridge->usesVsZapper() ||
            (cartridge->mapperId()!=1 && cartridge->mapperId()!=11) || palTiming || dendyTiming ||
            (stateVersion==31u?size_t(end-p)<4:size_t(end-p)!=4) || !read_u8(p,end,tag) || tag!=0xB2u ||
            !read_u16(p,end,pendingBoardAddress) || pendingBoardAddress<0x8000 ||
            !read_u8(p,end,pendingBoardData)) return false;
        pendingBoardWrite = true;
    }
    if(stateVersion==31u) {
        uint8_t tag=0,flags=0;
        const uint8_t expected=uint8_t(pendingBoardWrite)|(uint8_t(ppu.hasPendingOamHalfCopy())<<1);
        if(!read_u8(p,end,tag)||tag!=0xB3u||!read_u8(p,end,flags)||flags!=expected||
           !apu.loadNes001Output(p,end)||p!=end) return false;
    } else apu.migrateLegacyOutput();
    return true;
}
