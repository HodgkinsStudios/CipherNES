#pragma once

#include <cstdint>
#include "Mapper.h"

// iNES mapper 15: K-1029/K-1030P multicart ASIC.
class Mapper015 final : public Mapper {
public:
    Mapper015(uint16_t prgBanks, uint16_t chrBanks, bool conversion = false, uint32_t ramBytes = 0)
        : Mapper(prgBanks, chrBanks), conversionProfile(conversion), workRamBytes(ramBytes) { reset(); }
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING; }
    bool selectAssistedRam(bool work, bool graphics) {
        const bool changed = assistedRam != work || assistedChr != graphics;
        assistedRam = work; assistedChr = graphics; return changed;
    }
    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    uint8_t mirroringOverride() const override { return mirrorMode; }
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    const bool conversionProfile;
    const uint32_t workRamBytes;
    bool assistedRam = false, assistedChr = false;
    uint32_t mappedWorkBytes() const { return assistedRam ? 8192u : workRamBytes; }
    uint8_t latch = 0;
    uint8_t mode = 0;
    uint8_t mirrorMode = 1;
    uint16_t pages[4]{};
    void updateBanks();
};
