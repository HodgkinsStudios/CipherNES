#pragma once

#include <cstdint>
#include "Mapper.h"

// Mapper 4 (MMC3)
class Mapper004 final : public Mapper {
public:
    uint32_t capabilities() const override {
        return MAPPER_CAP_MIRRORING | MAPPER_CAP_IRQ | ((legacyScanlineIrq || legacyScanlineClock) ? MAPPER_CAP_SCANLINE : MAPPER_CAP_PPU_ADDRESS_BUS) |
            (mmc6 ? MAPPER_CAP_CPU_DIRECT : 0u) | (!mmc6 && !t9552 ? MAPPER_CAP_CPU_RAM_READ_PASSIVE : 0u);
    }
    Mapper004(uint16_t prgBanks, uint16_t chrBanks, uint32_t ramBytes = 8192,
              bool mmc6 = false, bool fixedMirroring = false, uint32_t chrRamBytes = 8192, bool mcAcc = false, bool t9552 = false, bool legacyScanlineIrq = false, bool legacyScanlineClock = false);

    void reset() override;
    void reset(bool hardReset) override;

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuReadDirect(uint16_t addr, uint8_t& data) override;
    bool cpuPeekDirect(uint16_t addr, uint8_t& data) const override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    uint8_t mirroringOverride() const override { return fixedMirroring ? 0xFF : mirrorMode; }

    bool irqState() const override { return irqActive; }
    void irqClear() override {
        irqActive = false;
        lastA12 = uint16_t(lastA12 & ~uint16_t(0x0007));
    }

    void scanline() override;
    void ppuAddressLatch(uint16_t addr) override;
    void ppuAddressBus(uint16_t addr) override;
    void setMmc3AlternateIrqRevision(bool alternate) override {
        alternateIrqRevision = !mcAcc && alternate;
    }

    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    // Bank registers
    uint8_t bankSelect = 0;
    uint8_t bankData[8]{};
    uint8_t prgMode = 0;
    uint8_t chrMode = 0;

    // Mirroring (0 = horizontal, 1 = vertical). 0xFF means none.
    uint8_t mirrorMode = 0xFF;

    // PRG-RAM
    const uint32_t ramBytes;
    const bool mmc6;
    const bool fixedMirroring;
    const uint32_t chrRamBytes;
    const bool t9552; // NES 2.0 mapper 4:5, canonical dump order
    uint8_t scramblePattern = 0;
    const bool mcAcc; // NES 2.0 submapper 4:3; falling-edge prescaler
    const bool legacyScanlineIrq; // disabled by default; exact archival tutorial mode only
    const bool legacyScanlineClock; // exact nonphysical raster diagnostic, standard counter semantics
    uint8_t mmc6Protect = 0;
    bool prgRamEnabled = false;
    bool prgRamWriteProtected = false;

    // IRQ
    uint8_t irqLatch = 0;
    uint8_t irqCounter = 0;
    bool irqReload = false;
    bool irqEnabled = false;
    bool irqActive = false;

    // Board/profile configuration, not mutable emulated state. It deliberately
    // survives reset and therefore does not need to be part of save states.
    bool alternateIrqRevision = false;

    // A12 edge detector. Bit 12 stores the previous A12 sample; low bits are
    // reserved for a tiny scheduler-phase IRQ delay without changing the save
    // state layout.
    uint16_t lastA12 = 0;
    uint8_t a12LowCounter = 0; // MC-ACC instead stores its modulo-8 edge phase here

    // Cached bank indices
    uint32_t prgBank[4]{};   // 8KB banks
    uint16_t chrBank[8]{};  // 1KB banks

    void clockIrqCounter();
    void updateBanks();
    uint32_t prgBankCount8k() const;
    uint32_t chrBankCount1k() const;
};
