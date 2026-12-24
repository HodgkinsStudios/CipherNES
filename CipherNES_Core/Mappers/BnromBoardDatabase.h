#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../image_identity.h"

namespace legacy_bnrom_boards {
struct Board {
    uint32_t workRamBytes;
    bool prgBusConflicts;
};

// Union Bond G-0002: 1 MiB PRG, 8 KiB CHR RAM, 8 KiB work RAM,
// hardwired horizontal mirroring and the ROM output disabled on latch writes.
// Exact program CRC32 54d98b79 / SHA-1 b96cb87b7cb300bc9225e8778d928672c2659ee6.
// Catalog: https://github.com/mamedev/mame/blob/master/hash/nes.xml#L57918-L57934
// The legacy header does not encode its latch or RAM wiring.
inline const Board* find(const uint8_t* image, std::size_t size) {
    static constexpr uint8_t header[16] = {
        0x4e,0x45,0x53,0x1a,0x40,0x00,0x22,0x20,0,0,0,0,0,0,0,0
    };
    static constexpr Board unionBond{8192u,false};
    if (!image || size != 16u + (1u << 20) || std::memcmp(image,header,sizeof(header))!=0)
        return nullptr;
    if (ciphernes_image::sha256(image,size) !=
        "1fecfcf15257496c2b052be4dc127b2d1c41995357b8b3252b91cbfa5a5479d0")
        return nullptr;
    return &unionBond;
}
} // namespace legacy_bnrom_boards
