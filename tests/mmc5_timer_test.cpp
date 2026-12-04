#include "Mappers/Mapper005.h"
#include "bus.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static void w(Mapper005&m,unsigned a,unsigned v){assert(m.cpuWriteDirect(a,v));}
static unsigned r(Mapper005&m,unsigned a){uint8_t d=0;assert(m.cpuReadDirect(a,d));return d;}
static void clocks(Mapper005&m,unsigned n){while(n--)m.cpuClock();}
static void boundary(Mapper005&m){for(int i=0;i<3;i++)m.beforePpuFetch(0x2000,0,0,0,0);m.beforePpuFetch(0x23c0,0,0,0,0);}
int main(){
 {Mapper005 m(32,128);w(m,0x520a,1);clocks(m,300);assert(!m.irqState()&&r(m,0x5209)==0);w(m,0x5209,0);clocks(m,255);assert(!m.irqState());m.cpuClock();assert(m.irqState());uint8_t d=0;assert(m.cpuPeekDirect(0x5209,d)&&d==0x80&&m.irqState());assert(r(m,0x5209)==0x80&&!m.irqState());clocks(m,1024);assert(!m.irqState());}
 puts("PASS timer high-byte preload, 256 M2 edges, peek, acknowledgement, one-shot stop");
 {Mapper005 m(32,128);for(unsigned count:{1u,2u,255u,256u,257u,65535u}){w(m,0x520a,count>>8);w(m,0x5209,count&255);clocks(m,count-1);assert(!m.irqState());clocks(m,1);assert(m.irqState()&&r(m,0x5209)==0x80);}w(m,0x520a,0);w(m,0x5209,0);clocks(m,100);assert(!m.irqState());w(m,0x520a,1);w(m,0x5209,0x10);clocks(m,16);w(m,0x520a,0);clocks(m,1);assert(!m.irqState());w(m,0x5209,4);clocks(m,2);w(m,0x5209,6);clocks(m,5);assert(!m.irqState());clocks(m,1);assert(m.irqState());}
 puts("PASS timer boundary counts, zero stop, live counter byte writes");
 {Mapper005 m(32,128);w(m,0x5203,1);w(m,0x5204,0x80);boundary(m);boundary(m);w(m,0x5010,0x80);w(m,0x5011,0);w(m,0x5209,1);m.cpuClock();w(m,0x5204,0);assert(m.irqState());assert(r(m,0x5204)==0xc0&&m.irqState());assert(r(m,0x5010)==0x81&&m.irqState());assert(r(m,0x5209)==0x80&&!m.irqState());w(m,0x5209,4);m.reset(false);clocks(m,10);assert(!m.irqState());w(m,0x5209,1);m.cpuClock();assert(m.irqState());m.reset(false);assert(!m.irqState()&&r(m,0x5209)==0);}
 puts("PASS independent raster/PCM/timer IRQs, M2 reset clears timer");
 {Mapper005 m(32,128);w(m,0x5209,10);clocks(m,3);std::vector<uint8_t>s;m.saveState(s);Mapper005 n(32,128);const uint8_t*p=s.data();assert(n.loadState(p,s.data()+s.size())&&p==s.data()+s.size());clocks(n,6);assert(!n.irqState());clocks(n,1);assert(n.irqState());std::vector<uint8_t>pending;n.saveState(pending);p=pending.data();assert(m.loadState(p,pending.data()+pending.size())&&m.irqState());assert(r(m,0x5209)==0x80);s.resize(s.size()-8);p=s.data();assert(n.loadState(p,s.data()+s.size())&&p==s.data()+s.size());clocks(n,100);assert(!n.irqState());}
 puts("PASS active and pending timer state round trip, Pass 3 state without timer tail");
 {Mapper005 m(32,128,8192,0,false);uint8_t d=0xab;assert(r(m,0x5010)==0);assert(!m.cpuWriteDirect(0x5209,1));assert(!m.cpuWriteDirect(0x520a,1));assert(!m.cpuReadDirect(0x5209,d)&&d==0xab);clocks(m,100);assert(!m.irqState());}
 puts("PASS letterless MMC5 revision reports zero and leaves timer addresses unmapped");
 std::vector<uint8_t> rom(16+32768+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[6]=0x50;rom[7]=8;
 {std::ofstream f("timer.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
 Bus b;auto c=std::make_shared<Cartridge>("timer.nes");assert(c->imageValid());b.insertCartridge(c);b.reset();b.cpuWrite(0x5209,10);unsigned dots=0;while(!c->irqState()&&dots<100){b.clock();dots++;}assert(dots==28);assert(b.cpuRead(0x5209,true)==0x80&&c->irqState());assert(b.cpuRead(0x5209)==0x80&&!c->irqState());
 // Real bus state includes patch-count data following the optional mapper tail.
 b.cpuWrite(0x5209,20);for(unsigned i=0;i<12;i++)b.clock();std::vector<uint8_t> bs;b.saveState(bs);const uint8_t* bp=bs.data();assert(b.loadState(bp,bs.data()+bs.size(),12));unsigned d2=0;while(!c->irqState()&&d2<100){b.clock();d2++;}assert(d2>=46&&d2<=48);assert(b.cpuRead(0x5209)==0x80);
 puts("PASS real PPU/CPU bus M2 timer and whole-machine state round trip");
}
