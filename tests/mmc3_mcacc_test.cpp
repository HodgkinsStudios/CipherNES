// NES 2.0 MC-ACC uses falling A12 edges divided by 8, not the MMC3 low filter.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, unsigned sub) {
    std::vector<uint8_t> rom(16+4*16384+8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=4;rom[5]=1;
    rom[6]=0x40;rom[7]=8;rom[8]=uint8_t(sub<<4);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
static void high(Cartridge& c) { c.ppuAddressBus(0x1000); }
static void low(Cartridge& c) { c.ppuAddressBus(0x0000); }
static void fall(Cartridge& c) { high(c); low(c); }
static void settle(Cartridge& c) { for (int i=0;i<8;++i) low(c); }
static void arm(Cartridge& c, uint8_t latch) {
    assert(c.cpuWrite(0xe000,0)); assert(c.cpuWrite(0xc000,latch));
    assert(c.cpuWrite(0xc001,0)); assert(c.cpuWrite(0xe001,0));
}
int main() {
    fixture("mcacc.nes",3);fixture("mmc3.nes",0);fixture("nec.nes",4);
    Cartridge a("mcacc.nes"), b("mmc3.nes"), n("nec.nes");
    assert(a.imageValid() && b.imageValid() && n.imageValid());
    arm(a,0);settle(a);high(a);for(int i=0;i<8;++i)high(a);
    assert(!a.irqState()); low(a); settle(a); assert(a.irqState());
    a.cpuWrite(0xe000,0);a.cpuWrite(0xe001,0);
    for(int i=0;i<7;++i){fall(a);settle(a);assert(!a.irqState());}
    fall(a);settle(a);assert(a.irqState());
    // Reload phase is reset by C001 even after a partial group of edges.
    arm(a,1);fall(a);settle(a);assert(!a.irqState());
    for(int i=0;i<3;++i){fall(a);settle(a);assert(!a.irqState());}
    std::vector<uint8_t> state; a.saveState(state);
    for(int i=0;i<4;++i){fall(a);settle(a);assert(!a.irqState());}
    fall(a);settle(a);assert(a.irqState());
    const uint8_t* p=state.data();assert(a.loadState(p,p+state.size())&&p==state.data()+state.size());
    for(int i=0;i<4;++i){fall(a);settle(a);assert(!a.irqState());}
    fall(a);settle(a);assert(a.irqState());
    arm(a,0);fall(a);settle(a);assert(a.irqState());
    a.cpuWrite(0xe000,0);for(int i=0;i<8;++i)fall(a);settle(a);assert(!a.irqState());
    a.cpuWrite(0xe001,0);for(int i=0;i<7;++i){fall(a);settle(a);assert(!a.irqState());}fall(a);settle(a);assert(a.irqState());
    for(auto* c:{&b,&n}){arm(*c,0);settle(*c);high(*c);for(int i=0;i<8;++i)high(*c);assert(c->irqState());c->cpuWrite(0xe000,0);c->cpuWrite(0xe001,0);settle(*c);high(*c);for(int i=0;i<8;++i)high(*c);}
    assert(b.irqState()&&!n.irqState());
    for(auto f:{"mcacc.nes","mmc3.nes","nec.nes"})std::remove(f);
    std::puts("PASS MC-ACC submapper 3 falling-edge divide-by-8, reload phase, disabled counting, state restoration, Sharp/NEC unchanged");
}
