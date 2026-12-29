#include "Mappers/MapperNt639.h"
#include <cassert>
#include <cstdio>
static unsigned prg(Mapper&m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static unsigned chr(Mapper&m,uint16_t a){uint32_t v;assert(m.ppuMapRead(a,v));return v;}
static void wr(Mapper&m,uint16_t a,uint8_t d){uint32_t v;assert(m.cpuMapWrite(a,v,d));}
int main(){
 MapperNt639 b;uint32_t x=0;
 assert(prg(b,0x8000)==14*8192u&&prg(b,0xe000)==15*8192u);
 assert(!b.cpuMapRead(0x6000,x)&&!b.ppuMapWrite(0,x,0));
 for(unsigned k=0;k<8;++k)assert(chr(b,uint16_t(k*1024))==k*1024);
 for(unsigned outer=0;outer<2;++outer) {
  wr(b,0x6000,uint8_t(outer*64));wr(b,0x8000,6);wr(b,0x8001,0x23);
  assert(prg(b,0x8000)==outer*131072u+3*8192u);
  assert(prg(b,0xe000)==outer*131072u+15*8192u);
  wr(b,0x8000,2);wr(b,0x8001,0x91);
  assert(chr(b,0x1000)==outer*262144u+0x91*1024u);
  for(unsigned i=0;i<4;++i){
   wr(b,0x7fff,uint8_t(0x20|(outer<<6)|(i<<1)));
   for(unsigned j=0;j<4;++j)assert(prg(b,uint16_t(0x8000+j*8192))==(outer*4+i)*32768u+j*8192u);
   wr(b,0x8000,2);wr(b,0x8001,0x43);
   assert(prg(b,0x8000)==(outer*4+i)*32768u);
  }
  wr(b,0x8000,6);wr(b,0x8001,8);
  assert(prg(b,0x8000)==outer*131072u+8*8192u);
 }
 wr(b,0x6000,0x06);wr(b,0x6000,0x66);
 std::vector<uint8_t> saved;b.saveState(saved);
 MapperNt639 c;auto p=static_cast<const uint8_t*>(saved.data());assert(c.loadState(p,p+saved.size()));
 for(unsigned off=0;off<32768;off+=8192)assert(prg(b,0x8000+off)==prg(c,0x8000+off));
 for(unsigned off=0;off<8192;off+=1024)assert(chr(b,off)==chr(c,off));
 wr(c,0xa000,1);assert(c.mirroringOverride()==0);
 c.reset();assert(prg(c,0x8000)==14*8192u&&chr(c,0x1400)==5*1024u);
 std::puts("PASS NT639 bank windows, independent latch modes, state and reset");
}
