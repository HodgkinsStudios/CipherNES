#pragma once

#include <cstdint>
#include "Mapper.h"

// Mapper 1 (MMC1)
class Mapper001 final : public Mapper {
public:
    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_RAM_READ_PASSIVE | (hardwiredMirror ? 0u : MAPPER_CAP_MIRRORING)
            | ((snrom() || ramBytes > 8192u || (chrBanks == 0 && prgBanks > 16)) ? MAPPER_CAP_PPU_ADDRESS_BUS : 0u);
    }
    Mapper001(uint16_t prgBanks, uint16_t chrBanks, uint8_t submapper = 0,
              bool mmc1a = false, uint32_t ramBytes = 8192u, uint32_t nvramBytes = 0,
              uint32_t chrRamBytes = 8192u, bool vsMotherboard = false)
        : Mapper(prgBanks, chrBanks), fixedPrg(submapper == 5 && prgBanks == 2),
          mmc1a(mmc1a || submapper == 3), hardwiredMirror(submapper == 7 || vsMotherboard),
          vsMotherboard(vsMotherboard), ramBytes(ramBytes), nvramBytes(nvramBytes), chrRamBytes(chrRamBytes) { reset(); }

    // Optional archival translation container: immutable for the life of a saved profile.
    void selectLogicalLastBank(bool on) { logicalLastBank=on && prgBanks==18 && chrBanks==0; updateBankWindows(); }
    void reset() override;
    bool usesCpuClock() const override { return true; }
    void cpuClockEx(uint64_t, uint16_t, bool, bool) override {
        previousWriteCycle = thisWriteCycle;
        thisWriteCycle = false;
    }

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    uint8_t mirroringOverride() const override { return hardwiredMirror ? 0xFF : mirrorMode; }
    void ppuAddressBus(uint16_t addr) override { currentPpuA12 = (addr & 0x1000u) != 0; }

    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    // KS-7058 disconnects the MMC1 mirroring output from CIRAM.
    // The cartridge header describes the physical nametable wiring.
    // Vs. CIRAM and shadowed work RAM are on the motherboard. Their
    // enables do not come from the MMC1 expansion PCB register outputs.
    const bool fixedPrg, mmc1a, hardwiredMirror, vsMotherboard;
    const uint32_t ramBytes, nvramBytes, chrRamBytes;
    bool snrom() const { return chrBanks == 0 && chrRamBytes == 8192u && prgBanks <= 16 && ramBytes == 8192u; }
    uint8_t activeChrRegister() const { return (control & 0x10u) && currentPpuA12 ? chrBank1 : chrBank0; }
    uint32_t prgRamAddress(uint16_t addr) const;
    bool logicalLastBank=false;
    uint16_t fixedBankA17(uint16_t bank) const;
    // MMC1 serial load register
    uint8_t shiftReg = 0x10; // 0b10000 indicates empty (per common implementations)
    uint8_t shiftCount = 0;
    bool previousWriteCycle = false, thisWriteCycle = false;

    // Internal registers
    uint8_t control = 0x0C;   // default: PRG mode 3, CHR mode 0, mirroring 0
    uint8_t chrBank0 = 0;
    uint8_t chrBank1 = 0;
    uint8_t prgBank = 0;

    // Derived state
    uint8_t mirrorMode = 0xFF; // 0=H,1=V,2=FOUR not used; MMC1 provides one-screen too
    bool prgRamEnabled = true;
    bool currentPpuA12 = false;

    // Derived PRG windows for both PPU A12 levels. Never serialized.
    uint32_t prgWindowBase[2][2]{};
    // Derived CHR window offsets. Standard 4 KiB-aligned and mirrored
    // power-of-two chips need no per-read division; unusual sizes retain
    // the exact general modulus. These fields are never serialized.
    uint32_t chrWindowBase[2]{};
    uint32_t chrAddressBytes = 0, chrOffsetMask = 0x0fffu;
    bool chrWindowNeedsModulo = false;
    uint32_t mapPrgRom(uint16_t addr, bool a12) const;
    void updateBankWindows();

    void commitRegister(uint16_t addr, uint8_t value);
    void updateMirroring();
    bool prgRamAccessible() const;
};
