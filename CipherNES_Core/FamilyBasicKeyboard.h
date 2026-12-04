#pragma once
#include <array>
#include <cstdint>

// HVC-007 expansion keyboard: CD4017 decade counter, two four-key
// columns per populated row, active-low D1-D4. Row 9 is unpopulated.
// This is a digital model; propagation delays and cassette audio are omitted.
struct FamilyBasicKeyboard {
    bool connected = false;
    uint8_t row = 0, output = 0;
    std::array<uint8_t,9> keys{}; // bit set = pressed, columns 0/1 in low/high nibble
    void reset() { row = 0; output = 0; }
    void attach(bool on) { connected = on; reset(); keys.fill(0); }
    void write(uint8_t data) {
        if (!connected) return;
        if (data & 1u) row = 0;
        else if ((output & 2u) && !(data & 2u)) row = (row + 1u) % 10u;
        output = data & 7u;
    }
    uint8_t read() const {
        if (!connected || !(output & 4u)) return 0;
        const uint8_t pressed = row < 9u ? keys[row] : 0u;
        return uint8_t((~(pressed >> ((output & 2u) ? 4u : 0u)) & 15u) << 1u);
    }
};
