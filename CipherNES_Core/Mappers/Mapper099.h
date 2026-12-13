#pragma once

#include "Mapper.h"

// iNES Mapper 99: Vs. System mapper (CNROM-like)
class Mapper099 : public Mapper {
public:
    Mapper099(uint16_t prgBanks16k, uint16_t chrBanks8k, bool arcade = false, uint8_t absentPrgMask = 0, bool absentChr = false);

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    void reset() override;

    uint32_t saveStateVersion() const override { return 2u; }
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    uint8_t bankSel = 0; // bit2 of $4016
    uint32_t prgBanks8k = 0;
    bool arcadeRam = false;
    const uint8_t absentPrgMask;
    const bool absentChr;
};
