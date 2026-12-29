#include "Mappers/MapperEvent2_555.h"
#include <cassert>
#include <vector>
static uint32_t rd(Mapper&m,uint16_t a){uint32_t n;assert(m.cpuMapRead(a,n));return n;}
static uint32_t chr(Mapper&m,uint16_t a){uint32_t n;assert(m.ppuMapRead(a,n));return n;}
static void wr(Mapper&m,uint16_t a,uint8_t d){uint32_t n;assert(m.cpuMapWrite(a,n,d));}
int main(){
 MapperEvent2_555 m;
 assert(rd(m,0x5000)==(Mapper::PRG_RAM_FLAG|0x2000u));assert(rd(m,0x57ff)==(Mapper::PRG_RAM_FLAG|0x27ffu));assert(rd(m,0x6000)==Mapper::PRG_RAM_FLAG);
 wr(m,0x8000,6);wr(m,0x8001,17);assert(rd(m,0x8000)==8192u);
 wr(m,0x5800,7);assert(rd(m,0x8000)==49*8192u);
 wr(m,0x5800,2);wr(m,0x8000,2);wr(m,0x8001,0x45);assert(chr(m,0x1000)==(Mapper::CHR_RAM_FLAG|5u*1024u));
 uint32_t n;assert(m.ppuMapWrite(0x1000,n,0x56)&&n==(Mapper::CHR_RAM_FLAG|5u*1024u));
 wr(m,0x5800,4);assert(!m.ppuMapWrite(0x1000,n,0x56)&&chr(m,0x1000)==(128u|0x45u)*1024u);
 uint8_t v;assert(m.cpuReadDirect(0x5c00,v)&&v==0x5c);
 wr(m,0x5800,8);std::vector<uint8_t> b;m.saveState(b);
 // Construct a snapshot of the actual timer one M2 edge before rollover.
 // This is a mapper-state unit test, not a modification of a real ROM run.
 b[2]=b[3]=b[4]=0xff;b[5]=0x1f;const auto*p=b.data();assert(m.loadState(p,b.data()+b.size()));
 m.cpuClock();assert(m.cpuPeekDirect(0x5800,v)&&v==0xdc);
 wr(m,0x5800,0);m.cpuClock();assert(m.cpuReadDirect(0x5800,v)&&v==0x5c);
}
