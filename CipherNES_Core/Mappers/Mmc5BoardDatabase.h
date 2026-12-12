#pragma once
#include <cstdint>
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
