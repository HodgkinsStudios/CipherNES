#include "../state_io.h"
#include "Mapper017.h"
#include "FfeLatch.h"

Mapper017::Mapper017(uint16_t prgBanks16k, uint16_t chrBanks8k, bool vertical, bool magic4m, int latchStart)
    : Mapper(prgBanks16k, chrBanks8k), initialVertical(vertical), magicCard4m(magic4m),legacyLatchStart(latchStart) {
    prgBanks8k = uint32_t(prgBanks16k) * 2u;
}

void Mapper017::reset() {
    fdsByteIrq.reset();
    latchMode = uint8_t(legacyLatchStart<0?1:legacyLatchStart); latchValue = 0; wramBank = 0;
    prgWriteProtected = true; ciram = true; mmc4Mode = false;
    mode42 = 3; mode43 = legacyLatchStart<0?0:3;
    for (int i = 0; i < 4; ++i) ntBanks[i] = uint8_t(i);
    latchFE[0] = latchFE[1] = true;
    chr1kMode = !magicCard4m && legacyLatchStart<0;
    irqSourcePA12 = false;

    bankingEnabled = legacyLatchStart<0;
    use2m = false;

    const uint8_t total8 = uint8_t(prgBanks8k ? prgBanks8k : 1);
    prg4m[0] = (total8 >= 4) ? uint8_t(total8 - 4) : 0;
    prg4m[1] = (total8 >= 3) ? uint8_t(total8 - 3) : 0;
    prg4m[2] = (total8 >= 2) ? uint8_t(total8 - 2) : 0;
    prg4m[3] = (total8 >= 1) ? uint8_t(total8 - 1) : 0;
    for (int i = 0; i < 4; i++) prg2m[i] = prg4m[i];

    chr8kBank = 0;
    for (int i = 0; i < 8; i++) chr1k[i] = uint8_t(i);

    irqEnabled = false;
    irqCounter = 0;
    lastA12 = false;
    irqActive = false;
    mirrorMode = initialVertical ? 1u : 0u;
}

void Mapper017::setMirroringFrom42Fx(uint16_t addr, uint8_t data) {
    const uint8_t mode = uint8_t(((addr & 1u) << 1) | ((data >> 4) & 1u));
    switch (mode) {
        case 0: mirrorMode = 3; break; // 1SC LO
        case 1: mirrorMode = 4; break; // 1SC HI
        case 2: mirrorMode = 1; break; // V
        case 3: mirrorMode = 0; break; // H
    }
}

void Mapper017::clockIrq() {
    if (!irqEnabled) return;
    const uint16_t prev = irqCounter;
    irqCounter = uint16_t(irqCounter + 1);
    if (prev == 0xFFFF && irqCounter == 0x0000) {
        irqActive = true;
    }
}

void Mapper017::cpuClock() {
    fdsByteIrq.clock();
    if (!irqSourcePA12) clockIrq();
}

void Mapper017::ppuAddressBus(uint16_t addr) {
    const bool a12 = (addr & 0x1000) != 0;
    if (irqSourcePA12 && a12 && !lastA12) {
        clockIrq();
    }
    lastA12 = a12;
}

bool Mapper017::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x5000 && addr < 0x6000) { mappedAddr = PRG_RAM_FLAG | (addr - 0x5000u); return true; }
    if (addr >= 0x6000 && addr < 0x8000) {
        // Play mode always exposes WRAM here. The GUI-mode upload
        // aperture is a separate BIOS memory map, not emulated here.
        mappedAddr = PRG_RAM_FLAG | (0x1000u + uint32_t(wramBank) * 0x2000u + (addr & 0x1FFFu));
        return true;
    }
    if (addr >= 0x8000) {
        const uint32_t slot = (uint32_t(addr - 0x8000) >> 13) & 0x03u;
        const uint32_t offset = addr & 0x1FFF;

        uint8_t bank = 0;
        if (bankingEnabled) {
            bank = use2m ? prg2m[slot] : prg4m[slot];
        } else {
            const auto banks = ffeLatchBanks(latchMode, latchValue);
            bank = uint8_t((slot < 2 ? banks.lo : banks.hi) * 2u + (slot & 1u));
        }

        // The SMC has 64 physical 8 KiB DRAM pages regardless of the
        // amount of data preloaded from the disk image.
        mappedAddr = PRG_RAM_FLAG | (0x9000u + uint32_t(bank & 63u) * 0x2000u + offset);
        return true;
    }
    return false;
}

bool Mapper017::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (fdsByteIrq.write(addr,data)) { mappedAddr = 0; return true; }
    if (addr >= 0x5000 && addr < 0x6000) { mappedAddr = PRG_RAM_FLAG | (addr - 0x5000u); return true; }
    if (addr >= 0x6000 && addr < 0x8000) return cpuMapRead(addr, mappedAddr);
    mappedAddr = 0;

    if (addr >= 0x42FC && addr <= 0x42FF) {
        setMirroringFrom42Fx(addr, data);
        mode42 = addr & 3u;
        latchMode = data >> 5;
        prgWriteProtected = (addr & 2u) != 0;
        return true;
    }

    if (addr >= 0x43FC && addr <= 0x43FF) {
        mode43 = addr & 3u;
        bankingEnabled = (addr & 0x0001) == 0;
        if (bankingEnabled) use2m = (addr & 0x0002) != 0;
        chr8kBank = data & 0x03;
        latchValue = uint8_t((latchValue & 0xFCu) | chr8kBank);
        return true;
    }

    if (addr == 0x4500) {
        // PMWW ImNC: C=bit0, I=bit3
        chr1kMode = (data & 0x01) != 0;
        irqSourcePA12 = (data & 0x08) != 0;
        wramBank = (data >> 4) & 3u;
        ciram = (data & 2u) != 0;
        mmc4Mode = (data & 4u) == 0;
        return true;
    }

    if (addr == 0x4501) {
        irqActive = false;
        irqEnabled = false;
        return true;
    }

    if (addr == 0x4502) {
        irqCounter = (irqCounter & 0xFF00u) | uint16_t(data);
        irqActive = false;
        return true;
    }

    if (addr == 0x4503) {
        irqCounter = (irqCounter & 0x00FFu) | (uint16_t(data) << 8);
        irqActive = false;
        irqEnabled = true;
        return true;
    }

    if (addr >= 0x4504 && addr <= 0x4507) {
        const int slot = int(addr - 0x4504);
        if (bankingEnabled && !use2m) prg4m[slot] = data & 0x3F;
        else {
            // Inactive 4M registers alias the 2M PPPPPPCC inputs.
            prg2m[slot] = (data >> 2) & 0x3F;
            chr8kBank = data & 3u;
            latchValue = uint8_t((latchValue & 0xFCu) | chr8kBank);
        }
        return true;
    }

    if (addr >= 0x4510 && addr <= 0x4517) {
        chr1k[int(addr - 0x4510)] = data;
        return true;
    }

    if (addr >= 0x4518 && addr <= 0x451B) { ntBanks[addr - 0x4518] = data; return true; }
    if (addr >= 0x8000) {
        if (!prgWriteProtected) return cpuMapRead(addr, mappedAddr);
        latchValue = data;
        const int slot = int((uint16_t(addr - 0x8000) >> 13) & 0x03);
        prg2m[slot] = (data >> 2) & 0x3F; // PPPPPPCC
        chr8kBank = data & 0x03;
        return true;
    }

    return false;
}

bool Mapper017::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        if (chr1kMode) {
            uint8_t bank = chr1k[(addr >> 10) & 0x07];
            if (mmc4Mode) {
                const unsigned half = addr >> 12;
                const unsigned reg = half * 4u + (latchFE[half] ? 2u : 0u) + ((addr >> 10) & 1u);
                bank = uint8_t((chr1k[reg] & 0xFCu) | ((addr >> 10) & 3u));
            }
            mappedAddr = uint32_t(magicCard4m ? (bank & 31u) : bank) * 0x0400u + (addr & 0x03FF);
            return true;
        }

        const uint32_t bank = bankingEnabled ? chr8kBank : ffeLatchBanks(latchMode, latchValue).chr;
        mappedAddr = bank * 0x2000u + addr;
        return true;
    }
    return false;
}

bool Mapper017::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF && latchMode < 4u) {
        return ppuMapRead(addr, mappedAddr);
    }
    return false;
}

bool Mapper017::cpuReadDirect(uint16_t addr, uint8_t& data) {
    return cpuPeekDirect(addr,data);
}

bool Mapper017::cpuPeekDirect(uint16_t addr, uint8_t& data) const {
    if (addr == 0x4500) {
        // No remote byte pending; physical save button released.
        const bool mirrorData = mirrorMode == 0 || mirrorMode == 4;
        data = uint8_t(0x40u | (latchMode << 3) | (mirrorData ? 4u : 0u) | mode42);
        return true;
    }
    if (addr == 0x4501) { data = uint8_t((latchValue & 0xFCu) | mode43); return true; }
    return false;
}

bool Mapper017::nametableMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (ciram || addr < 0x2000 || addr >= 0x3F00) return false;
    const uint8_t bank = ntBanks[(addr >> 10) & 3u];
    mappedAddr = uint32_t(magicCard4m ? (bank & 31u) : bank) * 0x400u + (addr & 0x3FFu);
    return true;
}

bool Mapper017::nametableMapWrite(uint16_t addr, uint32_t& mappedAddr) {
    return nametableMapRead(addr, mappedAddr);
}

void Mapper017::afterPpuRead(uint16_t addr, uint8_t) {
    if (!chr1kMode || !mmc4Mode || addr >= 0x2000) return;
    if ((addr & 0x0FF8u) == 0x0FD8u) latchFE[addr >> 12] = false;
    if ((addr & 0x0FF8u) == 0x0FE8u) latchFE[addr >> 12] = true;
}

// Exact mutable registers and IRQ state; constant ROM geometry is not serialized.
void Mapper017::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, mirrorMode);
    for (auto value : prg4m) write_u8(out, value);
    for (auto value : prg2m) write_u8(out, value);
    write_bool(out, bankingEnabled);
    write_bool(out, use2m);
    write_u8(out, chr8kBank);
    write_bool(out, chr1kMode);
    for (auto value : chr1k) write_u8(out, value);
    write_bool(out, irqEnabled);
    write_bool(out, irqSourcePA12);
    write_u16(out, irqCounter);
    write_bool(out, lastA12);
    write_bool(out, irqActive);
    write_u8(out, latchMode); write_u8(out, latchValue); write_u8(out, wramBank);
    write_bool(out, prgWriteProtected); write_bool(out, ciram); write_bool(out, mmc4Mode);
    for (auto b : ntBanks) write_u8(out,b);
    for (bool b : latchFE) write_bool(out,b);
    write_u8(out,mode42); write_u8(out,mode43);
    fdsByteIrq.save(out);
}
bool Mapper017::loadLegacyState(const uint8_t*& p, const uint8_t* end) {
    reset();
    using namespace ciphernes_state;
    if (!read_u8(p, end, mirrorMode)) return false;
    for (auto& value : prg4m) if (!read_u8(p, end, value)) return false;
    for (auto& value : prg2m) if (!read_u8(p, end, value)) return false;
    if (!read_bool(p, end, bankingEnabled)) return false;
    if (!read_bool(p, end, use2m)) return false;
    if (!read_u8(p, end, chr8kBank)) return false;
    if (!read_bool(p, end, chr1kMode)) return false;
    for (auto& value : chr1k) if (!read_u8(p, end, value)) return false;
    if (!read_bool(p, end, irqEnabled)) return false;
    if (!read_bool(p, end, irqSourcePA12)) return false;
    if (!read_u16(p, end, irqCounter)) return false;
    if (!read_bool(p, end, lastA12)) return false;
    if (!read_bool(p, end, irqActive)) return false;
    return true;
}

bool Mapper017::loadState(const uint8_t*& p, const uint8_t* end) {
    if (!loadStateV15(p,end) || !fdsByteIrq.load(p,end)) return false;
    // All current states store six-bit PRG registers and a two-bit CHR
    // selector. A damaged register must not become a silently aliased page.
    if (chr8kBank > 3u || (mirrorMode > 4u && mirrorMode != 0xFFu)) return false;
    for (auto value : prg4m) if (value > 63u) return false;
    for (auto value : prg2m) if (value > 63u) return false;
    return true;
}
bool Mapper017::loadStateV15(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!loadLegacyState(p,end)) return false;
    if (!read_u8(p,end,latchMode) || latchMode > 7 || !read_u8(p,end,latchValue) ||
        !read_u8(p,end,wramBank) || wramBank > 3 || !read_bool(p,end,prgWriteProtected) ||
        !read_bool(p,end,ciram) || !read_bool(p,end,mmc4Mode)) return false;
    for (auto& b : ntBanks) if (!read_u8(p,end,b)) return false;
    for (auto& b : latchFE) if (!read_bool(p,end,b)) return false;
    return read_u8(p,end,mode42) && mode42 < 4 && read_u8(p,end,mode43) && mode43 < 4;
}
