#include "Mappers/Mapper064.h"
#include "ciphernes_core.h"
#include <cassert>
#include <iostream>
#include <vector>
using Bytes=std::vector<uint8_t>;
static void wr(Mapper064&m,uint16_t a,uint8_t v){uint32_t dummy;assert(m.cpuMapWrite(a,dummy,v));}
static void fall(Mapper064&m,bool a12=false){m.ppuAddressBus(a12?0x1000:0);m.cpuClock();}
static void falls(Mapper064&m,unsigned n,bool a12=false){while(n--)fall(m,a12);}
static void write(Mapper064&m,uint16_t a,uint8_t v,bool a12=false){wr(m,a,v);fall(m,a12);}
static void pulse(Mapper064&m,unsigned low=16){falls(m,low);fall(m,true);}
static void readBank(Mapper064&m,unsigned a,unsigned bank){uint32_t offset=0;assert(m.cpuMapRead(a,offset)&&offset/8192==bank);}
static void state(Mapper064&m,Mapper064&copy){Bytes b;m.saveState(b);const uint8_t*p=b.data();assert(copy.loadState(p,p+b.size())&&p==b.data()+b.size());}
int main(){
 for(bool variant:{false,true}){
  Mapper064 m(16,32,variant);
  assert(m.irqState());for(auto a:{0x8000u,0xa000u,0xc000u,0xe000u})readBank(m,a,31);
  uint32_t offset=0;for(unsigned a=0;a<0x2000;a+=1024){assert(m.ppuMapRead(a,offset)&&offset==0);}
  if(!variant)assert(m.mirroringOverride()==1);
  write(m,0x8001,5);readBank(m,0x8000,5);m.reset(false);readBank(m,0x8000,5);m.reset(true);readBank(m,0x8000,31);
  for(unsigned latch:{0u,1u,7u,31u,255u}){
   m.reset(true);write(m,0xe000,0);write(m,0xc000,latch);write(m,0xe001,0);write(m,0xc001,1);
   unsigned expiry=4*(latch+1)+2;
   falls(m,expiry-1);assert(!m.irqState());fall(m);assert(m.irqState());wr(m,0xe000,0);wr(m,0xe001,0);
   if(latch){falls(m,4*(latch+1)-1);assert(!m.irqState());fall(m);assert(m.irqState());}
   else {falls(m,100);assert(!m.irqState());write(m,0xc000,1);falls(m,10);assert(m.irqState());}
  }
  m.reset(true);write(m,0xe000,0);write(m,0xc000,3);write(m,0xe001,0);falls(m,16);write(m,0xc001,0);
  for(int i=0;i<4;i++){pulse(m);fall(m,true);assert(!m.irqState());}
  pulse(m);assert(!m.irqState());fall(m,true);assert(m.irqState());
  wr(m,0xe000,0);wr(m,0xe001,0);for(int i=0;i<3;i++){pulse(m);fall(m,true);assert(!m.irqState());}pulse(m);fall(m,true);assert(m.irqState());
  m.reset(true);write(m,0xe000,0);write(m,0xc000,0);write(m,0xe001,0);falls(m,16);write(m,0xc001,0);
  pulse(m);fall(m,true);assert(!m.irqState());pulse(m,15);fall(m,true);assert(!m.irqState());pulse(m,16);assert(!m.irqState());fall(m,true);assert(m.irqState());
  wr(m,0xe000,0);wr(m,0xe001,0);for(int i=0;i<8;++i){pulse(m);fall(m,true);assert(!m.irqState());}
  m.reset(true);write(m,0xe000,0);write(m,0xc000,7);write(m,0xe001,0);write(m,0xc001,1);falls(m,21);
  Mapper064 clone(16,32,variant);state(m,clone);
  for(unsigned i=0;i<1000;++i){fall(m,i%17==0);fall(clone,i%17==0);assert(m.irqState()==clone.irqState());if(i%30==0){wr(m,0xe000,0);wr(clone,0xe000,0);wr(m,0xe001,0);wr(clone,0xe001,0);}}
 }
 std::cout<<"Measured RAMBO cold/warm, CPU first and repeat periods, zero latch, 16 sampled M2 threshold, edge delays, state parity PASS\n";
}
