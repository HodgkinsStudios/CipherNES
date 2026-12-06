#pragma once
#include <cstdint>
#include <string>

struct GameGeniePatch {
    uint16_t addr = 0;
    uint8_t  value = 0;
    bool     hasCompare = false;
    uint8_t  compare = 0;
};

// Parses NES Game Genie code (6 or 8 chars). Returns true on success.
bool parse_nes_game_genie(const std::string& code, GameGeniePatch& out);

// Exact stored-image validation; no firmware bytes are built into the core.
#include <cstddef>
bool validate_game_genie_boot_rom(const uint8_t* image, size_t size);
