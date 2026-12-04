#pragma once
#include <cstdint>

// Front Fareast Magic Card latch-based banking. These are electrical bank
// numbers before the image geometry is applied. See NESdev Super Magic Card.
struct FfeLatchBanks { uint8_t lo, hi, chr; };
inline FfeLatchBanks ffeLatchBanks(uint8_t mode, uint8_t data) {
    switch (mode & 7u) {
    case 0: return {uint8_t(data & 7u), 7, 0};
    case 1: return {uint8_t((data >> 2) & 15u), 7, uint8_t(data & 3u)};
    case 2: return {uint8_t(data & 15u), 15, 0};
    case 3: return {15, uint8_t(data & 15u), uint8_t((data >> 4) & 3u)};
    case 4: { const uint8_t bank = uint8_t(((data >> 4) & 3u) * 2u); return {bank, uint8_t(bank + 1), uint8_t(data & 3u)}; }
    case 5: return {6, 7, uint8_t(data & 3u)};
    case 6: return {6, 7, uint8_t(data & 1u)};
    default: return {6, 7, 0};
    }
}
