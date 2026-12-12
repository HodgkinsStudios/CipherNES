// ROM-free Action 53 mapper hardware checks.
#include "Mappers/Mapper028.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <fstream>
static void reg(Mapper028& m, uint8_t sel, uint8_t value) {
    uint32_t addr=0; assert(m.cpuMapWrite(0x5000,addr,sel)); assert(m.cpuMapWrite(0x8000,addr,value));
}
static unsigned bank(Mapper028& m, unsigned a14) {
    uint32_t addr=0; assert(m.cpuMapRead(a14?0xc000:0x8000,addr)); return addr/16384;
}
// Direct independent Boolean formulation of the documented A53 multiplexer.
static unsigned expected(unsigned mode, unsigned outer, unsigned inner, unsigned a14) {
    const unsigned prgMode=(mode>>2)&3;
    const bool fixed=(prgMode>=2 && (prgMode&1)==a14);
    const unsigned mask=fixed?1:((2u<<((mode>>4)&3))-1);
    const unsigned base=(outer<<1)|a14;
    const unsigned selected=(prgMode<2 || fixed)?(inner<<1)|a14:inner;
    return ((base&~mask)|(selected&mask));
}
int main(){
    for(unsigned count:{32u,128u,512u}) {
        Mapper028 m(count,0); assert(bank(m,1)==count-1);
        assert(!(m.capabilities()&MAPPER_CAP_BUS_CONFLICT));
        for(unsigned mode=0;mode<64;mode++) for(unsigned outer=0;outer<256;outer++) for(unsigned inner=0;inner<16;inner++) {
            reg(m,0x80,mode);reg(m,0x81,outer);reg(m,1,inner);
            for(unsigned a14=0;a14<2;a14++) assert(bank(m,a14)==expected(mode,outer,inner,a14)%count);
        }
        for(unsigned mir=0;mir<4;mir++) for(unsigned d4=0;d4<2;d4++) {
            reg(m,0x80,mir);reg(m,0,d4<<4); const uint8_t e[]={3,4,1,0}; assert(m.mirroringOverride()==e[mir<2?d4:mir]);
            reg(m,0x80,mir);reg(m,1,d4<<4); assert(m.mirroringOverride()==e[mir<2?d4:mir]);
        }
        reg(m,0x80,0x3f);reg(m,0x81,0x96);reg(m,1,7);reg(m,0,3);
        uint32_t mapped=0;assert(m.ppuMapWrite(0x1234,mapped,0x99)&&mapped==0x7234);
        auto lo=bank(m,0),hi=bank(m,1);m.reset();assert(bank(m,0)==lo&&bank(m,1)==hi);
        std::vector<uint8_t> st; m.saveState(st);Mapper028 r(count,0);const uint8_t* p=st.data();assert(r.loadState(p,st.data()+st.size())&&p==st.data()+st.size());assert(bank(r,0)==lo&&bank(r,1)==hi&&r.mirroringOverride()==0);assert(r.ppuMapRead(0x1234,mapped)&&mapped==0x7234);
    }
    // Full cartridge path: ROM bytes are zero, yet register writes must retain all bits.
    std::vector<uint8_t> rom(16+32*16384,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=32;rom[6]=0xc0;rom[7]=0x10;
    for(unsigned b=0;b<32;b++) {
        const auto base=16+b*16384;
        rom[base+0x3ff8]=uint8_t(b);
        // Independent last-bank markers used by the documented outer-bank
        // behavior test. They are synthetic, not copied from a diagnostic ROM.
        rom[base+0x3ff7]=b==31?0xff:0;
        rom[base+0x3ff9]=b==31?1:0;
    }
    std::ofstream f("mapper28_fixture.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());f.close();
    Cartridge c("mapper28_fixture.nes");assert(c.imageValid());uint8_t d=0;
    assert(c.cpuWrite(0x5000,0x80)&&c.cpuWrite(0xfff6,0));assert(c.cpuWrite(0x5000,0x81)&&c.cpuWrite(0xfff6,0xff));assert(c.cpuRead(0xbff8,d)&&d==30);assert(c.cpuRead(0xfff8,d)&&d==31);
    assert(c.cpuRead(0xfff7,d)&&d==0xff);assert(c.cpuRead(0xfff9,d)&&d==1);
    assert(c.cpuWrite(0xfff6,0));assert(c.cpuRead(0xbff8,d)&&d==0);assert(c.cpuRead(0xfff8,d)&&d==1);
    assert(c.cpuRead(0xfff7,d)&&d==0);assert(c.cpuRead(0xfff9,d)&&d==0);
    // A write to the data port must not AND with the currently visible
    // marker. Repeat last/first transitions with distinct values at $FFF7.
    assert(c.cpuWrite(0xfff7,0xff));assert(c.cpuRead(0xbff8,d)&&d==30);
    assert(c.cpuRead(0xfff9,d)&&d==1);
    assert(c.cpuWrite(0xfff7,0));assert(c.cpuRead(0xbff8,d)&&d==0);
    assert(c.cpuRead(0xfff9,d)&&d==0);
    // Explicit NES 2.0 chip population. Exercise the real cartridge path,
    // all four CHR latches, sub-page aliases, absent RAM, and roundtrip.
    for(unsigned ps:{0u,2u,5u,7u}) for(unsigned cs:{0u,2u,7u,8u,9u}) {
        auto image=rom; image[7]=0x18; image[10]=uint8_t(ps); image[11]=uint8_t(cs);
        {std::ofstream f("mapper28_geometry.nes",std::ios::binary);f.write((const char*)image.data(),image.size());}
        Cartridge g("mapper28_geometry.nes");assert(g.imageValid());
        const unsigned pr=ps?64u<<ps:0u, ch=cs?64u<<cs:0u;
        assert(g.prgRamMem().size()==pr&&g.chrMem().size()==ch);
        uint8_t val=0;
        assert(g.cpuWrite(0x6037,0x91)==bool(pr));
        if(pr){assert(g.cpuRead(0x6037,val)&&val==0x91);if(pr<8192)assert(g.cpuRead(uint16_t(0x6037+pr),val)&&val==0x91);}
        else assert(!g.cpuRead(0x6037,val));
        for(unsigned b=0;b<4;b++){
            assert(g.cpuWrite(0x5000,0)&&g.cpuWrite(0x8000,b));
            assert(g.ppuWrite(0x37,uint8_t(0x90+b))==bool(ch));
            assert(g.ppuRead(0x37,val)&&val==(ch?0x90+b:0x37));
            if(ch&&ch<8192)assert(g.ppuRead(uint16_t(0x37+ch),val)&&val==0x90+b);
        }
        if(ch){assert(g.cpuWrite(0x5000,0)&&g.cpuWrite(0x8000,0));assert(g.ppuRead(0x37,val)&&val==0x90+(ch<=8192?3:ch==16384?2:0));}
        std::vector<uint8_t> state;g.saveState(state);const uint8_t* p=state.data();
        assert(g.loadState(p,p+state.size(),22)&&p==state.data()+state.size());
        assert(g.prgRamMem().size()==pr&&g.chrMem().size()==ch);
    }
    std::remove("mapper28_geometry.nes");
    std::remove("mapper28_fixture.nes");std::puts("PASS mapper 28: 1,572,864 bank combinations, mirroring, 32KiB CHR RAM, soft reset, state, cartridge bus conflicts absent, explicit NES2 RAM geometry and aliases");
}
