#pragma once

#include <cstdint>
#include "Mapper.h"
#include "FfeFdsByteIrq.h"

// Front Fareast FFE cartridge family.
//
// Mapper 6: FFE mode-selectable latch with legacy default mode 1.
// Mapper 8: legacy alias with default mode 4 (32 KiB PRG).
class Mapper006 final : public Mapper {
public:
    Mapper006(uint16_t prgBanks, uint16_t chrBanks, uint16_t mapperNumber = 6, uint8_t initialMode = 1);

    uint32_t capabilities() const override {
        return MAPPER_CAP_MIRRORING | MAPPER_CAP_IRQ;
    }

    void reset() override;
    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    uint8_t mirroringOverride() const override { return mirrorMode; }
    bool usesCpuClock() const override { return true; }
    void cpuClock() override;
    bool irqState() const override { return irqActive || fdsByteIrq.irq(); }
    void irqClear() override { irqActive = false; fdsByteIrq.pending = false; }

    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

private:
    FfeFdsByteIrq fdsByteIrq;
    const uint16_t mapperNumber;
    uint16_t prg16[2]{};
    uint16_t chr8 = 0;
    uint16_t irqCounter = 0;
    uint8_t mirrorMode = 0xFF;
    bool irqEnabled = false;
    bool irqActive = false;
    const uint8_t initialMode;
    uint8_t latchMode = 1, latchValue = 0;
    bool prgWriteProtected = true;
    bool banking2m = false;
    uint8_t prg2m[4]{};
    void init2mFromLatch();
    void applyLatch();
public:
    bool loadStateV24(const uint8_t*& p, const uint8_t* end);
    bool loadStateV15(const uint8_t*& p, const uint8_t* end);
    bool loadLegacyState(const uint8_t*& p, const uint8_t* end);
};
