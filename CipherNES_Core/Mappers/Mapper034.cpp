#include "Mapper034.h"

#include "../state_io.h"

void Mapper034::reset() {
    prgBankSelect = 0;
    chrBank0 = 0;
    chrBank1 = 1;
}

bool Mapper034::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (prgRamBytes && addr >= 0x6000 && addr <= 0x7FFF) {
        mappedAddr = Mapper::PRG_RAM_FLAG | (uint32_t(addr & 0x1FFF) % prgRamBytes);
        return true;
    }

    if (addr >= 0x8000) {
        if (prgBanks <= 1) {
            mappedAddr = uint32_t(addr & 0x3FFF);
            return true;
        }
        const uint16_t banks32k = prgBanks > 1 ? uint16_t(prgBanks / 2) : 1;
        const uint16_t bank = prgBankSelect % banks32k;
        mappedAddr = uint32_t(bank) * 0x8000 + uint32_t(addr & 0x7FFF);
        return true;
    }

    return false;
}

bool Mapper034::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (addr >= 0x6000 && addr <= 0x7FFF) {
        // The latch and work RAM see the same write; RAM retains all eight bits.
        if (nina && addr == 0x7FFD) prgBankSelect = data & 1u;
        if (nina && addr == 0x7FFE) chrBank0 = data & (hybridConversion ? 0xFFu : 0x0Fu);
        if (nina && addr == 0x7FFF) chrBank1 = data & (hybridConversion ? 0xFFu : 0x0Fu);
        if (prgRamBytes) {
            mappedAddr = Mapper::PRG_RAM_FLAG | (uint32_t(addr & 0x1FFF) % prgRamBytes);
            return true;
        }
        if (nina && addr >= 0x7FFD) { mappedAddr = 0; return true; }
        return false;
    }
    // Old emulator-targeted conversions combine the NINA CHR ports with
    // BNROM-style PRG writes. Genuine NINA boards never decode this window.
    if ((!nina || combined || hybridConversion) && addr >= 0x8000) {
        // Original BNROM uses two address bits. Larger BxROM images
        // describe the documented oversize extension; retain all eight
        // latch bits and let the ROM geometry mirror unused lines.
        // Cartridge bus conflicts are applied upstream.
        prgBankSelect = prgBanks > 8u ? data : (data & 3u);
        mappedAddr = 0;
        return true;
    }

    return false;
}

bool Mapper034::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        if (!nina || chrBanks == 0) {
            mappedAddr = addr;
        } else if (addr <= 0x0FFF) {
            mappedAddr = uint32_t(chrBank0 % (chrBanks * 2u)) * 0x1000u + uint32_t(addr & 0x0FFF);
        } else {
            mappedAddr = uint32_t(chrBank1 % (chrBanks * 2u)) * 0x1000u + uint32_t(addr & 0x0FFF);
        }
        return true;
    }
    return false;
}

bool Mapper034::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF) {
        if (!nina || chrBanks == 0) {
            mappedAddr = addr;
        } else if (addr <= 0x0FFF) {
            mappedAddr = uint32_t(chrBank0 % (chrBanks * 2u)) * 0x1000u + uint32_t(addr & 0x0FFF);
        } else {
            mappedAddr = uint32_t(chrBank1 % (chrBanks * 2u)) * 0x1000u + uint32_t(addr & 0x0FFF);
        }
        return chrBanks == 0;
    }
    return false;
}

void Mapper034::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, prgBankSelect);
    write_u8(out, chrBank0);
    write_u8(out, chrBank1);
}

bool Mapper034::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!read_u8(p, end, prgBankSelect)) return false;
    if (p < end) {
        if (!read_u8(p, end, chrBank0)) return false;
        if (!read_u8(p, end, chrBank1)) return false;
    } else {
        chrBank0 = 0;
        chrBank1 = 1;
    }
    return true;
}
