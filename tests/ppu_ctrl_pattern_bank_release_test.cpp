#include <array>
#include <algorithm>
#include <vector>
#include <memory>
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <string>
#define private public
#include "ppu2C02.h"
#undef private
static void cfg(PPU2C02&p,int r){p.reset();p.setTimingRegion(r==1?1:r==2?2:0);p.vsRgbTiming=r==3;}
int main(int n,char**v){
 unsigned obs=0,mis=0,saves=0,rf=0,oc=0,non=0; if(n==2){
 FILE*f=fopen(v[1],"r");char h[1024];fgets(h,1024,f);int m,old,news,wh,mphase,wphase,width,rel,sh,sub,obg,osp,bg,sp,phy,rd,ale,obr;unsigned addr;
 while(fscanf(f,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%x,%d,%d,%d\n",&m,&old,&news,&wh,&mphase,&wphase,&width,&rel,&sh,&sub,&obg,&osp,&bg,&sp,&phy,&addr,&rd,&ale,&obr)==19){
  if(mphase!=1 || (addr&8192) || !rd)continue;PPU2C02 p;cfg(p,0);p.control.reg=old;p.mask.reg=0x1e;p.scanline=30;p.cycle=wh-8;while(p.cycle<=wh)p.clock();p.cpuWrite(0,news);while(p.cycle<=sh)p.clock();obs++;if(((p.ppu_address_bus>>12)&1)!=phy)mis++;
 }fclose(f);printf("Independently supplied ASIC pattern-read pin samples=%u mismatches=%u\n",obs,mis);}
 // Frozen package-pin aperture from the separate gate sweep. There is no
 // file dependency for normal project CTest/compile-and-run invocations.
 unsigned regularReads=0, bankFailures=0, ignore16=0;
 for (int wh: {80,81,82,83,84,85,86,87,260,261,262,263,264,265,266,267})
 for (int initial : {0,8,16,24}) for (int after : {0,8,16,24})
 for (bool tall : {false,true}) {
   PPU2C02 p;cfg(p,0);p.control.reg=uint8_t(initial|(tall?32:0));
   p.mask.reg=0x1e;p.scanline=30;p.cycle=wh-8;
   while(p.cycle<=wh)p.clock();
   p.cpuWrite(0,uint8_t(after|(tall?32:0)));
   for(int d=1; d<=6; ++d){int h=p.cycle;int slot=(h>=257&&h<=320)?(h-257)>>3:0;
    unsigned tile=p.sprite_scanline[slot].id; p.clock();
    if((h&7)!=6&&(h&7)!=0)continue;
    bool spr=h>=257&&h<=320;if(spr&&tall)++ignore16;
    bool expected=spr&&tall ? (tile&1) : (((d<3?initial:after)&(spr?8:16))!=0);
    if(bool(p.ppu_address_bus&0x1000u)!=expected)++bankFailures;++regularReads;
   }
 }
 printf("Nominal independently frozen PA12/CHR apertures=%u, 8x16 negative reads=%u, incorrect package bank=%u\n",regularReads,ignore16,bankFailures);
 mis+=bankFailures;
 // Frozen pin rule: with nominal RP2A03 M2 at H+1 half clock and writing
 // 3 half-ticks later, the package CHR PA12 value is old on H+1,H+2,
 // new on H+3. Existing non-2C02 cores retain their normal fetch behavior.
 for(int region=0;region<4;region++)for(int wh:{35,36,37,38,39,43,44,45,46,47,259,260,261,262,263,267,268,269,270,271,323,324,325,326,327})
 for(int initial:{0,8,16,24,32,40,48,56})for(int target:{0,8,16,24,32,40,48,56})for(int save=0;save<4;save++){
   PPU2C02 p,q;cfg(p,region);cfg(q,region);p.control.reg=initial;p.mask.reg=0x1e;p.scanline=30;p.cycle=wh-9;while(p.cycle<=wh)p.clock();p.cpuWrite(0,0x80|target);int obsq=-1;
   for(int dot=0;dot<=5;dot++){
    if(dot==save){std::vector<uint8_t> blob;p.saveState(blob);auto*v=(const uint8_t*)blob.data();assert(q.loadState(v,v+blob.size()));assert(v==blob.data()+blob.size());obsq=dot;++saves;}
    auto check=[&](const PPU2C02& z){int expectsize=region||dot>=2?target:initial, expectp=region||dot>=3?target:initial;++oc;if((z.control.reg&0x38)!=((expectsize&32)|(expectp&24)))++non;if(!z.control.enable_nmi)++non;};
    check(p);if(obsq>=0){check(q);if(p.ppu_address_bus!=q.ppu_address_bus)++rf;}
    if(dot<5){p.clock();if(obsq>=0)q.clock();}
   }
 }
 printf("PPUCTRL non-video + independent size/apply checks=%u mismatches=%u, mid-write saves=%u pin restore mismatches=%u\n",oc,non,saves,rf);
 return mis||non||rf;
}
