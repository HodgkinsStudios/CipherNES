#include "Mapper078.h"
#include "../state_io.h"

void Mapper078::reset() { prgBank = 0; chrBank = 0; mirrorBit = 0xFF; }

uint8_t Mapper078::mirroringOverride() const {
    if (wiring == Wiring::LegacyUnspecified) return mirrorBit;
    // Use deterministic latch bit 0 before its first write, not a static
    // nametable header flag: neither physical board has four-screen RAM.
    const uint8_t bit = mirrorBit == 1u ? 1u : 0u;
    return wiring == Wiring::SingleScreen ? uint8_t(3u + bit) : bit;
}

bool Mapper078::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x8000 && addr <= 0xBFFF) {
        mappedAddr = uint32_t(prgBank % (prgBanks ? prgBanks : 1)) * 0x4000u + uint32_t(addr & 0x3FFF);
        return true;
    }
    if (addr >= 0xC000) {
        const uint8_t bank = prgBanks ? uint8_t(prgBanks - 1) : 0;
        mappedAddr = uint32_t(bank) * 0x4000u + uint32_t(addr & 0x3FFF);
        return true;
    }
    return false;
}

bool Mapper078::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (addr >= 0x8000) {
        prgBank = data & 0x07;
        if (prgBanks) prgBank %= prgBanks;
        chrBank = (data >> 4) & 0x0F;
        if (chrBanks) chrBank = uint8_t(chrBank % chrBanks);
        else if (chrRamBytes <= 8192) chrBank = 0;
        mirrorBit = (data & 0x08) ? 1 : 0;
        mappedAddr = 0;
        return true;
    }
    return false;
}

bool Mapper078::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        mappedAddr = chrBanks ? (uint32_t(chrBank) * 0x2000u + addr) :
            (chrRamBytes ? (uint32_t(chrBank) * 0x2000u + addr) % chrRamBytes : Mapper::CHR_OPEN_BUS);
        return true;
    }
    return false;
}

bool Mapper078::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF) { mappedAddr = chrBanks ? (uint32_t(chrBank) * 0x2000u + addr) :
            (chrRamBytes ? (uint32_t(chrBank) * 0x2000u + addr) % chrRamBytes : Mapper::CHR_OPEN_BUS); return chrBanks == 0 && chrRamBytes != 0; }
    return false;
}

void Mapper078::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, prgBank); write_u8(out, chrBank); write_u8(out, mirrorBit);
}

bool Mapper078::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    // The old H/V override was numerically identical to the raw latch bit.
    // Reinterpret that bit through the installed board rather than persisting wiring.
    const uint8_t* next = p;
    uint8_t prg = 0, chr = 0, bit = 0;
    if (!read_u8(next, end, prg) || !read_u8(next, end, chr) || !read_u8(next, end, bit) ||
        prg > 7u || chr > 15u || (bit > 1u && bit != 0xFFu)) return false;
    prgBank = prg; chrBank = chr; mirrorBit = bit; p = next;
    return true;
}
