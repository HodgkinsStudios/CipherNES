#include "../CipherNES_Core/demoboy_board.h"
#include <cassert>
#include <iostream>
using namespace ciphernes_demoboy;
int main(){
 BootSelection s; assert(s.allowsNes()&&!s.allowsGb(true));
 assert(!s.select(BootMode::DemoBoyII,false)&&s.allowsNes());
 assert(s.select(BootMode::GameGenie,true)&&s.selected(BootMode::GameGenie));
 assert(s.select(BootMode::DemoBoyII,true)&&s.allowsGb(true)&&!s.allowsNes());
 assert(!s.selected(BootMode::GameGenie)&&!s.allowsGb(false));
 assert(s.select(BootMode::DemoBoyII,true)&&s.selected(BootMode::StandardNES));
 CaptureBoard::Border border{};border[0]=0x65;border[8191]=0x3e;
 CaptureBoard b(border);
 for(unsigned i=0;i<4;i++)b.cpuRamWrite(uint16_t(i*2048),uint8_t(1+i));
 for(unsigned i=0;i<4;i++)assert(b.cpuRamRead(uint16_t(i*2048))==1+i);
 uint8_t v=0;assert(b.resetHeld()&&!b.write4016(0));
 assert(b.write4016(1)&&!b.resetHeld()&&!b.write4016(1));
 b.setDip(0x86);assert(b.read4016(0xc0)==0xc6);
 assert(b.captureWrite(0,0xaa)&&b.captureWrite(16383,0x55)&&!b.captureWrite(16384,4));
 assert(b.chrRead(0,v)&&v==0);
 assert(!b.write4016(3)&&b.activeBank()==1);
 assert(b.chrRead(0,v)&&v==0xaa&&b.chrRead(16383,v)&&v==0x55);
 assert(b.captureWrite(0,0x33)&&b.chrRead(0,v)&&v==0xaa);
 assert(b.chrRead(16384,v)&&v==0x65&&b.chrRead(24575,v)&&v==0x3e&&!b.chrRead(24576,v));
 assert(b.write4016(0)&&b.resetHeld()&&b.activeBank()==0&&b.chrRead(0,v)&&v==0x33);
 b.beginIrq(13);b.clockIrq(12);assert(b.irq());b.clockIrq();assert(!b.irq());
 ClockRatio a,c;uint64_t clocks=0,sum=0;
 for(int i=0;i<10000;i++){assert(a.advance(7,5,3,clocks));sum+=clocks;}
 assert(c.advance(70000,5,3,clocks)&&sum==clocks&&a.remainder()==c.remainder());
 assert(!c.advance(1,1,0,clocks));
 ClockRatio generic,fast;uint64_t ntscSum=0,fastSum=0;
 for(unsigned i=0;i<10000000;++i){
   assert(generic.advance(1,184549376,236250000,clocks));
   auto one=fast.advanceNtscGbDot();assert(one==clocks&&fast.remainder()==generic.remainder());
   ntscSum+=clocks;fastSum+=one;
 }
 assert(ntscSum==fastSum);

 std::cout<<"Demo Boy board primitives and exclusive boot selection passed\n";
}
