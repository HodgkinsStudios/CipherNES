#pragma once

#include <cstdint>
#include "Mapper.h"

class Mapper078 final : public Mapper {
public:
    enum class Wiring : uint8_t { LegacyUnspecified, SingleScreen, HorizontalVertical };
    Mapper078(uint8_t prgBanks, uint8_t chrBanks, Wiring wiring = Wiring::LegacyUnspecified, uint32_t chrRamBytes = 8192)
        : Mapper(prgBanks, chrBanks), wiring(wiring), chrRamBytes(chrRamBytes) { reset(); }
    uint32_t capabilities() const override {
        // Both identified physical boards have AND-type PRG bus conflicts.
        // Keep the earlier latch behavior for ambiguous/undeclared images.
        return MAPPER_CAP_MIRRORING |
            (wiring != Wiring::LegacyUnspecified ? uint32_t(MAPPER_CAP_BUS_CONFLICT) : 0u);
    }
    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    uint8_t mirroringOverride() const override;
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;
private:
    const Wiring wiring;
    const uint32_t chrRamBytes;
    uint8_t prgBank = 0;
    uint8_t chrBank = 0;
    uint8_t mirrorBit = 0xFF; // CP164-compatible latch encoding; FF = no writes since reset.
};
