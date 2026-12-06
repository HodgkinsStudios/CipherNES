// CP035: verify the actual PPU/cartridge path, not merely mirroringOverride().
#include "cartridge.h"
#include "ppu2C02.h"
#include "Mappers/MapperCommonBoards.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

static unsigned long long checks=0;
static void check(bool b) { ++checks; assert(b); }
static void exercise(unsigned mapper) {
    constexpr unsigned prg=4*32768, chr=16*8192;
    std::vector<uint8_t> rom(16+prg+chr,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;
    rom[4]=8;rom[5]=16;rom[6]=uint8_t((mapper&15)<<4);rom[7]=uint8_t((mapper&240)|8);
    for(unsigned i=0;i<prg;++i)rom[16+i]=uint8_t(i/32768);
    for(unsigned i=0;i<chr;++i)rom[16+prg+i]=uint8_t(i/8192);
    const char* file="sachen_bus_matrix_fixture.nes";
    {std::ofstream f(file,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    auto c=std::make_shared<Cartridge>(file);check(c->imageValid()&&c->mapperId()==mapper);
    PPU2C02 ppu;ppu.connectCartridge(c);
    auto write=[&](unsigned r,unsigned d){check(c->cpuWrite(0x5100,uint8_t(r)));check(c->cpuWrite(0x5101,uint8_t(d)));};
    // Every 3-bit register value, including ignored bits, with the exact
    // published board equations. Check every 1 KiB slot in each 8 KiB bank.
    for(unsigned r2=0;r2<8;++r2)for(unsigned r4=0;r4<8;++r4)for(unsigned r6=0;r6<8;++r6){
        write(2,r2);write(4,r4);write(6,r6);
        unsigned expected=mapper==150?((r4&1)*4+(r6&3)):((r2&1)+2*(r4&1)+4*(r6&3));
        for(unsigned i=0;i<8;++i){check(ppu.ppuRead(uint16_t(i*1024))==expected);check(ppu.ppuRead(uint16_t(i*1024+1023))==expected);}
    }
    for(unsigned r5=0;r5<8;++r5){write(5,r5);for(unsigned addr:{0x8000,0xbfff,0xc000,0xffff}){uint8_t d=0;check(c->cpuRead(addr,d)&&d==(r5&3));}}
    // Fill the two physical pages through vertical mirroring, then test
    // all R7 encodings including ignored D0, all bytes and $3000 aliases.
    write(7,4);
    for(unsigned i=0;i<1024;++i){ppu.ppuWrite(uint16_t(0x2000+i),uint8_t(i^0x55));ppu.ppuWrite(uint16_t(0x2400+i),uint8_t(i^0xaa));}
    constexpr unsigned map[4][4]={{0,0,0,1},{0,0,1,1},{0,1,0,1},{1,1,1,1}};
    for(unsigned r7=0;r7<8;++r7){
        write(7,r7);
        for(unsigned q=0;q<4;++q)for(unsigned i=0;i<1024;++i){
            auto addr=uint16_t(0x2000+q*1024+i);auto expected=uint8_t(i^(map[r7>>1][q]?0xaa:0x55));
            check(ppu.ppuRead(addr)==expected);if(addr<0x2f00)check(ppu.ppuRead(uint16_t(addr+0x1000))==expected);
        }
        for(unsigned q=0;q<4;++q){unsigned addr=0x2000+q*1024+0x155;unsigned page=map[r7>>1][q];ppu.ppuWrite(addr,0x37);for(unsigned j=0;j<4;++j)check(ppu.ppuRead(0x2000+j*1024+0x155)==(map[r7>>1][j]==page?0x37:uint8_t(0x155^(page?0x55:0xaa))));ppu.ppuWrite(addr,uint8_t(0x155^(page?0xaa:0x55)));}
        // No new serialized representation required: restore existing mapper
        // state after changing the selected mirror mode and contents.
        std::vector<uint8_t> st;c->saveState(st);write(7,r7^6);ppu.ppuWrite(0x2000,0xff);
        const uint8_t* ptr=st.data();check(c->loadState(ptr,st.data()+st.size(),22)&&ptr==st.data()+st.size());
        for(unsigned q=0;q<4;++q)check(ppu.ppuRead(0x2000+q*1024)==(map[r7>>1][q]?0xaa:0x55));
    }
    // Internal palette accesses must bypass the board's custom nametable path.
    ppu.ppuWrite(0x3f00,0x0f);check((ppu.ppuRead(0x3f10)&0x3f)==0x0f);
    std::remove(file);
}
static void legacy(unsigned id) {
    MapperCommonBoards native(8,16,id), reordered(8,16,id,false,0,true);
    auto write=[](MapperCommonBoards& m,unsigned r,unsigned v){check(m.cpuWriteDirect(0x4100,uint8_t(r)));check(m.cpuWriteDirect(0x4101,uint8_t(v)));};
    for(unsigned r2=0;r2<8;++r2)for(unsigned r4=0;r4<8;++r4)for(unsigned r6=0;r6<8;++r6){
        for(auto* m:{&native,&reordered}){write(*m,2,r2);write(*m,4,r4);write(*m,6,r6);}
        unsigned expected=((r2&1)*8)+((r6&3)*2)+(r4&1);
        unsigned physical=id==150?((r4&1)*4+(r6&3)):((r2&1)+2*(r4&1)+4*(r6&3));
        uint32_t off=0;check(native.ppuMapRead(0x1234,off)&&off==physical*8192+0x1234);
        for(unsigned i=0;i<8;++i)check(reordered.ppuMapRead(uint16_t(i*1024+1023),off)&&off==expected*8192+i*1024+1023);
        // Old native-order state has stale derived CHR offsets. Same format,
        // same mapper ID; restoring it re-decodes the saved hardware registers.
        std::vector<uint8_t> old;native.saveState(old);const uint8_t* ptr=old.data();
        check(reordered.loadState(ptr,old.data()+old.size())&&ptr==old.data()+old.size());
        check(reordered.ppuMapRead(0x1234,off)&&off==expected*8192+0x1234);
        std::vector<uint8_t> now,again;reordered.saveState(now);write(reordered,4,r4^1);ptr=now.data();
        check(reordered.loadState(ptr,now.data()+now.size())&&ptr==now.data()+now.size());reordered.saveState(again);check(now==again);
    }
}
static void unidentifiedLegacy() {
    for(unsigned p16:{2u,4u}) {
        unsigned c8=p16==2?16:8;
        std::vector<uint8_t> rom(16+p16*16384+c8*8192,0);
        rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=uint8_t(p16);rom[5]=uint8_t(c8);rom[6]=0x30;rom[7]=0xf0;
        for(unsigned i=0;i<c8*8192;++i)rom[16+p16*16384+i]=uint8_t(i/8192);
        const char* f="sachen_unknown_legacy.nes";
        {std::ofstream out(f,std::ios::binary);out.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
        Cartridge c(f);check(c.imageValid()&&c.mapperId()==243);
        auto write=[&](unsigned reg,unsigned value){check(c.cpuWrite(0x4100,uint8_t(reg)));check(c.cpuWrite(0x4101,uint8_t(value)));};
        for(unsigned r2=0;r2<2;++r2)for(unsigned r4=0;r4<2;++r4)for(unsigned r6=0;r6<4;++r6){
            write(2,r2);write(4,r4);write(6,r6);uint8_t d=0;
            check(c.ppuRead(0,d)&&d==(r2+2*r4+4*r6)%c8);
        }
        std::remove(f);
    }
}
int main(){exercise(150);exercise(243);legacy(150);legacy(243);unidentifiedLegacy();std::printf("PASS Sachen full cartridge/PPU bus matrix: %llu checks\n",checks);}
