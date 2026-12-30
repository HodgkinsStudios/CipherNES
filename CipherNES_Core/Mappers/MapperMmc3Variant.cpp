#include "MapperMmc3Variant.h"
#include "../state_io.h"
#include <algorithm>
#include <cstring>

MapperMmc3Variant::MapperMmc3Variant(uint16_t p, uint16_t c, uint16_t m, bool explicitF003, uint32_t ramBytes)
    : Mapper(p, c), mapperNumber(m), f003(m == 245u && c == 0u && (p == 64u || explicitF003)), core(uint8_t(p), uint8_t(c), ramBytes) {
    switch (mapperNumber) {
        case 74:
            chrRamFirstPage = 0x08;
            chrRamLastPage = 0x09;
            chrRamPageCount = 2;
            break;
        case 192:
            chrRamFirstPage = 8; chrRamLastPage = 11; chrRamPageCount = 4;
            break;
        case 119:
            chrRamFirstPage = 0x40;
            chrRamLastPage = 0x7F;
            chrRamPageCount = 8;
            break;
        case 195:
            chrRamFirstPage = 0x00;
            chrRamLastPage = 0x03;
            chrRamPageCount = 4;
            break;
        case 199:
            chrRamFirstPage = 0x00;
            chrRamLastPage = 0x07;
            chrRamPageCount = 8;
            break;
        default:
            break;
    }
    if (mapperNumber == 12 || mapperNumber == 114) core.setMmc3AlternateIrqRevision(true);
    reset(true);
}

uint32_t MapperMmc3Variant::capabilities() const {
    uint32_t c = MAPPER_CAP_IRQ | MAPPER_CAP_PPU_ADDRESS_BUS;
    if (mapperNumber == 115 || mapperNumber == 121 || mapperNumber == 187 || mapperNumber == 208) c |= MAPPER_CAP_CPU_DIRECT;
    if (mapperNumber == 115) c |= MAPPER_CAP_CPU_PARTIAL_BUS;
    if (mapperNumber == 254) c |= MAPPER_CAP_CPU_READ_FILTER;
    if (mapperNumber == 118) c |= MAPPER_CAP_NAMETABLE;
    else c |= MAPPER_CAP_MIRRORING;
    return c;
}

void MapperMmc3Variant::reset() { reset(true); }

void MapperMmc3Variant::reset(bool hardReset) {
    if (mapperNumber == 128u) {
        if (hardReset) resetCounter = 0;
        else resetCounter = uint8_t((resetCounter + 1u) & 3u);
    }
    core.reset();
    if (mapperNumber == 12 || mapperNumber == 114) core.setMmc3AlternateIrqRevision(true);
    bankSelect = prgMode = chrMode = 0;
    std::memset(bankRegs, 0, sizeof(bankRegs));
    const uint8_t retained37 = exRegs[0];
    std::memset(exRegs, 0, sizeof(exRegs));
    if (mapperNumber == 37 && !hardReset) exRegs[0] = retained37;
    exIndex = 0;
    std::memset(ntPages, 0, sizeof(ntPages));
    ntRam.fill(0);
    variantMirror = 0xFF;
    prgRamEnabled = true;
    prgRamWriteProtected = false;

    // Super24 legacy multi-chip board powers on in menu EPROM/CHR-RAM mode.
    if (mapperNumber == 176) {
        exRegs[0] = 0x24; exRegs[1] = 0x9F;
        const uint8_t initial[8] = {0,2,4,5,6,7,0,1};
        std::memcpy(bankRegs, initial, sizeof(initial));
    }
    if (mapperNumber == 208) { mapper208Prg = 0x11; variantMirror = 1; }
    if (mapperNumber == 215) exRegs[1] = 0x0F; // documented outer-bank reset value

    if (mapperNumber == 198) {
        // Experimental Waixing-F model: fixed PRG slots, unlike MMC3 inversion.
        bankRegs[6] = 0; bankRegs[7] = 1;
    }
    if (mapperNumber == 199) {
        exRegs[0] = 0xFE;
        exRegs[1] = 0xFF;
        exRegs[2] = 0x01;
        exRegs[3] = 0x03;
    }

    if (mapperNumber == 45 && chrBanks == 0) {
        bankRegs[0] = 0;
        bankRegs[1] = 2;
        bankRegs[2] = 4;
        bankRegs[3] = 5;
        bankRegs[4] = 6;
        bankRegs[5] = 7;
    }
    if (mapperNumber == 45) exRegs[2] = 0x0F;
}

uint16_t MapperMmc3Variant::innerPrg(uint8_t slot) const {
    const uint16_t count = std::max<uint16_t>(1, uint16_t(prgBanks * 2u));
    const uint16_t last = mapperNumber == 176 ? 0x3Fu : uint16_t(count - 1u);
    const uint16_t second = mapperNumber == 176 ? 0x3Eu : (count > 1 ? uint16_t(count - 2u) : 0u);
    if (mapperNumber == 198) {
        if (slot == 0) return bankRegs[6];
        if (slot == 1) return bankRegs[7];
        return slot == 2 ? second : last;
    }
    if (!prgMode) {
        if (slot == 0) return bankRegs[6];
        if (slot == 1) return bankRegs[7];
        if (slot == 2) return second;
        return last;
    }
    if (slot == 0) return second;
    if (slot == 1) return bankRegs[7];
    if (slot == 2) return bankRegs[6];
    return last;
}

uint16_t MapperMmc3Variant::innerChr(uint8_t slot) const {
    if (mapperNumber == 198 && std::all_of(bankRegs, bankRegs + 6, [](uint8_t v){ return v == 0; })) return slot;
    const uint16_t r0 = uint16_t(bankRegs[0] & 0xFEu);
    const uint16_t r1 = uint16_t(bankRegs[1] & 0xFEu);
    uint16_t map[8];
    if (!chrMode) {
        map[0] = r0; map[1] = uint16_t(r0 + 1u);
        map[2] = r1; map[3] = uint16_t(r1 + 1u);
        map[4] = bankRegs[2]; map[5] = bankRegs[3];
        map[6] = bankRegs[4]; map[7] = bankRegs[5];
    } else {
        map[0] = bankRegs[2]; map[1] = bankRegs[3];
        map[2] = bankRegs[4]; map[3] = bankRegs[5];
        map[4] = r0; map[5] = uint16_t(r0 + 1u);
        map[6] = r1; map[7] = uint16_t(r1 + 1u);
    }
    return map[slot & 7u];
}

uint32_t MapperMmc3Variant::transformPrgPage(uint32_t page, uint8_t slot) const {
    switch (mapperNumber) {
        case 128:
            page = (page & 0x0Fu) | (uint32_t(resetCounter & 3u) << 4);
            break;
        case 44: {
            uint32_t block = exRegs[0] & 0x07u;
            if (block == 7u) block = 6u;
            page &= block <= 5u ? 0x0Fu : 0x1Fu;
            page |= block * 0x10u;
            break;
        }
        case 45: {
            // GA23C: inner/outer sources partition the selected address pins.
            // Outer register #2 D6-D7 selects PRG A21-A22.
            const uint32_t mask=0x3Fu ^ (exRegs[3] & 0x3Fu);
            const uint32_t outer=uint32_t(exRegs[1]) | ((uint32_t(exRegs[2]) & 0xC0u) << 2);
            page=(page & mask) | (outer & ~mask);
            break;
        }
        case 37: {
            const uint8_t outer = exRegs[0] & 7u;
            // Q drives A17 and gates the MMC3 A16; BB=3 forces A16.
            const uint32_t a16 = (outer & 3u) == 3u ? 8u : ((outer & 4u) ? (page & 8u) : 0u);
            page = (page & 7u) | a16 | ((outer & 4u) << 2);
            break;
        }
        case 47:
            page = (page & 0x0Fu) | ((exRegs[0] & 1u) << 4);
            break;
        case 49:
            if (exRegs[2] & 1u) {
                page = (page & 0x0Fu) | ((exRegs[0] & 3u) << 4);
            } else {
                page = uint32_t(exRegs[1] & 3u) * 4u + slot;
            }
            break;
        case 52:
            if (exRegs[0] & 0x08u) {
                page = (page & 0x0Fu) | (uint32_t(exRegs[0] & 0x07u) << 4);
            } else {
                page = (page & 0x1Fu) | (uint32_t(exRegs[0] & 0x06u) << 4);
            }
            break;
        case 114:
            if (exRegs[0] & 0x80u) {
                const uint32_t base = uint32_t(exRegs[0] & 0x0Fu) << 1;
                page = base + (slot & 1u);
            }
            break;
        case 115: {
            // Kǎshèng SFC-02B/-03/-004: D6 directly drives PRG A18 in
            // both modes; MMC3 drives the inner 256 KiB window in mode 0.
            const uint32_t outer = uint32_t(exRegs[0] & 0x40u) >> 1;
            if (exRegs[0] & 0x80u) {
                if (exRegs[0] & 0x20u)
                    page = (uint32_t(exRegs[0] & 0x0Eu) << 1) + slot;
                else
                    page = (uint32_t(exRegs[0] & 0x0Fu) << 1) + (slot & 1u);
            }
            page = (page & 0x1Fu) | outer;
            break;
        }
        case 121:
            // A9711/A9713: three independent protected PRG slots, each
            // selected by a bit-reversed six-bit latch. A9713 adds A18.
            if (slot && (exRegs[3] & (1u << (slot - 1u)))) page = ntPages[slot - 1u];
            page = (page & 0x1Fu) | ((prgBanks == 32u && (exRegs[2] & 0x80u)) ? 0x20u : 0u);
            break;
        case 123:
            if (exRegs[0] & 0x40u) {
                const uint32_t bank = (exRegs[0] & 0x05u)
                    | ((exRegs[0] & 0x08u) >> 2)
                    | ((exRegs[0] & 0x20u) >> 2);
                if (exRegs[0] & 0x02u) {
                    const uint32_t base = (bank & 0xFEu) << 1;
                    page = base + slot;
                } else {
                    const uint32_t base = bank << 1;
                    page = base + (slot & 1u);
                }
            }
            break;
        case 187:
            if (!(exRegs[0] & 0x80u)) {
                page &= 0x3Fu;
            } else {
                const uint32_t exPage = exRegs[0] & 0x1Fu;
                if (exRegs[0] & 0x20u) {
                    page = (exRegs[0] & 0x40u)
                        ? ((exPage & 0xFCu) + slot)
                        : (((exPage & 0xFEu) << 1) + slot);
                } else {
                    page = (exPage << 1) + (slot & 1u);
                }
            }
            break;
        case 176: {
            // Legacy Super24 board: outer register drives chip and base address;
            // the mode latch masks the MMC3 outputs before they reach the ROM.
            static const uint8_t innerMask[8] = {63,31,15,1,3,0,0,0};
            page = (page & innerMask[exRegs[0] & 7u]) | (uint32_t(exRegs[1]) << 1);
            break;
        }
        case 208:
            page = uint32_t(((mapper208Prg & 1u) | ((mapper208Prg >> 3) & 2u)) * 4u + slot);
            break;
        case 189:
            page = uint32_t(((exRegs[0] | (exRegs[0] >> 4)) & 0x07u) * 4u + slot);
            break;
        case 196:
            if (exRegs[0]) page = uint32_t(exRegs[1]) * 4u + slot;
            break;
        case 199:
            if (slot == 2u) page = exRegs[0];
            else if (slot == 3u) page = exRegs[1];
            break;
        case 205: {
            const uint32_t block = exRegs[0] & 3u;
            page &= block <= 1u ? 0x1Fu : 0x0Fu;
            page |= block * 0x10u;
            break;
        }
        case 224: {
            const uint32_t outer = uint32_t(exRegs[0] & 1u) << 6;
            if (!prgMode) {
                if (slot == 0) page = bankRegs[6] & 0x3Fu;
                else if (slot == 1) page = bankRegs[7] & 0x3Fu;
                else if (slot == 2) page = 0x3Eu;
                else page = 0x3Fu;
            } else {
                if (slot == 0) page = 0x3Eu;
                else if (slot == 1) page = bankRegs[6] & 0x3Fu;
                else if (slot == 2) page = bankRegs[7] & 0x3Fu;
                else page = 0x3Fu;
            }
            page |= outer;
            break;
        }
        case 215: {
            // Sugar Softec UNL-8237: NROM override and outer address lines.
            if (exRegs[0] & 0x80u) {
                unsigned bank16 = exRegs[0] & 0x0Fu;
                if (exRegs[0] & 0x20u) bank16 = (bank16 & ~1u) | (slot >> 1);
                page = bank16 * 2u + (slot & 1u);
            }
            page = (page & 0x1Fu) | (uint32_t(exRegs[1] & 3u) << 5);
            if (exRegs[0] & 0x40u) page = (page & ~0x10u) | (exRegs[1] & 0x10u);
            break;
        }
        case 245: {
            // On F003 the MMC3 sees PPU A12 grounded. The live A10/A11
            // select one of the lower-half CHR windows, and its A11 output
            // is wired to PRG A19. Reuse the serialized exRegs[0] for the
            // last externally sampled PPU A11:A10; old mapper-245 states
            // have zero in this otherwise-unused field.
            const uint8_t reg = f003 ? uint8_t(innerChr(exRegs[0] & 3u)) : bankRegs[0];
            const uint32_t outer = (reg & 2u) ? 0x40u : 0u;
            page = (page & 0x3Fu) | outer;
            break;
        }
        case 249:
            if (exRegs[0] & 2u) {
                if (page < 0x20u) {
                    page = (page & 1u) | ((page >> 3) & 2u) | ((page >> 1) & 4u) | ((page << 2) & 0x18u);
                } else {
                    page -= 0x20u;
                    page = (page & 3u) | ((page >> 1) & 4u) | ((page >> 4) & 8u)
                         | ((page >> 2) & 0x10u) | ((page << 3) & 0x20u)
                         | ((page << 2) & 0xC0u);
                }
            }
            break;
        default:
            break;
    }
    return page;
}

uint32_t MapperMmc3Variant::transformChrPage(uint32_t page, uint8_t slot) const {
    switch (mapperNumber) {
        case 128:
            page = (page & 0x7Fu) | (uint32_t(resetCounter & 3u) << 7);
            break;
        case 12:
            if (slot < 4u && (exRegs[0] & 0x01u)) page |= 0x100u;
            else if (slot >= 4u && (exRegs[0] & 0x10u)) page |= 0x100u;
            break;
        case 44: {
            uint32_t block = exRegs[0] & 0x07u;
            if (block == 7u) block = 6u;
            page &= block <= 5u ? 0x7Fu : 0xFFu;
            page |= block * 0x80u;
            break;
        }
        case 45:
            if (chrBanks) {
                const uint8_t n = uint8_t(exRegs[2] & 0x0Fu);
                const uint32_t mask = uint32_t(0xFFu >> (0x0Fu - n));
                // Select which low address lines come from MMC3; the
                // remaining lines come from the outer registers, not
                // an overlapping OR of both sources. The traced F0/8E
                // configuration distinguishes the two operations.
                const uint32_t outer=uint32_t(exRegs[0]) | (uint32_t(exRegs[2] & 0xF0u) << 4);
                page=(page & mask) | (outer & ~mask);
            }
            break;
        case 37:
            page = (page & 0x7Fu) | ((exRegs[0] & 4u) << 5);
            break;
        case 47:
            page = (page & 0x7Fu) | ((exRegs[0] & 1u) << 7);
            break;
        case 49:
            page = (page & 0x7Fu) | (uint32_t(exRegs[0] & 3u) << 7);
            break;
        case 52:
            if (exRegs[0] & 0x40u) {
                page = (page & 0x7Fu)
                     | (uint32_t((exRegs[0] & 0x04u) | ((exRegs[0] >> 4) & 0x03u)) << 7);
            } else {
                page = (page & 0xFFu)
                     | (uint32_t((exRegs[0] & 0x04u) | ((exRegs[0] >> 4) & 0x02u)) << 7);
            }
            break;
        case 115:
            page |= uint32_t(exRegs[1] & 1u) << 8;
            break;
        case 121:
            // A9711 wires CHR A18 directly to PPU A12, independent of inversion.
            page = (page & 0xFFu) | (prgBanks == 32u ? ((exRegs[2] & 0x80u) ? 0x100u : 0u) : ((slot & 4u) ? 0x100u : 0u));
            break;
        case 187:
            if ((chrMode && slot >= 4u) || (!chrMode && slot < 4u)) page |= 0x100u;
            break;
        case 199:
            if (slot == 0u) page = bankRegs[0];
            else if (slot == 1u) page = exRegs[2];
            else if (slot == 2u) page = bankRegs[1];
            else if (slot == 3u) page = exRegs[3];
            break;
        case 205: {
            const uint32_t block = exRegs[0] & 3u;
            if (block >= 2u) {
                page &= 0x7Fu;
                page |= 0x100u;
            }
            if (block == 1u || block == 3u) page |= 0x80u;
            break;
        }
        case 215:
            page = (page & 0xFFu) | (uint32_t(exRegs[1] & 0x0Cu) << 6);
            if (exRegs[0] & 0x40u) page = (page & ~0x80u) | (uint32_t(exRegs[1] & 0x20u) << 2);
            break;
        case 245:
            // Waixing F003: CHR-RAM address pins are connected directly to
            // the PPU. The MMC3 CHR outputs select PRG A19, not CHR pages.
            if (chrBanks == 0) page = slot;
            break;
        case 249:
            if (exRegs[0] & 2u) {
                page = (page & 3u) | ((page >> 1) & 4u) | ((page >> 4) & 8u)
                     | ((page >> 2) & 0x10u) | ((page << 3) & 0x20u)
                     | ((page << 2) & 0xC0u);
            }
            break;
        default:
            break;
    }
    return page;
}

bool MapperMmc3Variant::isMixedChrRamPage(uint32_t page) const {
    // TQROM A16 (bit 6) is wired to chip-enable, independent of A17.
    // Both $40-$7F and $C0-$FF therefore select the same 8 KiB CHR-RAM.
    if (mapperNumber == 119) return (page & 0x40u) != 0;
    return chrRamPageCount != 0 && page >= chrRamFirstPage && page <= chrRamLastPage;
}

uint32_t MapperMmc3Variant::mapChrPage(uint32_t page, uint32_t offset) const {
    if (isMixedChrRamPage(page)) {
        const uint32_t ramPage = mapperNumber == 119
            ? (page & 0x07u)
            : (page - chrRamFirstPage) % chrRamPageCount;
        return Mapper::CHR_RAM_FLAG | (ramPage * 0x400u + offset);
    }
    const uint32_t count = std::max<uint32_t>(1, chrBanks ? uint32_t(chrBanks) * 8u : 8u);
    // TQROM CHR A16 is chip select rather than an address bit. A17 is
    // not connected to its 64 KiB CHR-ROM chip either.
    if (mapperNumber == 119) page &= 0x3Fu;
    if (mapperNumber == 45 && chrBanks) {
        // The populated byte count is not an address decoder. Unwired upper
        // pins are ignored; do not modulo-fold non-power-of-two chip lengths.
        uint32_t pins=1; while (pins<count) pins<<=1;
        page &= pins - 1u;
        if (page>=count) return Mapper::CHR_OPEN_BUS;
    }
    return (page % count) * 0x400u + offset;
}

// TLSROM/TKSROM (mapper 118) wires the currently selected pattern-table
// bank register's bit 7 to CIRAM A10.  The selected registers are different
// when MMC3 CHR inversion flips, even if $8001 is never written again.
// Keep ntPages a derived cache; the serialized representation is unchanged.
void MapperMmc3Variant::updateTlsromNametables() {
    if (mapperNumber != 118) return;
    if (chrMode == 0) {
        ntPages[0] = ntPages[1] = uint8_t(bankRegs[0] >> 7);
        ntPages[2] = ntPages[3] = uint8_t(bankRegs[1] >> 7);
    } else {
        for (uint8_t i = 0; i < 4; ++i)
            ntPages[i] = uint8_t(bankRegs[i + 2] >> 7);
    }
}

void MapperMmc3Variant::observeMmc3Write(uint16_t a, uint8_t d) {
    if ((a & 0xE001u) == 0x8000u) {
        bankSelect = d;
        prgMode = uint8_t((d >> 6) & 1u);
        chrMode = uint8_t((d >> 7) & 1u);
        // Changing CHR mode rewires all four nametables immediately.
        updateTlsromNametables();
    } else if ((a & 0xE001u) == 0x8001u) {
        const uint8_t reg = uint8_t(bankSelect & 7u);
        bankRegs[reg] = (mapperNumber == 198 && reg >= 6) ? (d & (d >= 0x40 ? 0x4F : 0x3F)) : d;
        if (reg < 6) updateTlsromNametables();
    }
}

bool MapperMmc3Variant::cpuReadDirect(uint16_t a, uint8_t& d) {
    if (mapperNumber == 208 && a >= 0x5800u && a <= 0x5FFFu) {
        d = exRegs[a & 3u];
        return true;
    }
    if (mapperNumber == 115 && (a & 0xE003u) == 0x6002u) {
        // Three solder-pad bits; no pad population metadata, default 000.
        d &= 0xF8u;
        return true;
    }
    if (mapperNumber == 121 && a >= 0x5000u && a <= 0x5FFFu) {
        static const uint8_t protection[4] = {0x83, 0x83, 0x42, 0x00};
        static const uint8_t alternate[4] = {0x00, 0x02, 0x02, 0x03};
        d = ((a & 0x100u) ? alternate : protection)[exRegs[1] & 3u];
        return true;
    }
    if (mapperNumber == 187 && a >= 0x5000u && a <= 0x5FFFu) {
        static const uint8_t security[4] = { 0x83, 0x83, 0x42, 0x00 };
        d = security[exRegs[1] & 3u];
        return true;
    }
    return false;
}

void MapperMmc3Variant::cpuFilterRead(uint16_t a, uint8_t& d) {
    if (mapperNumber == 254 && a >= 0x6000u && a <= 0x7FFFu && !exRegs[0]) {
        d ^= exRegs[1];
    }
}

bool MapperMmc3Variant::cpuMapRead(uint16_t a, uint32_t& m) {
    if (mapperNumber == 198 && a >= 0x5000u && a < 0x6000u) {
        m = Mapper::PRG_RAM_FLAG | (0x2000u + (a & 0xFFFu)); return true;
    }
    if (a < 0x8000u) return (mapperNumber == 176 || mapperNumber == 37 || mapperNumber == 115) ? false : core.cpuMapRead(a, m);
    const uint8_t slot = uint8_t((a - 0x8000u) >> 13);
    uint32_t page = transformPrgPage(innerPrg(slot), slot);
    const uint32_t count = std::max<uint32_t>(1, uint32_t(prgBanks) * 2u);
    if (mapperNumber == 176 && page >= count) return false; // unpopulated ROM chip
    if (mapperNumber == 45) {
        uint32_t pins=1; while (pins<count) pins<<=1;
        page &= pins - 1u;
        if (page>=count) return false;
    }
    m = (page % count) * 0x2000u + (a & 0x1FFFu);
    return true;
}

bool MapperMmc3Variant::cpuMapWrite(uint16_t a, uint32_t& m, uint8_t d) {
    if (mapperNumber == 198 && a >= 0x5000u && a < 0x6000u) {
        m = Mapper::PRG_RAM_FLAG | (0x2000u + (a & 0xFFFu)); return true;
    }
    const auto writeCore = [&](uint16_t target, uint8_t value) -> bool {
        if (target >= 0x8000u) observeMmc3Write(target, value);
        return core.cpuMapWrite(target, m, value);
    };

    if (mapperNumber == 176) {
        if (a >= 0x5FF0u && a <= 0x5FF2u) {
            exRegs[a - 0x5FF0u] = d; m = 0; return true;
        }
        if (a >= 0x8000u) return writeCore(a, d);
        return false;
    }
    if (mapperNumber == 215) {
        // Register index/address permutations documented for the 8237 ASIC.
        // Address entries are the ordinal of $8000,$8001,...,$E001.
        static const uint8_t address[8][8] = {
            {0,1,2,3,4,5,6,7}, {3,2,0,4,1,5,6,7},
            {0,1,2,3,4,5,6,7}, {5,0,1,2,3,7,6,4},
            {3,1,0,4,2,5,6,7}, {0,1,2,3,4,5,6,7},
            {0,1,2,3,4,5,6,7}, {0,1,2,3,4,5,6,7}
        };
        static const uint8_t index[8][8] = {
            {0,1,2,3,4,5,6,7}, {0,2,6,1,7,3,4,5},
            {0,5,4,1,7,2,6,3}, {0,6,3,7,5,2,4,1},
            {0,2,5,3,6,1,7,4}, {0,1,2,3,4,5,6,7},
            {0,1,2,3,4,5,6,7}, {0,1,2,3,4,5,6,7}
        };
        switch (a & 0xF007u) {
            case 0x5000: exRegs[0] = d; m = 0; return true;
            case 0x5001: exRegs[1] = d; m = 0; return true;
            case 0x5007: exRegs[2] = d & 7u; m = 0; return true;
            default: break;
        }
        if (a >= 0x8000u) {
            const unsigned mode = exRegs[2] & 7u;
            const unsigned reg = address[mode][((a >> 12) & 6u) | (a & 1u)];
            const uint16_t target = uint16_t(0x8000u | ((reg & 6u) << 12) | (reg & 1u));
            if (!reg) d = uint8_t((d & 0xC0u) | index[mode][d & 7u]);
            return writeCore(target, d);
        }
    }

    static const uint8_t security[8] = { 0, 3, 1, 5, 6, 7, 2, 4 };

    if (mapperNumber == 114) {
        if (a < 0x8000u) {
            if (a >= 0x5000u) { exRegs[0] = d; m = 0; return true; }
            return false;
        }
        switch (a & 0xE001u) {
            case 0x8001u: return writeCore(0xA000u, d);
            case 0xA000u:
                exRegs[1] = 1;
                return writeCore(0x8000u, uint8_t((d & 0xC0u) | security[d & 7u]));
            case 0xA001u: return writeCore(0xC000u, d);
            case 0xC000u:
                if (exRegs[1]) { exRegs[1] = 0; return writeCore(0x8001u, d); }
                m = 0; return true;
            case 0xC001u: return writeCore(0xC001u, d);
            case 0xE000u: return writeCore(0xE000u, d);
            case 0xE001u: return writeCore(0xE001u, d);
            default: m = 0; return true;
        }
    }

    if (mapperNumber == 115 && a < 0x8000u) {
        const uint16_t decoded = a & 0xE003u;
        if (decoded == 0x6000u) exRegs[0] = d;
        else if (decoded == 0x6001u) exRegs[1] = uint8_t(d & 1u);
        else return false;
        m = 0;
        return true;
    }

    if (mapperNumber == 121) {
        if (a >= 0x5000u && a <= 0x5FFFu) {
            exRegs[1] = d & 3u;
            if (prgBanks == 32u && (a & 0xF180u) == 0x5180u) exRegs[2] = d & 0x80u;
            m = 0; return true;
        }
        const auto selectSlot = [&](unsigned slot) {
            ntPages[slot - 1u] = exRegs[0];
            exRegs[3] |= uint8_t(1u << (slot - 1u));
        };
        switch (a & 0xE003u) {
            case 0x8001u: {
                uint8_t reversed = 0;
                for (unsigned bit = 0; bit < 6; ++bit) reversed |= ((d >> bit) & 1u) << (5u - bit);
                exRegs[0] = reversed;
                if (exIndex == 0x26u) selectSlot(3);
                if (exIndex == 0x28u) selectSlot(2);
                if (exIndex == 0x2Au) selectSlot(1);
                return writeCore(a, d);
            }
            case 0x8003u:
                exIndex = d & 0x3Fu;
                switch (exIndex) {
                    case 0x26: case 0x20: case 0x29: case 0x2B: case 0x3C: case 0x3F: selectSlot(3); break;
                    case 0x28: selectSlot(2); break;
                    case 0x2A: selectSlot(1); break;
                    case 0x2C: if (exRegs[0]) selectSlot(3); break;
                    case 0x2F: break;
                    default: exRegs[3] = 0; break;
                }
                return writeCore(uint16_t(a & ~2u), d);
            default: break;
        }
    }

    if (mapperNumber == 123) {
        if (a < 0x8000u && (a & 0x0800u)) {
            exRegs[a & 1u] = d;
            m = 0;
            return true;
        }
        if (a >= 0x8000u && a < 0xA000u) {
            const uint8_t value = (a & 1u) ? d : uint8_t((d & 0xC0u) | security[d & 7u]);
            return writeCore(a, value);
        }
    }

    if (mapperNumber == 187) {
        if (a == 0x5000u || a == 0x6000u) {
            exRegs[0] = d;
            m = 0;
            return true;
        }
        if (a == 0x8000u) exRegs[1] = 1;
        if (a == 0x8001u && exRegs[1] != 1u) { m = 0; return true; }
    }

    if (mapperNumber == 199 && a == 0x8001u && (bankSelect & 0x08u)) {
        exRegs[bankSelect & 0x03u] = d;
        m = 0;
        return true;
    }
    if (mapperNumber == 199 && (a & 0xE001u) == 0xA000u) {
        switch (d & 3u) {
            case 0: variantMirror = 1; break;
            case 1: variantMirror = 0; break;
            case 2: variantMirror = 3; break;
            default: variantMirror = 4; break;
        }
    }
    if (mapperNumber == 254) {
        if (a == 0x8000u) exRegs[0] = 0xFF;
        if (a == 0xA001u) {
            exRegs[1] = d;
            prgRamEnabled = (d & 0x80u) != 0;
            prgRamWriteProtected = (d & 0x40u) != 0;
        }
    }

    if (mapperNumber == 182 && a >= 0x8000u) {
        static const uint8_t security[8] = { 0, 3, 1, 5, 6, 7, 2, 4 };
        switch (a & 0xE001u) {
            case 0x8001u: return writeCore(0xA000u, d);
            case 0xA000u: return writeCore(0x8000u, uint8_t((d & 0xF8u) | security[d & 7u]));
            case 0xC000u: return writeCore(0x8001u, d);
            case 0xC001u:
                writeCore(0xC000u, d);
                return writeCore(0xC001u, d);
            case 0xE000u: return writeCore(0xE000u, d);
            case 0xE001u: return writeCore(0xE001u, d);
            default: m = 0; return true;
        }
    }
    if (mapperNumber == 250 && a >= 0x8000u) {
        const uint16_t target = uint16_t((a & 0xE000u) | ((a & 0x0400u) >> 10));
        return writeCore(target, uint8_t(a & 0x00FFu));
    }
    if (mapperNumber == 196 && a >= 0x8000u) {
        uint16_t target;
        if (a >= 0xC000u) {
            target = uint16_t((a & 0xFFFEu) | ((a >> 2) & 1u) | ((a >> 3) & 1u));
        } else {
            target = uint16_t((a & 0xFFFEu) | ((a >> 2) & 1u) | ((a >> 3) & 1u) | ((a >> 1) & 1u));
        }
        return writeCore(target, d);
    }
    if (mapperNumber == 208) {
        // Discrete protection chip measured by krzysiobal (NESdev, 2022).
        // PRG bit order follows the established iNES dump convention.
        if (a >= 0x4800u && a <= 0x4FFFu) {
            mapper208Prg = d;
            variantMirror = (d & 0x20u) ? 0 : 1;
            m = 0; return true;
        }
        if (a >= 0x5000u && a <= 0x57FFu) {
            exIndex = d; m = 0; return true;
        }
        if (a >= 0x5800u && a <= 0x5FFFu) {
            const bool i0 = exIndex & 1u, i1 = exIndex & 2u,
                       i2 = exIndex & 4u, i3 = exIndex & 8u,
                       i4 = exIndex & 16u, i5 = exIndex & 32u,
                       i6 = exIndex & 64u, i7 = exIndex & 128u;
            const bool x0 = (i7 && !i3) || (!i7 && !i6);
            const bool x3 = (i4 && !i3) || (!i6 && !i4);
            const bool x4 = (!i6 && !i0) || (!i3 && i0);
            const bool x6 = (!i6 && !i1) || (!i3 && i1);
            const bool common = (!i6 && !i5) || (i6 && i5);
            const bool select = (!i3 && !i2) || (i3 && i2);
            const bool a0 = (!i7 && common) || (i7 && select);
            const bool a3 = (common && !i4) || (i4 && select);
            const bool a4 = (common && !i0) || (i0 && select);
            const bool a6 = (common && !i1) || (i1 && select);
            const uint8_t mask = 0xA6u | (a0 ? 1u : 0u) | (a3 ? 8u : 0u)
                | (a4 ? 16u : 0u) | (a6 ? 64u : 0u);
            const uint8_t xorBits = (x0 ? 1u : 0u) | (x3 ? 8u : 0u)
                | (x4 ? 16u : 0u) | (x6 ? 64u : 0u);
            exRegs[a & 3u] = uint8_t((d & mask) ^ xorBits);
            m = 0; return true;
        }
        // The separate latch drives CIRAM; MMC3 mirroring writes cannot.
        if ((a & 0xE001u) == 0xA000u) { m = 0; return true; }
    }
    if (mapperNumber == 189 && a >= 0x4120u && a <= 0x7FFFu) {
        exRegs[0] = d;
        m = 0;
        return true;
    }
    if (mapperNumber == 196 && a >= 0x6000u && a <= 0x6FFFu) {
        exRegs[0] = 1;
        exRegs[1] = uint8_t((d & 0x0Fu) | (d >> 4));
        m = 0;
        return true;
    }
    if (mapperNumber == 205 && a >= 0x6000u && a <= 0x7FFFu) {
        exRegs[0] = uint8_t(d & 3u);
        m = 0;
        return true;
    }
    if (mapperNumber == 224 && a == 0x5000u) {
        exRegs[0] = uint8_t((d >> 2) & 1u);
        m = 0;
        return true;
    }
    if (mapperNumber == 12 && a >= 0x4020u && a <= 0x5FFFu) {
        exRegs[0] = d;
        m = 0;
        return true;
    }
    if (mapperNumber == 249 && a == 0x5000u) {
        exRegs[0] = d;
        m = 0;
        return true;
    }
    if (mapperNumber == 45 && (a & 0xF001u) == 0x6001u) {
        // The separate reset decode works even while the sequential latch
        // is locked. It resets outer registers only, not MMC3 IRQ state.
        exRegs[0]=exRegs[1]=exRegs[3]=exIndex=0;
        exRegs[2]=0x0Fu; m=0; return true;
    }
    if (mapperNumber == 45 && (a & 0xF001u) == 0x6000u && !(exRegs[3] & 0x40u)) {
        exRegs[exIndex] = d;
        exIndex = uint8_t((exIndex + 1u) & 3u);
        m = 0;
        return true;
    }
    if ((mapperNumber == 37 || mapperNumber == 47 || mapperNumber == 49 || mapperNumber == 52)
        && a >= 0x6000u && a <= 0x7FFFu) {
        uint32_t ramMap = 0;
        const bool writable = core.cpuMapWrite(a, ramMap, d)
            && (ramMap & Mapper::PRG_RAM_FLAG) != 0;
        if (writable) {
            if (mapperNumber == 37) {
                exRegs[0] = uint8_t(d & 7u);
                m = 0;
            } else if (mapperNumber == 47) {
                exRegs[0] = uint8_t(d & 1u);
                m = 0;
            } else if (mapperNumber == 49) {
                exRegs[0] = uint8_t((d >> 6) & 3u);
                exRegs[1] = uint8_t((d >> 4) & 3u);
                exRegs[2] = uint8_t(d & 1u);
                m = 0;
            } else if ((exRegs[0] & 0x80u) == 0) {
                exRegs[0] = d;
                m = 0;
            } else {
                m = ramMap;
            }
        } else {
            m = 0;
        }
        return true;
    }
    if (mapperNumber == 44 && (a & 0xE001u) == 0xA001u) {
        exRegs[0] = uint8_t(d & 7u);
        if (exRegs[0] == 7u) exRegs[0] = 6u;
    }
    if (a >= 0x8000u) return writeCore(a, d);
    return core.cpuMapWrite(a, m, d);
}

bool MapperMmc3Variant::ppuMapRead(uint16_t a, uint32_t& m) {
    if (a > 0x1FFFu) return false;
    if (mapperNumber == 176) {
        const uint32_t page = innerChr(uint8_t(a >> 10));
        if (exRegs[0] & 0x20u) {
            m = Mapper::CHR_RAM_FLAG | ((page & 7u) << 10) | (a & 0x3FFu);
        } else {
            const uint32_t selected = page | (uint32_t(exRegs[2]) << 3);
            if (selected >= uint32_t(chrBanks) * 8u) return false;
            m = (selected << 10) | (a & 0x3FFu);
        }
        return true;
    }
    if (mapperNumber == 165) {
        const uint8_t half = uint8_t(a >> 12);
        const bool latch = (exRegs[0] & (1u << half)) != 0;
        const uint8_t reg = half == 0 ? (latch ? 1u : 0u) : (latch ? 4u : 2u);
        const uint8_t value = bankRegs[reg];
        if (value == 0) m = Mapper::CHR_RAM_FLAG | uint32_t(a & 0x0FFFu);
        else {
            const uint32_t count4k = std::max<uint32_t>(1, uint32_t(chrBanks) * 2u);
            m = (uint32_t(value >> 2) % count4k) * 0x1000u + (a & 0x0FFFu);
        }
        return true;
    }
    const uint8_t slot = uint8_t(a >> 10);
    const uint32_t page = transformChrPage(innerChr(slot), slot);
    m = mapChrPage(page, a & 0x3FFu);
    return true;
}

bool MapperMmc3Variant::ppuMapWrite(uint16_t a, uint32_t& m, uint8_t) {
    if (a > 0x1FFFu) return false;
    if (mapperNumber == 176) {
        if (!(exRegs[0] & 0x20u)) return false;
        m = Mapper::CHR_RAM_FLAG | ((innerChr(uint8_t(a >> 10)) & 7u) << 10) | (a & 0x3FFu);
        return true;
    }
    if (mapperNumber == 165) {
        const uint8_t half = uint8_t(a >> 12);
        const bool latch = (exRegs[0] & (1u << half)) != 0;
        const uint8_t reg = half == 0 ? (latch ? 1u : 0u) : (latch ? 4u : 2u);
        if (bankRegs[reg] != 0) return false;
        m = Mapper::CHR_RAM_FLAG | uint32_t(a & 0x0FFFu);
        return true;
    }
    const uint8_t slot = uint8_t(a >> 10);
    const uint32_t page = transformChrPage(innerChr(slot), slot);
    if (chrRamPageCount != 0) {
        if (!isMixedChrRamPage(page)) return false;
        m = mapChrPage(page, a & 0x3FFu);
        return true;
    }
    if (chrBanks != 0) return false;
    m = mapChrPage(page, a & 0x3FFu);
    return true;
}

void MapperMmc3Variant::ppuAddressBus(uint16_t a) {
    if (f003) {
        exRegs[0] = uint8_t((a >> 10) & 3u);
        // Physical MMC3 PA12 is tied low; no rising-edge IRQ clock.
        core.ppuAddressBus(uint16_t(a & ~0x1000u));
        return;
    }
    core.ppuAddressBus(a);
    if (mapperNumber != 165) return;

    if (exRegs[2]) {
        exRegs[0] = exRegs[1];
        exRegs[2] = 0;
    }
    const uint16_t key = uint16_t(a & 0x2FF8u);
    if (key == 0x0FD0u || key == 0x0FE8u) {
        const uint8_t half = uint8_t((a >> 12) & 1u);
        const uint8_t mask = uint8_t(1u << half);
        if (a & 0x08u) exRegs[1] |= mask;
        else exRegs[1] &= uint8_t(~mask);
        exRegs[2] = 1;
    }
}

bool MapperMmc3Variant::nametableRead(uint16_t a, uint8_t& d) {
    if (mapperNumber != 118) return false;
    const uint16_t f = uint16_t((a - 0x2000u) & 0x0FFFu);
    const uint8_t t = uint8_t(f >> 10);
    d = ntRam[uint16_t(ntPages[t] & 1u) * 0x400u + (f & 0x3FFu)];
    return true;
}

bool MapperMmc3Variant::nametableWrite(uint16_t a, uint8_t d) {
    if (mapperNumber != 118) return false;
    const uint16_t f = uint16_t((a - 0x2000u) & 0x0FFFu);
    const uint8_t t = uint8_t(f >> 10);
    ntRam[uint16_t(ntPages[t] & 1u) * 0x400u + (f & 0x3FFu)] = d;
    return true;
}

uint8_t MapperMmc3Variant::mirroringOverride() const {
    if (mapperNumber == 118) return 0xFF;
    if (mapperNumber == 199 || mapperNumber == 208) return variantMirror;
    return core.mirroringOverride();
}

void MapperMmc3Variant::saveState(std::vector<uint8_t>& o) const {
    using namespace ciphernes_state;
    std::vector<uint8_t> c;
    core.saveState(c);
    write_vec(o, c);
    write_u8(o, bankSelect);
    write_u8(o, prgMode);
    write_u8(o, chrMode);
    write_bytes(o, bankRegs, sizeof(bankRegs));
    write_bytes(o, exRegs, sizeof(exRegs));
    write_u8(o, exIndex);
    write_bytes(o, ntPages, sizeof(ntPages));
    write_u8(o, variantMirror);
    write_bool(o, prgRamEnabled);
    write_bool(o, prgRamWriteProtected);
    write_bytes(o, ntRam.data(), ntRam.size());
    if (mapperNumber == 128u) write_u8(o, resetCounter);
    if (mapperNumber == 208u) write_u8(o, mapper208Prg);
}

bool MapperMmc3Variant::loadState(const uint8_t*& p, const uint8_t* e) {
    using namespace ciphernes_state;
    std::vector<uint8_t> c;
    if (!read_vec(p, e, c)) return false;
    const uint8_t* q = c.data();
    if (!core.loadState(q, q + c.size())) return false;
    if (mapperNumber == 12 || mapperNumber == 114) core.setMmc3AlternateIrqRevision(true);
    if (!read_u8(p, e, bankSelect)
        || !read_u8(p, e, prgMode)
        || !read_u8(p, e, chrMode)
        || !read_bytes(p, e, bankRegs, sizeof(bankRegs))
        || !read_bytes(p, e, exRegs, sizeof(exRegs))
        || !read_u8(p, e, exIndex)
        || !read_bytes(p, e, ntPages, sizeof(ntPages))
        || !read_u8(p, e, variantMirror)
        || !read_bool(p, e, prgRamEnabled)
        || !read_bool(p, e, prgRamWriteProtected)
        || !read_bytes(p, e, ntRam.data(), ntRam.size())) return false;
    if (f003) {
        if (exRegs[0] > 3u) return false;
        // Historical state can contain an IRQ generated by the previously
        // incorrect PA12 signal. A physical F003 cannot assert that IRQ.
        core.irqClear();
        core.ppuAddressBus(0);
    }
    if (mapperNumber == 208u) return read_u8(p, e, mapper208Prg);
    return mapperNumber != 128u || read_u8(p, e, resetCounter);
}
