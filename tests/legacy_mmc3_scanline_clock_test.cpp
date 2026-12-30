#include "Mappers/Mapper004.h"
#include <cassert>
#include <vector>
int main(){
 Mapper004 strict(1,1),old(1,1,8192,false,false,8192,false,false,true),profile(1,1,8192,false,false,8192,false,false,false,true);
 assert((strict.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS)&&!(strict.capabilities()&MAPPER_CAP_SCANLINE));
 assert((old.capabilities()&MAPPER_CAP_SCANLINE)&&!(old.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS));
 assert((profile.capabilities()&MAPPER_CAP_SCANLINE)&&!(profile.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS));
 uint32_t a=0;
 auto start=[&](Mapper004&m,uint8_t value){m.reset();assert(m.cpuMapWrite(0xe000,a,0)&&m.cpuMapWrite(0xc000,a,value)&&m.cpuMapWrite(0xc001,a,0)&&m.cpuMapWrite(0xe001,a,0));};
 for(unsigned latch=1;latch<5;++latch){
   start(profile,latch);start(strict,latch);
   for(unsigned k=0;k<latch;++k){profile.scanline();strict.scanline();assert(!profile.irqState()&&!strict.irqState());}
   std::vector<uint8_t>b;profile.saveState(b);profile.scanline();strict.scanline();assert(profile.irqState()&&!strict.irqState());
   assert(profile.cpuMapWrite(0xe000,a,0)&&!profile.irqState());
   const uint8_t*p=b.data();assert(profile.loadState(p,p+b.size()));profile.scanline();assert(profile.irqState());
 }
 start(profile,1);start(old,1);start(strict,1);
 old.scanline();assert(old.irqState());profile.scanline();assert(!profile.irqState());
 for(unsigned k=0;k<4;++k){for(unsigned t=0;t<12;++t){profile.ppuAddressBus(0);strict.ppuAddressBus(0);}profile.ppuAddressBus(0x1000);strict.ppuAddressBus(0x1000);}
 assert(!profile.irqState()&&strict.irqState());profile.scanline();assert(profile.irqState());
}
