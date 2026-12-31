#pragma once

#include <array>
#include <cstdint>
#ifdef CIPHERNES_LAB_NTSC_CLOCK
#include "ntsc_crystal_clock.h"
#endif
#include <memory>
#include <vector>
#include "Vt03Video.h"
#include "custom_palette.h"

class Cartridge;

// NES PPU (2C02) - cycle-accurate core
class PPU2C02 {
public:
    void setGenieMenu(bool enabled) { if (genieMenu != enabled) invalidatePresentation(); genieMenu=enabled; }
    void connectCartridge(const std::shared_ptr<Cartridge>& cart);

    // CPU register access ($2000-$2007)
    uint8_t cpuRead(uint16_t addr, bool readOnly = false);
    void cpuWrite(uint16_t addr, uint8_t data);
    void dmaWriteOam(uint8_t data);
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    void laboratoryConfigureTiming(const ciphernes_clock::ColdPhase& phase,bool active){
        laboratoryTimingActive=active;laboratoryTiming=phase;
        laboratorySuppressNextVblank=false;
        laboratoryLastEvalValid=false;laboratoryLastEvenValid=false;
        laboratoryOamLatchFollowPending=false;
        laboratoryCtrlWriteSelected=false;laboratoryCtrlHorizontalOnly=false;laboratoryOamRowWritePending=false;laboratoryOamBusSelected=false;laboratoryOamLossPending=false;laboratoryOamSuppressWrite=false;laboratoryOamAcceptedPending=false;laboratoryOamAcceptedSuppress=false;laboratoryOamNextEvalReadPending=false;laboratoryCpuDotIndex=0;laboratoryCtrlCurrentCycle=0;laboratoryCtrlWriteCycle=0;
        laboratoryMaskWriteSelected=false;laboratoryRawMaskReg=mask.reg;laboratoryPixelPending=false;laboratoryMaskWriteCycle=0;
        laboratoryTileCopyConflictMask=0;
        laboratoryDotSequence=0;laboratoryReadEvents={};laboratoryLastAccessValid=false;
        laboratoryReadUnderAleDot=~uint64_t(0);
        laboratoryPreviousOamDotValid=false;
        laboratoryDataSelected=false;laboratorySelectedPalette=false;laboratoryLastReadValid=false;laboratoryDataFault=false;
        laboratoryWriteEvents={};laboratoryWriteIncrementPending=false;laboratoryAwaitingOverlapData=false;
    }
    void laboratorySelectData(uint64_t cpuCycle,bool write);
    void laboratorySetCpuDotIndex(uint64_t cycle,uint8_t dot){
        laboratoryCtrlCurrentCycle=cycle;laboratoryCpuDotIndex=dot;
        if(laboratoryCtrlWriteSelected&&cycle>laboratoryCtrlWriteCycle)laboratoryCtrlWriteSelected=false;
        if(laboratoryMaskWriteSelected&&cycle>laboratoryMaskWriteCycle)laboratoryMaskWriteSelected=false;
        if(laboratoryOamBusSelected&&cycle>laboratoryOamRowWriteCycle)laboratoryOamBusSelected=false;
    }
    void laboratoryStageMaskWrite(uint64_t cycle,uint8_t value){
        laboratoryMaskWriteSelected=true;laboratoryMaskWriteCycle=cycle;
        laboratoryMaskOldRaw=laboratoryRawMaskReg;laboratoryMaskValue=value;
    }
    void laboratoryStageCtrlWrite(uint64_t cycle,uint8_t priorBus,uint8_t value){
        laboratoryCtrlWriteSelected=true;laboratoryCtrlHorizontalOnly=false;laboratoryCtrlWriteCycle=cycle;
        laboratoryCtrlOldNt=uint8_t((tram_addr.reg>>10)&3);
        laboratoryCtrlOldBus=priorBus;laboratoryCtrlValue=value;
    }
    bool laboratoryAddrHighNext() const {return address_latch==0;}
    void laboratoryStageAddrHighWrite(uint64_t cycle,uint8_t priorBus,uint8_t value){
        if(address_latch!=0)return;
        // First PPUADDR byte directly drives t[10] from data bit 2.
        // Reuse the real guarded NT aperture timing, not an early write.
        // Restrict this trial to the actual horizontal NTX reload only.
        laboratoryStageCtrlWrite(cycle,uint8_t(priorBus>>2),uint8_t(value>>2));
        laboratoryCtrlHorizontalOnly=true;
    }
    void laboratoryStageOamRowWrite(uint64_t cycle,uint8_t priorBus,uint8_t value){
        laboratoryOamRowWritePending=true;laboratoryOamBusSelected=true;laboratoryOamRowWriteCycle=cycle;
        laboratoryOamRowPriorBus=priorBus;laboratoryOamRowValue=value;
    }
    bool laboratoryDataSelectionMatches(uint64_t cpuCycle,bool write) const {
        return laboratoryDataSelected&&laboratorySelectedCycle==cpuCycle&&laboratorySelectedWrite==write;
    }
    bool laboratoryAccessFaulted() const {return laboratoryDataFault;}
#endif

    // PPU bus access ($0000-$3FFF)
    uint8_t ppuRead(uint16_t addr, bool readOnly = false);
    void ppuWrite(uint16_t addr, uint8_t data);

    void setTimingRegion(uint8_t region) { palTiming = region == 1; dendyTiming = region == 2; }
    void setPalTiming(bool enabled) { setTimingRegion(enabled ? 1 : 0); }
    bool hasPendingOamHalfCopy() const { return (sprite_eval_tick & 0x80u) != 0; }
    int preRenderLine() const { return (palTiming || dendyTiming) ? 311 : 261; }
    int vblankStartLine() const { return dendyTiming ? 291 : 241; }
    // Isolated opt-in legacy CPU write port; never part of a strict NES state.
    struct LegacyVideoWriter { uint16_t address=0, high=0; bool latched=false; };
    // A compatibility-mode power cycle must not leave nonphysical writes in
    // strict video memory. Normal strict loads and resets retain the usual RAM.
    void clearAssistedDisplayMemory() {
        tbl_name={}; tbl_palette=PowerOnPalette; oam={}; rebuildPaletteColorCache();
    }
    void enableLegacyVideoWriter() { legacyWriterEnabled=true; legacyWriter={}; }
    void setLegacyCpuOamWriter(bool enabled) {legacyCpuOamWriter=enabled; legacyCpuOamAddress=0;}
    uint8_t legacyCpuOamLatch() const {return legacyCpuOamAddress;}
    void restoreLegacyCpuOamLatch(uint8_t addr) {legacyCpuOamAddress=addr;}
    void setLegacyPreRenderOam(bool enabled) { legacyPreRenderOam=enabled; }
    void setLegacyRightEdgeSpriteHit(bool enabled) { legacyRightEdgeSpriteHit=enabled; }
    // Exact optional legacy display interpretation, derived from profile.
    void setLegacyIgnoreMonochrome(bool enabled) { legacyIgnoreMonochrome=enabled; }
    const LegacyVideoWriter& legacyVideoWriter()const { return legacyWriter; }
    void restoreLegacyVideoWriter(LegacyVideoWriter value) { legacyWriter=value; }
    void reset();
    void clock();
    int16_t currentScanline() const { return scanline; }
    int16_t currentCycle() const { return cycle; }

    // NTSC 2C02 outputs pixel 0 at dot 4, after three pipeline dots.
    static constexpr int VideoOutputDelay = 3;
    // Frame output (ARGB)
    bool frame_complete = false;
    const std::array<uint32_t, 256 * 240>& getFrame() const { return frame; }
    bool setCustomPalette(const uint8_t* bytes, std::size_t size);
    bool customPaletteSupported() const { return !vt03Enabled && !vsRgbTiming && !genieMenu; }
    void setSpriteLimitRemoval(bool enabled);
    bool spriteLimitRemovalSupported() const { return customPaletteSupported() && passiveSpriteSupported; }
    const uint32_t* getPresentationFrame() const {
        return presentationActive() && presentationFrameValid ? enhancedFrame.data() : frame.data();
    }
    friend class VsDualMachine;


    void setCompositeCapture(bool enabled) { compositeCapture = enabled; compositeFrameValid = false; compositePixelsWritten = 0; }
    void restoreCompositePhase(uint64_t ppuTicks) { compositePhase = unsigned(ppuTicks % 3)*8 % 12; compositeFrameValid = false; compositePixelsWritten = 0; }
    bool compositeAvailable() const { return compositeCapture && compositeFrameValid && !palTiming && !dendyTiming && !vsRgbTiming; }
    const std::array<uint16_t, 256 * 240>& getCompositeCodes() const { return compositeCodes; }

    // Latched high when PPU triggers an NMI (vblank start + enabled)
    bool nmi = false;
    bool nmiLineActive() const { return nmi_output; }

    // Exposed OAM for DMA
    std::array<uint8_t, 256> oam{};

    // The ordinary PPU storage holds the console's two physical CIRAM pages.
    // Boards with separately represented CIRAM transfer these exact bytes at
    // a virtual cartridge boundary, never by copying rendered pixels.
    void exportMotherboardCiram(uint8_t* out) const {for(unsigned i=0;i<2048;++i)out[i]=tbl_name[i/1024][i%1024];}
    void importMotherboardCiram(const uint8_t* in) {for(unsigned i=0;i<2048;++i)tbl_name[i/1024][i%1024]=in[i];}

    // Save-state support
    void saveState(std::vector<uint8_t>& out) const;
    bool loadState(const uint8_t*& p, const uint8_t* end);
    // Captures the pre-render odd-frame dot-skip decision at frame boundaries.
    bool pendingOddFrameSkip() const { return odd_frame_skip_pending; }
    void restorePendingOddFrameSkip(bool pending) { odd_frame_skip_pending = pending && !vsRgbTiming; }
    void saveVideoPipeline(std::vector<uint8_t>& out) const;
    bool loadVideoPipeline(const uint8_t*& p, const uint8_t* end, bool present);

private:
    bool legacyWriterEnabled=false;
    bool legacyPreRenderOam=false; // opt-in configuration, strict physical default
    bool legacyRightEdgeSpriteHit=false; // opt-in, never stored in strict state
    bool legacyIgnoreMonochrome=false; // exact profile, state namespace isolates it
    bool legacyCpuOamWriter=false; // only the exact opted-in early demo
    uint8_t legacyCpuOamAddress=0;
    LegacyVideoWriter legacyWriter;
    bool palTiming = false;
    bool dendyTiming = false;
    bool vsRgbTiming = false;
    uint8_t vsPpuModel = 0xff; // immutable cartridge-derived hardware profile
    bool genieMenu = false;
    std::shared_ptr<Cartridge> cartridge;
    Cartridge* cartridgeRaw = nullptr;
    bool cartridgeUsesFetchHooks = false;
    bool cartridgeUsesScanlineHook = false;
    bool cartridgeUsesPpuAddressBus = false;
    bool cartridgeHandlesExternalNametables = false;
    bool cartridgeUsesDynamicMirroring = false;
    bool vt03Enabled=false;
    vt03_video::State vt03;
    uint8_t cartridgeFixedMirroring = 1;
    // Predecoded CIRAM table mapping for cartridges whose mirroring is fixed.
    // Dynamic-mirroring mappers still take the exact runtime path.
    std::array<uint8_t, 4> cartridgeFixedNametableMap{{0, 1, 0, 1}};

    // -----------------
    // PPU registers
    // -----------------
    union PPUCTRL {
        struct {
            uint8_t nametable_x : 1;
            uint8_t nametable_y : 1;
            uint8_t increment_mode : 1;
            uint8_t pattern_sprite : 1;
            uint8_t pattern_background : 1;
            uint8_t sprite_size : 1;
            uint8_t slave_mode : 1;
            uint8_t enable_nmi : 1;
        };
        uint8_t reg = 0x00;
    } control;

    union PPUMASK {
        struct {
            uint8_t grayscale : 1;
            uint8_t render_background_left : 1;
            uint8_t render_sprites_left : 1;
            uint8_t render_background : 1;
            uint8_t render_sprites : 1;
            uint8_t enhance_red : 1;
            uint8_t enhance_green : 1;
            uint8_t enhance_blue : 1;
        };
        uint8_t reg = 0x00;
    } mask;

    uint8_t pending_mask_reg = 0x00;
    uint8_t pending_mask_delay = 0x00;

    union PPUSTATUS {
        struct {
            uint8_t unused : 5;
            uint8_t sprite_overflow : 1;
            uint8_t sprite_zero_hit : 1;
            uint8_t vertical_blank : 1;
        };
        uint8_t reg = 0x00;
    } status;

    uint8_t oam_addr = 0x00;

    // VRAM address registers
    union LoopyRegister {
        struct {
            uint16_t coarse_x : 5;
            uint16_t coarse_y : 5;
            uint16_t nametable_x : 1;
            uint16_t nametable_y : 1;
            uint16_t fine_y : 3;
            uint16_t unused : 1;
        };
        uint16_t reg = 0x0000;
    } vram_addr, tram_addr;

    uint8_t fine_x = 0x00;
    uint8_t address_latch = 0x00;
    uint8_t ppu_data_buffer = 0x00;

    // The 2C02 multiplexes the low eight external address pins with the data
    // bus.  An ALE dot captures the low address in an external octal latch;
    // the following dot reads through that latch.  $2007 has its own
    // five-latch state machines which can overlap the rendering cadence.
    uint16_t ppu_address_bus = 0x0000;
    uint8_t ppu_octal_latch = 0x00;
    bool ppu_2007_read_sr = false;
    std::array<uint8_t, 5> ppu_2007_read_latches{{0, 1, 0, 1, 0}};
    uint8_t ppu_2007_read_pending = 0;
    bool ppu_2007_feedback_hold = false;
    bool ppu_2007_write_sr = false;
    std::array<uint8_t, 5> ppu_2007_write_latches{{0, 1, 0, 1, 0}};
    uint8_t ppu_2007_write_pending = 0;
    uint8_t ppu_2007_write_data = 0x00;
    uint8_t pending_vram_copy_delay = 0;
    // Derived host-side fast-path flag; reconstructed after reset/state load.
    // It is not serialized because the latch state above is authoritative.
    bool ppu_2007_io_active = false;

    // "Open bus" (last value driven on the PPU data bus). Used for
    // PPUSTATUS low bits and other bus-quirk behaviours.
    uint8_t ppu_open_bus = 0x00;
    // Each PPU I/O bus bit has an independent dynamic decay latch. Keep the
    // original scalar as bit 0's serialized compatibility value; the complete
    // per-bit state is reconstructed conservatively when loading old states.
    uint32_t ppu_open_bus_idle_cycles = 0;
    std::array<uint32_t, 8> ppu_open_bus_bit_idle_cycles{};
    // Bits whose independent dynamic decay timers still need clocking. Most
    // PPU dots do not touch the CPU-visible I/O bus, so this mask avoids eight
    // saturated timer checks on every one of the PPU's ~5.37 million dots/sec.
    uint8_t ppu_open_bus_decay_active_bits = 0;
    // Lazy ages, materialized only at a bus drive or the earliest expiry.
    uint32_t ppu_open_bus_elapsed = 0;
    uint32_t ppu_open_bus_next_decay = 0;

    // Track NMI output line level to generate edge-triggered NMIs.
    bool nmi_output = false;

    // -----------------
    // Memory
    // -----------------
    std::array<std::array<uint8_t, 1024>, 4> tbl_name{};   // 4 nametables (supports four-screen + one-screen)
    // NTSC 2C02 power-up palette observed by the Blargg hardware test.
    // Palette RAM is not cleared by reset, so these values are used only for
    // construction/power-up and then persist across soft resets.
    inline static constexpr std::array<uint8_t, 32> PowerOnPalette{{
        0x09,0x01,0x00,0x01,0x00,0x02,0x02,0x0D,
        0x08,0x10,0x08,0x24,0x00,0x00,0x04,0x2C,
        0x09,0x01,0x34,0x03,0x00,0x04,0x00,0x14,
        0x08,0x3A,0x00,0x02,0x00,0x20,0x2C,0x08
    }};
    std::array<uint8_t, 32> tbl_palette=PowerOnPalette;
    // Host-side decoded ARGB values for the 32 palette RAM entries. This is
    // derived from tbl_palette + the grayscale mask and is never serialized.
    std::array<uint32_t, 32> palette_color_cache{};

    // Palette addresses in flight from the pixel multiplexer to video output.
    std::array<uint8_t, VideoOutputDelay> video_palette_pipeline{};

    // Framebuffer
    std::array<uint32_t, 256 * 240> frame{};
    // Presentation-only data, not serialized or fed back into the emulation.
    ciphernes_palette::Table customPalette{};
    std::vector<uint32_t> enhancedFrame;
    bool customPaletteEnabled = false, spriteLimitRemovalEnabled = false;
    bool presentationFrameValid = false, passiveSpriteSupported = false;
    unsigned presentationPixelsWritten = 0;
    // Values are palette addresses 0x11..0x1f, bit 5 = behind background,
    // 0xff = no supplemental pixel. Only the independent visual pipeline
    // reads these values; nothing here is serialized or drives the bus.
    std::array<uint8_t, 256> extraSpritePixels{};
    std::array<uint8_t, VideoOutputDelay> extraSpritePipeline{{0xff,0xff,0xff}};
    int extraSpriteLine = -1;
    bool presentationActive() const {
        return (customPaletteEnabled && customPaletteSupported()) ||
            (spriteLimitRemovalEnabled && spriteLimitRemovalSupported());
    }
    void invalidatePresentation() {
        presentationFrameValid=false; presentationPixelsWritten=0;
        extraSpriteLine=-1; extraSpritePipeline.fill(0xff);
    }
    void prepareExtraSprites(int16_t sl);
    std::array<uint16_t, 256 * 240> compositeCodes{};
    bool compositeCapture = false, compositeFrameValid = false;
    unsigned compositePhase = 0, compositePixelsWritten = 0;

    // -----------------
    // Rendering pipeline
    // -----------------
    uint8_t bg_next_tile_id = 0x00;
    uint8_t bg_next_tile_attrib = 0x00;
    uint8_t bg_next_tile_lsb = 0x00;
    uint8_t bg_next_tile_msb = 0x00;
    bool bg_pattern_fetch_valid = false;

    uint16_t bg_shifter_pattern_lo = 0x0000;
    uint16_t bg_shifter_pattern_hi = 0x0000;
    uint16_t bg_shifter_attrib_lo = 0x0000;
    uint16_t bg_shifter_attrib_hi = 0x0000;

    struct SpriteEntry {
        uint8_t y = 0;
        uint8_t id = 0;
        uint8_t attr = 0;
        uint8_t x = 0;
    };

    std::array<SpriteEntry, 8> sprite_scanline{};
    // The 2C02 does not discover a scanline's sprites all at once.  Dots
    // 1-64 clear secondary OAM and dots 65-256 copy/evaluate primary OAM one
    // byte every two dots.  Keeping that pipeline visible is required for
    // timed $2004 reads and for the sprite flag set races.
    std::array<uint8_t, 32> secondary_oam{};
    uint8_t secondary_oam_addr = 0;
    uint8_t sprite_eval_tick = 0;
    uint8_t oam_latch = 0xFF;
    uint8_t oam_read_buffer = 0xFF;
    uint8_t oam_read_buffer_prev = 0xFF;
    bool secondary_oam_full = false;
    // Hardware OAM2ADDR has a separate overflow latch. Once raised, further
    // OAM2 address increments are inhibited until one of the sprite-engine
    // reset strobes (dots 63, 255, or 339) occurs while rendering is active.
    // AccuracyCoin 144 exercises this independently from the ordinary
    // "secondary OAM is full" evaluation state.
    bool secondary_oam_addr_overflowed = false;
    // Snapshot of the OAM2 overflow/freeze latch at sprite-fetch entry.
    // A wrap that occurs naturally near the end of the current fetch must not
    // retroactively turn that same fetch into a frozen-byte fetch; it affects
    // the following fetch only if the reset strobes are skipped.
    bool secondary_oam_fetch_frozen = false;
    bool oam_addr_overflowed = false;
    bool ninth_sprite_found = false;
    bool next_scanline_sprite_zero = false;
    std::array<uint8_t, 8> sprite_shifter_pattern_lo{};
    std::array<uint8_t, 8> sprite_shifter_pattern_hi{};
    std::array<uint8_t, 8> sprite_x_counter{};
    std::array<uint8_t, 8> sprite_counter_counting{};
    bool sprite_size_latched_for_fetch = false;

    uint8_t sprite_count = 0;
    bool sprite_zero_hit_possible = false;
    bool sprite_zero_being_rendered = false;
    bool sprite_zero_hit_pending = false;
    bool sprite_zero_hit_pending2 = false;
    bool oam_corruption_pending = false;
    uint8_t oam_corruption_row = 0;
    bool scanline0_sprite_eval_enable = false;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    bool laboratoryTimingActive=false;
    bool laboratorySuppressNextVblank=false;
    bool laboratoryOamLatchFollowPending=false;
    bool laboratoryCtrlWriteSelected=false,laboratoryCtrlHorizontalOnly=false;
    bool laboratoryMaskWriteSelected=false,laboratoryPixelPending=false;
    uint8_t laboratoryRawMaskReg=0,laboratoryMaskOldRaw=0,laboratoryMaskValue=0;
    uint8_t laboratoryPixelBgOn=0,laboratoryPixelBgOff=0;
    uint64_t laboratoryMaskWriteCycle=0;
    uint8_t laboratoryOutputMaskAt(int dotRelativeTime)const{
        if(!laboratoryMaskWriteSelected)return laboratoryRawMaskReg;
        const auto moment=laboratoryTiming.moment();
        const int cycleDelta=laboratoryCtrlCurrentCycle<laboratoryMaskWriteCycle?-1:0;
        const int at=cycleDelta*moment.CpuTicks+moment.boundary()+laboratoryCpuDotIndex*moment.DotTicks+dotRelativeTime;
        // Distinct output latch held until actual delayed PPU-side M2
        // release; never alter the shared rendering/evaluator mask.
        return at<moment.M2Release?laboratoryMaskOldRaw:laboratoryMaskValue;
    }
    bool laboratoryOamRowWritePending=false,laboratoryOamBusSelected=false;
    bool laboratoryOamEvalReadOverride=false;
    bool laboratoryOamNextEvalReadPending=false;
    uint8_t laboratoryOamNextEvalReadAddress=0;
    bool laboratoryOamLossPending=false,laboratoryOamSuppressWrite=false;
    bool laboratoryOamAcceptedPending=false,laboratoryOamAcceptedSuppress=false;
    uint8_t laboratoryOamAcceptedValue=0;
    bool laboratoryOamLossLate=false;
    uint8_t laboratoryOamLossOldAddress=0,laboratoryOamLossValue=0;
    uint8_t laboratoryOamEvalReadAddress=0;
    uint64_t laboratoryOamRowWriteCycle=0;
    uint8_t laboratoryOamRowPriorBus=0,laboratoryOamRowValue=0;
    void laboratoryOamRowChange(int16_t sl,uint8_t addressBeforeDot);
    uint8_t laboratoryOamAddressAtTurn() const {
        if(!laboratoryOamBusSelected)return oam_addr;
        const auto moment=laboratoryTiming.moment();
        const int delta=laboratoryCtrlCurrentCycle<laboratoryOamRowWriteCycle?-1:0;
        const int opens=delta*moment.CpuTicks+moment.boundary()+laboratoryCpuDotIndex*moment.DotTicks+moment.DotTicks/2;
        if(opens<=moment.M2Select||opens>=moment.M2Release)return oam_addr;
        // Actual address pins follow the guarded CPU write while M2 is
        // selected. The row beginning to open sees the settled byte only
        // once the physical data signal arrived, not the delayed callback.
        return opens<moment.DataSettled?laboratoryOamRowPriorBus:laboratoryOamRowValue;
    }
    uint8_t laboratoryCpuDotIndex=0,laboratoryCtrlOldNt=0,laboratoryCtrlOldBus=0,laboratoryCtrlValue=0;
    uint64_t laboratoryCtrlCurrentCycle=0,laboratoryCtrlWriteCycle=0;
    uint8_t laboratoryNametableAtReload()const {
        if(!laboratoryCtrlWriteSelected)return uint8_t((tram_addr.reg>>10)&3);
        const auto moment=laboratoryTiming.moment();
        // The monolithic C++ call begins a physical dot but its reload data
        // latch can close at the trailing boundary. In the measured v304
        // race the following CPU write is already selected before this
        // boundary; its new byte is not yet settled. At an exact select tie
        // the completed dot's transfer wins before the new CPU select.
        const int cycleDelta=laboratoryCtrlCurrentCycle<laboratoryCtrlWriteCycle?-1:0;
        const int at=cycleDelta*moment.CpuTicks+moment.boundary()+laboratoryCpuDotIndex*moment.DotTicks+moment.DotTicks;
        if(at<=moment.M2Select)return laboratoryCtrlOldNt;
        return uint8_t((at<moment.DataSettled?laboratoryCtrlOldBus:laboratoryCtrlValue)&3);
    }
    ciphernes_clock::ColdPhase laboratoryTiming;
    bool laboratoryLastEvalValid=false,laboratoryLastEvenValid=false;
    int16_t laboratoryLastEvalLine=0,laboratoryLastEvalDot=0;
    uint8_t laboratoryLastEvalAddrBefore=0,laboratoryLastEvenEvalAddrBefore=0;
    bool laboratoryPreviousOamDotValid=false;
    int16_t laboratoryPreviousOamLine=0,laboratoryPreviousOamDot=0;
    uint8_t laboratoryPreviousOamPrimary=0,laboratoryPreviousOamSecondary=0;
    struct LaboratoryReadEvent {uint64_t due=0,cpuCycle=0;bool active=false,shortened=false;};
    std::array<LaboratoryReadEvent,3> laboratoryReadEvents{};
    struct LaboratoryWriteEvent {uint64_t due=0,cpuCycle=0;uint8_t value=0,overlapData=0;bool active=false,overlap=false,secondAvailable=false,overlapLostSecond=false;};
    std::array<LaboratoryWriteEvent,3> laboratoryWriteEvents{};
    bool laboratoryWriteIncrementPending=false,laboratoryAwaitingOverlapData=false,laboratorySelectedAdjacentWrite=false;
    uint64_t laboratoryWriteIncrementDot=0,laboratoryOverlapCpuCycle=0;
    uint16_t laboratoryOverlapBase=0;
    bool laboratoryPendingWrite() const {for(const auto& e:laboratoryWriteEvents)if(e.active)return true;return laboratoryWriteIncrementPending||laboratoryAwaitingOverlapData;}
    void laboratoryWriteData(uint8_t data);
    void laboratoryWriteOverlapSecond(uint16_t base,uint8_t value);
    uint16_t laboratoryTileCopyConflictMask=0;
    uint64_t laboratoryDotSequence=0,laboratoryLastAccessCycle=0,laboratorySelectedCycle=0,laboratoryLastReadDot=0;
    uint64_t laboratoryReadUnderAleDot=~uint64_t(0);
    bool laboratoryLastAccessValid=false,laboratoryLastAccessWrite=false;
    bool laboratorySelectedPalette=false;
    uint8_t laboratorySelectedPaletteColor=0;
    bool laboratoryDataSelected=false,laboratorySelectedWrite=false,laboratorySelectedAccepted=true;
    bool laboratorySelectedAdjacentRead=false,laboratoryLastReadValid=false,laboratoryLastReadRendering=false,laboratoryLastReadOdd=false;
    bool laboratoryDataFault=false;
    uint8_t laboratoryLastReadAddress=0,laboratoryLastReadBus=0,laboratoryLastReadValue=0;
    bool laboratoryPendingRead() const {for(const auto& e:laboratoryReadEvents)if(e.active)return true;return false;}
    bool laboratoryConsumeDataSelection(bool write);
    uint8_t laboratoryReadData(uint16_t vram,bool& palette);
#endif
    bool vblank_nmi_suppressed = false;
    bool vblank_nmi_start_suppressed = false;

    // -----------------
    // Timing
    // -----------------
    int16_t scanline = 0;
    int16_t cycle = 0;
    bool odd_frame = false;
    bool odd_frame_skip_pending = false;
    // RP2C02G control-port output phases; O8_16 and CHR PA12 use independent latches.
    // These two bytes also occupy a pre-existing in-memory alignment gap.
    uint8_t pending_sprite_size_steps = 0;
    uint8_t pending_sprite_size_value = 0;


private:
    // Helpers
    bool renderingEnabled() const { return mask.render_background || mask.render_sprites; }
    bool renderingFetchActive() const {
        return renderingEnabled() && ((scanline >= 0 && scanline < 240) || scanline == preRenderLine());
    }

    void incrementScrollX();
    void incrementScrollY();
    void transferAddressX();
    void transferAddressY();

    void loadBackgroundShifters();
    void updateShifters(bool shiftSprites);
    void clockSpriteEvaluation(int16_t sl, bool sizeRose);
    void clockPpuDataBus(int16_t sl);
    void clockRenderingDataBus(int16_t sl);
    uint8_t fetchExternalPpuBus(uint8_t fetchKind = 0,uint8_t* extraPlane=nullptr,uint8_t spriteAttr=0);
    uint16_t spritePatternAddress(uint8_t slot, int16_t sl, bool highPlane) const;

    uint8_t readOAM(uint8_t index) const;
    uint8_t cpuReadOAMData() const;
    bool oamWriteBlockedByRendering() const;
    bool palOamRefreshActive() const { return palTiming && scanline >= 265 && scanline <= 310; }

    uint8_t pixelPaletteAddress(uint8_t palette, uint8_t pixel);
    void rebuildPaletteColorCache();
    void updatePaletteColorCacheEntry(uint8_t addr);
    void driveOpenBus(uint8_t value, uint8_t mask = 0xFF);
    void syncOpenBusDecay();
    void scheduleOpenBusDecay();
    uint8_t currentOpenBus() const;
};
