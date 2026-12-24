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
    // A BNROM variant can expose WRAM and electrically avoid contention on PRG writes.
    Mapper034 board(64,0,2,8192u,false,false);
    assert((board.capabilities()&MAPPER_CAP_BUS_CONFLICT)==0);
    uint32_t boardAddr=0;
    assert(board.cpuMapWrite(0x6037,boardAddr,0x93)&&boardAddr==(Mapper::PRG_RAM_FLAG|0x37u));
    assert(board.cpuMapRead(0x6037,boardAddr)&&boardAddr==(Mapper::PRG_RAM_FLAG|0x37u));
    assert(board.cpuMapWrite(0x8000,boardAddr,0x1d));
    assert(board.cpuMapRead(0xffff,boardAddr)&&boardAddr==30u*32768u-1u);
    std::vector<uint8_t> plainBusState;board.saveState(plainBusState);
    Mapper034 loadedBoard(64,0,2,8192u,false,false);
    const uint8_t* restorePtr=plainBusState.data();
    assert(loadedBoard.loadState(restorePtr,restorePtr+plainBusState.size())&&restorePtr==plainBusState.data()+plainBusState.size());
    assert(loadedBoard.cpuMapRead(0xffff,boardAddr)&&boardAddr==30u*32768u-1u);
    // Requiring an exact catalogued board prevents a matching header/size
    // on an unrelated image from enabling its electrical profile.
    std::vector<uint8_t> unknown1MiB(16+(1u<<20),0);
    unknown1MiB[0]='N';unknown1MiB[1]='E';unknown1MiB[2]='S';unknown1MiB[3]=26;
    unknown1MiB[4]=64;unknown1MiB[6]=0x22;unknown1MiB[7]=0x20;
    unknown1MiB[16+32768]=0x8a;
    {std::ofstream plain("anonymous-m34.nes",std::ios::binary);
     plain.write((const char*)unknown1MiB.data(),unknown1MiB.size());}
    Cartridge unrelated("anonymous-m34.nes");
    std::remove("anonymous-m34.nes");
    assert(unrelated.imageValid());
    uint8_t erased=0xff;
    assert(!unrelated.cpuWrite(0x6000,0x9f)&&!unrelated.cpuRead(0x6000,erased));
    assert(unrelated.cpuWrite(0x8000,1)&&unrelated.cpuRead(0x8000,erased)&&erased==0);

    // The software-conversion mode must not alter real NINA register decoding.
    Mapper034 physical(8,4,1,8192), historical(8,4,1,8192,true);
    for(unsigned v=0;v<256;++v){
        uint32_t a=0;
        assert(!physical.cpuMapWrite(0x8000,a,uint8_t(v)));
        assert(physical.cpuMapRead(0x8000,a)&&a==0);
        assert(historical.cpuMapWrite(0x8000,a,uint8_t(v)));
        assert(historical.cpuMapRead(0x8000,a)&&a==(v&3u)*32768u);
        assert(historical.cpuMapWrite(0x7ffe,a,uint8_t(v))&&a==(Mapper::PRG_RAM_FLAG|0x1ffeu));
        assert(historical.cpuMapWrite(0x7fff,a,uint8_t(v+1))&&a==(Mapper::PRG_RAM_FLAG|0x1fffu));
        assert(historical.ppuMapRead(0,a)&&a==(v%8)*4096u);
        assert(historical.ppuMapRead(0x1000,a)&&a==((v+1)%8)*4096u);
        assert(!(historical.capabilities()&MAPPER_CAP_BUS_CONFLICT));
    }
    std::vector<uint8_t> hybridState;historical.saveState(hybridState);
    Mapper034 restored(8,4,1,8192,true);const uint8_t* hs=hybridState.data();
    assert(restored.loadState(hs,hs+hybridState.size())&&hs==hybridState.data()+hybridState.size());
    uint32_t a=0;assert(restored.cpuMapRead(0x8000,a)&&a==3*32768u);
    // Unprofiled trainer images, including explicit NES2, retain normal NINA.
    for(bool nes2:{false,true}) {
        std::vector<uint8_t> r(16+512+8*16384+4*8192,0);
        r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=8;r[5]=4;r[6]=0x24;r[7]=nes2?0x28:0x20;r[8]=nes2?0x10:0;r[10]=nes2?7:0;
        for(unsigned b=0;b<4;b++)r[528+b*32768]=uint8_t(b);
        {std::ofstream f("m34.nes",std::ios::binary);f.write((const char*)r.data(),r.size());}
        Cartridge c("m34.nes");assert(c.imageValid());uint8_t d=0;
        assert(!c.cpuWrite(0x8000,3));assert(c.cpuRead(0x8000,d)&&d==0);
    }
    std::remove("m34.nes");std::puts("PASS mapper 34: explicit NINA/BNROM RAM population, mirrors, register overlay, bank decode, 1280 oversize latch checks, state roundtrip");
}
