#include "Mapper001.h"

#include "../state_io.h"

// -----------------------------------------------------------------------------
// Mapper001 (MMC1)
// -----------------------------------------------------------------------------
void Mapper001::reset() {
    shiftReg = 0x10;
    shiftCount = 0;
    previousWriteCycle = thisWriteCycle = false;

    // Deterministic cold-start model: fixed last PRG bank, contiguous 8 KiB CHR.
    // Actual ASIC latch power-on contents are not guaranteed.
    control = 0x0C;
    chrBank0 = 0;
    chrBank1 = 0;
    prgBank = 0;

    prgRamEnabled = true;
    currentPpuA12 = false;
    mirrorMode = 0xFF;
    updateMirroring();
    updateBankWindows();
}

void Mapper001::updateMirroring() {
    // Control bits 0-1: mirroring
    // 0: one-screen, lower bank
    // 1: one-screen, upper bank
    // 2: vertical
    // 3: horizontal
    uint8_t m = control & 0x03;
    if (m == 0) {
        mirrorMode = 3; // ONE_SCREEN_LO
    } else if (m == 1) {
        mirrorMode = 4; // ONE_SCREEN_HI
    } else if (m == 2) {
        mirrorMode = 1; // VERTICAL
    } else if (m == 3) {
        mirrorMode = 0; // HORIZONTAL
    }
}

void Mapper001::commitRegister(uint16_t addr, uint8_t value) {
    // Determine which internal register is being targeted by addr
    if (addr >= 0x8000 && addr <= 0x9FFF) {
        control = value & 0x1F;
        updateMirroring();
    } else if (addr >= 0xA000 && addr <= 0xBFFF) {
        chrBank0 = value & 0x1F;
    } else if (addr >= 0xC000 && addr <= 0xDFFF) {
        chrBank1 = value & 0x1F;
    } else if (addr >= 0xE000) {
        prgBank = value & 0x1F;
        // PRG RAM disable is bit 4: 0=enabled, 1=disabled
        prgRamEnabled = mmc1a || (prgBank & 0x10) == 0;
    }
    updateBankWindows();
}


bool Mapper001::prgRamAccessible() const {
    if (ramBytes == 0) return false;
    if (vsMotherboard) return true;
    if (!mmc1a && !prgRamEnabled) return false;
    // SNROM routes CHR A16 to the SRAM chip's additional enable input.
    return !snrom() || (activeChrRegister() & 0x10u) == 0;
}

uint32_t Mapper001::prgRamAddress(uint16_t addr) const {
    const uint8_t reg = activeChrRegister();
    uint32_t bank = 0;
    if (ramBytes >= 32768u) bank = (reg >> 2) & 3u; // SXROM: C,D -> A13,A14.
    else if (ramBytes == 16384u) {
        // SOROM uses CHR A15; SZROM (CHR-ROM >=16 KiB) uses A16.
        bank = (reg >> (chrBanks >= 2 ? 4 : 3)) & 1u;
        // The cartridge save backend persists a leading NVRAM segment.
        // Physical chip 1 is battery-backed, so store it first when mixed.
        if (nvramBytes == 8192u) bank ^= 1u;
    }
    return (bank * 8192u + (addr & 0x1FFFu)) % ramBytes;
}

uint16_t Mapper001::fixedBankA17(uint16_t bank) const {
    // MMC1A register bit 4 bypasses only the fixed-bank logic for PRG A17.
    if (mmc1a && (prgBank & 0x10u)) return uint16_t((bank & ~8u) | (prgBank & 8u));
    return bank;
}

bool Mapper001::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    // PRG-RAM
    if (addr >= 0x6000 && addr <= 0x7FFF) {
        if (prgRamAccessible()) {
            mappedAddr = Mapper::PRG_RAM_FLAG | prgRamAddress(addr);
            return true;
        }
        return false;
    }

    if (addr < 0x8000) return false;
    mappedAddr = prgWindowBase[currentPpuA12][(addr >> 14) & 1u] + (addr & 0x3FFFu);
    return true;
}

void Mapper001::updateBankWindows() {
    for (unsigned a12 = 0; a12 < 2; ++a12) {
        prgWindowBase[a12][0] = mapPrgRom(0x8000u, a12 != 0);
        prgWindowBase[a12][1] = mapPrgRom(0xC000u, a12 != 0);
    }
    chrAddressBytes = chrBanks ? uint32_t(chrBanks) * 8192u : chrRamBytes;
    chrOffsetMask = 0x0fffu;
    chrWindowNeedsModulo = false;
    if (!chrAddressBytes) {
        chrWindowBase[0] = chrWindowBase[1] = 0;
        return;
    }
    // For a complete 4 KiB window the aligned base and 12-bit offset
    // cannot cross the physical chip boundary. A small power-of-two RAM
    // aliases the high address bits directly. All other geometry still
    // uses the original modulo, including unusual legacy state values.
    if (chrAddressBytes < 4096u && !(chrAddressBytes & (chrAddressBytes - 1u)))
        chrOffsetMask = chrAddressBytes - 1u;
    else
        chrWindowNeedsModulo = (chrAddressBytes & 0x0fffu) != 0;
    for (unsigned slot=0; slot<2; ++slot) {
        const uint32_t bank = (control & 0x10u)
            ? uint32_t(slot ? chrBank1 : chrBank0)
            : uint32_t(chrBank0 & 0x1Eu) + slot;
        chrWindowBase[slot] = (bank * 4096u) % chrAddressBytes;
    }
}

uint32_t Mapper001::mapPrgRom(uint16_t addr, bool a12) const {
    if (fixedPrg) return addr & 0x7FFFu;

    const uint8_t prgMode = (control >> 2) & 0x03;
    const uint8_t prgBankSel = prgBank & 0x0F;
    // SUROM/SXROM 512 KiB PRG boards use CHR A16 as PRG A18.
    // In 4 KiB CHR mode the active CHR register depends on PPU A12.
    // The normally fixed PRG bank is fixed *inside* the selected 256 KiB half.
    const uint16_t outerPrgBase = (chrBanks == 0 && prgBanks > 16)
        ? uint16_t(((control & 0x10u) && a12 ? chrBank1 : chrBank0) & 0x10u)
        : 0u;

    if (prgMode == 0 || prgMode == 1) {
        // 32KB mode
        if (prgBanks <= 1u) {
            return uint32_t(addr & 0x3FFFu);
        }
        const uint16_t bank16 = uint16_t(outerPrgBase | (prgBankSel & 0x0Eu));
        const uint16_t bank32 = uint16_t(bank16 / 2u);
        const uint16_t banks32 = std::max<uint16_t>(1u, uint16_t(prgBanks / 2u));
        return uint32_t(bank32 % banks32) * 0x8000u + (addr & 0x7FFFu);
    }

    if (prgMode == 2) {
        // Fix first 16KB at $8000, switch 16KB at $C000
        if (addr >= 0x8000 && addr <= 0xBFFF) {
            return uint32_t(fixedBankA17(outerPrgBase) % std::max<uint16_t>(1u, prgBanks)) * 0x4000u + (addr & 0x3FFFu);
        }
        // $C000-$FFFF
        const uint16_t bank16k = uint16_t(outerPrgBase | prgBankSel);
        return uint32_t(bank16k % std::max<uint16_t>(1u, prgBanks)) * 0x4000u + (addr & 0x3FFFu);
    }

    // prgMode == 3
    // Switch 16KB at $8000, fix last 16KB at $C000
    if (addr >= 0x8000 && addr <= 0xBFFF) {
        const uint16_t bank16k = uint16_t(outerPrgBase | prgBankSel);
        return uint32_t(bank16k % std::max<uint16_t>(1u, prgBanks)) * 0x4000u + (addr & 0x3FFFu);
    }
    // $C000-$FFFF fixed to last bank
    const uint16_t last = logicalLastBank ? 17u : uint16_t(outerPrgBase | (prgBanks > 16 ? 15u : (prgBanks ? prgBanks - 1u : 0u)));
    return uint32_t(fixedBankA17(last) % std::max<uint16_t>(1u, prgBanks)) * 0x4000u + (addr & 0x3FFFu);
}

bool Mapper001::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    // M2 latches the actual CPU R/W line, including writes outside the serial port.
    const bool inhibitSerial = previousWriteCycle || thisWriteCycle;
    thisWriteCycle = true;
    // PRG-RAM
    if (addr >= 0x6000 && addr <= 0x7FFF) {
        if (prgRamAccessible()) {
            mappedAddr = Mapper::PRG_RAM_FLAG | prgRamAddress(addr);
            return true;
        }
        mappedAddr = 0;
        return true; // handled (ignored)
    }

    if (addr < 0x8000) return false;

    // Reset shift register if bit 7 set
    if (data & 0x80) {
        shiftReg = 0x10;
        shiftCount = 0;
        control |= 0x0C;
        updateMirroring();
        updateBankWindows();
        mappedAddr = 0;
        return true;
    }

    // D7 reset above remains effective even on consecutive write cycles.
    if (inhibitSerial) { mappedAddr = 0; return true; }

    // Serial load, LSB first
    uint8_t bit = data & 0x01;
    shiftReg = (shiftReg >> 1) | (bit << 4);
    shiftCount++;

    if (shiftCount == 5) {
        commitRegister(addr, shiftReg);
        shiftReg = 0x10;
        shiftCount = 0;
    }

    mappedAddr = 0;
    return true;
}

bool Mapper001::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr > 0x1FFF) return false;

    // The five-bit CHR outputs address 4 KiB units; absent high address
    // lines mirror the installed RAM chip. A missing chip drives no data.
    if (!chrAddressBytes) {
        mappedAddr = Mapper::CHR_OPEN_BUS;
        return true;
    }
    mappedAddr = chrWindowBase[addr >> 12] + (addr & chrOffsetMask);
    if (chrWindowNeedsModulo) mappedAddr %= chrAddressBytes;
    return true;
}

bool Mapper001::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr > 0x1FFF || chrBanks != 0 || chrRamBytes == 0) return false;
    return ppuMapRead(addr, mappedAddr);
}

void Mapper001::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, shiftReg);
    // The counter needs only three bits. Preserve the serialized length;
    // older states have both previously unused flag bits clear.
    write_u8(out, uint8_t(shiftCount | (previousWriteCycle ? 0x40 : 0) | (thisWriteCycle ? 0x80 : 0)));
    write_u8(out, control);
    write_u8(out, chrBank0);
    write_u8(out, chrBank1);
    write_u8(out, prgBank);
    write_u8(out, mirrorMode);
    write_bool(out, prgRamEnabled);
    write_bool(out, currentPpuA12);
}

bool Mapper001::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    // Even a rejected/truncated state can have changed mapper registers;
    // keep the derived cache consistent with the old partial-load semantics.
    struct Refresh { Mapper001& mapper; ~Refresh() { mapper.updateBankWindows(); } } refresh{*this};
    if (!read_u8(p,end,shiftReg)) return false;
    uint8_t serialState = 0;
    if (!read_u8(p,end,serialState)) return false;
    shiftCount = serialState & 7u;
    if (shiftCount > 4u || (serialState & 0x38u)) return false;
    previousWriteCycle = (serialState & 0x40u) != 0;
    thisWriteCycle = (serialState & 0x80u) != 0;
    if (!read_u8(p,end,control)) return false;
    if (!read_u8(p,end,chrBank0)) return false;
    if (!read_u8(p,end,chrBank1)) return false;
    if (!read_u8(p,end,prgBank)) return false;
    if (!read_u8(p,end,mirrorMode)) return false;
    if (!read_bool(p,end,prgRamEnabled)) return false;
    if (!read_bool(p,end,currentPpuA12)) return false;
    // Derived mirroring depends on control, but mirrorMode is already stored.
    return true;
}
