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

bool Mapper006::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr >= 0x6000 && addr < 0x8000) { mappedAddr = PRG_RAM_FLAG | (addr - 0x6000u); return true; }
    if (addr < 0x8000) return false;
    const uint16_t count = prgBanks ? prgBanks : 1u;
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
    mappedAddr = uint32_t(chr8 % count) * 0x2000u + addr;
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
}

bool Mapper006::loadState(const uint8_t*& p, const uint8_t* end) {
    return loadStateV15(p,end) && fdsByteIrq.load(p,end);
}
bool Mapper006::loadStateV15(const uint8_t*& p, const uint8_t* end) {
    fdsByteIrq.reset();
    using namespace ciphernes_state;
    return read_u16(p, end, prg16[0])
        && read_u16(p, end, prg16[1])
        && read_u16(p, end, chr8)
        && read_u16(p, end, irqCounter)
        && read_u8(p, end, mirrorMode)
        && read_bool(p, end, irqEnabled)
        && read_bool(p, end, irqActive)
        && read_u8(p, end, latchMode) && latchMode < 8u
        && read_u8(p, end, latchValue)
        && read_bool(p, end, prgWriteProtected);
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
    return true;
}
