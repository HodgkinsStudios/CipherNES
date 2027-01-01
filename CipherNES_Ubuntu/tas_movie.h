#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct TasInputFrame {
    uint8_t port1, port2, commands;
    TasInputFrame(uint8_t p1 = 0, uint8_t p2 = 0, uint8_t cmd = 0)
        : port1(p1), port2(p2), commands(cmd) {}
};

namespace tas_movie {
enum class FrameBoundary { Render, Vblank };
struct Movie {
    std::vector<TasInputFrame> frames;
    std::string romName, foreignChecksum, sourceCore;
    FrameBoundary boundary = FrameBoundary::Render;
    uint8_t connected = 3;
    bool unknownSync = false;
    int region = -1; // -1: not specified; 0: NTSC, 1: PAL, 2: Dendy
};

// External power-on, standard-pad movies. On failure, output remains empty.
bool load(const std::string& path, Movie& output, std::string& error);
}
