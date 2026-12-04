#pragma once
#include "Mapper.h"
#include "../state_io.h"

// WS multicart base board: separate PRG/mirror/lock and CHR latches.
// Board behavior cross-checked against Mesen2 Super40in1Ws.h (blob 89a36dcc).
// Additional CNROM, outer-bank and DIP variants are not yet modeled.
class Mapper332 final : public Mapper {
public:
    Mapper332(uint16_t p, uint16_t c) : Mapper(p,c) { reset(); }
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING; }
    uint8_t mirroringOverride() const override { return (prgLatch & 0x10u) ? 0 : 1; }
    void reset() override { prgLatch = chrLatch = 0; }
    bool cpuMapRead(uint16_t a, uint32_t& m) override {
        if (a < 0x8000u || !prgBanks) return false;
        unsigned bank = prgLatch & 7u;
        // D3 selects repeated 16 KiB bank; otherwise CPU A14 selects the half.
        if (!(prgLatch & 8u)) bank = (bank & ~1u) | ((a >> 14) & 1u);
        m = (bank % prgBanks) * 0x4000u + (a & 0x3FFFu);
        return true;
    }
    bool cpuMapWrite(uint16_t a, uint32_t& m, uint8_t d) override {
        if (a < 0x6000u || a >= 0x7000u) return false;
        m = 0;
        if (!(prgLatch & 0x20u)) {
            if (a & 1u) chrLatch = d;
            else prgLatch = d;
        }
        return true;
    }
    bool ppuMapRead(uint16_t a, uint32_t& m) override {
        if (a > 0x1FFFu || !chrBanks) return false;
        m = (unsigned(chrLatch) % chrBanks) * 0x2000u + a;
        return true;
    }
    bool ppuMapWrite(uint16_t, uint32_t&, uint8_t) override { return false; }
    void saveState(std::vector<uint8_t>& out) const override {
        ciphernes_state::write_u8(out,prgLatch);
        ciphernes_state::write_u8(out,chrLatch);
    }
    bool loadState(const uint8_t*& p, const uint8_t* end) override {
        return ciphernes_state::read_u8(p,end,prgLatch) && ciphernes_state::read_u8(p,end,chrLatch);
    }
private:
    uint8_t prgLatch=0, chrLatch=0;
};
