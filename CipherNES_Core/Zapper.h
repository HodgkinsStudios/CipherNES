#pragma once
#include <cstdint>

// NES Zapper D3/D4, with a beam-timed approximation of the photodiode.
// The aperture and RGB luma threshold are approximate, not game-specific.
struct Zapper {
    bool connected = false;
    int x = -1, y = -1;
    bool trigger = false;
    uint64_t lightUntil = 0;
    void attach(bool enabled) {
        if (connected != enabled) { *this = Zapper(); connected = enabled; }
    }
    void input(int px, int py, bool down) {
        if (!connected) return;
        if (px < 0 || px >= 256 || py < 0 || py >= 240) px = py = -1;
        x = px; y = py; trigger = down;
        if (x < 0) lightUntil = 0;
    }
    void observe(int px, int py, uint32_t argb, uint64_t dot) {
        if (!connected || x < 0 || px < x-4 || px > x+4 || py < y-4 || py > y+4) return;
        unsigned luma = (77*((argb>>16)&255) + 150*((argb>>8)&255) + 29*(argb&255)) >> 8;
        if (luma < 96) return;
        // Approximate persistence: dark gray ~19, light gray ~24, white ~26 lines.
        const unsigned lines = luma >= 224 ? 26 : luma >= 160 ? 24 : 19;
        const uint64_t expiry = dot + lines*341u;
        if (expiry > lightUntil) lightUntil = expiry;
    }
    uint8_t read(uint64_t dot) const {
        return uint8_t((trigger ? 0x10 : 0) | (x >= 0 && dot < lightUntil ? 0 : 8));
    }
};
