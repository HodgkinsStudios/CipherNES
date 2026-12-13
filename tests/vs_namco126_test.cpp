#include "cartridge.h"
#include "Mappers/MapperNamco108.h"
#include <cassert>
#include <fstream>
#include <vector>
#include <cstdio>
int main(){
    std::vector<uint8_t> bytes(16+65536+65536,0);
    bytes[0]='N';bytes[1]='E';bytes[2]='S';bytes[3]=26;bytes[4]=4;bytes[5]=8;bytes[6]=0xe8;bytes[7]=0xc9;bytes[10]=5;bytes[13]=0x24;bytes[15]=4;
    {std::ofstream f("126.nes",std::ios::binary); f.write(reinterpret_cast<char*>(bytes.data()),bytes.size());}
    Cartridge c("126.nes");assert(c.imageValid()&&c.mapperId()==206&&c.isVsUniSystem()&&!c.usesVsZapper()&&c.vsPpuModel()==4);assert(c.prgRamMem().size()==2048);
    const uint8_t expected[]={0xff,0xbf,0xb7,0x97,0x97,0x17,0x57,0x4f,0x6f,0x6b,0xeb,0xa9,0xb1,0x90,0x94,0x14,0x56,0x4e,0x6f,0x6b,0xeb,0xa9,0xb1,0x90,0xd4,0x5c,0x3e,0x26,0x87,0x83,0x13,0x51};uint8_t d=0;
    assert(c.cpuRead(0x5e00,d,false,0xa5)&&d==0xa5);
    for(auto e:expected){assert(c.cpuRead(0x5e01,d,true,0)&&d==e);assert(c.cpuRead(0x5e00,d,true,0x5a)&&d==0x5a);assert(c.cpuRead(0x5e01,d,false,0)&&d==e);}
    assert(c.cpuRead(0x5e01,d,false,0x69)&&d==0x69);assert(!c.cpuRead(0x5e02,d));assert(c.cpuRead(0x5e00,d));assert(c.cpuRead(0x5e01,d)&&d==0xff);
    std::vector<uint8_t> state;c.saveState(state);assert(c.cpuRead(0x5e01,d)&&d==0xbf);const uint8_t* p=state.data();assert(c.loadState(p,p+state.size(),23)&&p==state.data()+state.size());assert(c.cpuRead(0x5e01,d)&&d==0xbf);c.resetMapper(false);assert(c.cpuRead(0x5e01,d)&&d==0xff);
    MapperNamco108 ordinary(4,8,206);assert(!ordinary.cpuReadDirect(0x5e00,d)&&!ordinary.cpuReadDirect(0x5e01,d));
    bytes[7]=0xc8;{std::ofstream f("home.nes",std::ios::binary);f.write(reinterpret_cast<char*>(bytes.data()),bytes.size());}assert(!Cartridge("home.nes").imageValid());
    puts("PASS Namco 126 documented stream, open bus, peek/reset, state, explicit metadata and negative controls");
}
