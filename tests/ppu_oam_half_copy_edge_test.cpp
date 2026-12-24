#include <array>
#include <memory>
#include <vector>
#include <cstdint>
#include <cstdio>
#define private public
#include "ppu2C02.h"
#undef private
int main(){
 unsigned pass=0, fail=0;
 // Seed the observable state at the reduced hardware witness (not guest code).
 // Use independent phase controls on the size bit latch, with arbitrary
 // producer character data and several coordinate choices.
 for (int line:{15,31,47}) for(int oldDistance:{8,11,15,16}) 
 for(int release:{-1,0,1,2}) for(bool liveInside:{false,true}){
   auto q=std::make_unique<PPU2C02>();auto&p=*q;
   p.reset();p.setTimingRegion(0);p.mask.reg=0x1e;
   p.scanline=line;p.cycle=101;p.oam_addr=72;
   p.oam_latch=uint8_t(line-oldDistance);p.secondary_oam[0]=p.oam_latch;
   p.oam.fill(0xe0);p.oam[72]=liveInside?uint8_t(line-11):0xe0;
   p.control.reg=0;p.secondary_oam_addr=0;p.sprite_eval_tick=0;
   if(release>=0){p.cpuWrite(0,32); if(release==0)p.pending_sprite_size_steps=1;}
   p.clock();
   std::vector<uint8_t> blob;p.saveState(blob);
   auto r=std::make_unique<PPU2C02>();r->reset();
   auto* ptr=(const uint8_t*)blob.data();
   const bool valid=r->loadState(ptr,ptr+blob.size()) && ptr==blob.data()+blob.size();
   if(release==2){p.pending_sprite_size_steps=0; r->pending_sprite_size_steps=0;}
   p.clock();r->clock(); 
   const bool copy=liveInside&&(release==0||release==1);
   const bool extra=!liveInside&&(release==0||release==1)&&oldDistance<=15;
   const unsigned expected=copy?73:extra?77:76;
   const bool deterministic=valid&&p.oam_addr==r->oam_addr&&p.secondary_oam==r->secondary_oam&&p.sprite_eval_tick==r->sprite_eval_tick;
   const bool ok=deterministic&&p.oam_addr==expected;
   if(ok)++pass;else{++fail;std::printf("FAIL y=%d distance=%d release=%d live=%d observed=%u expected=%u replay=%d\n",line,oldDistance,release,liveInside,p.oam_addr,expected,deterministic);}
 }
 std::printf("total=%u pass=%u fail=%u\n",fail+pass,pass,fail);
 return fail?1:0;
}
