#pragma once

#include <cstdint>
#include "Mapper.h"

class Mapper232 final : public Mapper {
public:
    Mapper232(uint8_t prgBanks, uint8_t chrBanks, uint8_t submapper = 0) : Mapper(prgBanks, chrBanks), submapper(submapper) { reset(); }
    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;
private:
    const uint8_t submapper;
    uint8_t outerBank = 0;
    uint8_t innerBank = 0;
};
