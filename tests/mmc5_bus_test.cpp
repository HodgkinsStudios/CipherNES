#include "bus.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
int main(){
 std::vector<uint8_t> rom(16+32768+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[6]=0x50;rom[7]=8;
 {std::ofstream f("raster.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
 Bus b;auto c=std::make_shared<Cartridge>("raster.nes");assert(c->imageValid());b.insertCartridge(c);b.reset();b.cpuWrite(0x5203,10);b.cpuWrite(0x5204,0x80);b.cpuWrite(0x2001,0x18);
 unsigned hits=0;int lastLine=-1,lastDot=-1;
 for(unsigned i=0;i<341u*262u*4u;i++){
  int line=b.ppu.currentScanline(),dot=b.ppu.currentCycle();b.clock();
  if(c->irqState()){
   printf("IRQ at PPU read: line=%d dot=%d\n",line,dot);++hits;lastLine=line;lastDot=dot;
   assert((b.cpuRead(0x5204)&0xc0)==0xc0);assert(!c->irqState());
  }
 }
 assert(hits>=2);assert(lastLine==10&&lastDot==4);
 printf("PASS real PPU fetch stream, %u IRQs, final line=%d dot=%d\n",hits,lastLine,lastDot);
 // CPU bus PPUSTATUS monitoring only on exact non-debug reads. Arm a
 // deliberately synthetic sequence at real vblank to exercise snooping.
 for(unsigned i=0;i<341u*262u && !(b.ppu.currentScanline()==242&&b.ppu.currentCycle()==10);i++)b.clock();
 assert(b.ppu.currentScanline()==242);
 auto boundary=[&]{for(int i=0;i<3;i++)c->beforePpuFetch(0x2000,0,242,10,0);c->beforePpuFetch(0x23c0,0,242,10,0);};
 b.cpuWrite(0x5203,1);boundary();boundary();assert(c->irqState());assert(b.cpuRead(0x2002,true)&0x80);assert(c->irqState());assert(b.cpuRead(0x2002)&0x80);assert(!c->irqState());assert((b.cpuRead(0x5204)&0xc0)==0);
 puts("PASS real CPU bus PPUSTATUS read observation and debug-peek isolation");
 b.cpuWrite(0x2001,0);b.cpuWrite(0x5105,0xaa);
 for(unsigned mode=0;mode<4;mode++){
   b.cpuWrite(0x5104,2);b.cpuWrite(0x5c03,0x41);
   b.cpuWrite(0x5104,mode);b.ppu.ppuWrite(0x2c03,0x50+mode);
   assert(b.ppu.ppuRead(0x2003)==(mode<2?0x50+mode:0));
   b.cpuWrite(0x5104,2);assert(b.cpuRead(0x5c03)==(mode<2?0x50+mode:0x41));
 }
 puts("PASS full cartridge and PPU bus ExRAM mapping in every mode");
}
