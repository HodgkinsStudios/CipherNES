#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <vector>
#define private public
#include "ppu2C02.h"
#undef private
#include "ciphernes_core.cpp"
static std::vector<uint8_t> fixture(unsigned mapper=0) {
 std::vector<uint8_t>b(16+32768+8192,0xea);
 std::fill_n(b.begin(),16,0);
 b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=2;b[5]=1;b[6]=uint8_t(mapper*16);
 const std::array<uint8_t,34> code={0x78,0xd8,0xa2,0xff,0x9a,0xa9,0x01,0x8d,0x15,0x40,0xa9,0xbf,0x8d,0x00,0x40,0xa9,0x00,0x8d,0x01,0x40,0xa9,0x6f,0x8d,0x02,0x40,0xa9,0x08,0x8d,0x03,0x40,0x4c,0x1e,0x80,0xea};
 std::copy(code.begin(),code.end(),b.begin()+16);
 for(unsigned a:{0x7ffa,0x7ffc,0x7ffe}){b[16+a]=0;b[17+a]=0x80;}
 return b;
}
using H=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>;
static H create(unsigned region=0,unsigned mapper=0,double rate=44100) {
 H h(ciphernes_create(),ciphernes_destroy);assert(h&&ciphernes_set_timing_region(h.get(),region));
 auto b=fixture(mapper);assert(ciphernes_load_rom_image(h.get(),b.data(),b.size(),"nes001_synthetic_tone.nes"));
 ciphernes_set_audio_sample_rate(h.get(),rate);
 return h;
}
static std::vector<uint8_t> save(CIPHERNES_Handle*h) {
 std::vector<uint8_t>b(ciphernes_get_state_size(h));assert(!b.empty());
 assert(ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;
}
static std::vector<int16_t> drain(CIPHERNES_Handle*h) {
 std::vector<int16_t>v;std::array<int16_t,4096>a{};int n;
 while((n=ciphernes_take_audio_samples_i16(h,a.data(),a.size()))>0)v.insert(v.end(),a.begin(),a.begin()+n);return v;
}
static void clocks(CIPHERNES_Handle*h,unsigned n) {while(n--)h->bus.clock();}
static std::vector<int16_t> step(CIPHERNES_Handle*h,unsigned n) {
 std::vector<int16_t>v;
 while(n){const auto count=std::min(n,3000u);clocks(h,count);auto x=drain(h);v.insert(v.end(),x.begin(),x.end());n-=count;}return v;
}
static void armOam(PPU2C02&p) {
 p.mask.reg=0x1e;p.scanline=31;p.cycle=101;p.oam_addr=72;p.control.reg=0;
 p.oam_latch=19;p.secondary_oam[0]=p.oam_latch;
 p.oam.fill(0xe0);p.secondary_oam_addr=0;p.sprite_eval_tick=0;
 p.oam_addr_overflowed=false;p.secondary_oam_full=false;p.ninth_sprite_found=false;
 p.cpuWrite(0,32);p.pending_sprite_size_steps=1;p.clock();
 assert(p.hasPendingOamHalfCopy());
}
int main() {
 constexpr unsigned ext=681;
 for(unsigned region:{1,2}){auto h=create(region);assert(!h->bus.apu.usesNes001Output());clocks(h.get(),12345);assert(save(h.get())[4]==28);}
 {auto h=create(0,5);assert(!h->bus.apu.usesNes001Output());}
 unsigned stateChecks=0,badChecks=0,rates=0;
 for(double rate:{8000.,22050.,44100.,48000.,96000.,192000.,384000.}) {
  auto h=create(0,0,rate);assert(h->bus.apu.usesNes001Output());
  const unsigned n=360000;auto v=step(h.get(),n);
  assert(std::abs(double(v.size())-double(n/3)*rate/1789773.0)<1.1);
  assert(std::count_if(v.begin(),v.end(),[](auto x){return x!=0;})>v.size()/2);
  rates++;
 }
 for(unsigned cut:{100099u,144443u,201113u}) {
  auto a=create(),b=create();auto prefix=step(a.get(),cut);assert(!prefix.empty());
  auto x=save(a.get());assert(x[4]==31&&x[x.size()-ext]==0xb3);
  assert(ciphernes_load_state(b.get(),x.data(),x.size()));
  auto left=step(a.get(),120123),right=step(b.get(),120123);
  assert(!left.empty()&&left==right);assert(save(a.get())==save(b.get()));stateChecks++;
  // Reject malformed/truncated tags, impossible flags and a NaN history value.
  auto bad=x;bad[x.size()-ext]^=1;assert(!ciphernes_load_state(b.get(),bad.data(),bad.size()));badChecks++;
  bad=x;bad[x.size()-ext+1]=3;assert(!ciphernes_load_state(b.get(),bad.data(),bad.size()));badChecks++;
  bad=x;float nan=std::numeric_limits<float>::quiet_NaN();std::memcpy(bad.data()+bad.size()-sizeof(nan),&nan,sizeof(nan));assert(!ciphernes_load_state(b.get(),bad.data(),bad.size()));badChecks++;
  assert(!ciphernes_load_state(b.get(),x.data(),x.size()-1));badChecks++;
  auto legacy=x;legacy.resize(x.size()-ext);legacy[4]=28;
  assert(ciphernes_load_state(b.get(),legacy.data(),legacy.size()));
  assert(b->bus.apu.usesNes001Output());assert(!step(b.get(),30000).empty());stateChecks++;
 }
 // A live board history and both independent digital half-cycle latches.
 {auto a=create(0,1),b=create(0,1);step(a.get(),99999);
  a->bus.pendingBoardWrite=true;a->bus.pendingBoardAddress=0x9000;a->bus.pendingBoardData=1;
  armOam(a->bus.ppu);auto q=save(a.get());
  assert(q[4]==31&&q[q.size()-ext]==0xb3&&q[q.size()-ext+1]==3&&q[q.size()-ext-4]==0xb2);
  assert(ciphernes_load_state(b.get(),q.data(),q.size())&&b->bus.pendingBoardWrite&&b->bus.ppu.hasPendingOamHalfCopy());
  a->bus.ppu.clock();assert(!a->bus.ppu.hasPendingOamHalfCopy()&&b->bus.ppu.hasPendingOamHalfCopy());
  b->bus.ppu.clock();assert(!b->bus.ppu.hasPendingOamHalfCopy());
  a->bus.clock();b->bus.clock();assert(!a->bus.pendingBoardWrite&&!b->bus.pendingBoardWrite);
  assert(step(a.get(),33333)==step(b.get(),33333));stateChecks++;
 }
 // Host mute, then deterministic reenable on actual live APU state.
 {auto a=create(),b=create();step(a.get(),150000);
  ciphernes_set_audio_enabled(a.get(),0);assert(step(a.get(),30000).empty());
  auto q=save(a.get());assert(q[4]==28&&ciphernes_load_state(b.get(),q.data(),q.size()));
  ciphernes_set_audio_enabled(a.get(),1);ciphernes_set_audio_enabled(b.get(),1);
  assert(step(a.get(),90000)==step(b.get(),90000));stateChecks++;
  ciphernes_set_audio_sample_rate(a.get(),48000);ciphernes_set_audio_sample_rate(b.get(),48000);assert(step(a.get(),180123)==step(b.get(),180123));stateChecks++;
 }
 // Prior board state must not leak to a new hard-loaded ordinary cartridge.
 {auto a=create(),b=create();step(a.get(),120000);
  auto rom=fixture();assert(ciphernes_load_rom_image(a.get(),rom.data(),rom.size(),"nes001_synthetic_tone.nes"));
  assert(save(a.get())[4]==28);assert(step(a.get(),180000)==step(b.get(),180000));stateChecks++;
 }
 printf("ordinary NES-001 actual synthetic control: %u sample rates, %u deterministic state/migration/mute/reload results, %u malformed-state rejects; PAL/Dendy/mapper expansion remain unchanged model\n",rates,stateChecks,badChecks);
}
