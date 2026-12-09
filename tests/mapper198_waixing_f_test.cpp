// Synthetic, ROM-free contract test for the CP022 Waixing-F candidate.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, bool legacy=false, bool bad=false) {
    std::vector<uint8_t> d(16+640*1024,0);
    d[0]='N';d[1]='E';d[2]='S';d[3]=26;d[4]=40;
    d[6]=legacy?0x43:0x62;d[7]=legacy?0:0xC8;
    if (!legacy) { d[10]=bad?0x75:0x76;d[11]=7; }
    for(unsigned i=0;i<80;++i)d[16+i*8192]=uint8_t(i);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(d.data()),d.size());
}
int main(){
    fixture("waixing.nes");Cartridge c("waixing.nes");assert(c.imageValid()&&c.mapperId()==198&&c.prgRamMem().size()==12288);
    uint8_t v=0;auto read=[&](uint16_t a,uint8_t expected){assert(c.cpuRead(a,v)&&v==expected);};
    read(0x8000,0);read(0xa000,1);read(0xc000,78);read(0xe000,79);
    assert(c.cpuWrite(0x8000,6));assert(c.cpuWrite(0x8001,0x70));read(0x8000,0x40);
    assert(c.cpuWrite(0x8000,0x46));read(0x8000,0x40);read(0xc000,78);
    assert(c.cpuWrite(0x5000,0x5a));read(0x5000,0x5a);
    assert(c.cpuWrite(0xa001,0x80));assert(c.cpuWrite(0x6000,0xa5));read(0x6000,0xa5);read(0x5000,0x5a);
    assert(c.cpuWrite(0xa001,0xc0));c.cpuWrite(0x6000,0xff);read(0x6000,0xa5);
    assert(c.ppuWrite(0x0400,0x12));assert(c.ppuRead(0x0400,v)&&v==0x12);assert(c.ppuRead(0x0000,v)&&v==0);
    std::vector<uint8_t> state;c.saveState(state);assert(c.cpuWrite(0x5000,0x77));const uint8_t* p=state.data();assert(c.loadState(p,p+state.size()));read(0x5000,0x5a);read(0x8000,0x40);
    fixture("unknown_legacy.nes",true);Cartridge u("unknown_legacy.nes");assert(u.imageValid()&&u.mapperId()==4);
    fixture("bad_geometry.nes",false,true);Cartridge b("bad_geometry.nes");assert(!b.imageValid());
    std::puts("PASS mapper198 scoped geometry, PRG slots, CHR RAM, SRAM protection, scratch RAM, state and negative controls");
}
