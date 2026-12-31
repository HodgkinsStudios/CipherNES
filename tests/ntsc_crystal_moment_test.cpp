#include "ntsc_crystal_clock.h"
#include <cassert>
#include <iostream>
using ciphernes_clock::CrystalMoment;
using ciphernes_clock::ColdPhase;
int main(){
 unsigned checks=0;
 // Independent documented phase table, only in the unit test, not runtime.
 const int starts[]={8,2,4,6},rise[]={6,4,2,0},fall[]={5,3,1,7};
 const unsigned sampleDot[]={0,1,1,1};
 const unsigned readDot[]={0,1,0,0},maskWait[]={2,2,2,1};
 for(unsigned a=0;a<4;++a){CrystalMoment c{uint8_t(a)};
  assert(c.boundary()==starts[a]&&c.fraction(c.M2Select)==rise[a]&&c.fraction(c.M2Release)==fall[a]);checks+=3;
  assert(c.cpuSampleDotIndex()==sampleDot[a]);assert(c.ppuReadLatchDotIndex()==readDot[a]&&c.maskWaitCalls()==maskWait[a]);++checks;assert(c.earlyRelease()==(a==1||a==2));checks+=2;
  for(int t=-48;t<72;++t){int start=c.dotStartContaining(t);assert(start<=t&&t<start+8);assert(c.fraction(t)>=0&&c.fraction(t)<8);assert(c.nextDotStart(t)>t&&c.nextDotStart(t)<=t+8);assert(c.firstDotMiddleAfter(t)>t&&c.firstDotMiddleAfter(t)<=t+8);assert(c.dotStartContaining(t+24)==start+24);checks+=5;}
  assert(c.maskEffectDot()>c.M2Release&&c.maskEffectDot()<=c.M2Release+8);
  assert(c.addressCopyDot()==c.maskEffectDot()+(a==3?8:0));
  assert(c.addressCopyWaitCalls()==2);++checks;
  assert(c.dataAccessDot()==c.dataAleDot()+16&&c.dataAccessDot()>c.M2Release+20);checks+=3;
  for(unsigned d=0;d<3;++d)for(bool get:{false,true}){ColdPhase p{true,uint8_t(a),uint8_t(d),get};assert(p.valid()&&p.releaseLeadDots()==6+d&&p.moment().alignment==a&&p.getFirst==get);++checks;}
 }
 assert((!ColdPhase{true,4,0,true}.valid())&&(!ColdPhase{true,0,3,true}.valid()));checks+=2;
 std::cout<<"NTSC crystal event coordinate checks: "<<checks<<" PASS; four relative divider phases and 24 independent cold combinations. No guest phase result claim.\n";
}
