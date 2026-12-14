#pragma once

#include <cstdint>
#include "Mapper.h"

// Mapper 66 (GxROM / GNROM)
class Mapper066 final : public Mapper {
public:
    Mapper066(uint8_t prgBanks, uint8_t chrBanks, bool busConflicts = true, bool extendedChr = false)
        : Mapper(prgBanks, chrBanks), busConflicts(busConflicts), chrMask(extendedChr ? 0x0Fu : 0x03u) { reset(); }

    uint32_t capabilities() const override { return busConflicts ? MAPPER_CAP_BUS_CONFLICT : 0u; }
    void reset() override;

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    uint32_t saveStateVersion() const override { return 2u; }
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    const bool busConflicts; // Immutable board/profile selection, not state.
    const uint8_t chrMask; // Archival extended latch; standard GNROM uses two bits.
    uint8_t prgBankSelect = 0; // 32KB units
    uint8_t chrBankSelect = 0; // 8KB units
};
