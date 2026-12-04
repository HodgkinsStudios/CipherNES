#include "../state_io.h"
#include "Mapper033.h"

Mapper033::Mapper033(uint8_t prgBanks16k, uint8_t chrBanks8k, bool irqBoard)
    : Mapper(prgBanks16k, chrBanks8k), tc0690(irqBoard) {
    prgBanks8k = uint32_t(prgBanks16k) * 2u;
}

void Mapper033::reset() {
    prgReg0 = 0;
    prgReg1 = 1;
    chr2k0 = 0;
    chr2k1 = 1;
    chr1k[0] = 0;
    chr1k[1] = 1;
    chr1k[2] = 2;
    chr1k[3] = 3;
    mirrorMode = 0xFF;
    irqLatch = irqCounter = a12Low = irqDelay = 0;
    irqReload = irqEnabled = irqActive = lastA12 = false;
}

bool Mapper033::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x8000) {
        const uint32_t bank = (uint32_t(addr) - 0x8000u) >> 13; // 0..3 for $8000/$A000/$C000/$E000
        const uint32_t offset = addr & 0x1FFF;
        const uint32_t lastBank = (prgBanks8k == 0) ? 0 : (prgBanks8k - 1);
        const uint32_t secondLast = (prgBanks8k < 2) ? 0 : (prgBanks8k - 2);

        uint32_t sel = 0;
        switch (bank) {
            case 0: sel = prgReg0; break;
            case 1: sel = prgReg1; break;
            case 2: sel = secondLast; break;
            case 3: sel = lastBank; break;
            default: sel = 0; break;
        }
        if (prgBanks8k) sel %= prgBanks8k;
        mappedAddr = sel * 0x2000u + offset;
        return true;
    }
    return false;
}

bool Mapper033::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    (void)mappedAddr;
    if (tc0690 && addr >= 0xC000) {
        switch (addr & 0xE003) {
            case 0xC000: irqLatch = data ^ 0xFFu; break;
            case 0xC001: irqReload = true; break;
            case 0xC002: irqEnabled = true; break;
            case 0xC003: irqEnabled = false; irqClear(); break;
            case 0xE000: mirrorMode = (data & 0x40) ? 0 : 1; break;
            default: break;
        }
        return true;
    }
    if (addr >= 0x8000 && addr <= 0xBFFF) {
        const uint16_t r = addr & 0xA003;
        switch (r) {
            case 0x8000: {
                // .MPP PPPP: M=mirroring, P=PRG reg0
                const bool m = (data & 0x40) != 0;
                if (!tc0690) mirrorMode = m ? 0 : 1; // 0=H, 1=V
                prgReg0 = data & 0x3F;
            } break;
            case 0x8001:
                prgReg1 = data & 0x3F;
                break;
            case 0x8002:
                chr2k0 = uint16_t(data);
                break;
            case 0x8003:
                chr2k1 = uint16_t(data);
                break;
            case 0xA000:
                chr1k[0] = data;
                break;
            case 0xA001:
                chr1k[1] = data;
                break;
            case 0xA002:
                chr1k[2] = data;
                break;
            case 0xA003:
                chr1k[3] = data;
                break;
            default:
                break;
        }
        return true;
    }
    return false;
}

bool Mapper033::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr <= 0x1FFF) {
        if (chrBanks == 0) {
            mappedAddr = addr;
            return true;
        }

        if (addr < 0x0800) {
            mappedAddr = uint32_t(chr2k0) * 0x0800u + (addr & 0x07FF);
            return true;
        }
        if (addr < 0x1000) {
            mappedAddr = uint32_t(chr2k1) * 0x0800u + (addr & 0x07FF);
            return true;
        }
        const uint16_t sub = (addr - 0x1000) >> 10; // 0..3
        mappedAddr = uint32_t(chr1k[sub]) * 0x0400u + (addr & 0x03FF);
        return true;
    }
    return false;
}

bool Mapper033::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (addr <= 0x1FFF && chrBanks == 0) {
        mappedAddr = addr;
        return true;
    }
    return false;
}

// TC0690 uses a filtered A12 counter and delayed IRQ assertion. The
// 22-cycle delay follows the documented implementation reference; physical
// silicon timing remains to be independently verified.
void Mapper033::ppuAddressBus(uint16_t addr) {
    if (!tc0690) return;
    const bool a12 = (addr & 0x1000u) != 0;
    if (!a12) { if (a12Low != 255) ++a12Low; }
    else {
        if (!lastA12 && a12Low >= 8) {
            if (irqCounter == 0 || irqReload) irqCounter = irqLatch;
            else --irqCounter;
            irqReload = false;
            if (irqCounter == 0 && irqEnabled && !irqActive && !irqDelay) irqDelay = 22;
        }
        a12Low = 0;
    }
    lastA12 = a12;
}
void Mapper033::cpuClock() {
    if (irqDelay && --irqDelay == 0 && irqEnabled) irqActive = true;
}

// Exact mutable registers and IRQ state; constant ROM geometry is not serialized.
void Mapper033::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u8(out, mirrorMode);
    write_u8(out, prgReg0);
    write_u8(out, prgReg1);
    write_u16(out, chr2k0);
    write_u16(out, chr2k1);
    for (auto value : chr1k) write_u8(out, value);
    if (tc0690) {
        write_u8(out, irqLatch); write_u8(out, irqCounter); write_u8(out, a12Low); write_u8(out, irqDelay);
        write_bool(out, irqReload); write_bool(out, irqEnabled); write_bool(out, irqActive); write_bool(out, lastA12);
    }
}
bool Mapper033::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    if (!read_u8(p, end, mirrorMode)) return false;
    if (!read_u8(p, end, prgReg0)) return false;
    if (!read_u8(p, end, prgReg1)) return false;
    if (!read_u16(p, end, chr2k0)) return false;
    if (!read_u16(p, end, chr2k1)) return false;
    for (auto& value : chr1k) if (!read_u8(p, end, value)) return false;
    if (tc0690 && !(read_u8(p,end,irqLatch) && read_u8(p,end,irqCounter) && read_u8(p,end,a12Low) && read_u8(p,end,irqDelay)
        && read_bool(p,end,irqReload) && read_bool(p,end,irqEnabled) && read_bool(p,end,irqActive) && read_bool(p,end,lastA12))) return false;
    return true;
}
