// Synthetic 2A03/MMC3 latch isolation. No externally supplied cartridge data.
#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include "Mappers/Mapper004.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

namespace {
constexpr size_t headerSize = 16;
constexpr size_t prgSize = 32768;
constexpr size_t chrSize = 8192;

template <size_t N>
void install(std::vector<uint8_t>& rom, uint16_t address, const std::array<uint8_t, N>& data) {
    const size_t offset = headerSize + address - 0x8000u;
    assert(offset >= headerSize && offset + N <= headerSize + prgSize);
    std::copy(data.begin(), data.end(), rom.begin() + offset);
}

void writeFixture(const char* path, bool acknowledgeApu) {
    std::vector<uint8_t> rom(headerSize + prgSize + chrSize, 0);
    install(rom, 0xe000, std::array<uint8_t, 12>{
        0xa9, 0x00, // lda #0
        0x85, 0x00, // sta $00
        0x85, 0x01, // sta $01
        0x58,       // cli: deliberately allow the power-on frame IRQ
        0xe6, 0x00, // main: inc $00
        0x4c, 0x07, 0xe0 // jmp main
    });
    install(rom, 0xe100, std::array<uint8_t, 11>{
        0xe6, 0x01,       // inc $01: count IRQ handler entries
        0xa9, 0x00,       // lda #0
        0x8d, 0x00, 0xe0, // sta $E000: acknowledge MMC3 only
        0xad, uint8_t(acknowledgeApu ? 0x15 : 0x02), uint8_t(acknowledgeApu ? 0x40 : 0x00),
        0x40 // rti
    });
    install(rom, 0xfffa, std::array<uint8_t, 6>{0x00, 0xe1, 0x00, 0xe0, 0x00, 0xe1});
    rom[0]='N'; rom[1]='E'; rom[2]='S'; rom[3]=0x1a;
    rom[4]=2; rom[5]=1; rom[6]=0x40;
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(rom.data()), rom.size());
    assert(out.good());
}

void runFixture(bool acknowledgeApu) {
    const char* path = acknowledgeApu ? "synthetic_ack_both.nes" : "synthetic_ack_mmc3_only.nes";
    writeFixture(path, acknowledgeApu);

    auto cart = std::make_shared<Cartridge>(path);
    assert(cart && cart->imageValid() && cart->mapperId() == 4u);
    Bus bus;
    CPU6502 cpu;
    bus.cpu = &cpu;
    cpu.connect(&bus);
    bus.insertCartridge(cart);
    bus.reset(true);
    bus.apu.setAudioEnabled(false);

    for (uint32_t dot=0; dot<120000u && !bus.apu.irq; ++dot) {
        assert(!cart->irqState());
        bus.clock();
    }
    assert(bus.apu.irq && !cart->irqState());
    assert((bus.apu.cpuRead(0x4015u, true) & 0xc0u) == 0x40u);
    for (unsigned dot=0; dot<2048u; ++dot) bus.clock();

    if (acknowledgeApu) {
        assert(!bus.apu.irq && (bus.apu.cpuRead(0x4015u, true) & 0x40u) == 0u);
        assert(bus.ram[1] == 1);
    } else {
        assert(bus.apu.irq && (bus.apu.cpuRead(0x4015u, true) & 0x40u) == 0x40u);
        assert(bus.ram[1] > 1);
        // Establish both physical IRQ sources, without advancing the CPU.
        bus.cpuWrite(0xc000u, 1);
        bus.cpuWrite(0xc001u, 0);
        bus.cpuWrite(0xe001u, 0);
        for (unsigned edge=0; edge<2u; ++edge) {
            for (unsigned dot=0; dot<12u; ++dot) cart->ppuAddressBus(0x0000u);
            for (unsigned dot=0; dot<9u; ++dot) cart->ppuAddressBus(0x1000u);
        }
        assert(cart->irqState() && bus.apu.irq);
        bus.cpuWrite(0xe000u, 0);
        assert(!cart->irqState() && bus.apu.irq);
    }
    assert(std::remove(path) == 0);
}

void testProgrammedChrRegisters() {
    Mapper004 mapper(8, 32);
    std::array<uint8_t, 6> programmed {0x11,0x23,0x35,0x49,0x61,0x70};
    uint32_t address = 0;
    for (uint8_t reg=0; reg<programmed.size(); ++reg) {
        assert(mapper.cpuMapWrite(0x8000u, address, reg));
        assert(mapper.cpuMapWrite(0x8001u, address, programmed[reg]));
    }
    auto check = [&](const std::array<uint8_t,8>& pages) {
        for (unsigned page=0;page<pages.size();++page) {
            for (uint16_t offset : {0u, 1023u}) {
                const uint16_t ppuAddress = uint16_t(page * 1024u + offset);
                assert(mapper.ppuMapRead(ppuAddress,address));
                assert(address == uint32_t(pages[page])*1024u + offset);
                assert(!mapper.ppuMapWrite(ppuAddress,address,0x5a));
            }
        }
    };
    check({0x10,0x11,0x22,0x23,0x35,0x49,0x61,0x70});
    assert(mapper.cpuMapWrite(0x8000u, address, 0x80u));
    check({0x35,0x49,0x61,0x70,0x10,0x11,0x22,0x23});
    std::vector<uint8_t> state;
    mapper.saveState(state);
    mapper.reset();
    const uint8_t* cursor = state.data();
    assert(mapper.loadState(cursor, state.data()+state.size()));
    assert(cursor == state.data()+state.size());
    check({0x35,0x49,0x61,0x70,0x10,0x11,0x22,0x23});
}
}

int main() {
    runFixture(false);
    runFixture(true);
    testProgrammedChrRegisters();
    std::puts("PASS: MMC3 $E000 masks the cartridge IRQ only, $4015 acknowledges the APU line, programmed CHR banks/inversion and state restore are exact");
}
