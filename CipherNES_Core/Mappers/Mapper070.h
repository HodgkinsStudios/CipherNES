#pragma once
#include <cstdint>
#include "Mapper.h"

// iNES mapper 70: Bandai 74161/7432 board, hardwired mirroring from header.
class Mapper070 final : public Mapper {
public:
    Mapper070(uint16_t prgBanks, uint16_t chrBanks, bool oneScreen = false) : Mapper(prgBanks, chrBanks), oneScreenBoard(oneScreen) { reset(); }
    uint32_t capabilities() const override { return oneScreenBoard ? MAPPER_CAP_BUS_CONFLICT | MAPPER_CAP_MIRRORING : 0u; }
    uint8_t mirroringOverride() const override { return oneScreenBoard ? mirrorMode : 0xFF; }
    uint32_t saveStateVersion() const override { return oneScreenBoard ? 2u : 1u; }
    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;
private:
    const bool oneScreenBoard;
    uint8_t mirrorMode = 3;
    uint8_t prgBank = 0;
    uint8_t chrBank = 0;
};
