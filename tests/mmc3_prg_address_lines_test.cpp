#include "Mappers/Mapper004.h"
#include <cassert>
#include <cstdio>
int main(){
  // Non-power-of-two payload exposes the missing high-bit mask, unlike standard power-of-two sizes.
  for(unsigned n:{6u,16u,30u,32u,40u}){
    Mapper004 m(n,8);uint32_t a=0;unsigned count=n*2, mask=count<=64?63:255;
    for(unsigned mode:{0u,64u})for(unsigned v=0;v<256;v++){
      assert(m.cpuMapWrite(0x8000,a,mode|6));assert(m.cpuMapWrite(0x8001,a,v));
      assert(m.cpuMapRead(mode?0xc000:0x8000,a)&&a==((v&mask)%count)*8192u);
      assert(m.cpuMapRead(mode?0x8000:0xc000,a)&&a==(count-2)*8192u);
      assert(m.cpuMapWrite(0x8000,a,mode|7));assert(m.cpuMapWrite(0x8001,a,v));assert(m.cpuMapRead(0xa000,a)&&a==((v&mask)%count)*8192u);
      assert(m.cpuMapRead(0xe000,a)&&a==(count-1)*8192u);
    }
  }
  std::puts("PASS MMC3 six PRG address bits, fixed slots, both banking modes, legacy extension retained");
}
