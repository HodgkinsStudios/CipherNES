#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>
#define private public
#include "ppu2C02.h"
#undef private
#include "ciphernes_core.cpp"
static std::vector<uint8_t> state(CIPHERNES_Handle*h){
 std::vector<uint8_t>b(ciphernes_get_state_size(h));assert(!b.empty());
 assert(ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;
}
static void arm(PPU2C02&p,int y,int dist,bool later){
 p.mask.reg=0x1e;p.scanline=y;p.cycle=101;p.oam_addr=72;
 p.control.reg=0;p.oam_latch=uint8_t(y-dist);p.secondary_oam[0]=p.oam_latch;
 p.oam.fill(0xe0);p.secondary_oam_addr=0;p.sprite_eval_tick=0;p.oam_addr_overflowed=false;p.secondary_oam_full=false;p.ninth_sprite_found=false;
 p.cpuWrite(0,32);if(!later)p.pending_sprite_size_steps=1;
}
int main(){
 // Original synthetic, self-looping two-bank cart. No game payload.
 std::vector<uint8_t>rom(16+32768+8192,0xea);
 std::fill_n(rom.begin(),16,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=0x1a;
 rom[4]=2;rom[5]=1;rom[6]=0x10;
 rom[16+0x4000]=0x4c;rom[16+0x4001]=0;rom[16+0x4002]=0xc0;
 for(int x:{0x7ffa,0x7ffc,0x7ffe}){rom[16+x]=0;rom[17+x]=0xc0;}
 int phaseChecks=0,v28=0,v29=0,v30=0,negative=0;
 for(bool board:{false,true})for(bool later:{false,true})for(int y:{15,31,47})for(int dist:{8,12,15}){
  auto a=ciphernes_create(),b=ciphernes_create();
  assert(ciphernes_load_rom_image(a,rom.data(),rom.size(),"isolated_oam_test.nes"));
  assert(ciphernes_load_rom_image(b,rom.data(),rom.size(),"isolated_oam_test.nes"));
  const auto q=state(a);assert(q[4]==28&&ciphernes_load_state(b,q.data(),q.size())&&!b->bus.ppu.hasPendingOamHalfCopy());++v28;
  if(board){a->bus.pendingBoardWrite=true;a->bus.pendingBoardAddress=0x9000;a->bus.pendingBoardData=0x01;
   const auto l=state(a);assert(l[4]==29&&l[l.size()-4]==0xb2&&ciphernes_load_state(b,l.data(),l.size())&&b->bus.pendingBoardWrite);++v29;}
  arm(a->bus.ppu,y,dist,later);
  a->bus.ppu.clock();
  const auto m=state(a);assert(m[4]==(!later?30:board?29:28));
  if(!later){assert(a->bus.ppu.hasPendingOamHalfCopy());++v30;
    auto bad=m;bad[4]=board?29:28;assert(!ciphernes_load_state(b,bad.data(),bad.size()));++negative;
    bad=m;bad.pop_back();assert(!ciphernes_load_state(b,bad.data(),bad.size()));++negative;
  }
  assert(ciphernes_load_state(b,m.data(),m.size()));assert(b->bus.pendingBoardWrite==board);
  assert(b->bus.ppu.hasPendingOamHalfCopy()==!later);
  a->bus.ppu.clock();assert(a->bus.ppu.oam_addr==77&&!a->bus.ppu.hasPendingOamHalfCopy());
  if(!later)assert(b->bus.ppu.hasPendingOamHalfCopy()); // No shared latch.
  b->bus.ppu.clock();assert(b->bus.ppu.oam_addr==77&&!b->bus.ppu.hasPendingOamHalfCopy());
  assert(state(a)==state(b));++phaseChecks;
  ciphernes_destroy(a);ciphernes_destroy(b);
 }
 std::printf("v28 migrations=%d, v29 migrations=%d, v30 in-flight restores=%d, corrupt/incorrect-version rejects=%d, exact phase replays=%d\n",v28,v29,v30,negative,phaseChecks);
}
