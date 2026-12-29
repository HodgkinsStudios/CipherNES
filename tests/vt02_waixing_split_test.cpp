#include "Mappers/MapperVt02.h"
#include <cassert>
#include <cstdio>
int main() { MapperVt02 m(16,false,32);uint32_t addr=0;
 // Proprietary split CHR store and documented Waixing register scrambling.
 m.cpuMapWrite(0x8000,addr,5);m.cpuMapWrite(0x8001,addr,8);
 assert(m.ppuMapRead(0x0000,addr)&&addr==8u*1024u);
 m.cpuMapWrite(0x8000,addr,0);m.cpuMapWrite(0x8001,addr,13);
 assert(m.ppuMapRead(0x1c00,addr)&&addr==13u*1024u);
 m.cpuWriteDirect(0x2012,17);assert(m.ppuMapRead(0x1400,addr)&&addr==17u*1024u);
 // Nonphysical host conventional one-visible-line counter, not VT pin rule.
 m.cpuMapWrite(0xc000,addr,2);m.cpuMapWrite(0xc001,addr,0);m.cpuMapWrite(0xe001,addr,0);
 for(int n=0;n<16;++n){m.ppuAddressBus(0x1000);m.ppuAddressBus(0);}
 assert(!m.irqState());m.ppuClock(0,260,0);assert(!m.irqState());m.ppuClock(1,260,0);assert(!m.irqState());
 m.ppuClock(2,260,0);assert(m.irqState());m.cpuMapWrite(0xe000,addr,0);assert(!m.irqState());
 std::vector<uint8_t>s;m.saveState(s);const auto*p=s.data();m.reset();assert(m.loadState(p,p+s.size())&&p==s.data()+s.size());
 assert(m.ppuMapRead(0x1400,addr)&&addr==17u*1024u);
 puts("Waixing split-ROM mapping register permutation, bounded host scanline IRQ and exact state test passed; not physical VT IRQ claim");}
