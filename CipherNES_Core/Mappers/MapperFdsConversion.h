#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <algorithm>

// Discrete FDS-to-cartridge boards, not native disk-system emulation.
class MapperFdsConversion final : public Mapper {
public:
    MapperFdsConversion(uint16_t prg, uint16_t chr, uint16_t board, uint8_t variant)
        : Mapper(prg, chr), board(board), variant(variant) {}
    // NESdev's documented legacy mapper 108 PCB-disambiguation heuristic.
    static constexpr uint8_t legacy108(uint16_t chr, bool horizontal) {
        return chr == 0 ? (horizontal ? 1 : 3) : (chr > 2 ? 2 : 4);
    }
    uint32_t capabilities() const override {
        return (board == 40 ? MAPPER_CAP_IRQ : 0u) | (board == 103 ? MAPPER_CAP_MIRRORING : 0u);
    }
    void reset() override { reset(true); }
    void reset(bool hard) override {
        // Mapper 103 registers survive console RESET; power-up is deterministic.
        if (!hard && board == 103) return;
        bank = chrBank = 0; mirror = 0xff; count = 0;
        ramDisabled = enabled = irq = false;
    }
    bool cpuMapRead(uint16_t a, uint32_t& m) override {
        if (a < 0x6000) return false;
        if (board == 103) {
            const bool low = a < 0x8000, high = a >= 0xb800 && a < 0xd800;
            if (!ramDisabled && (low || high)) {
                m = PRG_RAM_FLAG | (low ? a-0x6000u : a-0xb800u+0x2000u); return true;
            }
            m = low ? prgOffset(bank,a) : 0x18000u + a-0x8000u; return true;
        }
        if (board == 108) {
            const unsigned pages = std::max(4u,unsigned(prgBanks)*2u);
            m = prgOffset(a < 0x8000 ? (variant == 4 ? pages-1 : bank) : pages-4+(a-0x8000u)/0x2000u,a);
            return true;
        }
        // NTDEC 2722: $6000 is ROM rather than SRAM.
        const unsigned page = a < 0x8000 ? 6u : a < 0xa000 ? 4u : a < 0xc000 ? 5u : a < 0xe000 ? bank&7u : 7u;
        m = prgOffset(page,a); return true;
    }
    bool cpuMapWrite(uint16_t a, uint32_t& m, uint8_t d) override {
        m = 0;
        if (board == 103) {
            // RAM writes are independent of the read mux.
            if (a >= 0x6000 && a < 0x8000) { m = PRG_RAM_FLAG | (a-0x6000u); return true; }
            if (a >= 0xb800 && a < 0xd800) { m = PRG_RAM_FLAG | (a-0xb800u+0x2000u); return true; }
            switch (a & 0xf000u) {
                case 0x8000: bank = d & 15u; return true;
                case 0xe000: mirror = (d & 8u) ? 0 : 1; return true;
                case 0xf000: ramDisabled = (d & 0x10u) != 0; return true;
                default: return false;
            }
        }
        if (a < 0x8000) return false;
        if (board == 108) {
            if (variant == 1 && a >= 0xf000) bank = d;
            if (variant == 2 && a >= 0xe000) bank = chrBank = d;
            if (variant == 3) bank = d;
            if (variant == 4) chrBank = d;
            return true;
        }
        switch (a & 0xe000u) {
            case 0x8000: enabled = irq = false; count = 0; break;
            case 0xa000: enabled = true; break;
            case 0xe000: bank = d & 7u; break;
        }
        return true;
    }
    bool ppuMapRead(uint16_t a, uint32_t& m) override {
        if (a >= 0x2000) return false;
        m = chrBanks ? (unsigned(chrBank)%chrBanks)*0x2000u+a : a; return true;
    }
    bool ppuMapWrite(uint16_t a, uint32_t& m, uint8_t) override { return chrBanks == 0 && ppuMapRead(a,m); }
    uint8_t mirroringOverride() const override { return mirror; }
    bool usesCpuClock() const override { return board == 40; }
    void cpuClock() override {
        if (board == 40 && enabled && count < 4096u && ++count == 4096u) { enabled = false; irq = true; }
    }
    bool irqState() const override { return irq; }
    void irqClear() override { irq = false; }
    void saveState(std::vector<uint8_t>& out) const override {
        using namespace ciphernes_state;
        write_u8(out,variant); write_u8(out,bank); write_u8(out,chrBank); write_u8(out,mirror);
        write_u16(out,count); write_bool(out,ramDisabled); write_bool(out,enabled); write_bool(out,irq);
    }
    bool loadState(const uint8_t*& p, const uint8_t* end) override {
        using namespace ciphernes_state;
        const uint8_t* q=p; uint8_t v,b,c,mi,r,e,i; uint16_t n;
        if (!read_u8(q,end,v)||!read_u8(q,end,b)||!read_u8(q,end,c)||!read_u8(q,end,mi)||
            !read_u16(q,end,n)||!read_u8(q,end,r)||!read_u8(q,end,e)||!read_u8(q,end,i) ||
            v!=variant || (mi!=0xff && mi>1) || n>4096 || r>1 || e>1 || i>1) return false;
        bank=b;chrBank=c;mirror=mi;count=n;ramDisabled=r;enabled=e;irq=i;p=q;return true;
    }
private:
    const uint16_t board;
    const uint8_t variant;
    uint8_t bank = 0, chrBank = 0, mirror = 0xff;
    uint16_t count = 0;
    bool ramDisabled = false, enabled = false, irq = false;
    uint32_t prgOffset(unsigned page, uint16_t addr) const {
        return (page % std::max(1u, unsigned(prgBanks)*2u))*0x2000u + (addr & 0x1fffu);
    }
};
