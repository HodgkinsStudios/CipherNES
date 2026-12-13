#include "cartridge.h"
#include "Mappers/MapperNamco108.h"
#include <cassert>
#include <fstream>
#include <vector>
#include <cstdio>
int main(){
    std::vector<uint8_t> b(16+131072+32768,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=8;b[5]=4;b[6]=0xe0;b[7]=0xc9;b[10]=5;b[13]=0x32;
    auto write=[&](const char* n){std::ofstream f(n,std::ios::binary);f.write(reinterpret_cast<char*>(b.data()),b.size());};
    write("x.nes");Cartridge c("x.nes");assert(c.imageValid()&&c.mapperId()==206&&c.isVsUniSystem()&&!c.usesVsZapper()&&c.vsPpuModel()==2&&c.prgRamMem().size()==2048);
    uint8_t d=0;
    auto read=[&](uint16_t a,uint8_t expected,bool peek=false){assert(c.cpuRead(a,d,peek,0x59)&&d==expected);};
    read(0x5678,0); read(0x54ff,5,true); read(0x5678,0);
    read(0x54ff,5);read(0x5678,1);read(0x578f,0x89);read(0x5567,0x37);
    std::vector<uint8_t> state;c.saveState(state);
    read(0x54ff,5);read(0x5678,0);read(0x578f,0xd1);read(0x5567,0x3e);
    const uint8_t* p=state.data();assert(c.loadState(p,p+state.size(),23)&&p==state.data()+state.size());read(0x5678,1);read(0x54ff,5);read(0x5678,0);
    assert(!c.cpuRead(0x54fe,d));assert(!c.cpuRead(0x5e01,d));
    c.cpuWrite(0x6000,0x55);read(0x6800,0x55);read(0x54ff,5);c.resetMapper(false);read(0x5678,0);
    MapperNamco108 ordinary(8,4,206);assert(!ordinary.cpuReadDirect(0x54ff,d)&&!ordinary.cpuReadDirect(0x5678,d));
    b[7]=0xc8;write("home.nes");assert(!Cartridge("home.nes").imageValid());
    b[7]=0xc9;b[13]=0x22;write("wrong_type.nes");assert(!Cartridge("wrong_type.nes").imageValid());
    b[13]=0x32;b[10]=0;write("wrong_ram.nes");assert(!Cartridge("wrong_ram.nes").imageValid());
    puts("PASS Xevious scoped two-phase device, peek, reset, state, motherboard RAM, metadata and negative controls");
}
