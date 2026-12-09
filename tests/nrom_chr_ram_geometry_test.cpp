// ROM-free verification of NES 2.0 NROM fixed CHR wiring.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void image(unsigned shift, bool nes2=true, bool rom=false) {
    std::vector<uint8_t> b(16+16384+(rom?8192:0),0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=1;b[5]=rom?1:0;b[7]=nes2?8:0;b[11]=uint8_t(shift);
    if(rom)b.back()=0x77;
    std::ofstream f("nrom_chr_fixture.nes",std::ios::binary);f.write((const char*)b.data(),b.size());
}
int main(){
    for(unsigned shift=0;shift<=7;shift++){
        image(shift);Cartridge c("nrom_chr_fixture.nes");assert(c.imageValid());
        const unsigned size=shift?64u<<shift:0u;assert(c.chrMem().size()==size);
        uint8_t d=0;assert(c.ppuRead(0x137,d)&&d==(size?0:0x37));
        assert(c.ppuWrite(0x137,0x9a)==bool(size));
        if(size){for(unsigned a=0x137%size;a<8192;a+=size)assert(c.ppuRead(uint16_t(a),d)&&d==0x9a);}
        else assert(c.ppuRead(0x137,d)&&d==0x37);
        std::vector<uint8_t> state;c.saveState(state);const uint8_t* p=state.data();assert(c.loadState(p,p+state.size(),22)&&p==state.data()+state.size());
        assert(c.chrMem().size()==size&&c.ppuRead(0x137,d)&&d==(size?0x9a:0x37));
        // Simulate the previous 8 KiB allocation by loading a legacy state.
        image(0,false);Cartridge legacy("nrom_chr_fixture.nes");assert(legacy.imageValid());
        assert(legacy.ppuWrite(0x137%(size?size:8192),0x51));
        state.clear();legacy.saveState(state);p=state.data();assert(c.loadState(p,p+state.size(),22)&&p==state.data()+state.size());
        assert(c.chrMem().size()==size&&c.ppuRead(0x137,d)&&d==(size?0x51:0x37));
    }
    image(8);assert(!Cartridge("nrom_chr_fixture.nes").imageValid());
    image(0,false);Cartridge legacy("nrom_chr_fixture.nes");assert(legacy.imageValid()&&legacy.chrMem().size()==8192);
    image(0,true,true);Cartridge rom("nrom_chr_fixture.nes");uint8_t d=0;assert(rom.imageValid()&&rom.ppuRead(0x1fff,d)&&d==0x77&&!rom.ppuWrite(0x1fff,0));
    std::remove("nrom_chr_fixture.nes");std::puts("PASS NROM NES2 CHR RAM: eight geometries, mirrors, open bus, legacy states, iNES and CHR ROM");
}
