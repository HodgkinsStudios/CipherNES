// Synthetic, ROM-free T9552 canonical bank order tests.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static unsigned perm(unsigned bank,const unsigned* column,unsigned count,unsigned base){
    unsigned result=bank&~(((1u<<count)-1)<<base);
    for(unsigned row=0;row<count;++row) if(bank&(1u<<(column[row]+base))) result|=1u<<(row+base);
    return result;
}
int main(){
    // Rows are the physical pin positions in canonical pattern 2 order;
    // values give the source bit in each alternate pattern.
    const unsigned p[4][4]={{2,3,1,0},{3,2,0,1},{0,1,2,3},{1,0,3,2}};
    const unsigned c[8][6]={{3,0,4,5,2,1},{2,3,1,0,5,4},{0,1,2,3,4,5},{4,2,0,1,5,3},{3,1,5,4,0,2},{2,0,3,4,5,1},{1,4,2,3,0,5},{0,3,4,5,1,2}};
    for(unsigned banks:{8u,16u}){
        std::vector<uint8_t> rom(16+banks*16384+262144,0);
        rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=banks;rom[5]=32;rom[6]=0x40;rom[7]=8;rom[8]=0x50;
        for(unsigned i=0;i<banks*2;++i)rom[16+i*8192]=i;
        for(unsigned i=0;i<256;++i)rom[16+banks*16384+i*1024]=i;
        {std::ofstream f("t9552.nes",std::ios::binary);f.write((const char*)rom.data(),rom.size());}
        Cartridge cart("t9552.nes");assert(cart.imageValid());uint8_t d=0;
        auto wr=[&](unsigned a,unsigned v){assert(cart.cpuWrite(a,v));};
        auto read=[&](unsigned a){assert(cart.cpuRead(a,d));return unsigned(d);};
        auto chr=[&](unsigned a){assert(cart.ppuRead(a,d));return unsigned(d);};
        wr(0x8000,6);wr(0x8001,2);assert(read(0x8000)==16%(banks*2)); // power-on pattern zero
        for(unsigned mode=0;mode<8;++mode){
            wr(0x5abc,mode|0xf8); // low 3 bits, full 5xxx mirror
            for(unsigned bank=0;bank<64;++bank){
                wr(0x8000,6);wr(0x8001,bank);assert(read(0x8000)==perm(bank,p[mode&3],4,1)%(banks*2));
                wr(0x8000,0x46);assert(read(0xc000)==perm(bank,p[mode&3],4,1)%(banks*2));
                assert(read(0x8000)==62%(banks*2)&&read(0xe000)==63%(banks*2));
            }
            for(unsigned bank=0;bank<256;++bank){
                wr(0x8000,2);wr(0x8001,bank);assert(chr(0x1000)==perm(bank,c[mode],6,2));
                wr(0x8000,0x82);assert(chr(0)==perm(bank,c[mode],6,2));
            }
        }
        // Older state bytes contained only PRG mode 0/1 and represented
        // canonical (unscrambled) bank order. Construct that exact state
        // layout via an ordinary MMC3 cartridge with identical geometry.
        rom[8]=0; {std::ofstream f("t9552_legacy.nes",std::ios::binary);f.write((const char*)rom.data(),rom.size());}
        Cartridge legacy("t9552_legacy.nes");assert(legacy.imageValid());
        assert(legacy.cpuWrite(0x8000,6)&&legacy.cpuWrite(0x8001,2));
        std::vector<uint8_t> old;legacy.saveState(old);const uint8_t* oldptr=old.data();
        assert(cart.loadState(oldptr,oldptr+old.size(),22)&&oldptr==old.data()+old.size());
        assert(read(0x8000)==2);std::remove("t9552_legacy.nes");
        wr(0x5000,7);wr(0x8000,6);wr(0x8001,8);auto before=read(0x8000);
        std::vector<uint8_t> state;cart.saveState(state);wr(0x5000,2);const uint8_t* ptr=state.data();assert(cart.loadState(ptr,ptr+state.size(),22));assert(read(0x8000)==before);
        cart.resetMapper(false);wr(0x8000,6);wr(0x8001,8);assert(read(0x8000)==before);
        cart.resetMapper(true);wr(0x8000,6);wr(0x8001,2);assert(read(0x8000)==16%(banks*2));
    }
    std::remove("t9552.nes");puts("PASS T9552: 8 patterns, 2 PRG geometries, PRG and CHR inversion, mirrors, power/soft reset, state roundtrip");
}
