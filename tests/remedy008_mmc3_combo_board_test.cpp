#include "Mappers/MapperSomari116.h"
#include "Mappers/MapperOuter134.h"
#include "Mappers/MapperA9461_219.h"
#include <cassert>
#include <vector>
static unsigned p(Mapper&m,uint16_t a){uint32_t x;assert(m.cpuMapRead(a,x));return x;}
static unsigned c(Mapper&m,uint16_t a){uint32_t x;assert(m.ppuMapRead(a,x));return x;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t x;assert(m.cpuMapWrite(a,x,d));}
int main(){
 MapperSomari116 s(16,64,0);
 w(s,0x8000,6);w(s,0x8001,5);assert(p(s,0x8000)==5*8192u);
 w(s,0x4100,0);w(s,0x8000,7);assert(p(s,0x8000)==7*8192u);
 w(s,0xb000,2);w(s,0xb001,3);assert(c(s,0)==0x32*1024u);
 w(s,0x4100,4);assert(c(s,0)==(0x100+0x32)*1024u);
 w(s,0x4100,1);assert(p(s,0x8000)==5*8192u);
 w(s,0x4100,2);
 // MMC1 serial bits must be separated by actual M2 cycles.
 for(unsigned i=0;i<5;++i){s.cpuClockEx(0,0,false,false);s.cpuClockEx(0,0,false,false);w(s,0xe000,(3>>i)&1u);}
 assert(p(s,0x8000)==3*16384u);
 w(s,0x4100,0);assert(p(s,0x8000)==7*8192u);
 std::vector<uint8_t>b;s.saveState(b);s.reset();const auto*q=b.data();assert(s.loadState(q,b.data()+b.size())&&q==b.data()+b.size());assert(p(s,0x8000)==7*8192u);
 MapperOuter134 t(64,128,8192);w(t,0x8000,6);w(t,0x8001,1);w(t,0x6001,2);assert(p(t,0x8000)==33*8192u);
 w(t,0x6001,0x8a);assert(p(t,0x8000)==32*8192u&&p(t,0xc000)==32*8192u);
 w(t,0x6000,8);w(t,0x6002,5);assert(c(t,0x123)==40*1024u+0x123);
 w(t,0x6000,0x88);w(t,0x6001,0);assert(p(t,0x8000)==32*8192u);
 MapperA9461_219 m(32,64);w(m,0x5002,0);w(m,0x5003,0);w(m,0x8000,6);w(m,0x8001,5);assert(p(m,0x8000)==5*8192u);
 w(m,0x8002,0x20);w(m,0x8000,0x26);w(m,0x8001,0x08);assert(p(m,0x8000)==4*8192u);
 w(m,0x8000,8);w(m,0x8001,2);w(m,0x8000,9);w(m,0x8001,6);assert(c(m,0)==35*1024u);
}
