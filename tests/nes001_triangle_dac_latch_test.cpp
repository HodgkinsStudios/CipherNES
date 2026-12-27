#include <algorithm>
#include <array>
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <limits>
#include <string>
#include <vector>
#include <cstdio>
#include <cassert>
#define private public
#include "apu2A03.h"
#undef private
static float expected(unsigned t,unsigned n,unsigned d){
 const float v=float(t)/8227.0f+float(n)/12241.0f+float(d)/22638.0f;
 return v?159.79f/((1.0f/v)+100.0f):0.0f;
}
int main(){
 APU2A03 a;a.reset();a.selectNes001Output(true);a.setChannelMask(0x1c);
 unsigned cases=0,clocks=0;
 for(unsigned seq=0;seq<32;seq++)for(unsigned d:{0u,48u,96u,127u})for(unsigned state=0;state<4;state++){
  a.tri.seqStep=seq;a.tri.enabled=state==3;a.tri.lengthCounter=state>0?2:0;a.tri.linearCounter=state>1?2:0;a.tri.timer=state==3?0:7;a.tri.timerCounter=0;
  a.dmc.outputLevel=d;
  const auto val=seq<16?15-seq:seq-16;
  assert(a.tri.output()==0);
  const auto want=expected(val,a.noise.output(),d);
  assert(std::abs(a.stockDacAtHalfCycle()-want)<1e-7f);
  a.setChannelMask(0x18);assert(std::abs(a.stockDacAtHalfCycle()-expected(0,a.noise.output(),d))<1e-7f);a.setChannelMask(0x1c);
  ++cases;
  if(state<2){for(int n=0;n<30;n++)a.tri.clockTimer();assert(a.tri.seqStep==seq);++clocks;}
 }
 for(unsigned timer:{0u,1u})for(unsigned start=0;start<32;start++){
  a.tri.enabled=true;a.tri.lengthCounter=a.tri.linearCounter=4;a.tri.timer=timer;a.tri.timerCounter=0;a.tri.seqStep=start;
  unsigned seq=start;
  for(unsigned n=0;n<66;n++){
   if(n%(timer+1)==0)seq=(seq+1)&31;
   a.tri.clockTimer();assert(a.tri.seqStep==seq);
   auto val=seq<16?15-seq:seq-16;
   assert(std::abs(a.stockDacAtHalfCycle()-expected(val,a.noise.output(),a.dmc.output()))<1e-7f);++clocks;
  }
 }
 a.selectNes001Output(false);
 assert(!a.usesNes001Output());assert(a.tri.output()==0); // excluded/legacy code path retained
 std::printf("physical triangle DAC: %u exact nonlinear latch/mask combinations, %u timer progression/hold observations; unchanged excluded legacy gate\n",cases,clocks);
}
