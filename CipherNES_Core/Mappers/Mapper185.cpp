#include "Mapper185.h"
#include "../state_io.h"

// Protected CNROM: D0-D1 select the CHR chip, not a bank of an 8 KiB ROM.
// The cartridge applies PRG-ROM AND bus conflicts before this latch sees data.
void Mapper185::reset() { selectLatch = 0; }

bool Mapper185::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x8000) { mappedAddr = addr & (prgBanks > 1 ? 0x7FFF : 0x3FFF); return true; }
    return false;
}

bool Mapper185::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (addr >= 0x8000) {
        selectLatch = data & 3u;
        mappedAddr = 0;
        return true;
    }
    return false;
}

bool Mapper185::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr > 0x1FFF) return false;
    if (chrBanks && chipSelect != 0xFF && selectLatch != chipSelect) {
        mappedAddr = d0Pullup ? CHR_OPEN_BUS_D0_PULLUP : CHR_OPEN_BUS;
    } else {
        // No fabricated protection sequence for an unknown legacy chip select.
        mappedAddr = chipSelect == 0xFF && chrBanks ?
            uint32_t(selectLatch % chrBanks) * 0x2000u + addr : uint32_t(addr);
    }
    return true;
}

bool Mapper185::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF && !chrBanks) { mappedAddr = addr; return true; }
    return false;
}

void Mapper185::saveState(std::vector<uint8_t>& out) const { ciphernes_state::write_u8(out, selectLatch); }
bool Mapper185::loadState(const uint8_t*& p, const uint8_t* end) {
    return ciphernes_state::read_u8(p, end, selectLatch) && selectLatch <= 3;
}
