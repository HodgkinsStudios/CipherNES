#include "../state_io.h"
#include "Mapper099.h"

Mapper099::Mapper099(uint16_t prgBanks16k, uint16_t chrBanks8k, bool arcade, uint8_t emptyMask, bool noChr)
    : Mapper(prgBanks16k, chrBanks8k), arcadeRam(arcade), absentPrgMask(emptyMask), absentChr(noChr) {
    prgBanks8k = uint32_t(prgBanks16k) * 2u;
}

void Mapper099::reset() {
    bankSel = 0;
}

bool Mapper099::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    // Single-CPU UniSystem with the dedicated shared-RAM jumper.
    // The 2 KiB motherboard RAM repeats four times; dual-CPU arbitration
    // requires a separate machine profile and is deliberately not modeled.
    if (arcadeRam && addr >= 0x6000 && addr < 0x8000) {
        mappedAddr = PRG_RAM_FLAG | (addr & 0x07FFu);
        return true;
    }
    if (addr >= 0x8000) {
        uint32_t bank = (addr - 0x8000u) >> 13;
        // The padded iNES 48 KiB image stores Gumshoe's alternate first
        // socket at bank 4; banks 1,2,3 never move. Empty sockets are open bus.
        if (bank == 0 && bankSel && prgBanks8k >= 5u) bank = 4;
        if (bank >= prgBanks8k || (bank<4 && (absentPrgMask&(1u<<bank)))) return false;
        mappedAddr = bank * 0x2000u + (addr & 0x1FFFu);
        return true;
    }
    return false;
}

bool Mapper099::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (arcadeRam && addr >= 0x6000 && addr < 0x8000) {
        mappedAddr = PRG_RAM_FLAG | (addr & 0x07FFu);
        return true;
    }
    if (addr == 0x4016) {
        bankSel = (data >> 2) & 0x01;
        return true;
    }
    return false;
}

bool Mapper099::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        if (absentChr) { mappedAddr=CHR_OPEN_BUS; return true; }
        if (chrBanks == 0) {
            mappedAddr = addr;
            return true;
        }
        const uint32_t banks = uint32_t(chrBanks);
        const uint32_t bank = uint32_t(bankSel);
        if (bank >= banks) {
            // The selected socket is absent: no CHR device drives AD0-AD7.
            mappedAddr = CHR_OPEN_BUS;
            return true;
        }
        mappedAddr = bank * 0x2000u + addr;
        return true;
    }
    return false;
}

bool Mapper099::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF && chrBanks == 0 && !absentChr) {
        mappedAddr = addr;
        return true;
    }
    return false;
}

// Exact mutable registers and IRQ state; constant ROM geometry is not serialized.
void Mapper099::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, bankSel);
}
bool Mapper099::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!read_u8(p, end, bankSel)) return false;
    return true;
}
