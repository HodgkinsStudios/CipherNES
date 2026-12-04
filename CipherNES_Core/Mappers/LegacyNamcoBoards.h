#pragma once
#include <cstdint>
// PCB metadata from supplied nesrecomp table, derived from MesenNesDB.txt
// (Mesen2 b9fa69ddc6d0). 1=horizontal, 2=vertical; SRAM size in bytes.
struct LegacyNamcoBoard { uint32_t crc; uint8_t sub; uint8_t mirror; uint16_t sram; };
static inline const LegacyNamcoBoard* legacyNamcoBoard(uint32_t crc) {
    static const LegacyNamcoBoard boards[] = {
        {0x077A9F0Eu, 1, 2, 0},
        {0x0C47946Du, 1, 2, 0},
        {0x1595B7D5u, 2, 2, 0},
        {0x162B85B6u, 2, 2, 0},
        {0x164C86A3u, 2, 2, 0},
        {0x1696354Cu, 1, 1, 0},
        {0x1DC0F740u, 2, 2, 0},
        {0x2447E03Bu, 2, 2, 0},
        {0x370C849Bu, 2, 2, 0},
        {0x429103C9u, 2, 2, 0},
        {0x46FD7843u, 2, 2, 0},
        {0x6EC51DE5u, 2, 2, 0},
        {0x71C8243Bu, 1, 2, 0},
        {0x7431D203u, 2, 2, 0},
        {0x7D3BB7C3u, 2, 2, 0},
        {0x808606F0u, 1, 2, 0},
        {0x81B7F1A8u, 1, 2, 0},
        {0x97267E45u, 2, 2, 0},
        {0xADFFD64Fu, 2, 2, 0},
        {0xB94C2CA8u, 2, 2, 0},
        {0xB9B2E109u, 1, 2, 0},
        {0xBD523011u, 1, 1, 0},
        {0xC247CC80u, 1, 2, 2048},
        {0xD0C50F17u, 2, 2, 0},
        {0xD323B806u, 2, 2, 0},
    };
    for (const auto& board : boards) if (board.crc == crc) return &board;
    return nullptr;
}
