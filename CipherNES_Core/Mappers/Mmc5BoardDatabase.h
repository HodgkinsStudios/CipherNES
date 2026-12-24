#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
#include "../image_identity.h"
// Physical PCB metadata, not an execution workaround. Source: NES Directory
// mapper 5 catalog (https://nesdir.github.io/mapper5.html), corroborated by
// NesCartDB and https://www.nesdev.org/wiki/ExROM. CRC is PRG+CHR only.
// Explicit NES 2.0 metadata always takes precedence.
enum class Mmc5Board { Unknown, ELROM, EKROM, ETROM, EWROM };
inline Mmc5Board mmc5LegacyBoard(uint32_t crc) {
    switch (crc) {
        case 0xED2465BEu: case 0x671F23A8u: case 0x0AFB395Eu:
        case 0xB0480AE9u: case 0xB4735FACu: case 0xBB7F829Au:
            return Mmc5Board::ELROM;
        case 0x0EC6C023u: case 0x9CBADC25u: case 0xBC80FB52u:
        case 0xD532E98Fu:
            return Mmc5Board::EKROM;
        case 0x15FE6D0Fu: case 0xFE3488D1u: case 0x1CED086Fu:
        case 0x6396B988u: case 0x9C18762Bu: case 0xEEE9A682u:
        case 0x8CE478DBu: case 0x39F2CE4Bu: case 0xACA15643u:
        // CP032: L'Empereur alternate (one PRG byte differs from 9C18762B;
        // identical CHR). Exact payload; ETROM trial reaches the scenario
        // menu, whereas EKROM and EWROM trials stall. See CP032_REPORT.md.
        case 0x26533405u:
            return Mmc5Board::ETROM;
        case 0x6F4E4312u: case 0xF540677Bu: case 0xF011E490u:
        case 0x184C2124u:
            return Mmc5Board::EWROM;
        default: return Mmc5Board::Unknown;
    }
}

// Metadata of the exact legacy ETROM archival variants independently
// qualified by the physical catalog and real accesses to the second chip.
// Requiring complete source bytes and the exact old header limits this data
// to the documented archive identities. No run-time game behavior varies.
inline Mmc5Board mmc5ExactLegacyBoard(const uint8_t* image, size_t bytes) {
    if (!image || bytes < 16u || (image[7] & 0x0cu)) return Mmc5Board::Unknown;
    struct Entry { size_t size; uint8_t prg, chr, flags; const char* sha256; };
    constexpr Entry entries[] = {
        {655376u,0x20,0x10,0x52,"173aacb6cef5d167dd2ee0dc1d70392ee27c0c69b0134780a55816ff69dba10b"},
        {393232u,0x10,0x10,0x52,"d44928eb9c4c0cf0ac869eb845fe24967e428bc3b7bd82b9639ffc7bee16bd95"},
        {393232u,0x10,0x10,0x50,"f13d77caac054b31a35993eaeeea0850768395923738656cdf3f0cc666f0f7ad"},
        // Nobunaga's Ambition II archival variant. Physical ETROM-01
        // retail board and this image's positive selection of WRAM bank 5.
        {393232u,0x10,0x10,0x50,"7691046e3ed3caea9f8e4d4918bd7baced17c6f23348ea42e60284ec5d1babd2"},
    };
    for (const auto& e : entries) {
        if (bytes != e.size) continue;
        const uint8_t header[16] = { 'N', 'E', 'S', 0x1a, e.prg, e.chr, e.flags, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        if (std::memcmp(image,header,sizeof(header)) == 0 &&
            ciphernes_image::sha256(image,bytes) == e.sha256)
            return Mmc5Board::ETROM;
    }
    return Mmc5Board::Unknown;
}
