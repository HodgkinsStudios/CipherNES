#include "Mappers/Mapper005.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void wr(Mapper005& m, unsigned a, unsigned v) { assert(m.cpuWriteDirect(a,v)); }
static unsigned rd(Mapper005& m, unsigned a) { uint8_t d=0; assert(m.cpuReadDirect(a,d)); return d; }
static void fetch(Mapper005& m, unsigned a, unsigned k=0, int sl=0, int dot=0) {m.beforePpuFetch(a,k,sl,dot,0);}
static void boundary(Mapper005& m) {fetch(m,0x2000);fetch(m,0x2000);fetch(m,0x2000);fetch(m,0x23c0);}
static unsigned nt(Mapper005& m, unsigned a) {uint8_t d=0;assert(m.nametableRead(a,d));return d;}
static unsigned attr(Mapper005& m, unsigned a) {uint8_t d=0;assert(m.attributeRead(a,d));return d;}
static unsigned chr(Mapper005& m, unsigned a) {uint32_t d=0;assert(m.ppuMapRead(a,d));return d;}
int main(){
 {Mapper005 m(32,128);wr(m,0x5203,1);fetch(m,0x2000);fetch(m,0x2000);fetch(m,0x2000);assert(rd(m,0x5204)==0);fetch(m,0x23c0);assert(rd(m,0x5204)==0x40);boundary(m);assert(!m.irqState());wr(m,0x5204,0x80);assert(m.irqState());m.irqClear();assert(m.irqState());assert(rd(m,0x5204)==0xc0);assert(!m.irqState());assert(rd(m,0x5204)==0x40);}
 puts("PASS IRQ at fourth read; disabled pending, late enable, level acknowledgement");
 // Independent address-history oracle. A read after three matching $2xxx
 // reads clocks once. Longer equal runs overlap; a single read does not
 // free-run the counter. Read at $5204 clears pending but not in-frame.
 const unsigned alphabet[] = {0x2000,0x2001,0x1000};
 for(unsigned word=0;word<2187;++word) for(unsigned target=1;target<=4;++target) {
    Mapper005 m(32,128);wr(m,0x5203,target);wr(m,0x5204,0x80);
    unsigned w=word,hist[7]{},count=0;
    for(unsigned i=0;i<7;++i) {
      hist[i]=alphabet[w%3];w/=3;
      const bool pulse=i>=3 && hist[i-3]>=0x2000 && hist[i-3]==hist[i-2] && hist[i-2]==hist[i-1];
      if(pulse)++count;
      fetch(m,hist[i]);assert(m.irqState()==(pulse && count==target+1));
      unsigned status=rd(m,0x5204);assert((status&0x40)==(count?0x40:0));assert(!m.irqState());
    }
 }
 for(unsigned target=1;target<=12;++target) {
    Mapper005 m(32,128);wr(m,0x5203,target);wr(m,0x5204,0x80);
    for(unsigned i=1;i<=12;++i){fetch(m,0x2000);assert(m.irqState()==(i==target+4));rd(m,0x5204);}
    // The last triple clocks on the first nonmatching read, but not the next.
    fetch(m,0x1234);assert(m.irqState()==(target==9));rd(m,0x5204);fetch(m,0x1234);assert(!m.irqState());
 }
 {Mapper005 m(32,128);wr(m,0x5203,2);wr(m,0x5204,0x80);for(int i=0;i<4;++i)fetch(m,0x27ff);
  std::vector<uint8_t> s;m.saveState(s);Mapper005 n(32,128);const uint8_t* p=s.data();
  assert(n.loadState(p,s.data()+s.size()) && p==s.data()+s.size());
  for(auto* mapper:{&m,&n}){fetch(*mapper,0x27ff);assert(!mapper->irqState());fetch(*mapper,0x0010);assert(mapper->irqState());}}
 puts("PASS overlapping MMC5 detector: 2187 seven-read patterns x four IRQ targets; twelve-read lane, edge acknowledgement and saturated state restore");
 {Mapper005 m(32,128);boundary(m);for(int i=0;i<3;i++)m.cpuClock();assert(rd(m,0x5204)==0x40);m.cpuClock();assert(rd(m,0x5204)==0);boundary(m);wr(m,0x5203,1);wr(m,0x5204,0x80);boundary(m);assert(m.irqState());m.beforeCpuRead(0xfffa);assert(!m.irqState());assert(rd(m,0x5204)==0);}
 puts("PASS three idle M2 edges and NMI-vector reset");
 {Mapper005 m(32,128);wr(m,0x5203,1);wr(m,0x5204,0x80);boundary(m);boundary(m);assert(m.irqState());m.afterCpuRead(0x200a,0x80);assert(m.irqState());m.afterCpuRead(0x2002,0);assert(m.irqState());m.afterCpuRead(0x2002,0x80);assert(rd(m,0x5204)==0);boundary(m);boundary(m);m.beforeCpuWrite(0x2009,0x18);assert(m.irqState());m.beforeCpuWrite(0x2001,0x18);assert(!m.irqState());assert(rd(m,0x5204)==0);}
 puts("PASS exact PPUSTATUS and PPUMASK transition snooping");
 {Mapper005 m(32,128);wr(m,0x5203,1);wr(m,0x5204,0x80);boundary(m);boundary(m);for(int i=0;i<4;i++)m.cpuClock();assert(m.irqState());boundary(m);assert(!m.irqState());assert(rd(m,0x5204)==0x40);for(int i=1;i<=240;i++)boundary(m);assert(rd(m,0x5204)==0);}
 puts("PASS pending across idle, line-zero acknowledgement, 241st boundary reset");
 {Mapper005 m(32,128);wr(m,0x5104,2);wr(m,0x5c00,0x91);wr(m,0x5c01,0x92);wr(m,0x5c02,0x93);wr(m,0x5fc0,0x03);wr(m,0x5104,0);wr(m,0x5200,0x82);wr(m,0x5202,5);m.beforeCpuWrite(0x2001,0x18);m.nametableWrite(0x2000,0x44);fetch(m,0x2000,1,261,322);assert(nt(m,0x2000)==0x91);fetch(m,0x23c0,2,261,324);assert(attr(m,0x23c0)==0xff);fetch(m,0x0013,3,261,326);assert(chr(m,0x0013)==5*4096+0x13);fetch(m,0x2000,1,261,330);assert(nt(m,0x2000)==0x92);fetch(m,0x2000,1,0,2);assert(nt(m,0x2000)==0x44);wr(m,0x5200,0xc2);fetch(m,0x2000,1,0,2);assert(nt(m,0x2000)==0x93);fetch(m,0x2000,0,0,3);assert(nt(m,0x2000)==0x44);}
 puts("PASS split prefetch columns, side threshold, palette, CHR, PPUDATA isolation");
 {Mapper005 m(32,128);wr(m,0x5104,2);wr(m,0x5c00,0xC5);wr(m,0x5104,1);wr(m,0x5130,2);m.beforeCpuWrite(0x2001,0x18);fetch(m,0x2000,1,0,2);fetch(m,0x23c0,2,0,4);assert(attr(m,0x23c0)==0xff);fetch(m,0x1234,3,0,6);assert(chr(m,0x1234)==133*4096+0x234);wr(m,0x5104,2);fetch(m,0x2000,0);assert(rd(m,0x5c00)==0xc5);}
 puts("PASS extended attribute palette and upper CHR bank");
 {Mapper005 m(32,128);boundary(m);wr(m,0x5203,1);wr(m,0x5204,0x80);fetch(m,0x2000);fetch(m,0x2000);fetch(m,0x2000);std::vector<uint8_t> s;m.saveState(s);Mapper005 n(32,128);const uint8_t* p=s.data();assert(n.loadState(p,s.data()+s.size()));assert(p==s.data()+s.size());fetch(n,0x23c0);assert(n.irqState());assert(rd(n,0x5204)==0xc0);}
 puts("PASS save-state round trip during armed scanline boundary");
 {Mapper005 m(32,128);for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++){wr(m,0x5205,a);wr(m,0x5206,b);assert((rd(m,0x5205)|(rd(m,0x5206)<<8))==a*b);}}
 puts("PASS all 65536 multiplier combinations");
 {Mapper005 m(32,128);wr(m,0x5104,2);wr(m,0x5c00,0x45);wr(m,0x5104,3);wr(m,0x5c00,0x99);assert(rd(m,0x5c00)==0x45);wr(m,0x5104,0);uint8_t d=0xA7;assert(!m.cpuReadDirect(0x5c00,d)&&d==0xA7);wr(m,0x5c00,0x88);wr(m,0x5104,2);assert(rd(m,0x5c00)==0);wr(m,0x5104,1);boundary(m);wr(m,0x5c00,0xCC);wr(m,0x5104,2);assert(rd(m,0x5c00)==0xCC);wr(m,0x5105,0xE4);wr(m,0x5106,0x63);wr(m,0x5107,2);m.nametableWrite(0x2000,0x13);m.nametableWrite(0x2400,0x24);assert(nt(m,0x2000)==0x13&&nt(m,0x2400)==0x24&&nt(m,0x2800)==0&&nt(m,0x2c00)==0x63&&attr(m,0x2fc0)==0xaa);}
 puts("PASS ExRAM CPU access modes and quadrant/fill routing");
 {Mapper005 m(32,128);wr(m,0x5010,0x80);wr(m,0x5011,0x55);float held=m.audioSample();wr(m,0x5011,0);assert(m.irqState()&&m.audioSample()==held);assert(rd(m,0x5010)==0x81&&!m.irqState());wr(m,0x5011,0);wr(m,0x5010,0);assert(!m.irqState());wr(m,0x5010,0x80);assert(m.irqState());wr(m,0x5011,0x66);assert(!m.irqState());wr(m,0x5010,0x81);wr(m,0x5114,0x80);m.afterCpuRead(0x8000,0);assert(m.irqState());assert(rd(m,0x5010)==0x81);wr(m,0x5114,0);m.afterCpuRead(0x8000,0);assert(!m.irqState());wr(m,0x5011,0);assert(!m.irqState());}
 puts("PASS PCM DAC hold, IRQ gate, acknowledge and ROM read-mode selection");
 {Mapper005 m(32,128);wr(m,0x5015,1);wr(m,0x5000,0x1f);wr(m,0x5002,0x20);wr(m,0x5003,0x18);assert(rd(m,0x5015)==1);for(int i=0;i<29830;i++)m.cpuClock();assert(rd(m,0x5015)==0);wr(m,0x5003,0x18);assert(rd(m,0x5015)==1);wr(m,0x5015,0);assert(rd(m,0x5015)==0);}
 puts("PASS expansion pulse length/status/enable transitions (not exact phase)");
 puts("12/12 raster/register groups passed");
}
