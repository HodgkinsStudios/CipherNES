#pragma once

#include <cstdint>
#include "Mapper.h"

class Mapper185 final : public Mapper {
public:
    Mapper185(uint16_t prgBanks, uint16_t chrBanks, uint8_t submapper, bool d0Pullup = false)
        : Mapper(prgBanks, chrBanks), chipSelect(submapper >= 4 && submapper <= 7 ? submapper - 4 : 0xFF), d0Pullup(d0Pullup) { reset(); }
    uint32_t capabilities() const override { return MAPPER_CAP_BUS_CONFLICT; }
    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;
private:
    const uint8_t chipSelect; // 0..3: fixed ROM chip select, FF: legacy metadata missing
    const bool d0Pullup; // Optional physical resistor on the external CHR D0 line.
    uint8_t selectLatch = 0;
};
