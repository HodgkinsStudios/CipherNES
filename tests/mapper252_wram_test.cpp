#include "cartridge.h"
#include <cassert>
#include <cstdint>
#include <fstream>
#include <vector>

static void makeRom(const char* path, uint8_t flags7, uint8_t workRamShift, bool battery=false) {
    std::vector<uint8_t> image(16 + 32768 + 8192, 0);
    image[0]='N'; image[1]='E'; image[2]='S'; image[3]=0x1a;
    image[4]=2; image[5]=1; image[6]=battery ? 0xc2 : 0xc0; image[7]=flags7;
    image[10]=workRamShift;
    for(unsigned i=0;i<4u;i++) image[16+8192*i]=static_cast<uint8_t>(0x40+i);
    std::ofstream output(path,std::ios::binary);
    output.write(reinterpret_cast<const char*>(image.data()),image.size());
    assert(output.good());
}
static uint8_t read(Cartridge& c, uint16_t a) {
    uint8_t data=0xee;
    assert(c.cpuRead(a,data));
    return data;
}
int main(){
    makeRom("legacy.nes",0xf0,0);
    Cartridge legacy("legacy.nes");
    assert(legacy.imageValid()&&legacy.prgRamMem().size()==0x2000);
    uint8_t junk=0;
    assert(!legacy.cpuRead(0x5fff,junk) && !legacy.cpuWrite(0x5fff,0x65));
    for(auto a:{0x6000u,0x6800u,0x7000u,0x7fffu}){
        const uint8_t expected=static_cast<uint8_t>((a>>8)^a);
        assert(legacy.cpuWrite(a,expected));
        assert(read(legacy,a)==expected);
    }
    // Accessible independently from fixed ROM and switchable banks.
    assert(read(legacy,0x8000)==0x40 && read(legacy,0xe000)==0x43);
    assert(legacy.cpuWrite(0x8fff,1) && read(legacy,0x8000)==0x41);
    assert(read(legacy,0x6000)==0x60 && read(legacy,0x7fff)==0x80);
    std::vector<uint8_t> state; legacy.saveState(state);
    assert(legacy.cpuWrite(0x7fff,0x1a));
    const uint8_t* p=state.data();
    assert(legacy.loadState(p,p+state.size()) && p==state.data()+state.size());
    assert(read(legacy,0x7fff)==0x80);
    legacy.resetMapper(false);
    assert(read(legacy,0x6000)==0x60 && read(legacy,0x7fff)==0x80);

    makeRom("explicit_2k.nes",0xf8,5);
    Cartridge small("explicit_2k.nes");
    assert(small.imageValid());
    assert(small.cpuWrite(0x61ff,0x59));
    assert(read(small,0x69ff)==0x59 && read(small,0x71ff)==0x59 && read(small,0x79ff)==0x59);
    makeRom("explicit_absent.nes",0xf8,0);
    Cartridge absent("explicit_absent.nes");
    assert(absent.imageValid());
    assert(!absent.cpuRead(0x6000,junk) && !absent.cpuWrite(0x7000,0xfa));

    makeRom("battery.nes",0xf0,0,true);
    {
        Cartridge saved("battery.nes");
        assert(saved.imageValid() && saved.cpuWrite(0x7f9a,0xcb));
        saved.flushSave();
    }
    Cartridge reopened("battery.nes");
    assert(reopened.imageValid() && read(reopened,0x7f9a)==0xcb);
}
