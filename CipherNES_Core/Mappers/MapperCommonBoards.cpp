#include "MapperCommonBoards.h"
#include "../state_io.h"

#include <algorithm>
#include <cstring>

MapperCommonBoards::MapperCommonBoards(uint16_t p, uint16_t c, uint16_t m, bool waixing, uint8_t pads, bool legacyChr)
    : Mapper(p, c), mapperNumber(m), waixing242(m == 242 && waixing), solderPads242(uint8_t(pads & 0x1Fu)),
      legacySachenChrOrder((m == 150 || m == 243) && legacyChr) { reset(); }

uint32_t MapperCommonBoards::capabilities() const {
    uint32_t caps = 0;
    switch (mapperNumber) {
        case 41: case 57: case 89: case 112: case 200: case 202:
        case 138: case 139: case 141: case 150: case 204: case 242: case 243:
            caps |= MAPPER_CAP_MIRRORING;
            break;
        default: break;
    }
    if (mapperNumber == 41) caps |= MAPPER_CAP_BUS_CONFLICT;
    if (mapperNumber == 138 || mapperNumber == 139 || mapperNumber == 141 || mapperNumber == 243 || mapperNumber == 150) caps |= MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_NAMETABLE;
    if (mapperNumber == 243 || mapperNumber == 150) caps |= MAPPER_CAP_CPU_PARTIAL_BUS;
    return caps;
}

void MapperCommonBoards::setPrg32(uint16_t bank32) {
    const uint16_t base = uint16_t(bank32 * 4u);
    for (int i = 0; i < 4; ++i) prg8[i] = uint16_t(base + i);
}
void MapperCommonBoards::setPrg16(int slot16, uint16_t bank16) {
    const uint16_t base = uint16_t(bank16 * 2u);
    prg8[slot16 * 2] = base;
    prg8[slot16 * 2 + 1] = uint16_t(base + 1u);
}
void MapperCommonBoards::setChr8(uint16_t bank8) {
    const uint16_t base = uint16_t(bank8 * 8u);
    for (int i = 0; i < 8; ++i) chr1[i] = uint16_t(base + i);
}

void MapperCommonBoards::reset() {
    std::memset(regs, 0, sizeof(regs));
    currentReg = outerChr = prgBank41 = chrBank41 = 0;
    ntRam.fill(0);
    mirrorMode = 0xFF;
    setPrg32(0);
    setChr8(0);

    const uint16_t count8 = std::max<uint16_t>(1u, uint16_t(prgBanks * 2u));
    switch (mapperNumber) {
        case 41:
            mirrorMode = 1;
            break;
        case 57:
            // The GKA power-on select latch is zero, so each CPU slot
            // mirrors the same 16 KiB program bank until its first write.
            setPrg16(0, 0);
            setPrg16(1, 0);
            mirrorMode = 1;
            break;
        case 89:
            setPrg16(1, prgBanks ? uint16_t(prgBanks - 1u) : 0u);
            mirrorMode = 3;
            break;
        case 112:
            prg8[2] = count8 > 1u ? uint16_t(count8 - 2u) : 0u;
            prg8[3] = uint16_t(count8 - 1u);
            mirrorMode = 1;
            update112();
            break;
        case 200:
            setPrg16(0, 0); setPrg16(1, 0); mirrorMode = 0;
            break;
        case 201:
            break;
        case 202:
            setPrg16(0, 0); setPrg16(1, 0); mirrorMode = 1;
            break;
        case 203:
            setPrg16(0, 0); setPrg16(1, 0);
            break;
        case 204:
            writeRegister(0x8000, 0);
            break;
        case 242:
            // ET-113 has a 512 KiB primary PRG chip followed by a 128 KiB
            // replacement chip in the 640 KiB image. /C=0 at reset selects
            // the replacement chip, and L=O=0 maps its first 16 KiB twice.
            if (!waixing242 && prgBanks == 40u) {
                setPrg16(0, 32u); setPrg16(1, 32u);
            } else if (!waixing242) {
                // Mapper 242 multicarts clear address latch on reset:
                // both halves decode 16 KiB bank zero, not a 32 KiB bank.
                // NESdev mapper 242 also documents the former number 301.
                setPrg16(0,0);setPrg16(1,0);
            } else setPrg32(0);
            mirrorMode = 1;
            break;
        case 138: case 139: case 141: case 150: case 243:
            update243();
            break;
        case 246:
            prg8[0] = prg8[1] = prg8[2] = 0;
            prg8[3] = 0xFFu;
            break;
        default: break;
    }
}

void MapperCommonBoards::update112() {
    prg8[0] = regs[0];
    prg8[1] = regs[1];
    chr1[0] = uint16_t(regs[2] & 0xFEu);
    chr1[1] = uint16_t(chr1[0] + 1u);
    chr1[2] = uint16_t(regs[3] & 0xFEu);
    chr1[3] = uint16_t(chr1[2] + 1u);
    chr1[4] = uint16_t(regs[4] | ((outerChr & 0x10u) << 4));
    chr1[5] = uint16_t(regs[5] | ((outerChr & 0x20u) << 3));
    chr1[6] = uint16_t(regs[6] | ((outerChr & 0x40u) << 2));
    chr1[7] = uint16_t(regs[7] | ((outerChr & 0x80u) << 1));
}

void MapperCommonBoards::update243() {
    if (mapperNumber == 138 || mapperNumber == 139 || mapperNumber == 141) {
        // SA8259 B/A/C wiring: register outputs shifted by 0/1/2 address lines.
        const unsigned shift = mapperNumber == 141 ? 1u : mapperNumber == 139 ? 2u : 0u;
        const bool simple = (regs[7] & 1u) != 0;
        setPrg32(regs[5] & 7u);
        for (unsigned slot = 0; slot < 4; ++slot) {
            unsigned bank = (regs[simple ? 0 : slot] & 7u) | ((regs[4] & 7u) << 3);
            bank = (bank << shift) | (slot & ((1u << shift)-1u));
            chr1[slot*2] = chrBanks ? uint16_t(bank*2) : uint16_t(slot*2);
            chr1[slot*2+1] = chr1[slot*2]+1;
        }
        mirrorMode = simple ? 1 : ((regs[7] >> 1) & 3u)==0 ? 1 : ((regs[7] >> 1) & 3u)==1 ? 0 : ((regs[7] >> 1) & 3u)==3 ? 3 : 0xFF;
        return;
    }
    const uint16_t prg32 = uint16_t(regs[5] & 0x03u);
    // Decode the published physical pinout for native dumps. The legacy
    // mapper-243 dump convention stores bank bits in R2/R6/R4 order;
    // cartridge metadata opts in only for independently verified payloads.
    const uint16_t chr8 = legacySachenChrOrder
        ? uint16_t(((regs[2] & 1u) << 3) | ((regs[6] & 3u) << 1) | (regs[4] & 1u))
        : mapperNumber == 150
        ? uint16_t(((regs[4] & 1u) << 2) | (regs[6] & 3u))
        : uint16_t((regs[2] & 1u) | ((regs[4] & 1u) << 1) | ((regs[6] & 3u) << 2));
    setPrg32(prg32);
    setChr8(chr8);
    switch ((regs[7] >> 1) & 3u) {
        case 0: mirrorMode = 0xFF; break; // S0-S0-S0-S1 is not representable by CIRAM override.
        case 1: mirrorMode = 0; break;
        case 2: mirrorMode = 1; break;
        default: mirrorMode = 4; break;
    }
}

bool MapperCommonBoards::cpuReadDirect(uint16_t addr, uint8_t& data) {
    return cpuPeekDirect(addr, data);
}

bool MapperCommonBoards::cpuPeekDirect(uint16_t addr, uint8_t& data) const {
    if ((mapperNumber != 243 && mapperNumber != 150)) return false;
    if ((addr & 0xC101u) == 0x4101u) {
        // ASIC drives only D0-D2; remaining bits retain CPU open bus.
        data = uint8_t((data & 0xF8u) | (regs[currentReg & 7u] & 7u));
        return true;
    }
    return false;
}

bool MapperCommonBoards::cpuWriteDirect(uint16_t addr, uint8_t data) {
    if (mapperNumber != 243 && mapperNumber != 150 && mapperNumber != 138 && mapperNumber != 139 && mapperNumber != 141) return false;
    switch (addr & 0xC101u) {
        case 0x4100u: currentReg = uint8_t(data & 7u); return true;
        case 0x4101u:
            regs[currentReg & 7u] = uint8_t(data & 7u);
            update243();
            return true;
        default: return false;
    }
}

void MapperCommonBoards::writeRegister(uint16_t addr, uint8_t data) {
    switch (mapperNumber) {
        case 41:
            if (addr <= 0x67FFu) {
                prgBank41 = uint8_t(addr & 7u);
                chrBank41 = uint8_t((chrBank41 & 3u) | ((addr >> 1) & 0x0Cu));
                setPrg32(prgBank41);
                setChr8(chrBank41);
                mirrorMode = (addr & 0x20u) ? 0u : 1u;
            } else if (prgBank41 >= 4u) {
                chrBank41 = uint8_t((chrBank41 & 0x0Cu) | (data & 3u));
                setChr8(chrBank41);
            }
            break;
        case 57:
            regs[(addr & 0x0800u) ? 1 : 0] = data;
            mirrorMode = (regs[1] & 0x08u) ? 0u : 1u;
            setChr8(uint16_t(((regs[0] & 0x40u) >> 3) | ((regs[0] | regs[1]) & 7u)));
            if (regs[1] & 0x10u) {
                const uint16_t page = uint16_t((regs[1] >> 5) & 6u);
                setPrg16(0, page); setPrg16(1, uint16_t(page + 1u));
            } else {
                const uint16_t page = uint16_t((regs[1] >> 5) & 7u);
                setPrg16(0, page); setPrg16(1, page);
            }
            break;
        case 89:
            setPrg16(0, uint16_t((data >> 4) & 7u));
            setChr8(uint16_t((data & 7u) | ((data & 0x80u) >> 4)));
            mirrorMode = (data & 8u) ? 4u : 3u;
            break;
        case 112:
            switch (addr & 0xE001u) {
                case 0x8000u: currentReg = uint8_t(data & 7u); break;
                case 0xA000u: regs[currentReg] = data; break;
                case 0xC000u: outerChr = data; break;
                case 0xE000u: mirrorMode = (data & 1u) ? 0u : 1u; break;
                default: break;
            }
            update112();
            break;
        case 200: {
            const uint16_t bank = uint16_t(addr & 7u);
            setPrg16(0, bank); setPrg16(1, bank); setChr8(bank);
            mirrorMode = (addr & 8u) ? 1u : 0u;
            break;
        }
        case 201:
            setPrg32(uint16_t(addr & 3u)); setChr8(uint16_t(addr & 7u));
            break;
        case 202: {
            const uint16_t bank = uint16_t((addr >> 1) & 7u);
            setChr8(bank);
            if ((addr & 9u) == 9u) { setPrg16(0, bank); setPrg16(1, uint16_t(bank + 1u)); }
            else { setPrg16(0, bank); setPrg16(1, bank); }
            mirrorMode = (addr & 1u) ? 0u : 1u;
            break;
        }
        case 203:
            setPrg16(0, uint16_t(data >> 2)); setPrg16(1, uint16_t(data >> 2));
            setChr8(uint16_t(data & 3u));
            break;
        case 204: {
            const uint16_t mask = uint16_t(addr & 6u);
            const uint16_t page0 = uint16_t(mask + (mask == 6u ? 0u : (addr & 1u)));
            const uint16_t page1 = uint16_t(mask + (mask == 6u ? 1u : (addr & 1u)));
            setPrg16(0, page0); setPrg16(1, page1); setChr8(page0);
            mirrorMode = (addr & 0x10u) ? 0u : 1u;
            break;
        }
        case 242: {
            if (waixing242) {
                // FW-01 Waixing RPG: A6-A3 select a *32 KiB* PRG bank,
                // A1 controls CIRAM, no multicart UNROM/NROM modes, and
                // CHR-RAM writes are never inhibited.  Data is not latched.
                // Sources: NESdev mapper 242 and NES Specifications Waixing
                // Zhan Shi board memory-control table.
                setPrg32(uint16_t((addr >> 3) & 0x0Fu));
                mirrorMode = (addr & 2u) ? 0u : 1u;
                regs[0] = uint8_t(addr & 0xFFu);
                break;
            }
            // UNL-43272: CPU address lines themselves form the bank/mode
            // latch; data bus contents are irrelevant.  PPp is the selected
            // 16 KiB bank within a 128 KiB outer region (QQ).
            const uint16_t outer = uint16_t((addr >> 5) & 3u) * 8u;
            const uint16_t pp = uint16_t((addr >> 3) & 3u);
            const uint16_t inner16 = uint16_t(pp * 2u + ((addr & 1u) ? 0u : ((addr >> 2) & 1u)));
            const bool nromMode = (addr & 0x80u) != 0;
            const bool select32 = (addr & 1u) != 0;
            regs[0] = uint8_t(addr & 0xFFu); // O bit/CHR RAM gate
            regs[1] = uint8_t((addr >> 8) & 1u); // solder pad /m mode
            if (nromMode && select32) {
                setPrg32(uint16_t((outer / 2u) + pp));
            } else {
                setPrg16(0, uint16_t(outer + inner16));
                if (nromMode) setPrg16(1, uint16_t(outer + inner16));
                else setPrg16(1, uint16_t(outer + ((addr & 0x200u) ? 7u : 0u)));
            }
            // For the ET-113's 640 KiB non-power-of-two image, /C selects
            // an independent chip. Wrap *within* that chip, never modulo 640
            // KiB (which otherwise spills pages across the chip boundary).
            // C=0 selects the final 128 KiB; C=1 selects the first 512 KiB.
            if (prgBanks == 40u) {
                const bool mainChip = (addr & 0x0400u) != 0;
                for (uint16_t &page : prg8)
                    page = mainChip ? uint16_t(page % 64u)
                                    : uint16_t(64u + (page % 16u));
            }
            mirrorMode = (addr & 2u) ? 0u : 1u;
            break;
        }
        case 246:
            if ((addr & 7u) <= 3u) prg8[addr & 3u] = data;
            else {
                const uint8_t slot2k = uint8_t(addr & 3u);
                const uint16_t base = uint16_t(data * 2u);
                chr1[slot2k * 2u] = base;
                chr1[slot2k * 2u + 1u] = uint16_t(base + 1u);
            }
            break;
        default: break;
    }
}

bool MapperCommonBoards::cpuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (mapperNumber == 55) {
        if (addr >= 0x8000u) mappedAddr = addr - 0x8000u;
        else if (addr >= 0x7000u) mappedAddr = PRG_RAM_FLAG | (addr & 0x07FFu);
        else if (addr >= 0x6000u) mappedAddr = 0x8000u + (addr & 0x07FFu);
        else return false;
        return true;
    }
    // Fong Shen Bang's 2 KiB RAM is only decoded at $6800-$6FFF.
    // The $6000 register window and $7000-$7FFF do not expose SRAM.
    if (mapperNumber == 242 && waixing242 && addr >= 0x6000u && addr <= 0x7FFFu) {
        mappedAddr = PRG_RAM_FLAG | uint32_t(addr & 0x1FFFu);
        return true;
    }
    if (mapperNumber == 246 && addr >= 0x6800u && addr <= 0x6FFFu) {
        mappedAddr = PRG_RAM_FLAG | uint32_t(addr & 0x07FFu);
        return true;
    }
    if (addr < 0x8000u) return false;
    const uint16_t count = std::max<uint16_t>(1u, uint16_t(prgBanks * 2u));
    const uint8_t slot = uint8_t((addr - 0x8000u) >> 13);
    uint16_t bank = prg8[slot];
    // The 246 PAL forces PRG A17 high for four small ranges near $FFE4.
    // This is important even with $E000-$FFFF nominally banked as usual:
    // $FFE4-FFE7, $FFEC-FFEF, $FFF4-FFF7, $FFFC-FFFF.
    if (mapperNumber == 246 && slot == 3u && (addr & 0xFFE4u) == 0xFFE4u)
        bank = uint16_t(bank | 0x10u);
    // 43272 solder-pad mode redirects just PRG A4..A0, leaving all higher
    // CPU address lines and the PRG bank latch untouched.  Unlike a CPU
    // register, the strapped pad level cannot change during emulation.
    uint16_t romOffset = uint16_t(addr & 0x1FFFu);
    if (mapperNumber == 242 && !waixing242 && (regs[1] & 1u))
        romOffset = uint16_t((romOffset & 0x1FE0u) | solderPads242);
    mappedAddr = uint32_t(bank % count) * 0x2000u + romOffset;
    return true;
}

bool MapperCommonBoards::cpuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t data) {
    if (mapperNumber == 55) {
        if (addr < 0x7000u || addr >= 0x8000u) return false;
        mappedAddr = PRG_RAM_FLAG | (addr & 0x07FFu);
        return true;
    }
    if (mapperNumber == 41) {
        if (!((addr >= 0x6000u && addr <= 0x67FFu) || addr >= 0x8000u)) return false;
    } else if (mapperNumber == 242 && waixing242 && addr >= 0x6000u && addr < 0x8000u) {
        mappedAddr = PRG_RAM_FLAG | uint32_t(addr & 0x1FFFu);
        return true;
    } else if (mapperNumber == 246) {
        if (addr >= 0x6000u && addr <= 0x67FFu) { writeRegister(addr, data); mappedAddr = 0; return true; }
        if (addr >= 0x6800u && addr <= 0x6FFFu) {
            mappedAddr = PRG_RAM_FLAG | uint32_t(addr & 0x07FFu); return true;
        }
        return false;
    } else if (mapperNumber == 243 || mapperNumber == 150 || mapperNumber == 138 || mapperNumber == 139 || mapperNumber == 141) {
        return false; // handled by cpuWriteDirect
    } else if (addr < 0x8000u) {
        return false;
    }
    writeRegister(addr, data);
    mappedAddr = 0;
    return true;
}

bool MapperCommonBoards::ppuMapRead(uint16_t addr, uint32_t& mappedAddr) {
    if (addr > 0x1FFFu) return false;
    const uint16_t count = std::max<uint16_t>(1u, uint16_t(chrBanks ? chrBanks * 8u : 8u));
    const uint8_t slot = uint8_t(addr >> 10);
    mappedAddr = uint32_t(chr1[slot] % count) * 0x0400u + uint32_t(addr & 0x03FFu);
    return true;
}
bool MapperCommonBoards::ppuMapWrite(uint16_t addr, uint32_t& mappedAddr, uint8_t) {
    // 43272 multicarts gate CHR RAM /WE while the NROM (O=1) modes run.
    if (mapperNumber == 242 && !waixing242 && (regs[0] & 0x80u)) return false;
    return chrBanks == 0 && ppuMapRead(addr, mappedAddr);
}

bool MapperCommonBoards::nametableRead(uint16_t addr, uint8_t& data) {
    if (mapperNumber != 243 && mapperNumber != 150 && mapperNumber != 138 && mapperNumber != 139 && mapperNumber != 141) return false;
    const uint16_t folded = uint16_t((addr - 0x2000u) & 0x0FFFu);
    const uint8_t table = uint8_t(folded >> 10);
    uint8_t page = 0;
    if (mapperNumber == 138 || mapperNumber == 139 || mapperNumber == 141) {
        const unsigned mode = (regs[7] & 1u) ? 0u : ((regs[7] >> 1) & 3u);
        page = mode == 0 ? (table & 1u) : mode == 1 ? (table >> 1) : mode == 2 ? (table != 0) : 0;
    } else switch ((regs[7] >> 1) & 3u) {
        case 0: page = table == 3u ? 1u : 0u; break;
        case 1: page = uint8_t((table >> 1) & 1u); break;
        case 2: page = uint8_t(table & 1u); break;
        default: page = 1u; break;
    }
    data = ntRam[uint16_t(page) * 0x400u + (folded & 0x03FFu)];
    return true;
}
bool MapperCommonBoards::nametableWrite(uint16_t addr, uint8_t data) {
    if (mapperNumber != 243 && mapperNumber != 150 && mapperNumber != 138 && mapperNumber != 139 && mapperNumber != 141) return false;
    const uint16_t folded = uint16_t((addr - 0x2000u) & 0x0FFFu);
    const uint8_t table = uint8_t(folded >> 10);
    uint8_t page = 0;
    if (mapperNumber == 138 || mapperNumber == 139 || mapperNumber == 141) {
        const unsigned mode = (regs[7] & 1u) ? 0u : ((regs[7] >> 1) & 3u);
        page = mode == 0 ? (table & 1u) : mode == 1 ? (table >> 1) : mode == 2 ? (table != 0) : 0;
    } else switch ((regs[7] >> 1) & 3u) {
        case 0: page = table == 3u ? 1u : 0u; break;
        case 1: page = uint8_t((table >> 1) & 1u); break;
        case 2: page = uint8_t(table & 1u); break;
        default: page = 1u; break;
    }
    ntRam[uint16_t(page) * 0x400u + (folded & 0x03FFu)] = data;
    return true;
}

void MapperCommonBoards::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    for (uint16_t v : prg8) write_u16(out, v);
    for (uint16_t v : chr1) write_u16(out, v);
    write_u8(out, mirrorMode); write_bytes(out, regs, sizeof(regs));
    write_u8(out, currentReg); write_u8(out, outerChr);
    write_u8(out, prgBank41); write_u8(out, chrBank41); write_bytes(out,ntRam.data(),ntRam.size());
}
bool MapperCommonBoards::loadState(const uint8_t*& p, const uint8_t* end) {
    using namespace ciphernes_state;
    for (uint16_t& v : prg8) if (!read_u16(p,end,v)) return false;
    for (uint16_t& v : chr1) if (!read_u16(p,end,v)) return false;
    const bool ok = read_u8(p,end,mirrorMode) && read_bytes(p,end,regs,sizeof(regs)) &&
           read_u8(p,end,currentReg) && read_u8(p,end,outerChr) &&
           read_u8(p,end,prgBank41) && read_u8(p,end,chrBank41) && read_bytes(p,end,ntRam.data(),ntRam.size());
    // CP034 and older saved derived bank arrays under native pinout rules.
    // The latched registers remain authoritative for the corrected layout.
    if (ok && legacySachenChrOrder) update243();
    return ok;
}
