#pragma once

#include "Mapper.h"
#include "FfeFdsByteIrq.h"

// iNES Mapper 17: Front Fareast Super Magic Card (subset: play mode banking + IRQ)
class Mapper017 : public Mapper {
public:
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING | MAPPER_CAP_IRQ | MAPPER_CAP_PPU_ADDRESS_BUS | MAPPER_CAP_NAMETABLE | MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_PPU_OBSERVE; }
    Mapper017(uint16_t prgBanks16k, uint16_t chrBanks8k, bool vertical = false, bool magicCard4m = false, int legacyLatchStart = -1);
    bool cpuReadDirect(uint16_t addr, uint8_t& data) override;
    bool cpuPeekDirect(uint16_t addr, uint8_t& data) const override;
    bool nametableMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool nametableMapWrite(uint16_t addr, uint32_t& mappedAddr) override;
    void afterPpuRead(uint16_t addr, uint8_t data) override;

    bool cpuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;
    bool ppuMapRead(uint16_t addr, uint32_t& mappedAddr) override;
    bool ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) override;

    uint8_t mirroringOverride() const override { return mirrorMode; }

    bool irqState() const override { return irqActive || fdsByteIrq.irq(); }
    void irqClear() override { irqActive = false; fdsByteIrq.pending = false; }
    bool usesCpuClock() const override { return true; }
    void cpuClock() override;
    void ppuAddressBus(uint16_t addr) override;
    void reset() override;

    uint32_t saveStateVersion() const override { return 3u; }
    void saveState(std::vector<uint8_t>& out) const override;
    bool loadState(const uint8_t*& p, const uint8_t* end) override;

    bool loadStateV15(const uint8_t*& p, const uint8_t* end);
    bool loadLegacyState(const uint8_t*& p, const uint8_t* end);
private:
    FfeFdsByteIrq fdsByteIrq;
    const bool initialVertical;
    const bool magicCard4m;
    const int legacyLatchStart;
    uint8_t latchMode = 1, latchValue = 0, wramBank = 0;
    bool prgWriteProtected = true, ciram = true, mmc4Mode = false;
    uint8_t ntBanks[4] = {0,1,2,3};
    bool latchFE[2] = {true,true};
    uint8_t mode42 = 3, mode43 = 0;
    uint8_t mirrorMode = 0xFF;
    uint32_t prgBanks8k = 0;

    // 4M banking ($4504-$4507)
    uint8_t prg4m[4] = {0, 1, 2, 3};
    // 2M banking ($8000/$A000/$C000/$E000)
    uint8_t prg2m[4] = {0, 1, 2, 3};

    bool bankingEnabled = true;
    bool use2m = false;

    // CHR
    uint8_t chr8kBank = 0;
    bool chr1kMode = true;
    uint8_t chr1k[8] = {0, 1, 2, 3, 4, 5, 6, 7};

    void setMirroringFrom42Fx(uint16_t addr, uint8_t data);

    // IRQ
    bool irqEnabled = false;
    bool irqSourcePA12 = false;
    uint16_t irqCounter = 0;
    bool lastA12 = false;
    bool irqActive = false;

    void clockIrq();
};
