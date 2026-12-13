// Magic Card 2M uses independent 8 KiB slots and an overlapping latch.
#include "cartridge.h"
#include "ciphernes_core.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(unsigned mapper,bool legacy){
    std::vector<uint8_t> b(16+32*8192+4*8192,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=16;b[5]=4;b[6]=uint8_t(mapper<<4|1);b[7]=legacy?0:8;b[8]=mapper==6&&!legacy?0x10:0;
    for(unsigned i=0;i<32;++i)std::fill_n(b.begin()+16+i*8192,8192,uint8_t(i));
    for(unsigned i=0;i<4;++i)std::fill_n(b.begin()+16+32*8192+i*8192,8192,uint8_t(0xa0+i));
    std::ofstream f("two.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
static uint8_t rd(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.cpuRead(a,d));return d;}
static uint8_t chr(Cartridge& c){uint8_t d=0;assert(c.ppuRead(0,d));return d;}
int main(){
    for(unsigned mapper:{6u,8u}) for(bool legacy:{false,true}) {
        fixture(mapper,legacy);Cartridge c("two.nes");assert(c.imageValid());c.resetMapper(true);
        assert(c.cpuWrite(0x42ff,0x20)); // mode 1, protected
        for(unsigned i=0;i<4;++i)assert(c.cpuWrite(uint16_t(0x8000+i*8192),uint8_t((10+i)*4+i)));
        // While disabled, the same writes update the ordinary latch.
        assert(rd(c,0x8000)==26&&rd(c,0xc000)==14&&chr(c)==0xa3);
        assert(c.cpuWrite(0x43fe,2));
        for(unsigned i=0;i<4;++i)assert(rd(c,uint16_t(0x8000+i*8192))==10+i);
        assert(chr(c)==0xa2);
        assert(c.cpuWrite(0xa123,0x7d)&&rd(c,0xa000)==31&&chr(c)==0xa1);
        // CHR protection remains tied to the 1M latch mode.
        assert(c.cpuWrite(0x42ff,0x80)&&!c.ppuWrite(0,0x42));
        assert(c.cpuWrite(0x42fd,0x20)&&c.cpuWrite(0xa123,0xbe)&&rd(c,0xa123)==0xbe);
        assert(c.cpuWrite(0x42ff,0x20)&&rd(c,0xa000)==31&&rd(c,0xa123)==0xbe);
        std::vector<uint8_t> state;c.saveState(state);c.resetMapper(true);const uint8_t*p=state.data();assert(c.loadState(p,p+state.size())&&p==state.data()+state.size());
        assert(rd(c,0xa123)==0xbe&&chr(c)==0xa1);
        assert(c.cpuWrite(0x43ff,3)&&rd(c,0x8000)==30&&rd(c,0xc000)==14&&chr(c)==0xa3);
        assert(c.cpuWrite(0x43fe,1)&&rd(c,0xa000)==31);
        assert(c.cpuWrite(0x43fd,0)&&rd(c,0xc000)==14);
        assert(!c.cpuWrite(0x43fc,0)); // no fabricated 4M mode on 1M/2M card
        // v24 omitted the inactive bank shadows: deterministic migration.
        c.resetMapper(true);state.clear();c.saveState(state);state.resize(state.size()-5);p=state.data();assert(c.loadState(p,p+state.size(),24)&&p==state.data()+state.size());
        const auto lo=rd(c,0x8000),hi=rd(c,0xc000);assert(c.cpuWrite(0x43fe,0)&&rd(c,0x8000)==lo&&rd(c,0xc000)==hi);
    }
    std::remove("two.nes");puts("PASS Magic Card 2M four bank shadows, enable/disable, CHR latch, write protection, DRAM, state and v24 migration");
}
