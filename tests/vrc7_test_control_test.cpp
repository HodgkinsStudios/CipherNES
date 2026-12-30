#include "Mappers/Mapper085.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

// Synthetic digital-state checks only; no audio output or samples exported.
struct OpState { double phase=0, envelope=0; bool feedbackClear=false; };
struct State { unsigned flags=0,divider=0,address=0; bool muted=false,silent=false;
 double am=0,pm=0; std::array<OpState,12> ops{}; };
static uint32_t u32(const std::vector<uint8_t>& b,size_t i){assert(i+4<=b.size());uint32_t v;std::memcpy(&v,&b[i],4);return v;}
static double f64(const std::vector<uint8_t>& b,size_t i){assert(i+8<=b.size());double v;std::memcpy(&v,&b[i],8);return v;}
static std::vector<uint8_t> save(Mapper085& m){std::vector<uint8_t> v;m.saveState(v);return v;}
static void load(Mapper085& m,const std::vector<uint8_t>& b){auto p=b.data();assert(m.loadState(p,p+b.size()));assert(p==b.data()+b.size());}
static State examine(Mapper085& m){auto b=save(m);State s;
 s.address=b[33];s.flags=b[34+15];s.muted=b[106]!=0;s.divider=b[107];s.am=f64(b,108);s.pm=f64(b,116);s.silent=(u32(b,124)&0x7fffffffu)==0;
 size_t p=148+4u*u32(b,144);assert(p+450==b.size());
 for(unsigned ch=0;ch<6;++ch){p+=7;for(unsigned op=0;op<2;++op){s.ops[ch*2+op]={f64(b,p),f64(b,p+8),f64(b,p+16)==0.0&&f64(b,p+24)==0.0};p+=34;}}
 return s;
}
static void raw(Mapper085& m,uint16_t a,uint8_t v){uint32_t mapped=0;assert(m.cpuMapWrite(a,mapped,v));}
static void reg(Mapper085& m,uint8_t a,uint8_t v){raw(m,0x9010,a);raw(m,0x9030,v);}
static void clocks(Mapper085& m,unsigned n){while(n--)m.cpuClock();}
static double wrap(double d){return d-std::floor(d);}
static bool close(double a,double b){double d=std::abs(a-b);return std::min(d,1.0-d)<1e-10;}
static void assertHold(const State& s){assert(s.silent);for(const auto& op:s.ops)assert(op.phase==0.0&&op.feedbackClear);}
static void assertEnvelopeEqual(const State& a,const State& b){for(unsigned i=0;i<12;++i)assert(a.ops[i].envelope==b.ops[i].envelope);}
int main(){
 constexpr double am=3.7/49716.0,pm=6.1/49716.0;
 Mapper085 m(4,1),control(4,1),replay(4,1);
 // Ordinary patch and explicit synthetic operator/frequency settings, not a song.
 reg(m,0,0xC1);reg(m,1,0xC1);reg(m,2,0);reg(m,3,0);
 reg(m,4,0xF7);reg(m,5,0xF7);reg(m,6,0x28);reg(m,7,0x28);
 reg(m,0x10,0x5D);reg(m,0x20,0x04);reg(m,0x30,0x00);
 clocks(m,36*10+17);auto a=examine(m);assert(a.silent&&a.divider==17&&close(a.am,10*am)&&close(a.pm,10*pm));
 // An idle underlying envelope remains off under test override but the actual
 // modulator/carrier phases and boolean nonzero output are no longer gated by it.
 reg(m,0x0F,1);unsigned active=0;for(unsigned i=0;i<97;++i){clocks(m,36);auto s=examine(m);active+=!s.silent;for(const auto& o:s.ops)assert(o.envelope==0.0);}
 assert(active>0);reg(m,0x0F,0);clocks(m,36);assert(examine(m).silent);
 // Actual key-on, then prove output override and phase hold cannot pause or
 // overwrite the real underlying envelopes, compared to independent unheld path.
 reg(m,0x20,0x14);clocks(m,36*3);const auto before=save(m);load(control,before);
 reg(m,0x0F,5);assertHold(examine(m));bool evolved=false;double previousEnvelope=examine(m).ops[0].envelope;
 for(unsigned i=0;i<101;++i){clocks(m,36);clocks(control,36);auto s=examine(m),c=examine(control);assertHold(s);assertEnvelopeEqual(s,c);evolved|=s.ops[0].envelope!=previousEnvelope;previousEnvelope=s.ops[0].envelope;}
 assert(evolved);
 reg(m,0x0F,2);auto h=examine(m);assert(h.am==0.0&&h.pm==0.0);
 clocks(m,36*17);h=examine(m);assert(h.am==0.0&&h.pm==0.0);
 reg(m,0x0F,8);a=examine(m);clocks(m,36*199);h=examine(m);
 assert(close(h.am,wrap(a.am+am*64*199))&&close(h.pm,wrap(a.pm+pm*1024*199)));
 reg(m,0x0F,10);clocks(m,36*21);h=examine(m);assert(h.am==0.0&&h.pm==0.0);
 // Every low-bit mask, high-bit masking, and mid-cycle restore parity. The
 // byte vectors remain internal; the result is only exact equality.
 for(unsigned mask=0;mask<16;++mask){reg(m,0x0F,uint8_t(mask|0xF0));assert(examine(m).flags==mask);
  clocks(m,53);auto state=save(m);load(replay,state);assert(save(replay)==state);
  for(unsigned k=0;k<9;++k){clocks(m,27+k);clocks(replay,27+k);assert(save(m)==save(replay));}
  auto s=examine(m);if(mask&2u)assert(s.am==0.0&&s.pm==0.0);if(mask&4u)assertHold(s);
 }
 // Hardware mute clears registers and AM, ignores register writes and holds
 // output silent, but the independent PM oscillator/update divider still runs.
 reg(m,0x0F,0);clocks(m,36*137+11);a=examine(m);raw(m,0xE000,0x40);h=examine(m);
 assert(h.muted&&h.silent&&h.am==0.0&&h.pm==a.pm&&h.divider==a.divider&&h.flags==0);
 reg(m,0x0F,0x0F);assert(examine(m).flags==0&&examine(m).address==0);
 clocks(m,36*211);h=examine(m);assert(h.muted&&h.silent&&h.am==0.0&&close(h.pm,wrap(a.pm+211*pm))&&h.divider==a.divider);
 raw(m,0xE000,0);a=examine(m);assert(!a.muted&&a.am==0.0&&a.silent);
 clocks(m,36*3);h=examine(m);assert(close(h.am,am*3)&&close(h.pm,wrap(a.pm+pm*3)));
 // Historic snapshots may contain the old raw test register value with a
 // nonphysical phase. On the next FM update the documented controls apply,
 // without any schema or ordinary snapshot layout change.
 auto legacy=save(m);legacy[49]=0xF6;load(replay,legacy);clocks(replay,36);h=examine(replay);assert(h.am==0.0&&h.pm==0.0);assertHold(h);
 m.reset();h=examine(m);assert(!h.muted&&h.divider==0&&h.am==0.0&&h.pm==0.0&&h.flags==0&&h.silent);
 std::cout<<"VRC7 digital test controls PASS: idle override, active envelope continuity, LFO hold/rapid, phase hold/silence, all 16 masks with exact state replay, reset/ignored writes, legacy active snapshot transition, cold reset\n";
}
