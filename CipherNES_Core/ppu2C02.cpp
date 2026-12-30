#include "diagnostic_trace.h"
#include "ppu2C02.h"
#include "cartridge.h"
#include "vs_ppu.h"

#include "state_io.h"
#include "sprite_shift_lanes.h"

void PPU2C02::connectCartridge(const std::shared_ptr<Cartridge>& cart) {
    legacyWriterEnabled=false; legacyWriter={}; legacyPreRenderOam=false; legacyRightEdgeSpriteHit=false; legacyIgnoreMonochrome=false; legacyCpuOamWriter=false; legacyCpuOamAddress=0;
    invalidatePresentation();
    cartridge = cart;
    cartridgeRaw = cart.get();
    passiveSpriteSupported = cart && cart->supportsPassiveSpritePresentation();
    vt03Enabled=cart&&cart->vt03Enabled();
    if(vt03Enabled){vt03={};for(unsigned i=0;i<32;++i)vt03.cgram[i]=PowerOnPalette[i];}
    vsPpuModel = cart ? cart->vsPpuModel() : vs_ppu::Unknown;
    vsRgbTiming = cart && cart->isVsUniSystem();
    rebuildPaletteColorCache();
    cartridgeUsesFetchHooks = cart && cart->usesPpuFetchHooks();
    cartridgeUsesScanlineHook = cart && cart->usesScanlineHook();
    cartridgeUsesPpuAddressBus = cart && cart->usesPpuAddressBus();
    cartridgeHandlesExternalNametables = cart && cart->handlesExternalNametables();
    cartridgeUsesDynamicMirroring = cart && cart->hasDynamicMirroring();
    cartridgeFixedMirroring = cart ? static_cast<uint8_t>(cart->mirroring())
                                   : static_cast<uint8_t>(Cartridge::Mirror::VERTICAL);

    // Decode fixed mirroring once at cartridge insertion rather than branching
    // through the mirror mode for every nametable byte fetched by the PPU.
    switch (static_cast<Cartridge::Mirror>(cartridgeFixedMirroring)) {
        case Cartridge::Mirror::HORIZONTAL:
            cartridgeFixedNametableMap = {{0, 0, 1, 1}};
            break;
        case Cartridge::Mirror::VERTICAL:
            cartridgeFixedNametableMap = {{0, 1, 0, 1}};
            break;
        case Cartridge::Mirror::ONE_SCREEN_LO:
            cartridgeFixedNametableMap = {{0, 0, 0, 0}};
            break;
        case Cartridge::Mirror::ONE_SCREEN_HI:
            cartridgeFixedNametableMap = {{1, 1, 1, 1}};
            break;
        case Cartridge::Mirror::FOUR_SCREEN:
        default:
            cartridgeFixedNametableMap = {{0, 1, 2, 3}};
            break;
    }
}

#include <algorithm>

#if defined(CIPHERNES_DEBUG_PPUSTATUS) || defined(CIPHERNES_DEBUG_OAMDATA) || defined(CIPHERNES_DEBUG_SPRITE0)
#include <cstdio>
#endif

namespace {
// NES master palette (approximate). Values are 0xRRGGBB.
static constexpr uint32_t kNesPalette[64] = {
    0x545454, 0x001E74, 0x081090, 0x300088, 0x440064, 0x5C0030, 0x540400, 0x3C1800,
    0x202A00, 0x083A00, 0x004000, 0x003C00, 0x00323C, 0x000000, 0x000000, 0x000000,
    0x989698, 0x084CC4, 0x3032EC, 0x5C1EE4, 0x8814B0, 0xA01464, 0x982220, 0x783C00,
    0x545A00, 0x287200, 0x087C00, 0x007628, 0x006678, 0x000000, 0x000000, 0x000000,
    0xECEEEC, 0x4C9AEC, 0x787CEC, 0xB062EC, 0xE454EC, 0xEC58B4, 0xEC6A64, 0xD48820,
    0xA0AA00, 0x74C400, 0x4CD020, 0x38CC6C, 0x38B4CC, 0x3C3C3C, 0x000000, 0x000000,
    0xECEEEC, 0xA8CCEC, 0xBCBCEC, 0xD4B2EC, 0xECB0EC, 0xECB4CC, 0xECC4B0, 0xE4D4A8,
    0xCCDCA0, 0xB4E4A8, 0xA8E4B4, 0xA0DCC8, 0xA0D0E4, 0xA0A2A0, 0x000000, 0x000000,
};

static inline uint16_t mirrorPaletteAddr(uint16_t addr) {
    addr &= 0x3FFF;
    if (addr >= 0x3F20) addr = 0x3F00 + (addr & 0x001F);
    // Palette special mirrors ($3F10/$3F14/$3F18/$3F1C -> $3F00/$3F04/$3F08/$3F0C)
    if (addr == 0x3F10) addr = 0x3F00;
    if (addr == 0x3F14) addr = 0x3F04;
    if (addr == 0x3F18) addr = 0x3F08;
    if (addr == 0x3F1C) addr = 0x3F0C;
    return addr;
}

}

static const uint32_t PPU_OPEN_BUS_DECAY_CYCLES = 341u * 262u * 30u;

void PPU2C02::syncOpenBusDecay() {
    if (!ppu_open_bus_elapsed) return;
    uint8_t active = ppu_open_bus_decay_active_bits;
    for (unsigned bit = 0; bit < 8; ++bit) {
        const uint8_t bitMask = uint8_t(1u << bit);
        if (!(active & bitMask)) continue;
        uint32_t& idle = ppu_open_bus_bit_idle_cycles[bit];
        idle += ppu_open_bus_elapsed;
        if (idle >= PPU_OPEN_BUS_DECAY_CYCLES) {
            ppu_open_bus = uint8_t(ppu_open_bus & uint8_t(~bitMask));
            active = uint8_t(active & uint8_t(~bitMask));
        }
    }
    ppu_open_bus_decay_active_bits = active;
    ppu_open_bus_idle_cycles = ppu_open_bus_bit_idle_cycles[0];
    ppu_open_bus_elapsed = 0;
}

void PPU2C02::scheduleOpenBusDecay() {
    uint32_t next = PPU_OPEN_BUS_DECAY_CYCLES;
    for (unsigned bit = 0; bit < 8; ++bit) {
        if (ppu_open_bus_decay_active_bits & (1u << bit))
            next = std::min(next, PPU_OPEN_BUS_DECAY_CYCLES - ppu_open_bus_bit_idle_cycles[bit]);
    }
    ppu_open_bus_next_decay = next;
}

void PPU2C02::driveOpenBus(uint8_t value, uint8_t mask) {
    if (mask == 0xff) {
        ppu_open_bus = value;
        ppu_open_bus_bit_idle_cycles.fill(0);
        ppu_open_bus_decay_active_bits = 0xff;
        ppu_open_bus_idle_cycles = ppu_open_bus_elapsed = 0;
        ppu_open_bus_next_decay = PPU_OPEN_BUS_DECAY_CYCLES;
        return;
    }
    syncOpenBusDecay();
    ppu_open_bus = uint8_t((ppu_open_bus & uint8_t(~mask)) | (value & mask));
    for (unsigned bit = 0; bit < 8; ++bit) {
        const uint8_t bitMask = uint8_t(1u << bit);
        if (mask & bitMask) ppu_open_bus_bit_idle_cycles[bit] = 0;
    }
    ppu_open_bus_decay_active_bits = uint8_t(ppu_open_bus_decay_active_bits | mask);
    ppu_open_bus_idle_cycles = ppu_open_bus_bit_idle_cycles[0];
    scheduleOpenBusDecay();
}

uint8_t PPU2C02::currentOpenBus() const {
    // Expired bits are cleared at their exact decay clock below, so the stored
    // bus value is already the externally visible value.
    return ppu_open_bus;
}

uint8_t PPU2C02::readOAM(uint8_t index) const {
    uint8_t data = oam[index];
    if ((index & 0x03) == 0x02) {
        data &= 0xE3;
    }
    return data;
}

bool PPU2C02::oamWriteBlockedByRendering() const {
    return palOamRefreshActive() || (renderingEnabled() && ((scanline >= 0 && scanline < 240) || scanline == preRenderLine()));
}

uint8_t PPU2C02::cpuReadOAMData() const {
    if (renderingEnabled() && scanline >= 0 && scanline < 240) {
        // Bus::clock() advances the PPU before the CPU performs its bus
        // operation.  OAMDATA is sampled at the end of the CPU read cycle,
        // which corresponds to the OAM evaluation latch from the preceding
        // PPU dot in this scheduler.
        return oam_read_buffer_prev;
    }
    return readOAM(oam_addr);
}

// ------------------------------------------------------------
// Reset
// ------------------------------------------------------------

bool PPU2C02::setCustomPalette(const uint8_t* bytes, std::size_t size) {
    if (size && !ciphernes_palette::decode(bytes, size, customPalette)) return false;
    customPaletteEnabled = size != 0;
    if (customPaletteEnabled) enhancedFrame.resize(256*240);
    invalidatePresentation();
    return true;
}

void PPU2C02::setSpriteLimitRemoval(bool enabled) {
    spriteLimitRemovalEnabled=enabled;
    if (enabled) enhancedFrame.resize(256*240);
    invalidatePresentation();
}

void PPU2C02::reset() {
    legacyWriterEnabled=false; legacyWriter={}; legacyPreRenderOam=false; legacyRightEdgeSpriteHit=false; legacyIgnoreMonochrome=false; legacyCpuOamWriter=false; legacyCpuOamAddress=0;
    invalidatePresentation();
    compositeFrameValid = false;
    compositePhase = 0;
    compositePixelsWritten = 0;
    control.reg = 0x00;
    mask.reg = 0x00;
    pending_sprite_size_steps = pending_sprite_size_value = 0;
    pending_mask_reg = 0x00;
    pending_mask_delay = 0x00;
    video_palette_pipeline.fill(0);
    if(vt03Enabled)vt03.resetPipeline();
    status.reg = 0x00;

    oam_addr = 0x00;
    address_latch = 0x00;
    ppu_data_buffer = 0x00;
    ppu_address_bus = 0x0000;
    ppu_octal_latch = 0x00;
    ppu_2007_read_sr = false;
    ppu_2007_read_latches = {{0, 1, 0, 1, 0}};
    ppu_2007_read_pending = 0;
    ppu_2007_feedback_hold = false;
    ppu_2007_write_sr = false;
    ppu_2007_write_latches = {{0, 1, 0, 1, 0}};
    ppu_2007_write_pending = 0;
    ppu_2007_write_data = 0x00;
    pending_vram_copy_delay = 0;
    ppu_2007_io_active = false;
    ppu_open_bus = 0x00;
    ppu_open_bus_idle_cycles = PPU_OPEN_BUS_DECAY_CYCLES;
    ppu_open_bus_bit_idle_cycles.fill(PPU_OPEN_BUS_DECAY_CYCLES);
    ppu_open_bus_decay_active_bits = 0;
    ppu_open_bus_elapsed = 0;
    ppu_open_bus_next_decay = PPU_OPEN_BUS_DECAY_CYCLES;
    rebuildPaletteColorCache();
    fine_x = 0x00;

    vram_addr.reg = 0x0000;
    tram_addr.reg = 0x0000;

    bg_next_tile_id = 0x00;
    bg_next_tile_attrib = 0x00;
    bg_next_tile_lsb = 0x00;
    bg_next_tile_msb = 0x00;
    bg_pattern_fetch_valid = false;

    bg_shifter_pattern_lo = 0x0000;
    bg_shifter_pattern_hi = 0x0000;
    bg_shifter_attrib_lo = 0x0000;
    bg_shifter_attrib_hi = 0x0000;

    sprite_count = 0;
    sprite_zero_hit_possible = false;
    sprite_zero_being_rendered = false;
    sprite_zero_hit_pending = false;
    sprite_zero_hit_pending2 = false;
    oam_corruption_pending = false;
    oam_corruption_row = 0;
    scanline0_sprite_eval_enable = false;
    vblank_nmi_suppressed = false;
    vblank_nmi_start_suppressed = false;
    for (auto& s : sprite_scanline) s = SpriteEntry{};
    secondary_oam.fill(0xFF);
    secondary_oam_addr = 0;
    sprite_eval_tick = 0;
    oam_latch = 0xFF;
    oam_read_buffer = 0xFF;
    oam_read_buffer_prev = 0xFF;
    secondary_oam_full = false;
    secondary_oam_addr_overflowed = false;
    secondary_oam_fetch_frozen = false;
    oam_addr_overflowed = false;
    ninth_sprite_found = false;
    next_scanline_sprite_zero = false;
    sprite_x_counter.fill(0);
    sprite_counter_counting.fill(0);
    sprite_shifter_pattern_lo.fill(0);
    sprite_shifter_pattern_hi.fill(0);
    sprite_size_latched_for_fetch = false;

    scanline = 0;
    cycle = 0;
    odd_frame = false;
    odd_frame_skip_pending = false;

    nmi = false;
    nmi_output = false;
    frame_complete = false;
}

// ------------------------------------------------------------
// CPU register interface
// ------------------------------------------------------------

uint8_t PPU2C02::cpuRead(uint16_t addr, bool readOnly) {
    uint8_t data = currentOpenBus();
    uint8_t drivenMask = 0xFF;
    bool refreshOpenBus = true;
    addr &= 0x0007;

    if (readOnly) {
        // Debug/peek reads; do not emulate side effects.
        switch (addr) {
            case 0x0: data = control.reg; break;
            case 0x1: data = mask.reg; break;
            case 0x2: data = uint8_t((status.reg & ~vs_ppu::statusMask(vsPpuModel)) | vs_ppu::statusValue(vsPpuModel)); break;
            case 0x3: data = oam_addr; break;
            case 0x4: data = vsRgbTiming ? currentOpenBus() : oam[oam_addr]; break;
            case 0x5: data = 0x00; break;
            case 0x6: data = 0x00; break;
            case 0x7: data = ppu_data_buffer; break;
        }
        return data;
    }

    switch (addr) {
        case 0x2: { // PPUSTATUS
            // Status read: upper 3 bits are status, lower 5 are stale bus bits.
            const bool vblankSetRace = (scanline == vblankStartLine() && cycle == 2);
            uint8_t statusSnapshot = status.reg;
            if (vblankSetRace) {
                statusSnapshot &= 0x7F;
                nmi = false;
                nmi_output = false;
            }
            // Sprite overflow reaches the CPU-facing status latch one PPU dot
            // after the evaluator detects the ninth sprite.  Bit 0 of the
            // otherwise-unused status field holds that delayed level.
            const bool overflowForCpu = (scanline == preRenderLine() && cycle <= 4)
                ? ((statusSnapshot & 0x20) != 0)
                : ((statusSnapshot & 0x01) != 0);
            data = (statusSnapshot & 0xC0)
                | (overflowForCpu ? 0x20 : 0x00)
                | (currentOpenBus() & 0x1F);
            data = uint8_t((data & ~vs_ppu::statusMask(vsPpuModel)) | vs_ppu::statusValue(vsPpuModel));
#ifdef CIPHERNES_DEBUG_PPUSTATUS
            std::fprintf(stderr, "R2002 sl=%d cy=%d raw=%02X data=%02X ctrl=%02X mask=%02X\n",
                         int(scanline), int(cycle), int(status.reg), int(data),
                         int(control.reg), int(mask.reg));
#endif
            // Clear vblank and reset address latch. The NMI output line falls
            // immediately; the bus decides whether the edge is still cancelable.
            status.vertical_blank = 0;
            nmi_output = false;
            nmi = false;
            address_latch = 0;
            break;
        }
        case 0x4: { // OAMDATA
            // Vs. RGB PPUs lack the CPU OAM readback path. Like a write-only
            // register, this leaves the CPU-facing PPU latch undriven.
            // NESdev PPU variants and physical Vs. characterization.
            if (vsRgbTiming) { data = currentOpenBus(); refreshOpenBus = false; }
            else data = cpuReadOAMData();
#ifdef CIPHERNES_DEBUG_OAMDATA
            std::fprintf(stderr, "R2004 sl=%d cy=%d mask=%02X oam=%02X data=%02X\n",
                         int(scanline), int(cycle), int(mask.reg), int(oam_addr), int(data));
#endif
            break;
        }
        case 0x7: { // PPUDATA
            const uint16_t vram = uint16_t(vram_addr.reg & 0x3FFF);
#ifdef CIPHERNES_DEBUG_PPU_BUS
            std::fprintf(stderr, "CPU R2007 sl=%d cy=%d v=%04X bus=%04X oct=%02X rb=%02X\n",
                         int(scanline), int(cycle), unsigned(vram_addr.reg),
                         unsigned(ppu_address_bus), unsigned(ppu_octal_latch),
                         unsigned(ppu_data_buffer));
#endif
            // The CPU sees the old buffer (or palette RAM on later home PPUs) now.  Refilling the
            // buffer and incrementing v are delayed by the $2007 state machine.
            data = ppu_data_buffer;
            if (vram >= 0x3F00 && !vsRgbTiming) {
                // Palette RAM drives only D0-D5. D6-D7 retain the previous
                // CPU-facing PPU bus value and are not refreshed by this read.
                data = uint8_t((ppuRead(vram) & 0x3F) | (currentOpenBus() & 0xC0));
                drivenMask = 0x3F;
            }
            // Consecutive accesses caused by a DMA halt can begin before the
            // previous internal buffer pulse reaches the next full PPU dot.
            // Commit that half-cycle pulse before retriggering the latch.
            if ((ppu_2007_read_pending >> 4) == 1) {
                ppu_data_buffer = fetchExternalPpuBus();
                const bool blank = !renderingEnabled()
                    || (scanline >= 240 && scanline < preRenderLine());
                if (blank) {
                    vram_addr.reg = uint16_t(vram_addr.reg
                        + (control.increment_mode ? 32 : 1));
                } else {
                    // Rendering-time $2007 clocks both scroll counters, not
                    // the linear PPUCTRL-selected address increment.
                    incrementScrollX();
                    incrementScrollY();
                }
            }
            // cpuRead() is invoked at the start of the CPU bus phase in this
            // core. /PPUSEL rises at its end, three PPU dots later.
            // High nibble: internal read-buffer sampling path. Low nibble:
            // external /RD/ALE pin-release path. The CPU callback occurs at
            // M2 rise, so the two paths reach their latches at different
            // points inside the bus phase.
            ppu_2007_read_pending = 0x43;
            ppu_2007_io_active = true;
            break;
        }
        default:
            // $2000, $2001, $2003, $2005, and $2006 are write-only. Reads
            // expose the current decay value without electrically refreshing it.
            data = currentOpenBus();
            refreshOpenBus = false;
            break;
    }

    // PPUSTATUS refreshes only D5-D7. Palette reads refresh only D0-D5,
    // and reads of write-only registers do not refresh the decay latch at all.
    if (refreshOpenBus) {
        driveOpenBus(data, addr == 0x2 ? uint8_t(0xE0 | vs_ppu::statusMask(vsPpuModel)) : drivenMask);
    }
    return data;
}

void PPU2C02::cpuWrite(uint16_t addr, uint8_t data) {
    CN_TRACE("PPU_REGISTER", addr, data, vram_addr.reg, tram_addr.reg, fine_x, address_latch);
    addr &= 0x0007;

    if (addr < 2 && vs_ppu::swapped(vsPpuModel)) addr ^= 1;

    // Writes drive the PPU's CPU data bus; treat as open bus update.
    driveOpenBus(data);

    switch (addr) {
        case 0x0: { // PPUCTRL
            const bool prev = control.enable_nmi;
            const uint8_t oldOutputs = control.reg & 0x38u;
            control.reg = data;
            if (!palTiming && !vsRgbTiming && !dendyTiming) {
                // O8_16 samples the register on release. BGSEL/OBSEL are
                // released there too, but the separate nPCLK latch that
                // drives PA12 contributes one additional output sample.
                const uint8_t changed = uint8_t((data ^ oldOutputs) & 0x38u);
                pending_sprite_size_steps = changed ? 2 : 0;
                pending_sprite_size_value = changed ? uint8_t((data & 0x20u)
                    | ((changed & 0x18u) ? (0x80u | (data & 0x18u)) : 0u)) : 0;
                control.reg = uint8_t((control.reg & 0xC7u) | oldOutputs);
            }
            // Update nametable select bits in tram addr
            tram_addr.nametable_x = control.nametable_x;
            tram_addr.nametable_y = control.nametable_y;

            // If NMI is enabled during vblank, the NMI line can immediately assert.
            if (!prev && control.enable_nmi && status.vertical_blank
                && !vblank_nmi_suppressed && !vblank_nmi_start_suppressed) {
                nmi = true;
            } else if (!control.enable_nmi) {
                nmi_output = false;
                nmi = false;
            }
            break;
        }
        case 0x1: { // PPUMASK
            // Exact legacy color-bar diagnostic opts out of the physical
            // monochrome output bit. Bus writes above remain unchanged.
            if (legacyIgnoreMonochrome) data &= 0xFEu;
            // The monochrome path and (on RP2C02/07) the blue tint pin
            // follow the register cell while the write strobe is asserted.
            // The red/green output latches hold until the write is released.
            // Unmeasured RGB and clone timings retain their old behavior.
            const uint8_t direct = (!vsRgbTiming && !dendyTiming) ? 0x81u : 0x01u;
            if ((mask.reg ^ data) & direct) {
                mask.reg = uint8_t((mask.reg & ~direct) | (data & direct));
                rebuildPaletteColorCache();
            }
            pending_mask_reg = data;
            // The CPU write callback occurs at M2 rise in this scheduler. The
            // rendering enables reach the PPU datapath three PPU dots later.
            pending_mask_delay = 3;
            break;
        }
        case 0x3: { // OAMADDR
            if (legacyCpuOamWriter) legacyCpuOamAddress=data;
            oam_addr = data;
            // A CPU-side OAM address write during forced blanking takes control
            // of the OAM address path.  In particular, the conventional
            // $2003=$00 before OAM DMA cancels any corruption transfer that was
            // armed when rendering was disabled earlier in the scanline.
            if (!oamWriteBlockedByRendering()) oam_corruption_pending = false;
            break;
        }
        case 0x4: { // OAMDATA -- same physical port as DMA PUT
            if (legacyCpuOamWriter) {
                // Exact optional nonphysical CPU write latch; DMA still uses
                // the normal physical OAM port and evaluation timing.
                if ((legacyCpuOamAddress & 3u)==2u) data &= 0xE3u;
                oam[legacyCpuOamAddress++]=data;
                break;
            }
            dmaWriteOam(data);
            break;
        }
        case 0x5: { // PPUSCROLL
            if (address_latch == 0) {
                // First write: X scroll
                fine_x = data & 0x07;
                tram_addr.coarse_x = data >> 3;
                address_latch = 1;
            } else {
                // Second write: Y scroll
                tram_addr.fine_y = data & 0x07;
                tram_addr.coarse_y = data >> 3;
                address_latch = 0;
            }
            break;
        }
        case 0x6: { // PPUADDR
            if (legacyWriterEnabled) {
                // All display scrolling remains on the normal $2000/$2005 path.
                if (!address_latch) legacyWriter.high=uint16_t(data&0x3F)<<8;
                else {legacyWriter.address=legacyWriter.high|data; legacyWriter.latched=true;}
                address_latch^=1;
                break;
            }
#ifdef CIPHERNES_DEBUG_PPU_BUS
            std::fprintf(stderr, "CPU W2006 sl=%d cy=%d data=%02X latch=%u v=%04X t=%04X bus=%04X oct=%02X\n",
                         int(scanline), int(cycle), unsigned(data), unsigned(address_latch),
                         unsigned(vram_addr.reg), unsigned(tram_addr.reg),
                         unsigned(ppu_address_bus), unsigned(ppu_octal_latch));
#endif
            if (address_latch == 0) {
                tram_addr.reg = uint16_t((uint16_t(data & 0x3F) << 8) | (tram_addr.reg & 0x00FF));
                address_latch = 1;
            } else {
                tram_addr.reg = uint16_t((tram_addr.reg & 0xFF00) | data);
                pending_vram_copy_delay = 3;
                ppu_2007_io_active = true;
                address_latch = 0;
            }
            break;
        }
        case 0x7: { // PPUDATA
            if (legacyWriterEnabled && legacyWriter.latched) {
                ppuWrite(legacyWriter.address,data);
                legacyWriter.address=(legacyWriter.address+(control.increment_mode?32u:1u))&0x3FFFu;
                break;
            }
            ppu_2007_write_data = data;
            ppu_2007_write_pending = 3;
            ppu_2007_io_active = true;
            break;
        }
        default:
            break;
    }
}

void PPU2C02::dmaWriteOam(uint8_t data) {
    // The 2A03 DMA PUT cycle is a write to the same $2004 port as a
    // CPU store. During active rendering it cannot replace OAM bytes.
    driveOpenBus(data);
    if (oamWriteBlockedByRendering()) {
        // Retain the existing rendering-time address approximation.
        // Simply preserving the low two bits regresses AccuracyCoin;
        // evaluator-dependent sub-dot collisions still need investigation.
        oam_addr = uint8_t((oam_addr + 4) & 0xFC);
        return;
    }
    if ((oam_addr & 0x03) == 0x02) {
        data &= 0xE3;
    }
    oam[oam_addr++] = data;
}

// ------------------------------------------------------------
// PPU memory interface
// ------------------------------------------------------------

uint8_t PPU2C02::ppuRead(uint16_t addr, bool readOnly) {
    uint8_t data = 0x00;
    addr &= 0x3FFF;

    if (addr <= 0x1FFF) {
        // The physical Game Genie generates patterns from address-line gates.
        if (genieMenu) {
            const unsigned shift=(addr&4)?4:6;
            return uint8_t(((addr>>shift)&1?0xf0:0)|((addr>>(shift+1))&1?0x0f:0));
        }
        // Cartridge CHR/pattern. Nametable/palette reads are handled locally;
        // avoiding a mapper virtual call for those hot-path fetches is a
        // noticeable speed win during normal rendering.
        if (cartridgeRaw && cartridgeRaw->ppuRead(addr, data)) {
            return data;
        }
        // If cartridge didn't handle, treat as CHR RAM not present (0)
        return 0x00;
    }

    if (addr >= 0x2000 && addr <= 0x3EFF) {
        // Some custom cartridges provide external/generated nametable data.
        // Normal mappers return false here, so the standard internal CIRAM path
        // below remains unchanged.
        if (cartridgeHandlesExternalNametables && cartridgeRaw->ppuRead(addr, data)) {
            return data;
        }

        addr &= 0x0FFF;
        uint16_t table = uint16_t((addr >> 10) & 0x03);
        const uint16_t offset = uint16_t(addr & 0x03FF);

        // Fixed mirroring is predecoded when the cartridge is connected. Only
        // mapper-controlled mirroring needs the runtime mode branch.
        if (!cartridgeUsesDynamicMirroring) {
            table = cartridgeFixedNametableMap[table];
        } else {
            const auto m = cartridgeRaw->mirroring();
            if (m == Cartridge::Mirror::VERTICAL) table = uint16_t(table & 0x01);
            else if (m == Cartridge::Mirror::HORIZONTAL) table = uint16_t(table >> 1);
            else if (m == Cartridge::Mirror::ONE_SCREEN_LO) table = 0;
            else if (m == Cartridge::Mirror::ONE_SCREEN_HI) table = 1;
        }

        CN_TRACE("CIRAM_READ", (addr & 0x0FFF) | 0x2000, table, offset, tbl_name[table][offset]);
        return tbl_name[table][offset];
    }

    if (addr >= 0x3F00 && addr <= 0x3FFF) {
        uint8_t v=0;
        if(vt03Enabled)v=uint8_t((currentOpenBus()&0xc0u)|vt03.read(uint8_t(addr)));
        else {addr=mirrorPaletteAddr(addr);v=uint8_t((currentOpenBus() & 0xC0) | (tbl_palette[addr & 0x001F] & 0x3F));}
        // Greyscale
        if (mask.grayscale) v = uint8_t((v & 0xC0) | (v & 0x30));
        return v;
    }

    return 0x00;
}

void PPU2C02::ppuWrite(uint16_t addr, uint8_t data) {
    CN_TRACE("PPU_WRITE", addr & 0x3FFF, data, vram_addr.reg, tram_addr.reg, fine_x, mask.reg);
    addr &= 0x3FFF;

    if (addr <= 0x1FFF) {
        if (genieMenu) return;
        // Cartridge CHR/pattern (CHR RAM writes)
        if (cartridgeRaw && cartridgeRaw->ppuWrite(addr, data)) {
            return;
        }
        // If cartridge didn't handle, nothing to write
        return;
    }

    if (addr >= 0x2000 && addr <= 0x3EFF) {
        // Custom cartridges may expose generated/external nametable RAM.
        // Normal mappers ignore this and fall through to internal CIRAM.
        if (cartridgeHandlesExternalNametables && cartridgeRaw->ppuWrite(addr, data)) {
            return;
        }

        addr &= 0x0FFF;
        uint16_t table = uint16_t((addr >> 10) & 0x03);
        const uint16_t offset = uint16_t(addr & 0x03FF);

        if (!cartridgeUsesDynamicMirroring) {
            table = cartridgeFixedNametableMap[table];
        } else {
            const auto m = cartridgeRaw->mirroring();
            if (m == Cartridge::Mirror::VERTICAL) table = uint16_t(table & 0x01);
            else if (m == Cartridge::Mirror::HORIZONTAL) table = uint16_t(table >> 1);
            else if (m == Cartridge::Mirror::ONE_SCREEN_LO) table = 0;
            else if (m == Cartridge::Mirror::ONE_SCREEN_HI) table = 1;
        }

        CN_TRACE("CIRAM_WRITE", (addr & 0x0FFF) | 0x2000, table, offset, data);
        tbl_name[table][offset] = data;
        return;
    }

    if (addr >= 0x3F00 && addr <= 0x3FFF) {
        if(vt03Enabled){vt03.write(uint8_t(addr),data);return;}
        addr = mirrorPaletteAddr(addr);
        const uint8_t paletteAddr = uint8_t(addr & 0x001F);
        tbl_palette[paletteAddr] = uint8_t(data & 0x3F);
        updatePaletteColorCacheEntry(paletteAddr);
        return;
    }
}

// ------------------------------------------------------------
// Internal helpers (scrolling & shifters)
// ------------------------------------------------------------

void PPU2C02::incrementScrollX() {
    if (mask.render_background || mask.render_sprites) {
        if (vram_addr.coarse_x == 31) {
            vram_addr.coarse_x = 0;
            vram_addr.nametable_x = ~vram_addr.nametable_x;
        } else {
            vram_addr.coarse_x++;
        }
    }
}

void PPU2C02::incrementScrollY() {
    if (mask.render_background || mask.render_sprites) {
        if (vram_addr.fine_y < 7) {
            vram_addr.fine_y++;
        } else {
            vram_addr.fine_y = 0;
            if (vram_addr.coarse_y == 29) {
                vram_addr.coarse_y = 0;
                vram_addr.nametable_y = ~vram_addr.nametable_y;
            } else if (vram_addr.coarse_y == 31) {
                vram_addr.coarse_y = 0;
            } else {
                vram_addr.coarse_y++;
            }
        }
    }
}

void PPU2C02::transferAddressX() {
    if (mask.render_background || mask.render_sprites) {
        vram_addr.nametable_x = tram_addr.nametable_x;
        vram_addr.coarse_x = tram_addr.coarse_x;
    }
}

void PPU2C02::transferAddressY() {
    if (mask.render_background || mask.render_sprites) {
        vram_addr.fine_y = tram_addr.fine_y;
        vram_addr.nametable_y = tram_addr.nametable_y;
        vram_addr.coarse_y = tram_addr.coarse_y;
    }
}

void PPU2C02::loadBackgroundShifters() {
    bg_shifter_pattern_lo = (bg_shifter_pattern_lo & 0xFF00) | bg_next_tile_lsb;
    bg_shifter_pattern_hi = (bg_shifter_pattern_hi & 0xFF00) | bg_next_tile_msb;

    if(vt03Enabled){vt03.bg2=uint16_t((vt03.bg2&0xff00u)|vt03.next2);vt03.bg3=uint16_t((vt03.bg3&0xff00u)|vt03.next3);}
    const uint8_t attr=(vt03Enabled&&(cartridgeRaw->vt03Control()&16u))?0u:bg_next_tile_attrib;
    bg_shifter_attrib_lo = (bg_shifter_attrib_lo & 0xFF00) | ((attr & 0x01) ? 0xFF : 0x00);
    bg_shifter_attrib_hi = (bg_shifter_attrib_hi & 0xFF00) | ((attr & 0x02) ? 0xFF : 0x00);
}

void PPU2C02::updateShifters(bool shiftSprites) {
    // The caller invokes this only while either background or sprite rendering
    // is enabled, so the background shifter edge is unconditional here.
    bg_shifter_pattern_lo <<= 1;
    bg_shifter_pattern_hi = uint16_t((bg_shifter_pattern_hi << 1) | 0x0001);
    bg_shifter_attrib_lo <<= 1;
    bg_shifter_attrib_hi <<= 1;
    if(vt03Enabled){vt03.bg2<<=1;vt03.bg3<<=1;}

    // Sprite shifters/counters run only across visible fetch dots 2-256. The
    // caller already knows the dot range, avoiding two repeated range tests and
    // a redundant renderingEnabled() check in this per-dot hot path.
    if (!shiftSprites) return;
    const uint8_t activeSprites = std::min<uint8_t>(sprite_count, 8);
    if(vt03Enabled)for(unsigned i=0;i<activeSprites;++i)if(!sprite_counter_counting[i]){vt03.spr2[i]<<=1;vt03.spr3[i]<<=1;}
    ciphernes_sprite_lanes::shift(sprite_shifter_pattern_lo, sprite_shifter_pattern_hi,
                                  sprite_x_counter, sprite_counter_counting, activeSprites);
}

void PPU2C02::clockSpriteEvaluation(int16_t sl, bool sizeRose) {
    if (sl < -1 || sl >= 240) return;

    bool rendering = renderingEnabled();
    // The PPUMASK select path reaches sprite fetch on the final delay dot.
    // In particular, disabling at dot 257/258 must prevent the X counter
    // reload later in that sprite's fetch slot.
    if (pending_mask_delay == 1 && (pending_mask_reg & 0x18) == 0) {
        rendering = false;
    }

    // RP2C02G sprite-engine reset strobes. These clear the OAM2 address
    // overflow/freeze latch only if rendering is active at the strobe.
    // Keeping this latch alive across forced blanking is what allows the
    // advanced Frozen OAM2 Increment behavior.
    if (rendering && (cycle == 63 || cycle == 255 || cycle == 339)) {
        secondary_oam_addr_overflowed = false;
        secondary_oam_fetch_frozen = false;
        // The dot-255 strobe clears the overflow latch, but the existing
        // evaluation cadence remains externally visible through $2004 until
        // sprite fetch begins. Dot 339 is safely in the idle/read phase.
        if (cycle == 339) secondary_oam_addr = 0;
    }

    const bool preRender = sl == -1;
    const uint8_t height = control.sprite_size ? 16 : 8;
    const uint8_t evalLine = uint8_t(sl);

    if (cycle >= 1 && cycle <= 64) {
        if (!rendering) return;
        if (cycle == 1) {
            secondary_oam_addr = 0;
            secondary_oam_full = false;
            sprite_eval_tick = 0;
            oam_addr_overflowed = false;
            ninth_sprite_found = false;
        }
        if (cycle & 1) {
            oam_latch = preRender ? secondary_oam[secondary_oam_addr] : 0xFF;
        } else {
            if (!preRender) secondary_oam[secondary_oam_addr] = oam_latch;
            secondary_oam_addr = uint8_t((secondary_oam_addr + 1) & 0x1F);
        }
        oam_read_buffer = 0xFF;
        return;
    }

    if (cycle >= 65 && cycle <= 256) {
        if (cycle == 65) {
            secondary_oam_addr = 0;
            ninth_sprite_found = false;
        }
        if (!rendering) {
            sprite_eval_tick &= 3u; // This half-cycle latch does not survive forced blank.
            return;
        }

        if (cycle & 1) {
            // Half-dot Mode4 split; only a real D5 rise can make
            // the formerly out-of-range buffered byte briefly eligible.
            const uint16_t oldDistance = uint16_t(evalLine) - uint16_t(oam_latch);
            const bool copyBeforeRead = sizeRose && !preRender && (sprite_eval_tick & 3u) == 0
                && !oam_addr_overflowed && !secondary_oam_full && !ninth_sprite_found
                && oldDistance >= 8u && oldDistance < 16u;
            sprite_eval_tick = uint8_t((sprite_eval_tick & 3u) | (copyBeforeRead ? 0x80 : 0));
            oam_latch = oam[oam_addr];
            // Attribute bits 2-4 are not present in the OAM evaluation path on
            // the revision-G PPU targeted by AccuracyCoin.
            if ((oam_addr & 3) == 2) oam_latch &= 0xE7;
            oam_read_buffer = oam_latch;
            return;
        }

        if (oam_addr_overflowed) {
            sprite_eval_tick &= 3u;
            oam_addr = uint8_t((oam_addr + 4) & 0xFC);
            oam_latch = secondary_oam[secondary_oam_addr];
            oam_read_buffer = oam_latch;
            return;
        }

        // If D5 transfers on the even dot, the old secondary latch still
        // feeds the low counter's half-cycle decision until primary OAM
        // replaces it. Keep that decision distinct from the normal copy.
        const uint16_t staleDistance = uint16_t(evalLine) - uint16_t(secondary_oam[secondary_oam_addr]);
        const bool copyAtEvenEdge = sizeRose && !preRender && (sprite_eval_tick & 3u) == 0
            && !secondary_oam_full && !ninth_sprite_found
            && staleDistance >= 8u && staleDistance < 16u;
        const bool lowAdvanceAlreadyLatched = copyAtEvenEdge || (sprite_eval_tick & 0x80u) != 0;
        sprite_eval_tick &= 3u;
        const uint8_t previousOamAddr = oam_addr;
        if (!secondary_oam_full && !preRender) secondary_oam[secondary_oam_addr] = oam_latch;
        const uint8_t secondaryRead = secondary_oam[secondary_oam_addr];

        if (sprite_eval_tick == 0) {
            const uint16_t distance = uint16_t(evalLine) - uint16_t(oam_latch);
            const bool inRange = !preRender && distance < height;
            if (!ninth_sprite_found && inRange) {
                if (!secondary_oam_full) {
                    oam_addr++;
                    secondary_oam_addr = uint8_t((secondary_oam_addr + 1) & 0x1F);
                    if (secondary_oam_addr == 0) {
                        secondary_oam_full = true;
                        secondary_oam_addr_overflowed = true;
                    }
                    if (cycle == 66) next_scanline_sprite_zero = true;
                } else {
                    ninth_sprite_found = true;
                    oam_addr++;
                    status.sprite_overflow = 1;
                }
                sprite_eval_tick = uint8_t((sprite_eval_tick + 1) & 3);
            } else {
                if (cycle == 66) next_scanline_sprite_zero = false;
                if (secondary_oam_full && !ninth_sprite_found) {
                    if ((oam_addr & 3) == 3) oam_addr++;
                    else oam_addr = uint8_t(oam_addr + 5);
                } else {
                    oam_addr = lowAdvanceAlreadyLatched
                        ? uint8_t(oam_addr + 5u) : uint8_t((oam_addr + 4u) & 0xFCu);
                }
            }
        } else {
            if (sprite_eval_tick == 3) {
                const uint16_t distance = uint16_t(evalLine) - uint16_t(oam_latch);
                if (distance < height) {
                    oam_addr = uint8_t(oam_addr + (secondary_oam_full ? 4 : 1));
                } else {
                    oam_addr = uint8_t((oam_addr + 1) & 0xFC);
                }
            } else {
                oam_addr++;
            }
            sprite_eval_tick = uint8_t((sprite_eval_tick + 1) & 3);
            if (!secondary_oam_full && !preRender) {
                secondary_oam_addr = uint8_t((secondary_oam_addr + 1) & 0x1F);
                if (secondary_oam_addr == 0) {
                    secondary_oam_full = true;
                    secondary_oam_addr_overflowed = true;
                }
            }
        }

        if (oam_addr < previousOamAddr && oam_addr < 4) oam_addr_overflowed = true;
        oam_latch = secondaryRead;
        oam_read_buffer = oam_latch;
        return;
    }

    if (cycle >= 257 && cycle <= 320) {
        if (rendering) oam_addr = 0;
        if (cycle == 257) {
            // Snapshot whether this fetch *starts* with OAM2ADDR frozen. A
            // normal fetch also wraps OAM2ADDR near its end; that wrap raises
            // the persistent latch for a later fetch, but must not alter the
            // byte-selection cadence of the fetch already in progress.
            secondary_oam_fetch_frozen = secondary_oam_addr_overflowed;
            // Under normal rendering, dot 255 reset OAM2ADDR to zero. If that
            // reset was skipped because rendering was disabled, preserve both
            // the address and the overflow latch into sprite fetch.
            if (!secondary_oam_addr_overflowed) secondary_oam_addr = 0;
            sprite_eval_tick = 0;
            sprite_count = 8;
            sprite_zero_hit_possible = next_scanline_sprite_zero;
        }
        if (rendering) {
            const uint8_t slot = uint8_t((cycle - 257) >> 3);
            const uint8_t phase = uint8_t((cycle - 257) & 7);
            const uint8_t base = uint8_t(slot << 2);
            if (slot < 8) {
                const bool frozenAtStartOfDot = secondary_oam_fetch_frozen;

                // Preserve the already-certified normal $2004 sprite-fetch
                // cadence. Only the OAM2-overflow path substitutes the live,
                // frozen OAM2 address for all four sprite fields.
                if (frozenAtStartOfDot) {
                    // An overflowed OAM2ADDR inhibits every sprite-fetch
                    // increment, so every OAM read exposes the same byte.
                    // If rendering is re-enabled part-way through the first
                    // four fetch phases, reconstruct the field latches whose
                    // strobes have already elapsed from that same frozen byte.
                    // This mirrors the hardware result (all four object bytes
                    // become the frozen OAM2 value) without disturbing the
                    // normal, already-certified fetch cadence.
                    oam_latch = secondary_oam[secondary_oam_addr];
                    if (phase <= 3) {
                        sprite_scanline[slot].y = oam_latch;
                        if (phase >= 1) sprite_scanline[slot].id = oam_latch;
                        if (phase >= 2) sprite_scanline[slot].attr = oam_latch;
                        if (phase >= 3) {
                            sprite_scanline[slot].x = oam_latch;
                            sprite_x_counter[slot] = oam_latch;
                        }
                    }
                } else {
                    if (phase == 0) sprite_scanline[slot].y = secondary_oam[base];
                    else if (phase == 1) sprite_scanline[slot].id = secondary_oam[uint8_t(base + 1)];
                    else if (phase == 2) sprite_scanline[slot].attr = secondary_oam[uint8_t(base + 2)];
                    else if (phase >= 3) {
                        sprite_scanline[slot].x = secondary_oam[uint8_t(base + 3)];
                        if (phase == 3) sprite_x_counter[slot] = sprite_scanline[slot].x;
                    }
                    oam_latch = secondary_oam[uint8_t(base + std::min<uint8_t>(phase, 3))];
                }

                // OAM2ADDR advances across the first four fetch dots while
                // rendering is active. Forced blanking pauses this counter.
                if (phase <= 3 && !secondary_oam_addr_overflowed) {
                    const uint8_t previous = secondary_oam_addr;
                    secondary_oam_addr = uint8_t((secondary_oam_addr + 1) & 0x1F);
                    if (previous == 0x1F) secondary_oam_addr_overflowed = true;
                }
            }
        }
        oam_read_buffer = oam_latch;
        return;
    }

    if (cycle == 339 && rendering) {
        for (uint8_t i = 0; i < 8; ++i) {
            sprite_counter_counting[i] = sprite_x_counter[i] != 0;
        }
    }
#ifdef CIPHERNES_DEBUG_PPU_BUS
    if (cycle == 339 && scanline < 10) {
        std::fprintf(stderr, "DOT339 sl=%d rend=%d x=%u count=%u lo=%02X hi=%02X spr0=%d\n",
                     int(scanline), rendering ? 1 : 0, unsigned(sprite_x_counter[0]),
                     unsigned(sprite_counter_counting[0]),
                     unsigned(sprite_shifter_pattern_lo[0]),
                     unsigned(sprite_shifter_pattern_hi[0]),
                     sprite_zero_hit_possible ? 1 : 0);
    }
#endif
    if ((cycle == 0 || cycle > 320) && rendering)
        oam_read_buffer = secondary_oam[secondary_oam_addr];
}

uint8_t PPU2C02::fetchExternalPpuBus(uint8_t fetchKind,uint8_t* extraPlane,uint8_t spriteAttr) {
    // The memory sees the high six PPU address pins plus the low byte held by
    // the external 74LS373 latch.  The returned byte then appears on those
    // same low pins, which matters when ALE and /RD overlap.
    uint16_t address = uint16_t((ppu_address_bus & 0x3F00) | ppu_octal_latch);
    // Palette RAM is internal. An external read while v points at $3Fxx is
    // serviced by the underlying nametable address ($2Fxx).
    if (address >= 0x3F00) address = uint16_t(address - 0x1000);
    if (cartridgeUsesFetchHooks && cartridge) {
        cartridge->beforePpuFetch(address, fetchKind, scanline, cycle, 0);
    }
    uint8_t data;
    if(vt03Enabled&&address<0x2000u&&fetchKind>=3&&fetchKind<=6){
        bool bg=fetchKind<=4;uint8_t attr=bg?bg_next_tile_attrib:spriteAttr;
        const unsigned plane=(address>>3)&1u;
        data=cartridgeRaw->vt03Pattern(address,fetchKind,attr,plane);
        if(extraPlane)*extraPlane=(cartridgeRaw->vt03Control()&(bg?2u:4u))?cartridgeRaw->vt03Pattern(address,fetchKind,attr,plane+2u):0u;
    }else{data=ppuRead(address);if(extraPlane)*extraPlane=0u;}
    CN_TRACE("PPU_FETCH", address, data, fetchKind, vram_addr.reg, tram_addr.reg, fine_x);
    if (cartridgeUsesFetchHooks && cartridge) {
        cartridge->afterPpuFetch(address, fetchKind, scanline, cycle, 0, data);
    }
    ppu_address_bus = uint16_t((ppu_address_bus & 0x3F00) | data);
    return data;
}

uint16_t PPU2C02::spritePatternAddress(uint8_t slot, int16_t sl, bool highPlane) const {
    const SpriteEntry& sprite = sprite_scanline[slot];
    // During the pre-render fetch the 8-bit scanline arithmetic observes
    // 261 as $05, which is what permits retained secondary-OAM sprites to be
    // fetched for scanline 0.
    const int16_t spriteLine = (sl == -1) ? 5 : sl;
    uint8_t row = uint8_t(spriteLine - int16_t(sprite.y));
    uint16_t address = 0;

    if (!control.sprite_size) {
        row &= 0x07;
        if (sprite.attr & 0x80) row = uint8_t(7 - row);
        address = uint16_t((control.pattern_sprite ? 0x1000 : 0x0000)
            | (uint16_t(sprite.id) << 4) | row);
    } else {
        if (sprite.attr & 0x80) row = uint8_t(15 - (row & 0x0F));
        else row &= 0x0F;
        uint16_t tile = uint16_t(sprite.id & 0xFE);
        if (row >= 8) {
            tile++;
            row = uint8_t(row - 8);
        }
        address = uint16_t(((sprite.id & 1) ? 0x1000 : 0x0000)
            | (tile << 4) | row);
    }
    if (highPlane) address = uint16_t(address + 8);
    return address;
}

void PPU2C02::prepareExtraSprites(int16_t sl) {
    extraSpriteLine=-1;
    // No primary-OAM evaluation occurs for scanline zero. If the actual
    // first eight latch entries cannot be matched, keep native presentation.
    if (sl<0 || sl>=239 || !renderingEnabled() || !spriteLimitRemovalSupported() ||
        !secondary_oam_full || secondary_oam_fetch_frozen) return;
    const unsigned height=control.sprite_size?16:8;
    unsigned normal=0, next=64;
    for (unsigned i=0;i<64;++i) {
        const uint8_t* s=oam.data()+4*i;
        const int row=sl-int(s[0]);
        if (row<0 || row>=int(height)) continue;
        const auto& physical=sprite_scanline[normal];
        if (physical.y!=s[0] || physical.id!=s[1] ||
            physical.attr!=(s[2]&0xe7u) || physical.x!=s[3]) return;
        if (++normal==8) { next=i+1; break; }
    }
    if (normal!=8 || next>=64) return;
    extraSpritePixels.fill(0xff);
    bool any=false;
    for(unsigned i=next;i<64;++i) {
        const uint8_t* s=oam.data()+i*4;
        int row=sl-int(s[0]);
        if (row<0 || row>=int(height)) continue;
        if (s[2]&0x80) row=int(height)-1-row;
        unsigned tile=s[1], bank=control.pattern_sprite?0x1000u:0u;
        if (height==16) {
            bank=(tile&1u)*0x1000u;
            tile=(tile&0xfeu)+unsigned(row/8);
            row&=7;
        }
        const uint16_t address=uint16_t(bank+tile*16u+unsigned(row));
        uint8_t lo=0,hi=0;
        if(!cartridgeRaw->peekSpritePattern(address,lo) ||
            !cartridgeRaw->peekSpritePattern(uint16_t(address+8),hi)) continue;
        for(unsigned col=0;col<8 && unsigned(s[3])+col<256;++col) {
            const unsigned x=unsigned(s[3])+col;
            if(extraSpritePixels[x]!=0xff) continue;
            const uint8_t bit=uint8_t(1u<<((s[2]&0x40)?col:7-col));
            const uint8_t pixel=uint8_t((lo&bit?1:0)|(hi&bit?2:0));
            if(!pixel) continue;
            extraSpritePixels[x]=uint8_t(0x10u|((s[2]&3u)<<2)|pixel|(s[2]&0x20u));
            any=true;
        }
    }
    if(any) extraSpriteLine=sl+1;
}

void PPU2C02::clockRenderingDataBus(int16_t sl) {
    const auto reverseByte = [](uint8_t b) {
        b = uint8_t((b >> 4) | (b << 4));
        b = uint8_t(((b & 0xCC) >> 2) | ((b & 0x33) << 2));
        return uint8_t(((b & 0xAA) >> 1) | ((b & 0x55) << 1));
    };

    if ((cycle >= 1 && cycle <= 256) || (cycle >= 321 && cycle <= 336)) {
        const uint8_t phase = uint8_t((cycle - 1) & 7);
        switch (phase) {
            case 0:
                if (bg_pattern_fetch_valid) {
                    loadBackgroundShifters();
                    bg_pattern_fetch_valid = false;
                }
                ppu_address_bus = uint16_t(0x2000 | (vram_addr.reg & 0x0FFF));
                break;
            case 1:
                bg_next_tile_id = fetchExternalPpuBus(1);
#ifdef CIPHERNES_DEBUG_PPU_BUS
                if (scanline < 10 && cycle >= 180 && cycle <= 200) {
                    std::fprintf(stderr, "BGNT sl=%d cy=%d id=%02X v=%04X bus=%04X oct=%02X\n",
                                 int(scanline), int(cycle), unsigned(bg_next_tile_id),
                                 unsigned(vram_addr.reg), unsigned(ppu_address_bus), unsigned(ppu_octal_latch));
                }
#endif
                break;
            case 2:
                ppu_address_bus = uint16_t(0x23C0
                    | (vram_addr.nametable_y << 11)
                    | (vram_addr.nametable_x << 10)
                    | ((vram_addr.coarse_y >> 2) << 3)
                    | (vram_addr.coarse_x >> 2));
                break;
            case 3: {
                uint8_t attr = fetchExternalPpuBus(2);
                if (vram_addr.coarse_y & 0x02) attr >>= 4;
                if (vram_addr.coarse_x & 0x02) attr >>= 2;
                bg_next_tile_attrib = uint8_t(attr & 0x03);
                break;
            }
            case 4:
                ppu_address_bus = uint16_t((control.pattern_background ? 0x1000 : 0x0000)
                    + (uint16_t(bg_next_tile_id) << 4) + vram_addr.fine_y);
                break;
            case 5:
                bg_next_tile_lsb = fetchExternalPpuBus(3,vt03Enabled?&vt03.next2:nullptr);
                break;
            case 6:
                ppu_address_bus = uint16_t((control.pattern_background ? 0x1000 : 0x0000)
                    + (uint16_t(bg_next_tile_id) << 4) + vram_addr.fine_y + 8);
                break;
            case 7:
                bg_next_tile_msb = fetchExternalPpuBus(4,vt03Enabled?&vt03.next3:nullptr);
                bg_pattern_fetch_valid = true;
                incrementScrollX();
                break;
        }
    } else if (cycle >= 257 && cycle <= 320) {
        const uint8_t slot = uint8_t((cycle - 257) >> 3);
        const uint8_t phase = uint8_t((cycle - 257) & 7);
        // The RP2C02 gates the input to the object FIFO with the sprite-Y
        // comparator. A rejected retained OAM2 entry still drives both
        // pattern fetches and all mapper-visible bus signals. Qualify the
        // home NTSC path; other chip profiles retain their previous behavior.
        const bool qualifyRange = !palTiming && !dendyTiming && !vsRgbTiming;
        if ((qualifyRange && phase == 1) || (!qualifyRange && cycle == 257))
            sprite_size_latched_for_fetch = control.sprite_size;
        const auto samplePattern = [&](uint8_t kind,uint8_t* extra) -> uint8_t {
            const uint8_t data = fetchExternalPpuBus(kind,extra,sprite_scanline[slot].attr);
            if (!qualifyRange) return data;
            const int row = int(uint8_t(sl == -1 ? preRenderLine() : sl))
                - int(sprite_scanline[slot].y);
            const int lines = sprite_size_latched_for_fetch ? 16 : 8;
            if(row>=0&&row<lines)return data;if(extra)*extra=0u;return 0u;
        };
        switch (phase) {
            case 0:
            case 2:
                ppu_address_bus = uint16_t(0x2000 | (vram_addr.reg & 0x0FFF));
                break;
            case 1:
            case 3:
                (void)fetchExternalPpuBus(1);
                break;
            case 4:
                ppu_address_bus = spritePatternAddress(slot, sl, false);
                break;
            case 5:
                sprite_shifter_pattern_lo[slot] = samplePattern(5,vt03Enabled?&vt03.spr2[slot]:nullptr);
                break;
            case 6:
                ppu_address_bus = spritePatternAddress(slot, sl, true);
                break;
            case 7:
                sprite_shifter_pattern_hi[slot] = samplePattern(6,vt03Enabled?&vt03.spr3[slot]:nullptr);
                if (sprite_scanline[slot].attr & 0x40) {
                    sprite_shifter_pattern_lo[slot] = reverseByte(sprite_shifter_pattern_lo[slot]);
                    sprite_shifter_pattern_hi[slot] = reverseByte(sprite_shifter_pattern_hi[slot]);
                    if(vt03Enabled){vt03.spr2[slot]=reverseByte(vt03.spr2[slot]);vt03.spr3[slot]=reverseByte(vt03.spr3[slot]);}
                }
                break;
        }
    } else if (cycle >= 337 && cycle <= 340) {
        if (cycle == 337 || cycle == 339) {
            ppu_address_bus = uint16_t(0x2000 | (vram_addr.reg & 0x0FFF));
        } else {
            const uint8_t ignored = fetchExternalPpuBus(1);
            if (cycle == 338) bg_next_tile_id = ignored;
        }
    } else if (cycle == 0 && sl != -1) {
        ppu_address_bus = uint16_t((control.pattern_background ? 0x1000 : 0x0000)
            + (uint16_t(bg_next_tile_id) << 4) + vram_addr.fine_y);
    }
}

void PPU2C02::clockPpuDataBus(int16_t sl) {
    const bool rendering = renderingEnabled();
    const bool renderLine = (sl >= -1 && sl < 240);
    const bool blank = !rendering || (scanline >= 240 && scanline < preRenderLine());

    // The five-latch $2007 read/write machines spend virtually every PPU dot
    // in this stable idle state.  Bypass their propagation work until a CPU
    // register access actually starts one of the machines.  Rendering bus
    // activity is still performed on every original dot, including the exact
    // ALE latch timing; only the provably inert CPU-I/O machinery is skipped.
    const bool ioMachineIdle = !ppu_2007_io_active;
    if (ioMachineIdle) {
        if (!rendering) {
            ppu_address_bus = uint16_t(vram_addr.reg & 0x3FFF);
            return;
        }
        if (!renderLine) return;

        clockRenderingDataBus(sl);
        // Rendering asserts ALE on odd dots after selecting the new PAR
        // address.  Capture AD0-AD7 at the same point as the full path.
        if (cycle & 1) ppu_octal_latch = uint8_t(ppu_address_bus);
        return;
    }
    // A simultaneous ALE + /RD pulse feeds the external data byte back into
    // the 74LS373 low-address latch.  The latch can retain that feedback for
    // the following rendering ALE dot instead of immediately accepting the
    // PAR's new low byte.  This is the phase-sensitive behavior exercised by
    // AccuracyCoin's "ALE + Read" test.
    const bool preserveFeedbackLatch = ppu_2007_feedback_hold;
    ppu_2007_feedback_hold = false;

    uint8_t earlyReadPhase = uint8_t(ppu_2007_read_pending >> 4);
    uint8_t externalReadDelay = uint8_t(ppu_2007_read_pending & 0x0F);
    const bool earlyReadAle = earlyReadPhase == 3;
    const bool earlyReadBufferClock = earlyReadPhase == 1;
    if (earlyReadPhase > 0) earlyReadPhase--;
    if (externalReadDelay > 0 && --externalReadDelay == 0) ppu_2007_read_sr = true;
    ppu_2007_read_pending = uint8_t((earlyReadPhase << 4) | externalReadDelay);
    if (ppu_2007_write_pending > 0 && --ppu_2007_write_pending == 0) {
        ppu_2007_write_sr = true;
    }

    // Full-clock half of the two five-latch $2007 state machines.
    ppu_2007_read_latches[0] = ppu_2007_read_sr ? 1 : 0;
    ppu_2007_read_latches[2] = ppu_2007_read_latches[1] ? 0 : 1;
    ppu_2007_read_latches[4] = ppu_2007_read_latches[3] ? 0 : 1;
    const bool readBufferClock = ppu_2007_read_latches[4] && !ppu_2007_read_latches[2];
    const bool readAle = !ppu_2007_read_latches[4] && ppu_2007_read_latches[2];

    ppu_2007_write_latches[0] = ppu_2007_write_sr ? 1 : 0;
    ppu_2007_write_latches[2] = ppu_2007_write_latches[1] ? 0 : 1;
    ppu_2007_write_latches[4] = ppu_2007_write_latches[3] ? 0 : 1;
    const bool writeAle = !ppu_2007_write_latches[4] && ppu_2007_write_latches[2];
    const bool previousWriteDataPhase = ppu_2007_write_latches[1]
        && !ppu_2007_write_latches[3];

    const bool normalAle = rendering && renderLine && (cycle & 1);
    const bool normalRead = rendering && renderLine && !(cycle & 1);
    const bool readLine = earlyReadBufferClock || readBufferClock || normalRead;
    const bool ale = earlyReadAle || readAle || writeAle || normalAle;
#ifdef CIPHERNES_DEBUG_PPU_BUS
    if (readAle || readBufferClock || writeAle) {
        std::fprintf(stderr, "SM sl=%d cy=%d rALE=%d rBUF=%d wALE=%d nALE=%d nRD=%d v=%04X bus=%04X oct=%02X\n",
                     int(scanline), int(cycle), readAle ? 1 : 0, readBufferClock ? 1 : 0,
                     writeAle ? 1 : 0, normalAle ? 1 : 0, normalRead ? 1 : 0,
                     unsigned(vram_addr.reg), unsigned(ppu_address_bus), unsigned(ppu_octal_latch));
    }
#endif

    if ((earlyReadAle || readAle || writeAle) && !readLine) {
        ppu_address_bus = uint16_t(vram_addr.reg & 0x3FFF);
        ppu_octal_latch = uint8_t(ppu_address_bus);
    }

    // A second $2006 write does not copy t to v at the CPU register boundary.
    // It reaches the video address path a few PPU clocks later.
    if (pending_vram_copy_delay > 0) {
        pending_vram_copy_delay--;
        if (pending_vram_copy_delay == 0) {
#ifdef CIPHERNES_DEBUG_PPU_BUS
            std::fprintf(stderr, "COPYV sl=%d cy=%d old=%04X new=%04X bus=%04X oct=%02X RD=%d ALE=%d\n",
                         int(scanline), int(cycle), unsigned(vram_addr.reg), unsigned(tram_addr.reg),
                         unsigned(ppu_address_bus), unsigned(ppu_octal_latch), readLine ? 1 : 0, ale ? 1 : 0);
#endif
            vram_addr.reg = tram_addr.reg;
            // Pattern fetches drive their own external address. A CPU scroll
            // reload changes v, but cannot drive v's nametable high bits over
            // the selected background/sprite pattern-generator pins while
            // the low byte is held by the board's external address latch.
            const bool bgFetchWindow = !dendyTiming && !vsRgbTiming
                && ((cycle >= 1 && cycle <= 256) || (cycle >= 321 && cycle <= 336));
            const bool spriteFetchWindow = cycle >= 257 && cycle <= 320;
            const bool patternBus = rendering && renderLine
                && (bgFetchWindow || spriteFetchWindow) && ((cycle - 1) & 7) >= 4;
            if (!patternBus) ppu_address_bus = uint16_t(vram_addr.reg & 0x3FFF);
        }
    }

    if (!rendering) ppu_address_bus = uint16_t(vram_addr.reg & 0x3FFF);

    // When ALE and /RD are both active, the value already on the shared pins
    // feeds back into the octal latch before the rendering PAR is selected.
    if (ale && readLine) ppu_octal_latch = uint8_t(ppu_address_bus);

    if (rendering && renderLine) clockRenderingDataBus(sl);

    if (ale && !readLine && !preserveFeedbackLatch) ppu_octal_latch = uint8_t(ppu_address_bus);

    // The delayed $2007 buffer read happens after the rendering address mux.
    if (earlyReadBufferClock) {
        ppu_data_buffer = fetchExternalPpuBus();
        if (ale) {
            // fetchExternalPpuBus() leaves the returned data on AD0-AD7. With
            // ALE still asserted, that byte is immediately captured by the
            // external address latch and remains there through the next dot.
            ppu_octal_latch = uint8_t(ppu_address_bus);
            ppu_2007_feedback_hold = true;
        }
    }
    if (readBufferClock) (void)fetchExternalPpuBus();

    // Half-clock propagation.
    ppu_2007_read_latches[1] = ppu_2007_read_latches[0] ? 0 : 1;
    ppu_2007_read_latches[3] = ppu_2007_read_latches[2] ? 0 : 1;
    if (!ppu_2007_read_latches[3]) ppu_2007_read_sr = false;

    ppu_2007_write_latches[1] = ppu_2007_write_latches[0] ? 0 : 1;
    ppu_2007_write_latches[3] = ppu_2007_write_latches[2] ? 0 : 1;
    if (!ppu_2007_write_latches[3]) ppu_2007_write_sr = false;
    const bool writeDataPhase = ppu_2007_write_latches[1]
        && !ppu_2007_write_latches[3];
    if (writeDataPhase) {
        // An already sampled CRAM cell cannot be recolored retroactively by
        // the CPU write port. Snapshot only matching in-flight addresses;
        // other pixels and grayscale/tint pins keep their normal timing.
        if (!palTiming && !dendyTiming && !vsRgbTiming &&
            (ppu_address_bus & 0x3f00u) == 0x3f00u && sl >= 0 && sl < 240) {
            const uint8_t entry = uint8_t(mirrorPaletteAddr(ppu_address_bus) & 31);
            const uint8_t old = tbl_palette[entry] & 63;
            if (old != (ppu_2007_write_data & 63))
                for (uint8_t &tag : video_palette_pipeline)
                    if (tag == entry) tag = uint8_t(0x80 | old);
        }
        // With ALE low during a rendering fetch, the external 74LS373
        // still drives the low VRAM address pins. A sampled VRAM byte on
        // the multiplexed data pins is not a new address.
        // This deliberately does not model ALE-high overlap or internal CRAM.
        const bool stableExternalWrite = normalRead && !ale
            && (ppu_address_bus & 0x3F00u) != 0x3F00u;
        const uint16_t writeAddress = stableExternalWrite
            ? uint16_t((ppu_address_bus & 0x3F00u) | ppu_octal_latch)
            : ppu_address_bus;
        ppuWrite(writeAddress, ppu_2007_write_data);
    }

    if (previousWriteDataPhase || earlyReadBufferClock) {
        if (blank) vram_addr.reg = uint16_t(vram_addr.reg + (control.increment_mode ? 32 : 1));
        else {
            // See NESdev PPU scrolling, "$2007 reads and writes". Model
            // simultaneous ordinary and CPU-I/O counter clocks as one pulse.
            // The rendering bus has already clocked X; Y at dot 256 follows
            // this function. Do not clock either counter twice on that dot.
            const bool normalX = ((cycle >= 1 && cycle <= 256)
                || (cycle >= 321 && cycle <= 336)) && (cycle & 7) == 0;
            if (!normalX) incrementScrollX();
            if (cycle != 256) incrementScrollY();
        }
    }

    // Re-arm the common idle fast path only after both latch halves and every
    // delayed operation have returned to their exact stable state.
    ppu_2007_io_active =
        ppu_2007_feedback_hold
        || ppu_2007_read_pending != 0
        || ppu_2007_read_sr
        || ppu_2007_write_pending != 0
        || ppu_2007_write_sr
        || pending_vram_copy_delay != 0
        || ppu_2007_read_latches[0] != 0
        || ppu_2007_read_latches[1] != 1
        || ppu_2007_read_latches[2] != 0
        || ppu_2007_read_latches[3] != 1
        || ppu_2007_read_latches[4] != 0
        || ppu_2007_write_latches[0] != 0
        || ppu_2007_write_latches[1] != 1
        || ppu_2007_write_latches[2] != 0
        || ppu_2007_write_latches[3] != 1
        || ppu_2007_write_latches[4] != 0;
}

static constexpr uint32_t decodeHomeOutputColor(uint8_t index, uint8_t outputMask, bool palTiming) {
    if ((outputMask & 1)) index = uint8_t(index & 0x30);
    // The 2C02 color-emphasis pins attenuate the non-emphasized phases of
    // the composite signal. Decode the output color when PPUMASK or a
    // palette byte changes, not in the per-pixel rendering hot path.
    // This RGB approximation preserves the base palette when no emphasis is
    // selected and gives the host a distinct output for emphasis states.
    uint32_t rgb = kNesPalette[index];
    uint8_t emphasis = uint8_t(outputMask >> 5);
    // RP2C07 swaps red/green emphasis pins relative to the 2C02.
    if (palTiming) emphasis = uint8_t((emphasis & 4u) | ((emphasis & 1u) << 1) | ((emphasis & 2u) >> 1));
    if (emphasis) {
        uint32_t r = (rgb >> 16) & 0xFFu;
        uint32_t g = (rgb >> 8) & 0xFFu;
        uint32_t b = rgb & 0xFFu;
        // Emphasizing R reduces G/B; emphasizing G reduces R/B;
        // emphasizing B reduces R/G. Multiple emphasis bits combine.
        if (emphasis & 1u) { g = (g * 3u + 2u) / 4u; b = (b * 3u + 2u) / 4u; }
        if (emphasis & 2u) { r = (r * 3u + 2u) / 4u; b = (b * 3u + 2u) / 4u; }
        if (emphasis & 4u) { r = (r * 3u + 2u) / 4u; g = (g * 3u + 2u) / 4u; }
        rgb = (r << 16) | (g << 8) | b;
    }
    return 0xFF000000u | rgb;
}

// Every RGB result is a pure function of the six-bit DAC sample, four
// output mask bits and the region's emphasis-pin wiring. Generate the exact
// existing integer conversion at compile time. In-flight palette samples
// still use the current mask at emission; there is no cached emulated state.
using HomeOutputTable = std::array<std::array<std::array<uint32_t, 64>, 16>, 2>;
static constexpr HomeOutputTable makeHomeOutputTable() {
    HomeOutputTable table{};
    for (unsigned region = 0; region < 2; ++region)
        for (unsigned mode = 0; mode < 16; ++mode)
            for (unsigned index = 0; index < 64; ++index)
                table[region][mode][index] = decodeHomeOutputColor(
                    uint8_t(index), uint8_t(((mode & 14u) << 4) | (mode & 1u)), region != 0);
    return table;
}
static constexpr auto kHomeOutputTable = makeHomeOutputTable();

static inline uint32_t decodeOutputColor(uint8_t index, uint8_t outputMask, uint8_t vsPpuModel, bool palTiming) {
    if (vs_ppu::valid(vsPpuModel)) {
        if (outputMask & 1) index = uint8_t(index & 0x30);
        return vs_ppu::color(vsPpuModel, index, outputMask >> 5);
    }
    const unsigned mode = ((outputMask >> 4) & 14u) | (outputMask & 1u);
    return kHomeOutputTable[palTiming][mode][index];
}

void PPU2C02::updatePaletteColorCacheEntry(uint8_t addr) {
    addr &= 0x1F;
    palette_color_cache[addr] = decodeOutputColor(tbl_palette[addr] & 0x3F,mask.reg,vsPpuModel, (palTiming || dendyTiming));
}

void PPU2C02::rebuildPaletteColorCache() {
    for (uint8_t addr = 0; addr < 32; ++addr) {
        updatePaletteColorCacheEntry(addr);
    }
}

uint8_t PPU2C02::pixelPaletteAddress(uint8_t palette, uint8_t pixel) {
    // Hot path: palette bytes and grayscale conversion are decoded only when
    // either input changes, leaving one canonical-address lookup per pixel.
    uint8_t addr = uint8_t(((uint16_t(palette) << 2) + uint16_t(pixel)) & 0x1F);
    if ((addr & 0x13) == 0x10) addr = uint8_t(addr & 0x0F);
    return addr;
}


// ------------------------------------------------------------
// Main PPU clock
// ------------------------------------------------------------

void PPU2C02::clock() {
    const bool sizeRose = pending_sprite_size_steps == 1
        && (pending_sprite_size_value & 0x20u) != 0
        && !control.sprite_size && !palTiming && !dendyTiming && !vsRgbTiming;
    const bool patternBankRelease = pending_sprite_size_steps == 3;
    if (patternBankRelease) {
        control.reg = uint8_t((control.reg & 0xE7u) | (pending_sprite_size_value & 0x18u));
        pending_sprite_size_value = pending_sprite_size_steps = 0;
    } else if (pending_sprite_size_steps && --pending_sprite_size_steps == 0) {
        control.reg = uint8_t((control.reg & 0xDFu) | (pending_sprite_size_value & 0x20u));
        if (pending_sprite_size_value & 0x80u) pending_sprite_size_steps = 3;
        else pending_sprite_size_value = 0;
    }
    if (compositeCapture) compositePhase = (compositePhase + 8) % 12;
    // Sample the external address held from the previous dot before this dot's
    // internal address generator updates it. This aligns mapper observation
    // with the PPU's external address/data bus phase.
    if (cartridgeUsesPpuAddressBus) {
        cartridgeRaw->ppuAddressBus(uint16_t(ppu_address_bus & 0x3FFF));
    }

    // PA12 is live during the second half of a CHR fetch; the low
    // address remains on the motherboard octal latch. Leave nametable,
    // 8x16 sprite, blank, and foreign-chip paths alone.
    if (patternBankRelease && renderingEnabled()
        && (scanline < 240 || scanline == preRenderLine())
        && ((cycle & 7) == 6 || (cycle & 7) == 0)) {
        const bool bg = (cycle >= 1 && cycle <= 256) || (cycle >= 321 && cycle <= 336);
        const bool obj = cycle >= 257 && cycle <= 320 && !control.sprite_size;
        if (bg || obj)
            ppu_address_bus = uint16_t((ppu_address_bus & 0xEFFFu) |
                ((bg ? control.pattern_background : control.pattern_sprite) ? 0x1000u : 0u));
    }

    oam_read_buffer_prev = oam_read_buffer;
    status.unused = uint8_t((status.unused & 0x1E) | status.sprite_overflow);

    if (ppu_open_bus_decay_active_bits != 0 && ++ppu_open_bus_elapsed >= ppu_open_bus_next_decay) {
        syncOpenBusDecay();
        scheduleOpenBusDecay();
    }

    auto applyPendingMask = [&]() {
        if (pending_mask_delay > 0) {
            pending_mask_delay--;
            if (pending_mask_delay == 0) {
                const bool oldRendering = (mask.render_background || mask.render_sprites);
                const bool newRendering = (pending_mask_reg & 0x18) != 0;
                const bool inEvalRange = (scanline >= 0 && scanline < 240) || scanline == preRenderLine();
                if (oldRendering && !newRendering && inEvalRange) {
                    bg_pattern_fetch_valid = false;
                    if (cycle >= 1 && cycle <= 64) {
                        oam_corruption_row = uint8_t((cycle >> 1) & 0x1F);
                    } else if (cycle >= 65 && cycle <= 256) {
                        oam_corruption_row = uint8_t(((sprite_count + 3) & ~0x03) & 0x1F);
                    } else if (cycle >= 257 && cycle <= 320) {
                        oam_corruption_row = uint8_t((((cycle - 257) / 8) * 4) & 0x1F);
                    } else {
                        oam_corruption_row = 0;
                    }
                    oam_corruption_pending = true;
                }
                if (!oldRendering && newRendering && inEvalRange) {
                    if (scanline == preRenderLine() && cycle > 66) {
                        scanline0_sprite_eval_enable = true;
                    }
                }
                const bool outputColorChanged = ((mask.reg ^ pending_mask_reg) & 0xE1u) != 0;
                mask.reg = pending_mask_reg;
                if (outputColorChanged) rebuildPaletteColorCache();
#ifdef CIPHERNES_DEBUG_PPU_BUS
                if (scanline < 10) {
                    std::fprintf(stderr, "MASK sl=%d cy=%d old=%d new=%d x=%u count=%u lo=%02X hi=%02X spr0=%d\n",
                                 int(scanline), int(cycle), oldRendering ? 1 : 0,
                                 newRendering ? 1 : 0, unsigned(sprite_x_counter[0]),
                                 unsigned(sprite_counter_counting[0]),
                                 unsigned(sprite_shifter_pattern_lo[0]),
                                 unsigned(sprite_shifter_pattern_hi[0]),
                                 sprite_zero_hit_possible ? 1 : 0);
                }
#endif
            }
        }
    };

    // Visible scanlines: 0..239
    // Post-render: 240
    // VBlank: 241..260
    // Pre-render: 261

    // Convert internal scanline to OLC-style pre-render (-1)
    int16_t sl = scanline;
    if (sl == preRenderLine()) sl = -1;

    // Sample the odd-frame shortening decision late enough for precisely
    // timed PPUMASK writes, but preserve the final pre-render bus phase. The
    // shortened clock is consumed as the next visible scanline's idle dot.
    const bool oddFrameRenderEnabled = pending_mask_delay > 0
        ? ((pending_mask_reg & 0x18) != 0)
        : (mask.render_background || mask.render_sprites);
    if (sl == -1 && cycle == 339) {
        odd_frame_skip_pending = !palTiming && !dendyTiming && !vsRgbTiming && odd_frame && oddFrameRenderEnabled;
    }
    if (sl == 0 && cycle == 0 && odd_frame_skip_pending) {
        cycle = 1;
        odd_frame_skip_pending = false;
    }

    // Clear vblank at pre-render
    if (sl == -1 && cycle == 1) {
        vblank_nmi_suppressed = true;
        nmi_output = false;
        status.sprite_zero_hit = 0;
        status.sprite_overflow = 0;
        sprite_zero_hit_pending = false;
        sprite_zero_hit_pending2 = false;
        scanline0_sprite_eval_enable = false;

        // Clear sprite shifters
        sprite_shifter_pattern_lo.fill(0);
        sprite_shifter_pattern_hi.fill(0);
        if(vt03Enabled){vt03.spr2.fill(0);vt03.spr3.fill(0);}
    }
    if (sl == -1 && cycle == 2) {
        status.vertical_blank = 0;
        vblank_nmi_suppressed = false;
    }

    // RP2C07 refreshes OAM during late vblank even when rendering is disabled.
    // Preserve the RAM contents while advancing its address once per two dots.
    if (palOamRefreshActive() && cycle != 0 && (cycle & 1) == 0) ++oam_addr;
    // On the NTSC 2C02, the eight pre-render refresh accesses can transfer
    // the selected OAM row into row zero. This is a different direction
    // from the forced-blanking row corruption handled later in clock().
    if (!legacyPreRenderOam && sl == -1 && cycle >= 1 && cycle <= 8 && renderingEnabled()
        && !palTiming && !dendyTiming && !vsRgbTiming && (oam_addr & 0xF8)) {
        const unsigned col = unsigned(cycle - 1);
        oam[col] = oam[(oam_addr & 0xF8u) + col];
    }
    clockSpriteEvaluation(sl, sizeRose);

    // A register callback follows the PPU sample at M2 rise. The high
    // interval ends between the first and second subsequent output samples
    // (~1.875 NTSC / 1.9 PAL dots). Test the saved pending phase before
    // emitting that second pixel; rendering enables keep their existing edge.
    if (pending_mask_delay == 2 && !vsRgbTiming && !dendyTiming &&
        ((mask.reg ^ pending_mask_reg) & 0x60u)) {
        mask.reg = uint8_t((mask.reg & 0x9Fu) | (pending_mask_reg & 0x60u));
        rebuildPaletteColorCache();
    }

    // Shift the video-output pipeline independently of the sprite/background
    // logic. Pixel 0 is emitted at dot 4, not dot 1 (2C02 internal pipeline).
    // Select the palette colour at emission time: asynchronous grayscale
    // changes affect the pixel already travelling towards the video pins.
    if (sl >= 0 && sl < 240 && cycle >= 1 && cycle <= 256 + VideoOutputDelay) {
        if (cycle > VideoOutputDelay) {
            const int x = cycle - 1 - VideoOutputDelay;
            // The 2C07's fixed black border intrudes into the nominal
            // picture by one top scanline and two pixels on either side.
            // This is video output only: the PPU still evaluates sprites,
            // fetches background data and updates status at those positions.
            const bool palBorder = palTiming && (sl == 0 || x < 2 || x >= 254);
            const uint8_t tag = video_palette_pipeline[0];
            const bool sampled = (tag & 0x80u) != 0;
            if(vt03Enabled){
                const uint16_t v=vt03.video[0];
                frame[size_t(sl)*256+size_t(x)]=(v&0x1000u)?vt03_video::color(v):decodeOutputColor(v&63u,mask.reg,vsPpuModel,(palTiming||dendyTiming));
            }else frame[size_t(sl) * 256 + size_t(x)] = palBorder ? 0xFF000000u :
                (sampled ? decodeOutputColor(tag & 63, mask.reg, vsPpuModel, (palTiming || dendyTiming)) : palette_color_cache[tag]);
            if (presentationActive()) {
                if (presentationPixelsWritten == 0) presentationFrameValid = false;
                ++presentationPixelsWritten;
                const uint8_t extra=extraSpritePipeline[0];
                const bool supplemental=spriteLimitRemovalEnabled && spriteLimitRemovalSupported() && extra!=0xff;
                const uint8_t index=supplemental ? tbl_palette[extra & 0x1f] & 63 :
                    (sampled ? tag & 63 : tbl_palette[tag] & 63);
                const unsigned pos=size_t(sl)*256+size_t(x);
                enhancedFrame[pos]=palBorder ? 0xff000000u :
                    customPaletteEnabled && customPaletteSupported() ?
                        ciphernes_palette::color(customPalette,index,mask.reg,palTiming||dendyTiming) :
                        supplemental ? palette_color_cache[extra&0x1f] : frame[pos];
            }
            if (compositeCapture&&!vt03Enabled) {
                if (compositePixelsWritten == 0) compositeFrameValid = false;
                ++compositePixelsWritten;
                const uint8_t color = (sampled ? tag & 63 : tbl_palette[tag]) & (mask.grayscale ? 0x30 : 0x3f);
                compositeCodes[size_t(sl)*256+size_t(x)] = uint16_t(color | ((mask.reg >> 5) << 6) | (compositePhase << 9));
            }
        }
        if (spriteLimitRemovalEnabled) {
            extraSpritePipeline[0]=extraSpritePipeline[1];
            extraSpritePipeline[1]=extraSpritePipeline[2];
            extraSpritePipeline[2]=0xff;
        }
        video_palette_pipeline[0] = video_palette_pipeline[1];
        video_palette_pipeline[1] = video_palette_pipeline[2];
        video_palette_pipeline[2] = 0;
        if(vt03Enabled){vt03.video[0]=vt03.video[1];vt03.video[1]=vt03.video[2];vt03.video[2]=0;}
    }
    const bool visiblePixel = sl >= 0 && sl < 240 && cycle >= 1 && cycle <= 256;
    // On the RP2C02G, the vertical visibility transition after pre-render
    // reaches the background output latch one dot later than horizontal
    // visibility on subsequent lines. Only this background sample is
    // transparent; sprite selection and forced-blank palette output are
    // independent paths. Do not infer equivalent behavior on other chips.
    const bool firstLineBgClosed = sl == 0 && cycle == 1
        && !palTiming && !dendyTiming && !vsRgbTiming;
    auto pixelMask = mask;
    // While sprites keep the NTSC 2C02 rendering machinery running, the
    // per-layer background visibility gate leads the shared mask commit.
    // Do not move fetch/OAM/forced-blank or the sprite-zero status latch.
    if (!palTiming && !dendyTiming && !vsRgbTiming &&
        pending_mask_delay && pending_mask_delay <= 2 &&
        (mask.reg & pending_mask_reg & 0x10u)) {
        pixelMask.reg = uint8_t((pixelMask.reg & ~0x08u) |
                                (pending_mask_reg & 0x08u));
    }
    if (visiblePixel) {
        // Sprite zero owns priority over all later OAM slots. Its hit-status
        // circuit sees the pre-shift inputs, not the post-shift video sample.
        if (mask.render_sprites && (cycle > 8 || mask.render_sprites_left)) {
            sprite_zero_being_rendered = sprite_count != 0 && !sprite_counter_counting[0]
                && ((sprite_shifter_pattern_lo[0] | sprite_shifter_pattern_hi[0] | (vt03Enabled?(vt03.spr2[0]|vt03.spr3[0]):0u)) & 0x80);
            if (mask.render_background && !firstLineBgClosed && sprite_zero_hit_possible && sprite_zero_being_rendered
                && !status.sprite_zero_hit && !sprite_zero_hit_pending && !sprite_zero_hit_pending2
                && (cycle > 9 || (mask.render_background_left && mask.render_sprites_left))
                && ((bg_shifter_pattern_lo | bg_shifter_pattern_hi | (vt03Enabled?(vt03.bg2|vt03.bg3):0u)) & (0x8000u >> fine_x))) {
#ifdef CIPHERNES_DEBUG_SPRITE0
                if (cycle >= 248) {
                    const uint16_t bit = uint16_t(0x8000u >> fine_x);
                    const unsigned bg = ((bg_shifter_pattern_hi & bit) ? 2u : 0u) | ((bg_shifter_pattern_lo & bit) ? 1u : 0u);
                    const unsigned sp = ((sprite_shifter_pattern_hi[0] & 0x80) ? 2u : 0u) | ((sprite_shifter_pattern_lo[0] & 0x80) ? 1u : 0u);
                    std::fprintf(stderr, "SPR0 sl=%d cy=%d sprx=%u bg=%u spr=%u status=%02X\n",
                                 int(sl), int(cycle), unsigned(sprite_scanline[0].x), bg, sp, unsigned(status.reg));
                }
#endif
                // A sprite at X=$FF does not hit on the final dot.
                if (cycle < 256 || sprite_scanline[0].x != 0xFF)
                    sprite_zero_hit_pending = true;
            }
        }
        // The forced-blank palette selector still samples before the data bus
        // advances v. Shifting this path by a dot breaks CPU-timed color bars.
        if (!(mask.reg & 0x18)) {
            const bool forcedPalette = (vram_addr.reg & 0x3F00u) == 0x3F00u;
            video_palette_pipeline[2] = forcedPalette
                ? uint8_t(mirrorPaletteAddr(vram_addr.reg) & 0x1Fu)
                : pixelPaletteAddress(0,0);
            if(vt03Enabled)vt03.video[2]=vt03.sample(forcedPalette?uint8_t(vram_addr.reg):0u,(cartridgeRaw->vt03Control()&128u)!=0);
        }
    }
    applyPendingMask();

    if ((mask.render_background || mask.render_sprites) && sl >= -1 && sl < 240) {
        if ((cycle >= 2 && cycle < 258) || (cycle >= 321 && cycle < 338)) {
            updateShifters(cycle < 257);
        }
    }

    // Fetch commits follow the shifter edge on a dot. Keeping that ordering
    // is observable when a hybrid nametable fetch supplies a one-pixel tile.
    clockPpuDataBus(sl);
    if (spriteLimitRemovalEnabled && cycle==320) prepareExtraSprites(sl);

    // The video commutator samples the shifted pattern data, independently
    // of the sprite-zero status circuit. Keep the full three-dot output
    // pipeline (also used for palette-address forced blanking and grayscale).
    if (visiblePixel && (pixelMask.reg & 0x18)) {
        uint8_t bg_pixel = 0;
        uint8_t bg_palette = 0;

        if (pixelMask.render_background && !firstLineBgClosed) {
            const uint16_t bit_mux = 0x8000 >> fine_x;
            uint8_t p0 = (bg_shifter_pattern_lo & bit_mux) ? 1 : 0;
            uint8_t p1 = (bg_shifter_pattern_hi & bit_mux) ? 1 : 0;
            bg_pixel = (p1 << 1) | p0;
            if(vt03Enabled){if(vt03.bg2&bit_mux)bg_pixel|=4u;if(vt03.bg3&bit_mux)bg_pixel|=8u;}

            uint8_t a0 = (bg_shifter_attrib_lo & bit_mux) ? 1 : 0;
            uint8_t a1 = (bg_shifter_attrib_hi & bit_mux) ? 1 : 0;
            bg_palette = (a1 << 1) | a0;

            // Left-side masking
            if (cycle <= 8 && !pixelMask.render_background_left) {
                bg_pixel = 0;
                bg_palette = 0;
            }
        }

        uint8_t spr_pixel = 0;
        uint8_t spr_palette = 0;
        uint8_t spr_priority = 0;

        if (pixelMask.render_sprites) {
            if (cycle <= 8 && !pixelMask.render_sprites_left) {
                // masked
            } else {
                const uint8_t activeSprites = std::min<uint8_t>(sprite_count, 8);
                if (activeSprites >= 4&&!vt03Enabled) {
                    unsigned eligible = ciphernes_sprite_lanes::eligible(
                        sprite_shifter_pattern_lo, sprite_shifter_pattern_hi,
                        sprite_counter_counting, activeSprites);
                    while (eligible) {
                        const unsigned i = unsigned(__builtin_ctz(eligible));
                        eligible &= eligible - 1u;
                        // Keep existing out-of-picture filtering and OAM
                        // priority. The mask only removes transparent/held lanes.
                        if (sprite_scanline[i].y >= 240) continue;
                        const uint8_t p0 = (sprite_shifter_pattern_lo[i] & 0x80) ? 1 : 0;
                        const uint8_t p1 = (sprite_shifter_pattern_hi[i] & 0x80) ? 1 : 0;
                        spr_pixel = (p1 << 1) | p0;
                        spr_palette = (sprite_scanline[i].attr & 0x03) + 0x04;
                        spr_priority = (sprite_scanline[i].attr & 0x20) ? 1 : 0;
                        break;
                    }
                } else {
                    // Sparse scanlines retain the scalar early-exit path.
                    for (uint8_t i=0;i<activeSprites;++i) {
                        if (sprite_scanline[i].y >= 240 || sprite_counter_counting[i]) continue;
                        const uint8_t p0 = (sprite_shifter_pattern_lo[i] & 0x80) ? 1 : 0;
                        const uint8_t p1 = (sprite_shifter_pattern_hi[i] & 0x80) ? 1 : 0;
                        uint8_t p = (p1 << 1) | p0;
                        if(vt03Enabled){if(vt03.spr2[i]&0x80u)p|=4u;if(vt03.spr3[i]&0x80u)p|=8u;}
                        if (!p) continue;
                        spr_pixel=p; spr_palette=(sprite_scanline[i].attr & 3u)+4;
                        spr_priority=(sprite_scanline[i].attr & 0x20u)?1:0;
                        break;
                    }
                }
            }
        }

        // Some old emulator-oriented previews place sprite zero's only
        // nontransparent pixel at x=255. Hardware excludes this edge.
        // Only explicitly selected opt-in profiles allow the *actual* final
        // pixel coincidence, after the visible shifter sample. Do not force
        // status for a transparent layer or another sprite.
        if (cycle==256 && legacyRightEdgeSpriteHit && pixelMask.render_sprites && pixelMask.render_background
            && sprite_zero_hit_possible && sprite_count && !sprite_counter_counting[0]
            && ((sprite_shifter_pattern_lo[0] | sprite_shifter_pattern_hi[0]) & 0x80u)
            && bg_pixel && !status.sprite_zero_hit && !sprite_zero_hit_pending && !sprite_zero_hit_pending2)
            sprite_zero_hit_pending=true;
        uint8_t final_pixel = 0;
        uint8_t final_palette = 0;
#ifdef CIPHERNES_DEBUG_PPU_BUS
        if (((sl == 4 || sl == 5) && cycle >= 190 && cycle <= 210)
            || (sl == 4 && cycle >= 145 && cycle <= 185)) {
            std::fprintf(stderr, "PIX sl=%d cy=%d bg=%u spr=%u spr0poss=%d spr0rend=%d sx=%u sc=%u lo=%02X hi=%02X\n",
                         int(sl), int(cycle), unsigned(bg_pixel), unsigned(spr_pixel),
                         sprite_zero_hit_possible ? 1 : 0, sprite_zero_being_rendered ? 1 : 0,
                         unsigned(sprite_scanline[0].x), unsigned(sprite_counter_counting[0]),
                         unsigned(sprite_shifter_pattern_lo[0]), unsigned(sprite_shifter_pattern_hi[0]));
        }
#endif

        if (bg_pixel == 0 && spr_pixel == 0) {
            final_pixel = 0;
            final_palette = 0;
        } else if (bg_pixel == 0 && spr_pixel > 0) {
            final_pixel = spr_pixel;
            final_palette = spr_palette;
        } else if (bg_pixel > 0 && spr_pixel == 0) {
            final_pixel = bg_pixel;
            final_palette = bg_palette;
        } else {
            // Both non-zero
            if (spr_priority == 0) {
                final_pixel = spr_pixel;
                final_palette = spr_palette;
            } else {
                final_pixel = bg_pixel;
                final_palette = bg_palette;
            }
        }
        if(vt03Enabled){uint8_t mode=cartridgeRaw->vt03Control();bool sprite=final_palette>=4u;uint8_t index=vt03_video::select(sprite,final_palette&3u,final_pixel,(mode&6u)!=0);vt03.video[2]=vt03.sample(index,(mode&128u)!=0);}
        else video_palette_pipeline[2] = pixelPaletteAddress(final_palette, final_pixel);
        // A physical opaque sprite always wins the OAM priority contest,
        // even when its behind-background bit subsequently hides it.
        if (spriteLimitRemovalEnabled && extraSpriteLine==sl && !spr_pixel &&
            pixelMask.render_sprites && (cycle>8 || pixelMask.render_sprites_left)) {
            const uint8_t extra=extraSpritePixels[cycle-1];
            if (extra!=0xff && (!(extra&0x20) || !bg_pixel))
                extraSpritePipeline[2]=extra&0x1f;
        }
    }

    if ((mask.render_background || mask.render_sprites) && sl >= -1 && sl < 240) {

        if (cycle == 256) {
            incrementScrollY();
        }

        if (cycle == 257) {
            loadBackgroundShifters();
            transferAddressX();
        }

        if (sl == -1 && cycle >= 280 && cycle < 305) {
            transferAddressY();
        }
    }

    if (!renderingEnabled() && sl >= 0 && sl < 240 && cycle >= 1 && cycle < 257) {
        const uint8_t activeSprites = std::min<uint8_t>(sprite_count, 8);
        for (uint8_t i = 0; i < activeSprites; i++) {
            if (!sprite_counter_counting[i]) continue;
            if (sprite_x_counter[i] > 0) sprite_x_counter[i]--;
            if (sprite_x_counter[i] == 0) sprite_counter_counting[i] = 0;
        }
    }

    // Sprite counters continue counting through forced blanking, but shifters
    // stop.  updateShifters() models both paths; dot 339 controls whether a
    // freshly fetched counter enters counting mode.

    // MMC3-style scanline IRQ tick (pragmatic approach)
    // Tick near the end of each visible scanline when rendering is enabled
    if (sl >= 0 && sl < 240 && cycle == 260 && (mask.render_background || mask.render_sprites)) {
        if (cartridgeUsesScanlineHook) cartridgeRaw->scanline();
    }

    // VBlank set
    if (sl == vblankStartLine() && cycle == 1) {
        status.vertical_blank = 1;
        vblank_nmi_start_suppressed = true;
    }
    if (sl == vblankStartLine() && cycle == 3) {
        vblank_nmi_start_suppressed = false;
    }

    if (oam_corruption_pending && renderingEnabled()
        && (((scanline >= 0 && scanline < 240) || scanline == preRenderLine()) && cycle == 1)) {
        const uint8_t dst = uint8_t(oam_corruption_row << 3);
        for (uint8_t i = 0; i < 8; i++) {
            oam[uint8_t(dst + i)] = oam[i];
        }
        oam_corruption_pending = false;
    }

    if (sprite_zero_hit_pending2) {
        sprite_zero_hit_pending2 = false;
        status.sprite_zero_hit = 1;
    }
    if (sprite_zero_hit_pending) {
        sprite_zero_hit_pending = false;
        sprite_zero_hit_pending2 = true;
    }

    // Model the PPU's NMI output line (edge triggered at the CPU).
    // The line is high whenever both vblank is set and NMI is enabled.
    const bool new_nmi_output = !vblank_nmi_suppressed && !vblank_nmi_start_suppressed
        && (status.vertical_blank != 0) && (control.enable_nmi != 0);
    if (!nmi_output && new_nmi_output) {
        // Rising edge
        nmi = true;
    }
    nmi_output = new_nmi_output;

    // Advance timing
    cycle++;
    if (cycle >= 341) {
        cycle = 0;
        scanline++;
        if (scanline > preRenderLine()) {
            scanline = 0;
            odd_frame = !odd_frame;
            frame_complete = true;
            presentationFrameValid = presentationActive() && presentationPixelsWritten == 256*240;
            presentationPixelsWritten = 0;
            compositeFrameValid = compositeCapture && !vt03Enabled && compositePixelsWritten == 256*240;
            compositePixelsWritten = 0;
#ifdef CIPHERNES_DIAGNOSTIC_TRACE
            if (ciphernes_trace::active) {
                for (unsigned i=0; i<tbl_name.size(); ++i)
                    ciphernes_trace::snapshot("CIRAM_FRAME", i, tbl_name[i].data(), tbl_name[i].size());
                if (cartridgeRaw) {
                    const auto& chr = cartridgeRaw->chrMem();
                    const auto& ram = cartridgeRaw->chrRamMem();
                    ciphernes_trace::snapshot("CHR_FRAME", 0, chr.data(), chr.size());
                    ciphernes_trace::snapshot("CHR_RAM_FRAME", 0, ram.data(), ram.size());
                    CN_TRACE("PPU_FRAME", vram_addr.reg, tram_addr.reg, fine_x, control.reg, mask.reg,
                             static_cast<unsigned>(cartridgeRaw->mirroring()));
                }
            }
#endif
        }
    }

    // Clear frame_complete once the host has had a chance to sample it
    if (frame_complete && scanline == 0 && cycle == 1) {
        frame_complete = false;
    }
}

// ------------------------------
// Save-state support
// ------------------------------
void PPU2C02::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, control.reg);
    write_u8(out, mask.reg);
    write_u8(out, pending_mask_reg);
    // Previous versions used only bits 0..1 in this byte. Preserve the
    // versioned wire length, including exact mid-write mask/size overlap.
    write_u8(out, uint8_t(pending_mask_delay | (pending_sprite_size_steps << 2)
        | ((pending_sprite_size_value & 0x20u) >> 1)
        | ((pending_sprite_size_value & 0x18u) << 2)
        | (pending_sprite_size_value & 0x80u)));
    write_u8(out, status.reg);
    write_u8(out, oam_addr);

    write_u16(out, vram_addr.reg);
    write_u16(out, tram_addr.reg);
    write_u8(out, fine_x);
    write_u8(out, address_latch);
    write_u8(out, ppu_data_buffer);
    write_u8(out, ppu_open_bus);
    write_u32(out, ppu_open_bus_idle_cycles + ((ppu_open_bus_decay_active_bits & 1u) ? ppu_open_bus_elapsed : 0u));
    write_u16(out, ppu_address_bus);
    write_u8(out, ppu_octal_latch);
    write_bool(out, ppu_2007_read_sr);
    write_bytes(out, ppu_2007_read_latches.data(), ppu_2007_read_latches.size());
    write_u8(out, ppu_2007_read_pending);
    write_bool(out, ppu_2007_write_sr);
    write_bytes(out, ppu_2007_write_latches.data(), ppu_2007_write_latches.size());
    write_u8(out, ppu_2007_write_pending);
    write_u8(out, ppu_2007_write_data);
    write_u8(out, pending_vram_copy_delay);

    write_bool(out, frame_complete);
    write_bool(out, nmi);
    write_bool(out, nmi_output);

    write_bytes(out, oam.data(), oam.size());
    write_bytes(out, tbl_name.data(), sizeof(tbl_name));
    write_bytes(out, tbl_palette.data(), tbl_palette.size());

    // Pipeline
    write_u8(out, bg_next_tile_id);
    write_u8(out, bg_next_tile_attrib);
    write_u8(out, bg_next_tile_lsb);
    write_u8(out, bg_next_tile_msb);
    write_bool(out, bg_pattern_fetch_valid);

    write_u16(out, bg_shifter_pattern_lo);
    write_u16(out, bg_shifter_pattern_hi);
    write_u16(out, bg_shifter_attrib_lo);
    write_u16(out, bg_shifter_attrib_hi);

    write_bytes(out, sprite_scanline.data(), sizeof(sprite_scanline));
    write_bytes(out, secondary_oam.data(), secondary_oam.size());
    write_u8(out, secondary_oam_addr);
    write_u8(out, sprite_eval_tick);
    write_u8(out, oam_latch);
    write_u8(out, oam_read_buffer);
    write_bool(out, secondary_oam_full);
    write_bool(out, secondary_oam_addr_overflowed);
    write_bool(out, secondary_oam_fetch_frozen);
    write_bool(out, oam_addr_overflowed);
    write_bool(out, ninth_sprite_found);
    write_bool(out, next_scanline_sprite_zero);
    write_bytes(out, sprite_shifter_pattern_lo.data(), sprite_shifter_pattern_lo.size());
    write_bytes(out, sprite_shifter_pattern_hi.data(), sprite_shifter_pattern_hi.size());
    write_bytes(out, sprite_x_counter.data(), sprite_x_counter.size());
    write_bytes(out, sprite_counter_counting.data(), sprite_counter_counting.size());
    write_bool(out, sprite_size_latched_for_fetch);

    write_u8(out, sprite_count);
    write_bool(out, sprite_zero_hit_possible);
    write_bool(out, sprite_zero_being_rendered);
    write_bool(out, sprite_zero_hit_pending);
    write_bool(out, sprite_zero_hit_pending2);
    write_bool(out, oam_corruption_pending);
    write_u8(out, oam_corruption_row);
    write_bool(out, scanline0_sprite_eval_enable);
    write_bool(out, vblank_nmi_suppressed);
    write_bool(out, vblank_nmi_start_suppressed);

    // Timing
    write_pod(out, scanline);
    write_pod(out, cycle);
    write_bool(out, odd_frame);
    if(vt03Enabled)vt03.save(out);

    // NOTE: framebuffer is derived; we don't store it to keep states smaller.
}

bool PPU2C02::loadState(const uint8_t*& p, const uint8_t* end) {
    invalidatePresentation();
    compositeFrameValid = false;
    compositePixelsWritten = 0;
    using namespace ciphernes_state;
    if (!read_u8(p,end,control.reg)) return false;
    if (!read_u8(p,end,mask.reg)) return false;
    if (p < end) {
        if (!read_u8(p,end,pending_mask_reg)) return false;
        uint8_t pending = 0;
        if (!read_u8(p,end,pending)) return false;
        pending_mask_delay = pending & 3u;
        pending_sprite_size_steps = uint8_t((pending >> 2) & 3u);
        pending_sprite_size_value = uint8_t(((pending & 0x10u) << 1)
            | ((pending & 0x60u) >> 2) | (pending & 0x80u));
        if ((!(pending & 0x80u) && (pending & 0x60u))
            || (pending_sprite_size_steps == 3 && !(pending & 0x80u))
            || (!pending_sprite_size_steps && pending_sprite_size_value)) return false;
    } else {
        pending_sprite_size_steps = pending_sprite_size_value = 0;
        pending_mask_reg = mask.reg;
        pending_mask_delay = 0;
    }
    // Old states have the same mask bytes but may have deferred all three
    // tint bits. Normalize an in-flight write to the current output phase.
    if (!vsRgbTiming && !dendyTiming && pending_mask_delay > 0 &&
        pending_mask_delay <= 3) {
        const uint8_t applied = pending_mask_delay == 1 ? 0xE0u : 0x80u;
        mask.reg = uint8_t((mask.reg & ~applied) | (pending_mask_reg & applied));
    }
    if (!read_u8(p,end,status.reg)) return false;
    if (!read_u8(p,end,oam_addr)) return false;

    if (!read_u16(p,end,vram_addr.reg)) return false;
    if (!read_u16(p,end,tram_addr.reg)) return false;
    if (!read_u8(p,end,fine_x)) return false;
    if (!read_u8(p,end,address_latch)) return false;
    if (!read_u8(p,end,ppu_data_buffer)) return false;
    if (!read_u8(p,end,ppu_open_bus)) return false;
    if (!read_u32(p,end,ppu_open_bus_idle_cycles)) return false;
    // Existing save states serialize one decay timer. Reconstruct all eight
    // independent latches from that conservative compatibility value.
    ppu_open_bus_bit_idle_cycles.fill(ppu_open_bus_idle_cycles);
    if (ppu_open_bus_idle_cycles >= PPU_OPEN_BUS_DECAY_CYCLES) {
        ppu_open_bus = 0;
        ppu_open_bus_decay_active_bits = 0;
    } else {
        ppu_open_bus_decay_active_bits = 0xFF;
    }
    ppu_open_bus_elapsed = 0;
    scheduleOpenBusDecay();
    if (!read_u16(p,end,ppu_address_bus)) return false;
    if (!read_u8(p,end,ppu_octal_latch)) return false;
    if (!read_bool(p,end,ppu_2007_read_sr)) return false;
    if (!read_bytes(p,end,ppu_2007_read_latches.data(),ppu_2007_read_latches.size())) return false;
    if (!read_u8(p,end,ppu_2007_read_pending)) return false;
    // This is a sub-dot transient and is intentionally not part of the state
    // file format. Save states are taken between host frames, where no active
    // ALE feedback pulse can be pending.
    ppu_2007_feedback_hold = false;
    if (!read_bool(p,end,ppu_2007_write_sr)) return false;
    if (!read_bytes(p,end,ppu_2007_write_latches.data(),ppu_2007_write_latches.size())) return false;
    if (!read_u8(p,end,ppu_2007_write_pending)) return false;
    if (!read_u8(p,end,ppu_2007_write_data)) return false;
    if (!read_u8(p,end,pending_vram_copy_delay)) return false;
    ppu_2007_io_active =
        ppu_2007_feedback_hold
        || ppu_2007_read_pending != 0
        || ppu_2007_read_sr
        || ppu_2007_write_pending != 0
        || ppu_2007_write_sr
        || pending_vram_copy_delay != 0
        || ppu_2007_read_latches[0] != 0
        || ppu_2007_read_latches[1] != 1
        || ppu_2007_read_latches[2] != 0
        || ppu_2007_read_latches[3] != 1
        || ppu_2007_read_latches[4] != 0
        || ppu_2007_write_latches[0] != 0
        || ppu_2007_write_latches[1] != 1
        || ppu_2007_write_latches[2] != 0
        || ppu_2007_write_latches[3] != 1
        || ppu_2007_write_latches[4] != 0;

    if (!read_bool(p,end,frame_complete)) return false;
    if (!read_bool(p,end,nmi)) return false;
    if (!read_bool(p,end,nmi_output)) return false;

    if (!read_bytes(p,end,oam.data(),oam.size())) return false;
    if (!read_bytes(p,end,tbl_name.data(),sizeof(tbl_name))) return false;
    if (!read_bytes(p,end,tbl_palette.data(),tbl_palette.size())) return false;
    rebuildPaletteColorCache();

    if (!read_u8(p,end,bg_next_tile_id)) return false;
    if (!read_u8(p,end,bg_next_tile_attrib)) return false;
    if (!read_u8(p,end,bg_next_tile_lsb)) return false;
    if (!read_u8(p,end,bg_next_tile_msb)) return false;
    if (!read_bool(p,end,bg_pattern_fetch_valid)) return false;

    if (!read_u16(p,end,bg_shifter_pattern_lo)) return false;
    if (!read_u16(p,end,bg_shifter_pattern_hi)) return false;
    if (!read_u16(p,end,bg_shifter_attrib_lo)) return false;
    if (!read_u16(p,end,bg_shifter_attrib_hi)) return false;

    if (!read_bytes(p,end,sprite_scanline.data(),sizeof(sprite_scanline))) return false;
    if (!read_bytes(p,end,secondary_oam.data(),secondary_oam.size())) return false;
    if (!read_u8(p,end,secondary_oam_addr)) return false;
    if (!read_u8(p,end,sprite_eval_tick) || (sprite_eval_tick & 0x7Cu) || sprite_eval_tick > 0x80u) return false;
    if (!read_u8(p,end,oam_latch)) return false;
    if (!read_u8(p,end,oam_read_buffer)) return false;
    // Reconstruct the preceding-dot sample; it is derived from the serialized
    // current OAM read buffer and does not need its own state field.
    oam_read_buffer_prev = oam_read_buffer;
    if (!read_bool(p,end,secondary_oam_full)) return false;
    if (!read_bool(p,end,secondary_oam_addr_overflowed)) return false;
    if (!read_bool(p,end,secondary_oam_fetch_frozen)) return false;
    if (!read_bool(p,end,oam_addr_overflowed)) return false;
    if (!read_bool(p,end,ninth_sprite_found)) return false;
    if (!read_bool(p,end,next_scanline_sprite_zero)) return false;
    if (!read_bytes(p,end,sprite_shifter_pattern_lo.data(),sprite_shifter_pattern_lo.size())) return false;
    if (!read_bytes(p,end,sprite_shifter_pattern_hi.data(),sprite_shifter_pattern_hi.size())) return false;
    if (!read_bytes(p,end,sprite_x_counter.data(),sprite_x_counter.size())) return false;
    if (!read_bytes(p,end,sprite_counter_counting.data(),sprite_counter_counting.size())) return false;
    if (!read_bool(p,end,sprite_size_latched_for_fetch)) return false;

    if (!read_u8(p,end,sprite_count)) return false;
    if (!read_bool(p,end,sprite_zero_hit_possible)) return false;
    if (!read_bool(p,end,sprite_zero_being_rendered)) return false;
    if (!read_bool(p,end,sprite_zero_hit_pending)) return false;
    if (!read_bool(p,end,sprite_zero_hit_pending2)) return false;
    if (!read_bool(p,end,oam_corruption_pending)) return false;
    if (!read_u8(p,end,oam_corruption_row)) return false;
    if (!read_bool(p,end,scanline0_sprite_eval_enable)) return false;
    if (!read_bool(p,end,vblank_nmi_suppressed)) return false;
    if (!read_bool(p,end,vblank_nmi_start_suppressed)) return false;

    if (!read_pod(p,end,scanline)) return false;
    if (!read_pod(p,end,cycle)) return false;
    if (!read_bool(p,end,odd_frame)) return false;
    if(vt03Enabled&&!vt03.load(p,end))return false;
    // This sub-frame latch is consumed before the host-visible frame boundary,
    // so it is intentionally reconstructed as inactive after loading a state.
    odd_frame_skip_pending = false;

    return true;
}

void PPU2C02::saveVideoPipeline(std::vector<uint8_t>& out) const {
    ciphernes_state::write_bytes(out, video_palette_pipeline.data(), video_palette_pipeline.size());
}

bool PPU2C02::loadVideoPipeline(const uint8_t*& p, const uint8_t* end, bool present) {
    if (!present) { video_palette_pipeline.fill(0); return true; }
    if (!ciphernes_state::read_bytes(p, end, video_palette_pipeline.data(), video_palette_pipeline.size())) return false;
    for (uint8_t address : video_palette_pipeline) if (address >= 32 && (address & 0xc0u) != 0x80u) return false;
    return true;
}
