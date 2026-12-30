#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace ciphernes_palette {
constexpr std::size_t BaseBytes = 64 * 3, FullBytes = 8 * BaseBytes;
inline bool validSize(std::size_t bytes) { return bytes == BaseBytes || bytes == FullBytes; }
using Table = std::array<uint32_t, 512>;
// Banks are in emphasis-bit order; base palettes use the core's existing RGB attenuation.
inline bool decode(const uint8_t* bytes, std::size_t size, Table& out) {
    if (!bytes || !validSize(size)) return false;
    for (unsigned e=0; e<8; ++e) for (unsigned i=0; i<64; ++i) {
        const unsigned offset = (size == FullBytes ? e*64+i : i)*3;
        unsigned r=bytes[offset], g=bytes[offset+1], b=bytes[offset+2];
        if (size == BaseBytes) {
            if (e&1) { g=(g*3+2)/4; b=(b*3+2)/4; }
            if (e&2) { r=(r*3+2)/4; b=(b*3+2)/4; }
            if (e&4) { r=(r*3+2)/4; g=(g*3+2)/4; }
        }
        out[e*64+i]=0xff000000u|(r<<16)|(g<<8)|b;
    }
    return true;
}
inline uint32_t color(const Table& table, uint8_t index, uint8_t mask, bool pal) {
    unsigned e=mask>>5;
    if (pal) e=(e&4)|((e&1)<<1)|((e&2)>>1);
    return table[e*64+(index & ((mask&1)?0x30:0x3f))];
}
}
