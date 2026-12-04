#include "bus.h"
#include "cartridge.h"
#include "Mappers/Mapper005.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static void w(Mapper005&m,unsigned a,unsigned v){assert(m.cpuWriteDirect(a,v));}
static unsigned r(Mapper005&m,unsigned a){uint8_t d=0;assert(m.cpuReadDirect(a,d));return d;}
static unsigned prg(Mapper005&m,unsigned a){uint32_t d=0;assert(m.cpuMapRead(a,d));return d;}
static unsigned chr(Mapper005&m,unsigned a){uint32_t d=0;assert(m.ppuMapRead(a,d));return d;}
static unsigned nt(Mapper005&m,unsigned a){uint8_t d=0;assert(m.nametableRead(a,d));return d;}
static void boundary(Mapper005&m){for(int i=0;i<3;i++)m.beforePpuFetch(0x2000,0,0,0,0);m.beforePpuFetch(0x23c0,0,0,0,0);}
int main(){
 {Mapper005 m(32,128,16384,8192);assert(r(m,0x5c00)==0);w(m,0x5c00,0x99);assert(r(m,0x5c00)==0);w(m,0x5104,2);w(m,0x5c00,0x91);w(m,0x5105,0xe4);assert(m.nametableWrite(0x2000,0x41));assert(m.nametableWrite(0x2400,0x42));w(m,0x5106,0x63);w(m,0x5107,2);w(m,0x5101,3);w(m,0x5130,2);w(m,0x5120,7);w(m,0x5100,0);w(m,0x5113,4);w(m,0x5114,0x85);w(m,0x5117,0x84);w(m,0x5102,2);w(m,0x5103,1);w(m,0x5205,17);w(m,0x5206,19);m.reset(false);assert(prg(m,0x8000)==5*8192u);assert(prg(m,0xe000)==63*8192u);assert(prg(m,0x6000)==(Mapper::PRG_RAM_FLAG|8192u));uint32_t a=0;assert(m.cpuMapWrite(0x6000,a,0x33)&&a==0);assert(r(m,0x5c00)==0x91);w(m,0x5c00,0x99);assert(r(m,0x5c00)==0x91);assert(nt(m,0x2000)==0x41&&nt(m,0x2400)==0x42&&nt(m,0x2c00)==0x63&&nt(m,0x2fc0)==0xaa);assert(chr(m,0)==(512+7)*1024u);w(m,0x5121,8);assert(chr(m,1024)==8*1024u);assert((r(m,0x5205)|(r(m,0x5206)<<8))==323);}
 puts("PASS cold ExRAM protection and selective soft reset: PRG/CHR, CIRAM, ExRAM, fill, multiplier");
 {Mapper005 m(32,128);w(m,0x5203,1);w(m,0x5204,0x80);boundary(m);boundary(m);assert(m.irqState());w(m,0x5015,1);w(m,0x5003,0x18);w(m,0x5010,0x80);w(m,0x5011,0x55);float sample=m.audioSample();w(m,0x5011,0);m.reset(false);assert(!m.irqState());assert(r(m,0x5015)==1);assert(m.audioSample()==sample);w(m,0x5204,0x80);assert(m.irqState());assert(r(m,0x5204)==0xc0);w(m,0x5010,0x80);assert(m.irqState());assert(r(m,0x5010)==0x81&&!m.irqState());}
 puts("PASS soft reset gates IRQ outputs without clearing pending state, retains pulse and DAC");
 std::vector<uint8_t> rom(16+32768+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[6]=0x50;rom[7]=8;
 {std::ofstream f("peek.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
 Bus b;auto c=std::make_shared<Cartridge>("peek.nes");assert(c->imageValid());b.insertCartridge(c);b.reset();
 auto edge=[&]{for(int i=0;i<3;i++)c->beforePpuFetch(0x2000,0,0,0,0);c->beforePpuFetch(0x23c0,0,0,0,0);};
 b.cpuWrite(0x5203,1);b.cpuWrite(0x5204,0x80);edge();edge();assert(c->irqState());assert(b.cpuRead(0x5204,true)==0xc0);assert(b.cpuRead(0xfffa,true)==0);assert(b.cpuRead(0xfffb,true)==0);assert(c->irqState());assert(b.cpuRead(0x5204)==0xc0);assert(!c->irqState());
 puts("PASS debugger reads of IRQ status and NMI vector do not mutate mapper");
 b.cpuWrite(0x5114,0x80);b.cpuWrite(0x5010,0x81);assert(b.cpuRead(0x8000,true)==0);assert(!c->irqState());assert(b.cpuRead(0x8000)==0);assert(c->irqState());assert(b.cpuRead(0x5010,true)==0x81);assert(c->irqState());assert(b.cpuRead(0x5010)==0x81&&!c->irqState());
 puts("PASS debugger ROM/PCM reads have no DAC or IRQ side effects");
 for(unsigned addr:{0x5000u,0x5001u,0x5100u,0x5200u,0x5800u,0x6000u}){b.cpuWrite(0x0000,0xa7);assert(b.cpuRead(addr)==0xa7);}b.cpuWrite(0x5104,0);b.cpuWrite(0x0000,0x6d);assert(b.cpuRead(0x5c00)==0x6d);assert(b.cpuRead(0x5c00,true)==0x6d);
 puts("PASS full CPU open bus for write-only registers, absent WRAM and CPU-inaccessible ExRAM");
}
