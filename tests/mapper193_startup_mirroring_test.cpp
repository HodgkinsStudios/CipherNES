#include "bus.h"
#include "cartridge.h"
#include "ppu2C02.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

static void makeRom(const char* file, bool nes2, bool vertical) {
    std::vector<uint8_t> bytes(16 + 131072 + 262144, 0);
    bytes[0]='N'; bytes[1]='E'; bytes[2]='S'; bytes[3]=0x1a;
    bytes[4]=8; bytes[5]=32; bytes[6]=0x10 | unsigned(vertical);
    bytes[7]=nes2 ? 0xc8 : 0xc0;
    for (uint8_t n=0;n<16;++n) bytes[16+8192*n]=0x40+n;
    for (unsigned n=0;n<128;++n) bytes[16+131072+2048*n]=n;
    std::ofstream f(file,std::ios::binary);
    f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());
    assert(f.good());
}

static void checkPages(PPU2C02& p, bool vertical) {
    p.ppuWrite(0x2000,0x25);
    p.ppuWrite(0x2400,0x91);
    assert(p.ppuRead(0x2000,true)==(vertical ? 0x25 : 0x91));
    assert(p.ppuRead(0x2400,true)==0x91);
    assert(p.ppuRead(0x2800,true)==(vertical ? 0x25 : p.ppuRead(0x2c00,true)));
    if (vertical) assert(p.ppuRead(0x2c00,true)==0x91);
}

int main(){
    for (unsigned type=0;type<4;++type) {
        const bool nes2=(type&2)!=0, headerV=(type&1)!=0, coldV=nes2&&headerV;
        makeRom("fixture.nes",nes2,headerV);
        auto c=std::make_shared<Cartridge>("fixture.nes");
        assert(c->imageValid() && c->mapperId()==193);
        PPU2C02 p; p.connectCartridge(c); p.reset();
        auto mode=[&](bool v) {
            assert(c->mirroring()==(v ? Cartridge::Mirror::VERTICAL : Cartridge::Mirror::HORIZONTAL));
            checkPages(p,v);
        };
        mode(coldV);
        uint8_t data=0;
        assert(c->cpuRead(0xe000,data) && data==0x4f);
        assert(c->cpuWrite(0x6003,4)); assert(c->cpuRead(0x8000,data) && data==0x44);
        assert(c->cpuWrite(0x6000,16)); assert(c->ppuRead(0x0000,data) && data==8);
        assert(c->ppuRead(0x0800,data) && data==9);
        assert(c->cpuWrite(0x6ff4,0xa3)); mode(false);
        assert(c->cpuWrite(0x7ffc,0x42)); mode(true);
        assert(c->cpuWrite(0x6005,0xff)); mode(true);

        std::vector<uint8_t> state;
        c->saveState(state);
        assert(c->cpuWrite(0x6004,1)); mode(false);
        const uint8_t* start=state.data();
        assert(c->loadState(start,start+state.size()) && start==state.data()+state.size());
        mode(true);
        c->resetMapper(false); mode(coldV);
        assert(c->cpuWrite(0x6004,coldV ? 1 : 0)); mode(!coldV);
        c->resetMapper(true); mode(coldV);
    }
    std::puts("PASS: mapper 193 NES 2.0 startup arrangement, legacy H, both latch states and aliasing, bank/data controls and state");
}
