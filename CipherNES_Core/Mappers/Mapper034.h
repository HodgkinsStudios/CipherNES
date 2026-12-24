#pragma once

#include <cstdint>
#include "Mapper.h"

// Mapper 34 combines two unrelated discrete-logic cartridge boards.
class Mapper034 final : public Mapper {
public:
    Mapper034(uint16_t prgBanks, uint16_t chrBanks, uint8_t submapper = 0, uint32_t ramBytes = UINT32_MAX, bool legacyCombined = false, bool bnromBusConflicts = true)
        : Mapper(prgBanks, chrBanks), nina(submapper == 1 || (submapper == 0 && chrBanks > 1)), prgRamBytes(ramBytes == UINT32_MAX ? (nina ? 8192u : 0u) : ramBytes), combined(legacyCombined && nina), busConflicts(!nina && bnromBusConflicts) { reset(); }

    uint32_t capabilities() const override { return busConflicts ? MAPPER_CAP_BUS_CONFLICT : 0u; }

    // Nonstandard historical image; only enabled by an exact opt-in profile.
    void selectHybridConversion(bool enabled) { hybridConversion = enabled && nina; }
    void reset() override;

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    const bool nina;
    const uint32_t prgRamBytes;
    const bool combined;
    bool hybridConversion=false;
    const bool busConflicts;
    uint8_t prgBankSelect = 0;
    uint8_t chrBank0 = 0;
    uint8_t chrBank1 = 1;
};
