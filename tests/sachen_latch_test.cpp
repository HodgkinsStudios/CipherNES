// ROM-free register, banking, nametable and read-only regressions.
#include "Mappers/MapperCommonBoards.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void exercise(unsigned id) {
    MapperCommonBoards m(8,16,id);
    uint32_t offset=0; uint8_t data=0;
    auto w=[&](uint8_t reg,uint8_t v){assert(m.cpuWriteDirect(0x5100,reg));assert(m.cpuWriteDirect(0x5101,v));};
    w(5,3); assert(m.cpuMapRead(0x8000,offset)&&offset==3*32768u);
    w(2,1); w(4,1); w(6,2);
    const unsigned bank=id==150?6:11;
    assert(m.ppuMapRead(0x1234,offset)&&offset==bank*8192u+0x1234u);
    assert(!m.ppuMapWrite(0x1234,offset,0));
    assert(m.cpuWriteDirect(0x4100,6));
    data=0xA8; assert(m.cpuReadDirect(0x4101,data)&&data==0xAA);
    data=0x58; assert(m.cpuPeekDirect(0x5101,data)&&data==0x5A);
    data=0xAB; assert(!m.cpuPeekDirect(0x4100,data)&&data==0xAB);
    std::vector<uint8_t> before,after; m.saveState(before); data=0xF8;
    assert(m.cpuPeekDirect(0x4101,data)&&data==0xFA); m.saveState(after); assert(before==after);
    w(7,0); assert(m.nametableWrite(0x2000,0x11)&&m.nametableWrite(0x2C00,0x22));
    for(uint16_t a:{0x2000,0x2400,0x2800})assert(m.nametableRead(a,data)&&data==0x11);
    assert(m.nametableRead(0x2C00,data)&&data==0x22);
    w(7,2); assert(m.nametableRead(0x2400,data)&&data==0x11);assert(m.nametableRead(0x2800,data)&&data==0x22);
    w(7,4); assert(m.nametableRead(0x2400,data)&&data==0x22);assert(m.nametableRead(0x2800,data)&&data==0x11);
    w(7,6); for(uint16_t a:{0x2000,0x2400,0x2800,0x2C00})assert(m.nametableRead(a,data)&&data==0x22);
    const uint8_t* p=before.data(); assert(m.loadState(p,before.data()+before.size())&&p==before.data()+before.size());
    assert(m.ppuMapRead(0x1234,offset)&&offset==bank*8192u+0x1234u);
    // Explicit NES2 cartridge: no legacy metadata normalization involved.
    std::vector<uint8_t> rom(16+8*16384+16*8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;
    rom[4]=8;rom[5]=16;rom[6]=uint8_t((id&15)<<4);rom[7]=uint8_t((id&240)|8);
    const char* f="sachen_fixture.nes"; {std::ofstream out(f,std::ios::binary);out.write(reinterpret_cast<char*>(rom.data()),rom.size());}
    Cartridge c(f);assert(c.imageValid()&&c.mapperId()==id);assert(c.cpuWrite(0x4100,6)&&c.cpuWrite(0x4101,5));
    assert(c.cpuRead(0x4101,data,false,0xB0)&&data==0xB5);assert(c.cpuRead(0x4101,data,true,0xD8)&&data==0xDD);
    std::remove(f);
}
int main(){exercise(150);exercise(243);std::puts("PASS SA-015 / SA-020A register decode, partial open bus, non-mutating peek, CHR/PRG banking, nametable wiring and serialized state");}
