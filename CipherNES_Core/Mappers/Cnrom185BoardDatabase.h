#pragma once
#include <cstdint>
// Physical chip-select metadata only (PRG+CHR CRC32, header excluded).
// Source: supplied nesrecomp common/nes_known_dumps.inc, generated from
// Mesen2 MesenNesDB.txt b9fa69ddc6d0 (NES 2.0 header database, NesCartDB,
// Nestopia). All mapper-185 entries from that dataset are retained.
// No executable ROM patches or per-title execution rules.
inline uint8_t cnrom185LegacySubmapper(uint32_t crc) {
    switch (crc) {
        // Sansuu 1 alternate PRG agrees with the documented chip-select value.
        case 0x02361407u: return 6;
        // Sansuu 3 with modified PRG CRC B3598CD0: its program selects
        // both CHR address lines high. Identical program + actual graphics
        // reproduced on an independently archived two-bank CNROM conversion.
        // The unmodified 87DA4BD0 cartridge remains on its documented select 2.
        case 0x98DC1099u: return 7;
        case 0x0F05FF0Au: return 4;
        case 0x5C2E138Eu: return 6;
        case 0x74F0A89Fu: return 7;
        case 0x7CE2B173u: return 6;
        case 0x87D7CAF0u: return 6;
        case 0x87DA4BD0u: return 6;
        case 0x892CBBC2u: return 6;
        case 0x8E62D229u: return 6;
        case 0x9C521240u: return 5;
        case 0xA310F18Cu: return 7;
        case 0xA8A9B982u: return 7;
        case 0xAFBFAA77u: return 6;
        case 0xCF0C9D97u: return 5;
        case 0xD40FA953u: return 5;
        case 0xD4E1E59Eu: return 6;
        default: return 0; // Wiring cannot be determined from a legacy header.
    }
}

// Catalogued early HVC-CNROM-256K-01 cartridge with TCF-MB-0 mask ROMs.
// NesCartDB profile 1261 identifies payload CRC 9C521240 and April 1986
// production. NESdev CNROM documents the early board's 10k D0 pull-up.
// This describes a passive electrical component, not a software bypass.
inline bool cnrom185BoardD0Pullup(uint32_t crc) { return crc == 0x9C521240u; }
