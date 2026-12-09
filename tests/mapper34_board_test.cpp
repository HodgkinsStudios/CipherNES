// Mapper 34: explicit NINA/BNROM board selection and optional RAM population.
#include "cartridge.h"
#include "Mappers/Mapper034.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
int main(){
    for(unsigned sub:{1u,2u}) for(unsigned shift:{0u,2u,5u,7u}) {
        const bool nina=sub==1;
        std::vector<uint8_t> r(16+4*16384+(nina?16384:0),0);
        r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=4;r[5]=nina?2:0;
        r[6]=0x20;r[7]=0x28;r[8]=uint8_t(sub<<4);r[10]=uint8_t(shift);r[11]=nina?0:7;
        r[16]=0xff;r[16+32768]=0x42;
        if(nina)for(unsigned b=0;b<4;b++)r[16+65536+b*4096]=uint8_t(0x80+b);
        {std::ofstream f("m34.nes",std::ios::binary);f.write((const char*)r.data(),r.size());}
        Cartridge c("m34.nes");assert(c.imageValid());
        unsigned n=shift?64u<<shift:0;uint8_t d=0;
        assert(c.prgRamMem().size()==n);
        assert(c.cpuWrite(0x6037,0x93)==bool(n));
        if(n){assert(c.cpuRead(0x6037,d)&&d==0x93);if(n<8192)assert(c.cpuRead(uint16_t(0x6037+n),d)&&d==0x93);}
        else assert(!c.cpuRead(0x6037,d));
        assert(c.cpuWrite(0x7ffd,0xa1)==(nina||n));
        if(n)assert(c.cpuRead(0x7ffd,d)&&d==0xa1);
        if(nina){assert(c.cpuRead(0x8000,d)&&d==0x42);assert(c.cpuWrite(0x7ffe,2)&&c.cpuWrite(0x7fff,3));assert(c.ppuRead(0,d)&&d==0x82);assert(c.ppuRead(0x1000,d)&&d==0x83);}
        else{assert(c.cpuRead(0x8000,d)&&d==0xff);assert(c.cpuWrite(0x8000,1));assert(c.cpuRead(0x8000,d)&&d==0x42);}
        std::vector<uint8_t> state;c.saveState(state);const uint8_t*p=state.data();assert(c.loadState(p,p+state.size(),22)&&p==state.data()+state.size());assert(c.prgRamMem().size()==n);
    }
    // Oversize BNROM is documented as an extension of the original two-bit
    // board. Exercise every latch value, both CPU windows, and state restore.
    for(unsigned count:{8u,16u,32u,64u,512u}) {
        Mapper034 m(count,0,2,0); uint32_t a=0;
        assert(m.capabilities() & MAPPER_CAP_BUS_CONFLICT);
        for(unsigned v=0;v<256;v++) {
            assert(m.cpuMapWrite(0xffff,a,uint8_t(v)));
            const unsigned expected=(count>8?v:v&3u)%(count/2);
            assert(m.cpuMapRead(0x8000,a)&&a==expected*32768u);
            assert(m.cpuMapRead(0xffff,a)&&a==expected*32768u+32767u);
        }
        std::vector<uint8_t> state;m.saveState(state);Mapper034 restored(count,0,2,0);const uint8_t*p=state.data();
        assert(restored.loadState(p,p+state.size())&&p==state.data()+state.size());
        assert(restored.cpuMapRead(0xffff,a)&&a==count/2*32768u-1u);
    }
    std::remove("m34.nes");std::puts("PASS mapper 34: explicit NINA/BNROM RAM population, mirrors, register overlay, bank decode, 1280 oversize latch checks, state roundtrip");
}
