#include <array>
#include <cassert>
#include <cstdint>
#include <memory>
#include <vector>
#define private public
#include "ppu2C02.h"
#undef private

// An ordinary even-dot rendering read shares the pins with a PPUDATA write.
// The RAM's A0-A7 inputs come from the closed physical address latch, not
// from the byte that the same RAM has just driven on the PPU's AD0-AD7 pins.
static void section(uint8_t low, uint8_t previous, uint8_t writeByte) {
    PPU2C02 p;
    p.reset();
    p.scanline = 4;
    p.cycle = 2;
    p.mask.render_background = 1;
    const uint16_t address = uint16_t(0x2000 | low);
    const uint16_t aliasUsingTheDataPins = uint16_t(0x2000 | previous);
    p.ppu_address_bus = address;
    p.ppu_octal_latch = low;
    p.ppuWrite(address, previous);
    p.ppuWrite(aliasUsingTheDataPins, 0x77);
    p.ppu_2007_io_active = true;
    p.ppu_2007_write_data = writeByte;
    p.ppu_2007_write_latches = {{1, 0, 1, 0, 1}};
    p.clockPpuDataBus(4);
    assert(p.ppuRead(address, true) == writeByte);
    assert(p.ppuRead(aliasUsingTheDataPins, true) == 0x77);
}

int main() {
    for (unsigned slot = 0; slot < 5; ++slot) {
        section(uint8_t(0x34 + 3 * slot), uint8_t(0x56 + 5 * slot),
                uint8_t(0xA0 + slot));
    }
}
