#include "../state_io.h"
#include "Mapper007.h"

#include <algorithm>

Mapper007::Mapper007(uint8_t prgBanks, uint8_t chrBanks, uint8_t submapper, uint32_t ramBytes)
    : Mapper(prgBanks, chrBanks), submapper(submapper), ramBytes(ramBytes) {
    reset();
}

void Mapper007::reset() {
    prgBank32k = 0;
    mirrorMode = 3; // Deterministic power-on latch zero; always one-screen.
}

bool Mapper007::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x6000 && addr < 0x8000 && ramBytes) {
        mappedAddr = PRG_RAM_FLAG | (uint32_t(addr & 0x1FFF) % ramBytes);
        return true;
    }
    if (addr >= 0x8000) {
        // 32KB banking ($8000-$FFFF)
        if (prgBanks <= 1) {
            mappedAddr = uint32_t(addr & 0x3FFF);
            return true;
        }
        const uint32_t banks32k = std::max<uint32_t>(1, uint32_t(prgBanks) / 2u);
        const uint32_t bank = uint32_t(prgBank32k) % banks32k;
        mappedAddr = bank * 0x8000u + uint32_t(addr & 0x7FFF);
        return true;
    }
    return false;
}

bool Mapper007::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (addr >= 0x6000 && addr < 0x8000 && ramBytes) {
        mappedAddr = PRG_RAM_FLAG | (uint32_t(addr & 0x1FFF) % ramBytes);
        return true;
    }
    if (addr >= 0x8000) {
        // Standard AxROM uses three PRG bank bits. The documented 512 KiB
        // AxROM-compatible variant wires D3 to the fourth PRG bank bit.
        prgBank32k = data & (prgBanks > 16u ? 0x0Fu : 0x07u);
        // Bit 4: one-screen mirroring select (0=NT0, 1=NT1)
        mirrorMode = (data & 0x10) ? 4 : 3;
        mappedAddr = 0;
        return true;
    }
    return false;
}

bool Mapper007::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        // AxROM boards typically use CHR-RAM (chrBanks==0) or fixed CHR.
        mappedAddr = addr;
        return true;
    }
    return false;
}

bool Mapper007::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF) {
        if (chrBanks == 0) {
            mappedAddr = addr;
            return true;
        }
        return false;
    }
    return false;
}

// Exact mutable registers and IRQ state; constant ROM geometry is not serialized.
void Mapper007::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, prgBank32k);
    write_u8(out, mirrorMode);
}
bool Mapper007::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!read_u8(p, end, prgBank32k)) return false;
    if (!read_u8(p, end, mirrorMode)) return false;
    return true;
}
