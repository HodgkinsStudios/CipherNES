// Synthetic cartridge fixtures; no external ROMs or filenames identify wiring.
#include "cartridge.h"
#include "Mappers/Mapper078.h"
#include "ppu2C02.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>

using M = Cartridge::Mirror;
static constexpr std::array<uint16_t,4> nt{0x2023,0x2423,0x2823,0x2C23};

static void fixture(const char* name, bool nes2, uint8_t sub) {
    constexpr size_t chr = 16u + 8u * 0x4000u;
    std::vector<uint8_t> r(chr + 16u * 0x2000u,0xFF);
    const uint8_t hdr[16] = {'N','E','S',0x1A,8,16,0xE8,
        uint8_t(nes2 ? 0x48 : 0x40), uint8_t(sub<<4),0,0,0,0,0,0,0};
    std::copy(hdr,hdr+16,r.begin());
    for (unsigned p=0; p<8; ++p) {
        const size_t start = 16u + p * 0x4000u;
        r[start+0x200] = uint8_t(0x80+p);
        r[start+0x242] = p == 5 ? 0x4A : 0x27;
    }
    for (unsigned n=0; n<256; ++n) r[16u + 7u * 0x4000u + 0x100u + n] = uint8_t(n);
    for (unsigned c=0; c<16; ++c) {
        const size_t start = chr + c * 0x2000u;
        r[start] = uint8_t(0x40+c);
        r[start+0x1FFF] = uint8_t(0x50+c);
    }
    std::ofstream f(name,std::ios::binary);
    assert(f.write(reinterpret_cast<const char*>(r.data()),r.size()));
}

static uint8_t cpu(Cartridge& c, uint16_t addr) { uint8_t d=0; assert(c.cpuRead(addr,d)); return d; }
static uint8_t ppu(Cartridge& c, uint16_t addr) { uint8_t d=0; assert(c.ppuRead(addr,d)); return d; }

int main() {
    unsigned latchCases = 0;
    for (const uint8_t sub : {1,3}) {
        const char* filename = "mapper078_fixture.nes";
        fixture(filename,true,sub);
        auto c = std::make_shared<Cartridge>(filename);
        assert(c->imageValid() && c->mapperId()==78u && c->hasDynamicMirroring());
        auto mirror = [=](unsigned data) {
            return sub == 1u ? ((data & 8u) ? M::ONE_SCREEN_HI : M::ONE_SCREEN_LO)
                             : ((data & 8u) ? M::VERTICAL : M::HORIZONTAL);
        };
        assert(c->mirroring()==mirror(0));
        assert(!c->cpuWrite(0x7FFF,0xFF));
        for (unsigned data=0; data<256; ++data) {
            for (const unsigned bus : {0x00u,0x55u,0xAAu,0xFFu}) {
                const unsigned d = data & bus;
                // Fixed-window ROM value collides with the CPU regardless of prior bank.
                assert(c->cpuWrite(uint16_t(0xC100u+bus),uint8_t(data)));
                assert(cpu(*c,0x8200)==0x80u+(d&7u) && cpu(*c,0xC200)==0x87);
                assert(ppu(*c,0x0000)==0x40u+(d>>4) && ppu(*c,0x1FFF)==0x50u+(d>>4));
                assert(c->mirroring()==mirror(d));
                ++latchCases;
            }
        }
        assert(c->cpuWrite(0xC1FF,5));
        assert(c->cpuWrite(0x8242,0xFF)); // Conflict uses PRG byte in old bank 5, not target bank.
        assert(cpu(*c,0x8200)==0x82 && ppu(*c,0x0000)==0x44 && c->mirroring()==mirror(8));
        assert(!c->ppuWrite(0,0x11) && ppu(*c,0)==0x44);
        std::vector<uint8_t> state;
        c->saveState(state);
        assert(c->cpuWrite(0xC1FF,0x10));
        const uint8_t* p=state.data(); assert(c->loadState(p,p+state.size()));
        assert(p==state.data()+state.size() && c->mirroring()==mirror(8) && ppu(*c,0)==0x44 && cpu(*c,0x8200)==0x82);
        c->resetMapper(true); assert(c->mirroring()==mirror(0) && ppu(*c,0)==0x40 && cpu(*c,0x8200)==0x80);
        PPU2C02 picture;
        picture.connectCartridge(c);
        // Exercise actual CIRAM aliases on the PPU bus, not just the enum.
        picture.ppuWrite(nt[0],0x11);
        if (sub==1) {
            for (auto addr:nt) assert(picture.ppuRead(addr)==0x11);
            assert(c->cpuWrite(0xC1FF,8));
            picture.ppuWrite(nt[1],0x22);
            for (auto addr:nt) assert(picture.ppuRead(addr)==0x22);
            assert(c->cpuWrite(0xC1FF,0));
            for (auto addr:nt) assert(picture.ppuRead(addr)==0x11);
        } else {
            picture.ppuWrite(nt[2],0x22);
            assert(picture.ppuRead(nt[1])==0x11 && picture.ppuRead(nt[3])==0x22);
            assert(c->cpuWrite(0xC1FF,8));
            assert(picture.ppuRead(nt[2])==0x11 && picture.ppuRead(nt[1])==0x22);
        }
    }
    for (const bool nes2 : {false,true}) {
        fixture("mapper078_ambiguous.nes",nes2,0);
        Cartridge c("mapper078_ambiguous.nes");
        assert(c.imageValid() && c.mirroring()==M::FOUR_SCREEN);
        assert(c.cpuWrite(0xC100,0x5D)); // Visible PRG byte is zero, legacy writes remain unmasked.
        assert(cpu(c,0x8200)==0x85 && ppu(c,0)==0x45 && c.mirroring()==M::VERTICAL);
    }
    // Interpret the numeric bit of a CP164 three-byte state through immutable wiring.
    Mapper078 direct(8,16,Mapper078::Wiring::SingleScreen);
    const uint8_t old[]{2,4,1};
    const uint8_t* p=old;
    assert(direct.loadState(p,p+3) && p==old+3 && direct.mirroringOverride()==4);
    std::vector<uint8_t> bytes;
    direct.saveState(bytes);
    assert(std::equal(bytes.begin(),bytes.end(),old,old+3));
    const uint8_t corrupt[]{0,0,6};
    p=corrupt;
    assert(!direct.loadState(p,p+3) && p==corrupt && direct.mirroringOverride()==4);
    std::remove("mapper078_fixture.nes");
    std::remove("mapper078_ambiguous.nes");
    std::printf("PASS %u mapper-78 electrical cases, old-bank AND, CIRAM aliases, reset and compatible latch serialization\n",latchCases);
}
