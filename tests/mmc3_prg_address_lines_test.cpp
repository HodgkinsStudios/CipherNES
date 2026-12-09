#include "Mappers/Mapper004.h"
#include <cassert>
#include <cstdio>
int main(){
  // Non-power-of-two payload exposes the missing high-bit mask, unlike standard power-of-two sizes.
  for(unsigned n:{6u,16u,30u,32u,40u,127u,128u,129u,255u,256u,512u}){
    Mapper004 m(n,8);uint32_t a=0;unsigned count=n*2, mask=count<=64?63:255;
    for(unsigned mode:{0u,64u})for(unsigned v=0;v<256;v++){
      assert(m.cpuMapWrite(0x8000,a,mode|6));assert(m.cpuMapWrite(0x8001,a,v));
      assert(m.cpuMapRead(mode?0xc000:0x8000,a)&&a==((v&mask)%count)*8192u);
      assert(m.cpuMapRead(mode?0x8000:0xc000,a)&&a==(count-2)*8192u);
      assert(m.cpuMapWrite(0x8000,a,mode|7));assert(m.cpuMapWrite(0x8001,a,v));assert(m.cpuMapRead(0xa000,a)&&a==((v&mask)%count)*8192u);
      assert(m.cpuMapRead(0xe000,a)&&a==(count-1)*8192u);
    }
  }
  // Larger image geometry is a legacy-extension arithmetic test, not a claim
  // that a physical standard MMC3 can address these capacities.
  Mapper004 big(128,256); uint32_t a=0;
  assert(big.ppuMapRead(0,a)&&a==0);
  assert(big.cpuMapWrite(0x8000,a,2)&&big.cpuMapWrite(0x8001,a,255));
  assert(big.ppuMapRead(0x1000,a)&&a==255u*1024u);
  Mapper004 large(256,0); assert(large.cpuMapRead(0xe000,a)&&a==511u*8192u);
  std::vector<uint8_t> state; large.saveState(state); Mapper004 restored(256,0);
  const uint8_t* p=state.data(); assert(restored.loadState(p,p+state.size())&&p==state.data()+state.size());
  assert(restored.cpuMapRead(0xe000,a)&&a==511u*8192u);
  std::puts("PASS MMC3 six PRG address bits, fixed slots, both banking modes, legacy extension retained");
}
