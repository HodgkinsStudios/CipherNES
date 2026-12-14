#include "MapperMulticart.h"
#include "../state_io.h"

namespace {
static const uint8_t kPrg244[4][4] = {
    {0,1,2,3}, {3,2,1,0}, {0,2,1,3}, {3,1,2,0}
};
static const uint8_t kChr244[8][8] = {
    {0,1,2,3,4,5,6,7}, {0,2,1,3,4,6,5,7},
    {0,1,4,5,2,3,6,7}, {0,4,1,5,2,6,3,7},
    {0,4,2,6,1,5,3,7}, {0,2,4,6,1,3,5,7},
    {7,6,5,4,3,2,1,0}, {7,6,5,4,3,2,1,0}
};
}

MapperMulticart::MapperMulticart(uint16_t prgBanks, uint16_t chrBanks, uint16_t mapper, uint32_t ramBytes, bool resetCollection)
    : Mapper(prgBanks, chrBanks), mapperNumber(mapper), workRamBytes(ramBytes),
      legacyResetCollection(resetCollection && (mapper == 233 || mapper == 227) && prgBanks == 32 && chrBanks == 32) {
    reset(true);
}

uint32_t MapperMulticart::capabilities() const {
    switch (mapperNumber) {
        case 225: return MAPPER_CAP_MIRRORING | MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_CPU_PARTIAL_BUS;
        case 226: case 227: case 228: case 229:
        case 230: case 231: case 233: case 235: case 255:
            return MAPPER_CAP_MIRRORING;
        default:
            return 0;
    }
}

void MapperMulticart::set32k(uint16_t page32k) {
    prgPage[0] = uint16_t(page32k * 2u);
    prgPage[1] = uint16_t(page32k * 2u + 1u);
}

void MapperMulticart::reset() { reset(true); }

// Legacy 32-game image layout: each 16 KiB program is mirrored and its
// matching 8 KiB pattern bank is rotated eight positions. The mirroring
// table follows matching standalone cartridges, not a measured PCB latch.
void MapperMulticart::selectLegacyGame(uint8_t game) {
    static constexpr uint8_t mirror233[32] = {
        0,0,1,0,0,0,0,0, 0,0,0,1,1,0,0,0,
        0,0,1,1,1,1,0,1, 0,0,0,0,0,1,1,0
    };
    // Prefer the corresponding ordinary standalone board mirroring rather
    // than the often inconsistent header bits in old pirate variants.
    static constexpr uint8_t mirror227[32] = {
        1,1,1,1,1,1,1,0, 0,1,0,0,1,0,0,1,
        0,0,1,0,1,0,1,1, 1,0,1,1,1,1,1,0
    };
    regs[0] = game & 31u; regs[1] = 0;
    prgPage[0] = prgPage[1] = regs[0];
    chrPage = (regs[0] + 24u) & 31u;
    mirrorMode = (mapperNumber == 227 ? mirror227 : mirror233)[regs[0]];
    resetSeen = true; resetToggle = false; suppressInitialReset = false;
}

void MapperMulticart::reset(bool hardReset) {
    if (legacyResetCollection) {
        selectLegacyGame(hardReset || !resetSeen ? 0 : uint8_t(regs[0] + 1u));
        return;
    }
    // The optional 74LS670 register file has no console-reset input.
    // Use deterministic zero on hard power-up, preserve on soft reset.
    if (mapperNumber != 225u || hardReset) regs[0] = regs[1] = 0;
    prgPage[0] = 0;
    prgPage[1] = 1;
    chrPage = 0;
    mirrorMode = 0xFF;
    suppressInitialReset = false;

    if (mapperNumber == 235u || (mapperNumber == 227u && chrBanks == 0)) {
        writeLatch(0x8000u, 0);
    } else if (mapperNumber == 230u) {
        if (hardReset || !resetSeen) {
            resetToggle = true;
            resetSeen = true;
        } else {
            resetToggle = !resetToggle;
        }
        if (resetToggle) {
            prgPage[0] = 0; prgPage[1] = 7; mirrorMode = 1;
        } else {
            prgPage[0] = 8; prgPage[1] = 9; mirrorMode = 0;
        }
    } else if (mapperNumber == 233u) {
        if (hardReset || !resetSeen) {
            resetToggle = false;
            resetSeen = true;
        } else {
            resetToggle = !resetToggle;
        }
        update226Style(true);
    }
}

void MapperMulticart::update226Style(bool mapper233Mode) {
    uint16_t page = uint16_t(regs[0] & 0x1Fu);
    if (mapper233Mode) page |= uint16_t(resetToggle ? 0x20u : 0u);
    else page |= uint16_t((regs[0] & 0x80u) >> 2);
    page |= uint16_t((regs[1] & 1u) << 6);
    if (regs[0] & 0x20u) prgPage[0] = prgPage[1] = page;
    else { prgPage[0] = uint16_t(page & 0xFEu); prgPage[1] = uint16_t((page & 0xFEu) + 1u); }
    mirrorMode = (regs[0] & 0x40u) ? 1u : 0u;
}

void MapperMulticart::writeLatch(uint16_t addr, uint8_t data) {
    switch (mapperNumber) {
        case 225: {
            const uint16_t high = uint16_t((addr >> 8) & 0x40u);
            const uint16_t page = uint16_t(((addr >> 6) & 0x3Fu) | high);
            if (addr & 0x1000u) prgPage[0] = prgPage[1] = page;
            else { prgPage[0] = uint16_t(page & 0xFEu); prgPage[1] = uint16_t((page & 0xFEu) + 1u); }
            chrPage = uint16_t((addr & 0x3Fu) | high);
            mirrorMode = (addr & 0x2000u) ? 0u : 1u;
            break;
        }
        case 226:
        case 233:
            regs[addr & 1u] = data;
            update226Style(mapperNumber == 233u);
            break;
        case 227: {
            if (chrBanks == 0) {
                const uint16_t page = uint16_t(((addr >> 2) & 0x1Fu) | ((addr & 0x100u) >> 3));
                const bool nrom = (addr & 0x80u) != 0;
                const bool wide = (addr & 1u) != 0;
                const bool fixedLast = (addr & 0x200u) != 0;
                regs[0] = uint8_t(addr);
                regs[1] = uint8_t(addr >> 8);
                prgPage[0] = wide ? uint16_t(page & ~1u) : page;
                if (nrom) prgPage[1] = wide ? uint16_t(prgPage[0] + 1u) : page;
                else if (workRamBytes) prgPage[1] = prgPage[0];
                else prgPage[1] = fixedLast ? uint16_t(page | 7u) : uint16_t(page & ~7u);
                mirrorMode = (addr & 2u) ? 0u : 1u;
                break;
            }
            const uint16_t page = uint16_t(((addr >> 2) & 0x1Fu) | ((addr & 0x100u) >> 3));
            const bool s = (addr & 1u) != 0;
            const bool l = (addr & 0x200u) != 0;
            const bool mode = (addr & 0x80u) != 0;
            if (mode) {
                if (s) { prgPage[0] = uint16_t(page & 0xFEu); prgPage[1] = uint16_t((page & 0xFEu) + 1u); }
                else prgPage[0] = prgPage[1] = page;
            } else if (s) {
                prgPage[0] = uint16_t(page & 0x3Eu);
                prgPage[1] = l ? uint16_t(page | 0x07u) : uint16_t(page & 0x38u);
            } else {
                prgPage[0] = page;
                prgPage[1] = l ? uint16_t(page | 0x07u) : uint16_t(page & 0x38u);
            }
            mirrorMode = (addr & 2u) ? 0u : 1u;
            break;
        }
        case 228: {
            uint16_t chip = uint16_t((addr >> 11) & 3u);
            if (chip == 3u) chip = 2u;
            const uint16_t page = uint16_t(((addr >> 6) & 0x1Fu) | (chip << 5));
            if (addr & 0x20u) prgPage[0] = prgPage[1] = page;
            else { prgPage[0] = uint16_t(page & 0xFEu); prgPage[1] = uint16_t((page & 0xFEu) + 1u); }
            chrPage = uint16_t(((addr & 0x0Fu) << 2) | (data & 3u));
            mirrorMode = (addr & 0x2000u) ? 0u : 1u;
            break;
        }
        case 229:
            chrPage = uint16_t(addr & 0xFFu);
            if ((addr & 0x1Eu) == 0u) { prgPage[0] = 0; prgPage[1] = 1; }
            else prgPage[0] = prgPage[1] = uint16_t(addr & 0x1Fu);
            mirrorMode = (addr & 0x20u) ? 0u : 1u;
            break;
        case 230:
            if (resetToggle) {
                prgPage[0] = uint16_t(data & 7u);
            } else {
                const uint16_t page = uint16_t((data & 0x1Fu) + 8u);
                if (data & 0x20u) prgPage[0] = prgPage[1] = page;
                else { prgPage[0] = uint16_t((data & 0x1Eu) + 8u); prgPage[1] = uint16_t((data & 0x1Eu) + 9u); }
                mirrorMode = (data & 0x40u) ? 1u : 0u;
            }
            break;
        case 231: {
            const uint16_t page = uint16_t(((addr >> 5) & 1u) | (addr & 0x1Eu));
            prgPage[0] = uint16_t(page & 0x1Eu);
            prgPage[1] = page;
            mirrorMode = (addr & 0x80u) ? 0u : 1u;
            break;
        }
        case 235: {
            // A8/A9 select one of four 1 MiB sockets. Preserve the established
            // 2 MiB board population (0/2), while a full 4 MiB image exposes
            // the full two-bit socket address in the documented legacy dump
            // order 0,2,1,3 (A9 is the lower ROM-image index bit).
            const uint16_t socket = uint16_t((addr >> 8) & 3u);
            const bool fullImage = prgBanks == 256u;
            const uint16_t physical = fullImage ? uint16_t(((socket & 1u) << 1) | (socket >> 1)) : uint16_t(socket >> 1);
            const uint16_t page32 = uint16_t((addr & 0x1Fu) | (physical << 5));
            if ((!fullImage && (socket & 1u)) || uint32_t(page32)*2u >= prgBanks)
                prgPage[0] = prgPage[1] = 0xFFFFu;
            else if (addr & 0x0800u)
                prgPage[0] = prgPage[1] = uint16_t(page32 * 2u + ((addr >> 12) & 1u));
            else set32k(page32);
            mirrorMode = (addr & 0x0400u) ? 3u : ((addr & 0x2000u) ? 1u : 0u);
            break;
        }
        case 240:
            set32k(uint16_t((data >> 4) & 0x0Fu));
            chrPage = uint16_t(data & 0x0Fu);
            break;
        case 241:
            set32k(data);
            break;
        case 244:
            if (data & 0x08u) chrPage = kChr244[(data >> 4) & 7u][data & 7u];
            else set32k(kPrg244[(data >> 4) & 3u][data & 3u]);
            break;
        case 255: {
            const uint16_t bit = (addr & 0x1000u) ? 0u : 1u;
            const uint16_t page = uint16_t(((addr >> 8) & 0x40u) | ((addr >> 6) & 0x3Fu));
            prgPage[0] = uint16_t(page & ~bit);
            prgPage[1] = uint16_t(page | bit);
            chrPage = uint16_t(((addr >> 8) & 0x40u) | (addr & 0x3Fu));
            mirrorMode = (addr & 0x2000u) ? 0u : 1u;
            break;
        }
        default: break;
    }
}

// ET-4310/K-1010 boards with the 74LS670 populate four four-bit registers.
// The two otherwise unused saved register bytes pack these four nibbles.
// Higher CPU data lines float; mirrors decode A0-A1 within $5800-$5FFF.
bool MapperMulticart::cpuReadDirect(uint16_t addr, uint8_t& data) {
    if (mapperNumber != 225u || addr < 0x5800u || addr >= 0x6000u) return false;
    const unsigned shift = (addr & 1u) * 4u;
    data = uint8_t((data & 0xF0u) | ((regs[(addr >> 1) & 1u] >> shift) & 0x0Fu));
    return true;
}
bool MapperMulticart::cpuWriteDirect(uint16_t addr, uint8_t data) {
    if (mapperNumber != 225u || addr < 0x5800u || addr >= 0x6000u) return false;
    const unsigned shift = (addr & 1u) * 4u;
    uint8_t& packed = regs[(addr >> 1) & 1u];
    packed = uint8_t((packed & ~(0x0Fu << shift)) | ((data & 0x0Fu) << shift));
    return true;
}

bool MapperMulticart::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if ((mapperNumber == 241u || (mapperNumber == 227u && chrBanks == 0)) && workRamBytes && addr >= 0x6000u && addr < 0x8000u) {
        mappedAddr = PRG_RAM_FLAG | ((addr - 0x6000u) % workRamBytes);
        return true;
    }
    if (addr < 0x8000u) return false;
    const uint16_t count = prgBanks ? prgBanks : 1u;
    const uint8_t slot = uint8_t((addr - 0x8000u) >> 14);
    if (mapperNumber == 235u && prgPage[slot] >= count) return false;
    mappedAddr = uint32_t(prgPage[slot] % count) * 0x4000u + uint32_t(addr & 0x3FFFu);
    // The menu-count solder pads replace ROM A0-A3 when the m latch is set.
    // Default pad population is zero; the cartridge header does not encode it.
    if (mapperNumber == 227u && chrBanks == 0 && !workRamBytes && (regs[1] & 4u)) mappedAddr &= ~0xFu;
    return true;
}

bool MapperMulticart::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if ((mapperNumber == 241u || (mapperNumber == 227u && chrBanks == 0)) && workRamBytes && addr >= 0x6000u && addr < 0x8000u) {
        mappedAddr = PRG_RAM_FLAG | ((addr - 0x6000u) % workRamBytes);
        return true;
    }
    bool handled = false;
    if (mapperNumber == 240u) handled = addr >= 0x4020u && addr <= 0x5FFFu;
    else handled = addr >= 0x8000u;
    if (!handled) return false;
    if (!legacyResetCollection) writeLatch(addr, data);
    mappedAddr = 0;
    return true;
}

bool MapperMulticart::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr > 0x1FFFu) return false;
    const uint16_t count = chrBanks ? chrBanks : 1u;
    mappedAddr = uint32_t(chrPage % count) * 0x2000u + addr;
    return true;
}
bool MapperMulticart::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t /*data*/) {
    if (chrBanks != 0 || addr > 0x1FFFu) return false;
    if (mapperNumber == 227u && !workRamBytes && (regs[0] & 0x80u)) return false;
    mappedAddr = addr;
    return true;
}

void MapperMulticart::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_u16(out, prgPage[0]); write_u16(out, prgPage[1]); write_u16(out, chrPage);
    write_u8(out, regs[0]); write_u8(out, regs[1]); write_u8(out, mirrorMode);
    write_bool(out, resetToggle); write_bool(out, resetSeen); write_bool(out, suppressInitialReset);
}
bool MapperMulticart::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    const bool ok = read_u16(p,end,prgPage[0]) && read_u16(p,end,prgPage[1]) && read_u16(p,end,chrPage) &&
           read_u8(p,end,regs[0]) && read_u8(p,end,regs[1]) && read_u8(p,end,mirrorMode) &&
           read_bool(p,end,resetToggle) && read_bool(p,end,resetSeen) && read_bool(p,end,suppressInitialReset);
    if (!ok || !legacyResetCollection) return ok;
    // Older generic mapper-227/233 states cannot represent this layout. Validate
    // stored bank relationship and reject inconsistent legacy state data.
    if (regs[0] >= 32 || regs[1] != 0 || !resetSeen || resetToggle || suppressInitialReset ||
        prgPage[0] != regs[0] || prgPage[1] != regs[0] || chrPage != ((regs[0] + 24u) & 31u)) return false;
    const uint8_t savedMirror = mirrorMode;
    selectLegacyGame(regs[0]);
    return savedMirror == mirrorMode;
}
