// Independent synthetic hardware contract: sprite status survives vblank reads;
// the APU frame IRQ survives CPU interrupt service until software acknowledges it.
#include "ppu2C02.h"
#include "apu2A03.h"
#include "bus.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static void at(PPU2C02& p,int sl,int dot){for(int i=0;i<180000;++i){if(p.currentScanline()==sl&&p.currentCycle()==dot)return;p.clock();}assert(false);}
static void spriteTest(int count){
 const char* name="status_fixture.nes";std::vector<uint8_t> rom(16+16384,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;
 {std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
 auto cart=std::make_shared<Cartridge>(name);assert(cart->imageValid());PPU2C02 p;p.connectCartridge(cart);p.reset();
 for(int i=0;i<8;i++)p.ppuWrite(i,0xff); // opaque tile 0; zero-initialized name tables
 p.oam.fill(0xff);for(int i=0;i<count;i++){p.oam[4*i]=40;p.oam[4*i+1]=0;p.oam[4*i+2]=0;p.oam[4*i+3]=16+i*8;}
 p.cpuWrite(1,0x1e);at(p,241,20);auto s=p.cpuRead(2);assert((s&0xc0)==0xc0);assert(bool(s&0x20)==(count==9));
 assert((p.cpuRead(2)&0xe0)==(s&0x60)); // read clears VBL only
 p.cpuWrite(1,0);at(p,261,1);assert((p.cpuRead(2,true)&0x60)==(s&0x60));p.clock();assert((p.cpuRead(2,true)&0x60)==0);
 std::remove(name);
}
static void irqTest(){
 Bus b;b.reset(true);auto& a=b.apu;a.reset();a.setAudioEnabled(false);for(int i=0;i<30000;i++){a.clockFrameIrqPulse();a.clock();}assert(a.cpuRead(0x4015,true)&0x40);assert(a.irq);
 for(int i=0;i<10000;i++){a.clockFrameIrqPulse();a.clock();assert(a.irq);assert(a.cpuRead(0x4015,true)&0x40);}
 assert(b.cpuRead(0x4015)&0x40);for(int i=0;i<8;i++){b.cpuRead(0);a.clockFrameIrqPulse();a.clock();}assert(!(a.cpuRead(0x4015,true)&0x40));assert(!a.irq);
 a.cpuWrite(0x4017,0x40);for(int i=0;i<70000;i++){a.clockFrameIrqPulse();a.clock();}assert(!(a.cpuRead(0x4015,true)&0x40));assert(!a.irq);
 a.softReset();for(int i=0;i<70000;i++){a.clockFrameIrqPulse();a.clock();}assert(!(a.cpuRead(0x4015,true)&0x40));assert(!a.irq);
 a.reset();for(int i=0;i<30000;i++){a.clockFrameIrqPulse();a.clock();}assert(a.cpuRead(0x4015,true)&0x40);assert(a.irq);
}
int main(){spriteTest(8);spriteTest(9);irqTest();std::puts("PASS sprite hit/overflow lifetime (8/9 sprites), persistent frame IRQ, acknowledgement, inhibit and reset");}
