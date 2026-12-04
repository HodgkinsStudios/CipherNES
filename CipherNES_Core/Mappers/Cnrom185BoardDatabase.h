#pragma once
#include <cstdint>
// Physical chip-select metadata only (PRG+CHR CRC32, header excluded).
// Source: supplied nesrecomp common/nes_known_dumps.inc, generated from
// Mesen2 MesenNesDB.txt b9fa69ddc6d0 (NES 2.0 header database, NesCartDB,
// Nestopia). All mapper-185 entries from that dataset are retained.
// No executable ROM patches or per-title execution rules.
inline uint8_t cnrom185LegacySubmapper(uint32_t crc) {
    switch (crc) {
        // Legacy variants of the documented Sansuu 1/3 CNROM+SECURITY
        // boards. NESdev lists CS=2 for both. Sansuu 1 variant has the
        // identical catalogued PRG, and Sansuu 3 the identical catalogued CHR.
        // Exact full payload CRCs; no modification of the alternate dump.
        case 0x02361407u: return 6;
        case 0x98DC1099u: return 6;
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
