#include "../state_io.h"
#include "Mapper064.h"

#include <algorithm>
#include <cstring>

Mapper064::Mapper064(uint8_t prgBanks, uint8_t chrBanks, bool variant) : Mapper(prgBanks, chrBanks), variant158(variant) {
    reset();
}

uint8_t Mapper064::prgBankCount8k() const {
    return uint8_t(prgBanks * 2);
}

uint16_t Mapper064::chrBankCount1k() const {
    if (chrBanks == 0) return 8;
    return uint16_t(chrBanks * 8);
}

void Mapper064::reset() {
    // Cold chip cells observed on the characterized Tengen RAMBO-1.
    // All PRG banks are $1F, CHR is 1 KiB bank zero, RF is selected.
    bankSelect = 0xef;
    regSelect = 0x0f;
    chrInvert = true;
    prgMode = true;
    chr1kMode = true;
    std::memset(reg, 0, sizeof(reg));
    reg[6] = reg[7] = reg[15] = 0x1f;

    mirrorMode = 1;
    ciram.fill(0);
    std::memset(ntPage, 0, sizeof(ntPage));

    irqLatch = 0xff;
    irqCounter = 0;
    irqReload = true;
    irqEnabled = false;
    irqActive = true;
    irqCycleMode = true;
    cpuPrescaler = 0;
    irqDelay = 0;
    a12Previous = false;
    a12LowDots = 0;
    a12Filter = 2; // deterministic long-power-off approximation; measured 2–5.
    cpuStage = CpuStage::Expiry;
    cpuTicks = 1018;
    cpuRestart = false;
    updateBanks();
}

void Mapper064::reset(bool hardReset) {
    // The chip has no console RESET input. A warm reset preserves all cells.
    if (hardReset) reset();
}

void Mapper064::updateBanks() {
    // --- PRG banks (8KB)
    const uint8_t prgCount = std::max<uint8_t>(1, prgBankCount8k());
    const uint8_t last = uint8_t(0x1fu % prgCount);

    const uint8_t r6 = uint8_t((reg[0x6] & 0x1f) % prgCount);
    const uint8_t r7 = uint8_t((reg[0x7] & 0x1f) % prgCount);
    const uint8_t rF = uint8_t((reg[0xF] & 0x1f) % prgCount);

    if (!prgMode) {
        prgBank[0] = r6;
        prgBank[1] = r7;
        prgBank[2] = rF;
        prgBank[3] = last;
    } else {
        prgBank[0] = rF;
        prgBank[1] = r7;
        prgBank[2] = r6;
        prgBank[3] = last;
    }

    // --- CHR banks (1KB)
    const uint16_t chrCount = std::max<uint16_t>(1, chrBankCount1k());

    // Helper for 2KB mode: R0/R1 are 2KB (even), split into two 1KB slots.
    const uint16_t r0_2k = uint16_t(reg[0x0] & 0xFE);
    const uint16_t r1_2k = uint16_t(reg[0x1] & 0xFE);

    // 1KB banks
    const uint16_t r0_1k = uint16_t(reg[0x0]);
    const uint16_t r1_1k = uint16_t(reg[0x1]);
    const uint16_t r2 = uint16_t(reg[0x2]);
    const uint16_t r3 = uint16_t(reg[0x3]);
    const uint16_t r4 = uint16_t(reg[0x4]);
    const uint16_t r5 = uint16_t(reg[0x5]);
    const uint16_t r8 = uint16_t(reg[0x8]);
    const uint16_t r9 = uint16_t(reg[0x9]);

    if (!chrInvert) {
        if (!chr1kMode) {
            chrBank[0] = (r0_2k + 0) % chrCount;
            chrBank[1] = (r0_2k + 1) % chrCount;
            chrBank[2] = (r1_2k + 0) % chrCount;
            chrBank[3] = (r1_2k + 1) % chrCount;
        } else {
            chrBank[0] = (r0_1k) % chrCount;
            chrBank[1] = (r8) % chrCount;
            chrBank[2] = (r1_1k) % chrCount;
            chrBank[3] = (r9) % chrCount;
        }
        chrBank[4] = (r2) % chrCount;
        chrBank[5] = (r3) % chrCount;
        chrBank[6] = (r4) % chrCount;
        chrBank[7] = (r5) % chrCount;
    } else {
        // Inverted: low 4KB uses R2-R5, high 4KB uses R0/R1(+R8/R9 depending on mode)
        chrBank[0] = (r2) % chrCount;
        chrBank[1] = (r3) % chrCount;
        chrBank[2] = (r4) % chrCount;
        chrBank[3] = (r5) % chrCount;

        if (!chr1kMode) {
            chrBank[4] = (r0_2k + 0) % chrCount;
            chrBank[5] = (r0_2k + 1) % chrCount;
            chrBank[6] = (r1_2k + 0) % chrCount;
            chrBank[7] = (r1_2k + 1) % chrCount;
        } else {
            chrBank[4] = (r0_1k) % chrCount;
            chrBank[5] = (r8) % chrCount;
            chrBank[6] = (r1_1k) % chrCount;
            chrBank[7] = (r9) % chrCount;
        }
    }
    if (variant158) {
        // 800037: bit 7 of the selected *raw* CHR bank controls CIRAM
        // A10.  Do not inspect chrBank[] after modulo, because ROMs with
        // 128 KiB CHR memory would discard that bit.
        if (!chrInvert) {
            if (!chr1kMode) {
                ntPage[0] = uint8_t(reg[0] >> 7);
                ntPage[1] = uint8_t(reg[0] >> 7);
                ntPage[2] = uint8_t(reg[1] >> 7);
                ntPage[3] = uint8_t(reg[1] >> 7);
            } else {
                ntPage[0] = uint8_t(reg[0] >> 7);
                ntPage[1] = uint8_t(reg[8] >> 7);
                ntPage[2] = uint8_t(reg[1] >> 7);
                ntPage[3] = uint8_t(reg[9] >> 7);
            }
        } else {
            for (unsigned i=0; i<4; ++i) ntPage[i] = uint8_t(reg[i+2] >> 7);
        }
    }
}

bool Mapper064::nametableRead(uint16_t addr, uint8_t& data) {
    if (!variant158 || (addr & 0x3FFFu) < 0x2000u || (addr & 0x3FFFu) >= 0x3F00u)
        return false;
    const uint16_t offset = uint16_t((addr - 0x2000u) & 0x0FFFu);
    data = ciram[uint16_t(ntPage[offset >> 10]) * 0x400u + (offset & 0x3FFu)];
    return true;
}

bool Mapper064::nametableWrite(uint16_t addr, uint8_t data) {
    if (!variant158 || (addr & 0x3FFFu) < 0x2000u || (addr & 0x3FFFu) >= 0x3F00u)
        return false;
    const uint16_t offset = uint16_t((addr - 0x2000u) & 0x0FFFu);
    ciram[uint16_t(ntPage[offset >> 10]) * 0x400u + (offset & 0x3FFu)] = data;
    return true;
}

bool Mapper064::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x8000 && addr <= 0x9FFF) {
        mappedAddr = uint32_t(prgBank[0]) * 0x2000u + uint32_t(addr & 0x1FFF);
        return true;
    }
    if (addr >= 0xA000 && addr <= 0xBFFF) {
        mappedAddr = uint32_t(prgBank[1]) * 0x2000u + uint32_t(addr & 0x1FFF);
        return true;
    }
    if (addr >= 0xC000 && addr <= 0xDFFF) {
        mappedAddr = uint32_t(prgBank[2]) * 0x2000u + uint32_t(addr & 0x1FFF);
        return true;
    }
    if (addr >= 0xE000) {
        mappedAddr = uint32_t(prgBank[3]) * 0x2000u + uint32_t(addr & 0x1FFF);
        return true;
    }
    return false;
}

bool Mapper064::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    mappedAddr = 0;

    if (addr >= 0x8000 && addr <= 0x9FFF) {
        if ((addr & 0x0001) == 0) {
            bankSelect = data;
            regSelect = data & 0x0F;
            chrInvert = (data & 0x80) != 0;
            prgMode = (data & 0x40) != 0;
            chr1kMode = (data & 0x20) != 0;
            updateBanks();
        } else {
            // The measured PRG latch is five bits. Unwired indices A–E
            // have no observable effect; eight CHR latches retain all bits.
            if (regSelect == 6 || regSelect == 7 || regSelect == 15)
                reg[regSelect] = data & 0x1f;
            else if (regSelect < 6 || regSelect == 8 || regSelect == 9)
                reg[regSelect] = data;
            updateBanks();
        }
        return true;
    }

    if (addr >= 0xA000 && addr <= 0xBFFF) {
        if ((addr & 0x0001) == 0) {
            // Mapper 64 mirroring: 0 vertical, 1 horizontal
            if (!variant158) mirrorMode = (data & 0x01) ? 0 : 1;
            return true;
        }
        // $A001 unused/unknown
        return true;
    }

    if (addr >= 0xC000 && addr <= 0xDFFF) {
        if ((addr & 0x0001) == 0) {
            irqLatch = data;
        } else {
            // Restart counter, not /IRQ. If the A12 filter is full the
            // next qualified high sample is swallowed; CPU mode samples
            // its latch at +5 M2, or +1 on an early A12->CPU transition.
            const bool cpuMode = (data & 1u) != 0;
            const bool early = cpuMode && !irqCycleMode && a12Filter < 16;
            irqCycleMode = cpuMode;
            irqDelay = 0;
            irqReload = true;
            irqCounter = 0;
            if (cpuMode) {
                cpuStage = CpuStage::Capture;
                cpuTicks = early ? 1 : 5;
                cpuRestart = true; // the write's own M2 fall is time zero
            } else {
                cpuStage = CpuStage::Hold;
                cpuTicks = 0;
                cpuRestart = false;
                if (a12Filter == 16) a12Filter = 17;
            }
        }
        return true;
    }

    if (addr >= 0xE000) {
        if ((addr & 0x0001) == 0) {
            irqEnabled = false;
            irqActive = false;
        } else {
            irqEnabled = true;
        }
        return true;
    }

    return false;
}

bool Mapper064::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        const uint8_t bank = uint8_t((addr >> 10) & 0x07);
        mappedAddr = uint32_t(chrBank[bank]) * 0x0400u + uint32_t(addr & 0x03FF);
        return true;
    }
    return false;
}

bool Mapper064::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF) {
        if (chrBanks == 0) {
            const uint8_t bank = uint8_t((addr >> 10) & 0x07);
            mappedAddr = uint32_t(chrBank[bank]) * 0x0400u + uint32_t(addr & 0x03FF);
            return true;
        }
        return false;
    }
    return false;
}

void Mapper064::clockIrqCounter() {
    // Reload on the first counted edge after C001, including zero latch.
    // Subsequent automatic zero reloads never assert; a nonzero latch
    // resumes the ordinary decrement-to-zero behavior.
    if (irqReload) {
        irqCounter = irqLatch;
        irqReload = false;
        if (!irqCounter) irqDelay = 1;
    } else if (irqCounter) {
        if (--irqCounter == 0) irqDelay = 1;
    } else irqCounter = irqLatch;
}

void Mapper064::ppuAddressBus(uint16_t addr) {
    // Retain only the actual current address level. This chip samples it
    // at M2 falling edges; glitches between samples cannot clock it.
    a12Previous = (addr & 0x1000u) != 0;
}

void Mapper064::scanline() {
    // Physical address-line sampling owns the counter.
}

void Mapper064::cpuClock() {
    // A12 IRQ is asserted at the fall AFTER the counting fall. E000/E001
    // writes in that cycle are already visible; a disabled expiry is lost.
    if (irqDelay && --irqDelay == 0 && irqEnabled) irqActive = true;
    if (a12Previous) {
        if (a12Filter == 16 && !irqCycleMode) clockIrqCounter();
        a12Filter = 0;
    } else if (a12Filter < 16) ++a12Filter;
    if (!irqCycleMode) return;
    if (cpuRestart) { cpuRestart = false; return; }
    if (cpuStage == CpuStage::Hold || !cpuTicks || --cpuTicks) return;
    switch (cpuStage) {
        case CpuStage::Capture:
            // The first load's expiry is one plus four times latch later.
            cpuTicks = uint16_t(4u * irqLatch + 1u);
            cpuStage = CpuStage::Expiry;
            break;
        case CpuStage::Expiry:
            if (irqEnabled) irqActive = true;
            cpuTicks = 3;
            cpuStage = CpuStage::Reload;
            break;
        case CpuStage::Reload:
            // Latch read is three M2 after each expiry. Zero disables
            // repeating expiration until a later reload sees nonzero.
            if (irqLatch) {
                cpuTicks = uint16_t(4u * irqLatch + 1u);
                cpuStage = CpuStage::Expiry;
            } else cpuTicks = 4;
            break;
        case CpuStage::Hold:
            break;
    }
}

// Exact mutable registers and IRQ state; constant ROM geometry is not serialized.
void Mapper064::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    // Marker cannot collide with a valid old prefix: regSelect <= 15.
    write_u8(out, 0xffu);
    write_u8(out, 0xfeu);
    write_u8(out, bankSelect);
    write_u8(out, regSelect);
    write_bool(out, chrInvert);
    write_bool(out, prgMode);
    write_bool(out, chr1kMode);
    for (auto value : reg) write_u8(out, value);
    write_u8(out, mirrorMode);
    write_u8(out, irqLatch);
    write_u8(out, irqCounter);
    write_bool(out, irqReload);
    write_bool(out, irqEnabled);
    write_bool(out, irqActive);
    write_bool(out, irqCycleMode);
    write_u8(out, cpuPrescaler);
    write_u8(out, irqDelay);
    write_bool(out, a12Previous);
    write_u8(out, a12LowDots);
    if (variant158) write_bytes(out, ciram.data(), ciram.size());
    write_u8(out, uint8_t(cpuStage));
    write_u16(out, cpuTicks);
    write_bool(out, cpuRestart);
    write_u8(out, a12Filter);
}
bool Mapper064::loadCommon(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!read_u8(p, end, bankSelect)) return false;
    if (!read_u8(p, end, regSelect)) return false;
    if (!read_bool(p, end, chrInvert)) return false;
    if (!read_bool(p, end, prgMode)) return false;
    if (!read_bool(p, end, chr1kMode)) return false;
    for (auto& value : reg) if (!read_u8(p, end, value)) return false;
    if (!read_u8(p, end, mirrorMode)) return false;
    if (!read_u8(p, end, irqLatch)) return false;
    if (!read_u8(p, end, irqCounter)) return false;
    if (!read_bool(p, end, irqReload)) return false;
    if (!read_bool(p, end, irqEnabled)) return false;
    if (!read_bool(p, end, irqActive)) return false;
    if (!read_bool(p, end, irqCycleMode)) return false;
    if (!read_u8(p, end, cpuPrescaler)) return false;
    if (!read_u8(p, end, irqDelay)) return false;
    if (!read_bool(p, end, a12Previous)) return false;
    if (!read_u8(p, end, a12LowDots)) return false;
    if (regSelect > 15 || cpuPrescaler >= 4 || irqDelay > 2) return false;
    if (variant158 && !read_bytes(p, end, ciram.data(), ciram.size())) return false;
    updateBanks();
    return true;
}
bool Mapper064::loadState(const uint8_t*& p,const uint8_t* end) {
    using namespace ciphernes_state;
    if (size_t(end-p)<2 || p[0]!=0xffu || p[1]!=0xfeu) return loadLegacyState(p,end);
    p+=2;
    uint8_t stage=0;
    if (!loadCommon(p,end) || !read_u8(p,end,stage) || stage>uint8_t(CpuStage::Reload) ||
        !read_u16(p,end,cpuTicks) || cpuTicks>1025 ||
        !read_bool(p,end,cpuRestart) || !read_u8(p,end,a12Filter) || a12Filter>17 ||
        irqDelay>1) return false;
    cpuStage=CpuStage(stage);
    return true;
}
bool Mapper064::loadLegacyState(const uint8_t*& p,const uint8_t* end) {
    if (!loadCommon(p,end)) return false;
    // Older states do not contain an M2 filter or exact latch capture phase.
    // Preserve visible banks/latches and IRQ level, migrate to the nearest
    // deterministic countdown; exact cross-model cycle replay is not implied.
    a12Filter=uint8_t(std::min<unsigned>(16,a12LowDots/3));
    irqDelay=uint8_t(std::min<unsigned>(irqDelay,1));
    cpuRestart=false;
    cpuStage=irqCycleMode ? (irqReload ? CpuStage::Capture : CpuStage::Expiry) : CpuStage::Hold;
    cpuTicks=irqCycleMode ? uint16_t(irqReload ? 4u-cpuPrescaler : 4u*irqCounter + 4u-cpuPrescaler) : 0;
    return true;
}
