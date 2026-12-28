#pragma once

#include <cstdint>
#include "Mapper.h"

// Mapper 0 (NROM)
class Mapper000 final : public Mapper {
public:
    uint32_t capabilities() const override { return MAPPER_CAP_CPU_RAM_READ_PASSIVE; }
    Mapper000(uint8_t prgBanks, uint8_t chrBanks, uint32_t ramBytes = 8192u, uint32_t chrRamBytes = 8192u) : Mapper(prgBanks, chrBanks), ramBytes(ramBytes), chrRamBytes(chrRamBytes) {}

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
private:
    const uint32_t ramBytes;
    const uint32_t chrRamBytes;
};
