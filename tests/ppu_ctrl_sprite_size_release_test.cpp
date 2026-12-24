#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
#define private public
#include "ppu2C02.h"
#undef private
static void profile(PPU2C02& p,int r){p.reset();p.setTimingRegion(r==1?1:r==2?2:0);p.vsRgbTiming=r==3;}
int main(){
 unsigned states=0,apertures=0,outputs=0,bad=0,side=0,lines=0;
 // Independent RP2C02G (nominal reset) has M2↑ at H+1 half-tick;
 // O8_16 holds throughout write and transfers at terminal M2↓ on H+2.
 for(int region=0;region<4;region++)for(int dir=0;dir<2;dir++)
 for(int h: {0,63,64,65,66,67,70,71,72,73,126,255,256,257,258,259,260,261,262,263,264,265,295,296,318,319,320,337,338})
 for(int y: {0,15,127,239,241})for(int save:{0,1,2})for(bool maskWrite:{false,true}){
   PPU2C02 p,q;profile(p,region);profile(q,region);
   p.scanline=y;p.cycle=h+1;p.control.reg=uint8_t(dir?0:32);
   p.mask.reg=0; if(maskWrite)p.cpuWrite(1,0x41);
   p.cpuWrite(0,uint8_t(dir?0xa0:0x80));
   auto check=[&](const PPU2C02& z,int dot){++outputs;unsigned want=uint8_t(region||dot>=2 ? dir:!dir);if(z.control.sprite_size!=want)++bad;if(!z.control.enable_nmi)++side;};
   bool cloned=false;
   for(int dots=0;dots<=4;dots++){
    check(p,dots);if(cloned){check(q,dots);if(p.mask.reg!=q.mask.reg)++side;}
    if(dots==save){std::vector<uint8_t>s;p.saveState(s);auto*next=(const uint8_t*)s.data();if(!q.loadState(next,next+s.size())||next!=s.data()+s.size())++side;cloned=true;check(q,dots);++states;}
    if(dots!=4){p.clock();if(cloned)q.clock();}
   }++apertures;
 }
 // Exercise the actual OAM comparator on the odd/read + even/evaluate path,
 // using y exactly eight apart (out of 8px range but inside 16px).
 for(int half=0;half<3;half++)for(int d=0;d<2;d++){
   PPU2C02 p;profile(p,0);p.control.reg=d?0:32;p.mask.reg=0x1e;p.scanline=15;
   p.cycle=66-half;
   p.oam.fill(0xff);p.oam[0]=7;p.oam[1]=0x40;p.oam[2]=0;p.oam[3]=0x18;
   p.oam_addr=0;p.oam_latch=7;p.secondary_oam_addr=0;p.sprite_eval_tick=0;
   p.cpuWrite(0,d?32:0);
   while(p.cycle<=66)p.clock();
   const bool admitted=p.sprite_eval_tick==1;const bool newSizeAtCompare=half>=1;
   if(admitted!=(newSizeAtCompare?bool(d):!d))++bad;++lines;
 }
 printf("cases=%u observations=%u save_restores=%u range_frontiers=%u mismatches=%u unrelated_errors=%u layout=%zu\n",apertures,outputs,states,lines,bad,side,sizeof(PPU2C02));
 return bad||side;
}
