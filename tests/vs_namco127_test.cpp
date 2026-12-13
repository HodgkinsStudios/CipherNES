#include "cartridge.h"
#include "Mappers/MapperNamco108.h"
#include <cassert>
#include <fstream>
#include <vector>
#include <cstdio>
int main(){
    std::vector<uint8_t> b(16+65536+32768,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=4;b[5]=4;b[6]=0xe0;b[7]=0xc9;b[10]=5;b[13]=0x12;
    auto write=[&](const char* n){std::ofstream f(n,std::ios::binary);f.write(reinterpret_cast<char*>(b.data()),b.size());};
    write("127.nes");Cartridge c("127.nes");assert(c.imageValid()&&c.mapperId()==206&&c.isVsUniSystem()&&!c.usesVsZapper()&&c.vsPpuModel()==2&&c.prgRamMem().size()==2048);
    uint8_t d=0;assert(c.cpuRead(0x5e00,d,false,0x35)&&d==0x35);
    for(unsigned i=0;i<10;i++){
        uint8_t expected=i==4?0xb4:i==9?0x6f:0x59;
        assert(c.cpuRead(0x5e01,d,true,0x59)&&d==expected);
        assert(c.cpuRead(0x5e00,d,true,0x31)&&d==0x31);
        assert(c.cpuRead(0x5e01,d,false,0x59)&&d==expected);
    }
    assert(c.cpuRead(0x5e01,d,false,0xab)&&d==0xab);assert(!c.cpuRead(0x5e02,d));
    c.cpuRead(0x5e00,d);for(int i=0;i<4;i++)c.cpuRead(0x5e01,d);
    std::vector<uint8_t> st;c.saveState(st);assert(c.cpuRead(0x5e01,d)&&d==0xb4);
    const uint8_t* p=st.data();assert(c.loadState(p,p+st.size(),23)&&p==st.data()+st.size());assert(c.cpuRead(0x5e01,d)&&d==0xb4);
    c.resetMapper(false);assert(c.cpuRead(0x5e01,d,false,0xc2)&&d==0xc2);
    MapperNamco108 ordinary(4,4,206);assert(!ordinary.cpuReadDirect(0x5e00,d)&&!ordinary.cpuReadDirect(0x5e01,d));
    // A11 aliases the same reset and response register, not a second stream.
    assert(c.cpuRead(0x5600,d,false,0x22)&&d==0x22);
    for(unsigned i=0;i<10;++i){
        const uint16_t addr=(i&1)?0x5e01:0x5601;
        const uint8_t expected=i==4?0xb4:i==9?0x6f:0xa3;
        assert(c.cpuRead(0x5601,d,true,0xa3)&&d==expected);
        assert(c.cpuRead(0x5600,d,true,0x42)&&d==0x42);
        assert(c.cpuRead(addr,d,false,0xa3)&&d==expected);
    }
    assert(c.cpuRead(0x5601,d,false,0xa3)&&d==0xa3);
    assert(!c.cpuRead(0x5602,d)&&!c.cpuRead(0x5e02,d));
    assert(c.cpuRead(0x5e00,d));for(int i=0;i<4;++i)assert(c.cpuRead(0x5601,d));
    st.clear();c.saveState(st);assert(c.cpuRead(0x5601,d)&&d==0xb4);
    p=st.data();assert(c.loadState(p,p+st.size(),23)&&p==st.data()+st.size());assert(c.cpuRead(0x5e01,d)&&d==0xb4);
    MapperNamco108 n126(4,4,206,126);assert(!n126.cpuReadDirect(0x5600,d)&&!n126.cpuReadDirect(0x5601,d));
    MapperNamco108 xevious(4,4,206,MapperNamco108::XeviousProtection);assert(!xevious.cpuReadDirect(0x5600,d)&&!xevious.cpuReadDirect(0x5601,d));
    assert(!ordinary.cpuReadDirect(0x5600,d)&&!ordinary.cpuReadDirect(0x5601,d));
    b[7]=0xc8;write("home.nes");assert(!Cartridge("home.nes").imageValid());
    b[7]=0xc9;b[13]=0x22;write("wrong_type.nes");assert(!Cartridge("wrong_type.nes").imageValid());
    puts("PASS Namco 127 two documented positions, unknown open bus, shared A11 aliases, peek/reset, state, explicit metadata and negative controls");
}
