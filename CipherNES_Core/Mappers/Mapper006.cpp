#include "Mapper006.h"
#include "FfeLatch.h"

#include "../state_io.h"

Mapper006::Mapper006(uint16_t prgBanks,
                     uint16_t chrBanks,
                     uint16_t mapperNumber, uint8_t initialMode)
    : Mapper(prgBanks, chrBanks), mapperNumber(mapperNumber), initialMode(mapperNumber == 8 ? 4u : initialMode) {
    reset();
}

void Mapper006::reset() {
    fdsByteIrq.reset();
    latchMode = initialMode;
    latchValue = 0;
    prgWriteProtected = true;
    applyLatch();
    init2mFromLatch();
    irqCounter = 0;
    mirrorMode = 0xFF;
    irqEnabled = false;
    irqActive = false;
}

void Mapper006::applyLatch() {
    const auto banks = ffeLatchBanks(latchMode, latchValue);
    prg16[0] = banks.lo;
    prg16[1] = banks.hi;
    chr8 = banks.chr;
}

void Mapper006::init2mFromLatch() {
    banking2m = false;
    for (unsigned slot=0; slot<4; ++slot)
        prg2m[slot] = uint8_t(prg16[slot >> 1] * 2u + (slot & 1u));
}

bool Mapper006::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x6000 && addr < 0x8000) { mappedAddr = PRG_RAM_FLAG | (addr - 0x6000u); return true; }
    if (addr < 0x8000) return false;
    const uint16_t count = prgBanks ? prgBanks : 1u;
    if (banking2m) {
        const unsigned slot = (addr - 0x8000u) >> 13;
        const uint32_t page = prg2m[slot] % (uint32_t(count) * 2u);
        mappedAddr = PRG_RAM_FLAG | (0x2000u + page * 0x2000u + (addr & 0x1FFFu));
        return true;
    }
    const uint8_t slot = uint8_t((addr - 0x8000) >> 14);
    mappedAddr = PRG_RAM_FLAG | (0x2000u + uint32_t(prg16[slot] % count) * 0x4000u
               + uint32_t(addr & 0x3FFFu));
    return true;
}

bool Mapper006::cpuMapWrite(uint16_t addr,
                            uint32_t& mappedAddr,
                            uint8_t data) {
    if (fdsByteIrq.write(addr,data)) { mappedAddr = 0; return true; }
    switch (addr) {
        case 0x42FC: case 0x42FD: case 0x42FE: case 0x42FF: {
            const uint8_t mirror = uint8_t(((addr & 1u) << 1) | ((data >> 4) & 1u));
            const uint8_t modes[] = {3, 4, 1, 0};
            mirrorMode = modes[mirror];
            latchMode = data >> 5;
            prgWriteProtected = (addr & 2u) != 0;
            applyLatch();
            mappedAddr = 0;
            return true;
        }
        // The older Magic Card 2M selects the four 8 KiB slots at $43FE.
        // $43FF restores the latch map; $43FD also disables the bank mode.
        // Do not claim the later 4M-only enable/register aperture.
        case 0x43FD: case 0x43FE: case 0x43FF:
            banking2m = addr == 0x43FE;
            latchValue = uint8_t((latchValue & 0xFCu) | (data & 3u));
            applyLatch();
            mappedAddr = 0;
            return true;
        case 0x4501:
            irqEnabled = false;
            irqActive = false;
            mappedAddr = 0;
            return true;
        case 0x4502:
            irqCounter = uint16_t((irqCounter & 0xFF00u) | data);
            irqActive = false;
            mappedAddr = 0;
            return true;
        case 0x4503:
            irqCounter = uint16_t((irqCounter & 0x00FFu)
                                | (uint16_t(data) << 8));
            irqEnabled = true;
            irqActive = false;
            mappedAddr = 0;
            return true;
        default:
            break;
    }

    if (addr >= 0x6000 && addr < 0x8000) { mappedAddr = PRG_RAM_FLAG | (addr - 0x6000u); return true; }
    if (addr < 0x8000) return false;

    if (prgWriteProtected) {
        latchValue = data;
        prg2m[(addr - 0x8000u) >> 13] = uint8_t(data >> 2);
        applyLatch();
    }

    else {
        // Unprotected writes modify the currently addressed PRG DRAM page.
        // They do not clock the banking latch.
        return cpuMapRead(addr, mappedAddr);
    }

    mappedAddr = 0;
    return true;
}

bool Mapper006::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr > 0x1FFF) return false;
    const uint16_t count = chrBanks ? chrBanks : 4u; // FFE boards expose 32 KiB CHR RAM.
    mappedAddr = uint32_t((banking2m ? (latchValue & 3u) : chr8) % count) * 0x2000u + addr;
    return true;
}

bool Mapper006::ppuMapWrite(uint16_t addr,
                            uint32_t& mappedAddr,
                            uint8_t /*data*/) {
    return latchMode < 4u && ppuMapRead(addr, mappedAddr);
}

void Mapper006::cpuClock() {
    fdsByteIrq.clock();
    if (!irqEnabled) return;
    ++irqCounter;
    if (irqCounter == 0) {
        irqActive = true;
    }
}

void Mapper006::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u16(out, prg16[0]);
    write_u16(out, prg16[1]);
    write_u16(out, chr8);
    write_u16(out, irqCounter);
    write_u8(out, mirrorMode);
    write_bool(out, irqEnabled);
    write_bool(out, irqActive);
    write_u8(out, latchMode);
    write_u8(out, latchValue);
    write_bool(out, prgWriteProtected);
    fdsByteIrq.save(out);
    write_bool(out, banking2m);
    for (auto b : prg2m) write_u8(out,b);
}

bool Mapper006::loadState(const uint8_t*& p, const uint8_t* end) {
    if (!loadStateV24(p,end) || !ciphernes_state::read_bool(p,end,banking2m)) return false;
    // Modern states serialize electrical bank numbers, not arbitrary
    // offsets. Reject out-of-range registers rather than silently wrapping.
    if (prg16[0] > 15u || prg16[1] > 15u || chr8 > 3u ||
        (mirrorMode > 4u && mirrorMode != 0xFFu)) return false;
    for (auto& b : prg2m) if (!ciphernes_state::read_u8(p,end,b) || b > 63u) return false;
    return true;
}
bool Mapper006::loadStateV24(const uint8_t*& p, const uint8_t* end) {
    return loadStateV15(p,end) && fdsByteIrq.load(p,end);
}
bool Mapper006::loadStateV15(const uint8_t*& p, const uint8_t* end) {
    fdsByteIrq.reset();
    using namespace ciphernes_state;
    const bool ok = read_u16(p, end, prg16[0])
        && read_u16(p, end, prg16[1])
        && read_u16(p, end, chr8)
        && read_u16(p, end, irqCounter)
        && read_u8(p, end, mirrorMode)
        && read_bool(p, end, irqEnabled)
        && read_bool(p, end, irqActive)
        && read_u8(p, end, latchMode) && latchMode < 8u
        && read_u8(p, end, latchValue)
        && read_bool(p, end, prgWriteProtected);
    if (ok) init2mFromLatch();
    return ok;
}

bool Mapper006::loadLegacyState(const uint8_t*& p, const uint8_t* end) {
    fdsByteIrq.reset();
    using namespace ciphernes_state;
    bool oldMode = false;
    if (!read_u16(p,end,prg16[0]) || !read_u16(p,end,prg16[1]) ||
        !read_u16(p,end,chr8) || !read_u16(p,end,irqCounter) ||
        !read_u8(p,end,mirrorMode) || !read_bool(p,end,irqEnabled) ||
        !read_bool(p,end,irqActive) || !read_bool(p,end,oldMode)) return false;
    latchMode = initialMode;
    latchValue = latchMode == 4 ? uint8_t((prg16[0] / 2u) << 4 | (chr8 & 3u)) :
        uint8_t((prg16[0] << 2) | (chr8 & 3u));
    prgWriteProtected = true;
    init2mFromLatch();
    return true;
}
