#include "ppu2C02.h"
#include "cartridge.h"
#include <vector>
#include <array>
#include <cassert>
#include <cstdio>
#include <memory>
#include <fstream>
#include <algorithm>
static void at(PPU2C02&p,int y,int x){for(int i=0;i<115000;i++){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}std::abort();}
static void setup(PPU2C02&pp,const std::shared_ptr<Cartridge>&board,int region,int mask){
 pp.connectCartridge(board);pp.setTimingRegion(region);pp.reset();pp.oam.fill(0xfe);pp.setCompositeCapture(true);
 for(unsigned i=0;i<32;i++)pp.ppuWrite(0x3f00+i,uint8_t(i%4==0?0x21:0x16));
 for(unsigned i=0;i<0x1000;i++)pp.ppuWrite(0x2000+i,0);
 at(pp,245,40);pp.cpuWrite(5,0);pp.cpuWrite(5,0);pp.cpuWrite(1,mask);
}
int main(){
 std::vector<uint8_t> rom(16+16384+8192);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;rom[5]=1;
 std::fill(rom.begin()+16+16384,rom.end(),0xff);
 {std::ofstream fs("anonymous_synthetic_bg_bitmap.nes",std::ios::binary);fs.write(reinterpret_cast<const char*>(rom.data()),rom.size());assert(fs);}
 auto board=std::make_shared<Cartridge>("anonymous_synthetic_bg_bitmap.nes");std::remove("anonymous_synthetic_bg_bitmap.nes");assert(board->imageValid());
 unsigned nums=0;
 for(int region=0;region<3;++region)for(int from:{0x1e,0x16,0x0a})for(int dot:{80,81,82,127,180})for(int save=0;save<=3;++save){
   int to=(from^0x08)&0xff;
   PPU2C02 p;setup(p,board,region,from);
   at(p,2,dot);p.cpuWrite(1,to);
   for(int k=0;k<save;++k)p.clock();
   std::vector<uint8_t> state;p.saveState(state);p.saveVideoPipeline(state);
   PPU2C02 restore;setup(restore,board,region,from);
   auto*b=state.data();const uint8_t*begin=b,*end=b+state.size();
   assert(restore.loadState(begin,end)&&restore.loadVideoPipeline(begin,end,true)&&begin==end);
   at(p,2,dot+14);at(restore,2,dot+14);
   // Only evaluate samples still in flight or after the snapshot; the current
   // frame's prior displayed origin is not part of serialized output.
   const int boundary=dot+(region==0&&(from&0x10)?0:2);
   for(int x=std::max(dot-1,dot+save-4);x<dot+9;++x){
    const bool ink=x<boundary?(from&0x08):(to&0x08);
    const unsigned want=ink?0x16:0x21;
    const auto ix=2*256+x;
    const auto out=p.getCompositeCodes()[ix]&63;
    if(out!=want || (restore.getCompositeCodes()[ix]&63)!=want || p.getFrame()[ix]!=restore.getFrame()[ix]){
     std::printf("FAIL region %d from %02X write dot %d restore after %d emission x=%d live=%02x restored=%02x expected=%02x\n",region,from,dot,save,x,unsigned(out),unsigned(restore.getCompositeCodes()[ix]&63),want);return 1;
    }
    nums++;
   }
 }
 printf("PASS %u exact BG-only fall+rise and forced-blank/Dendy/PAL samples across 180 restore cutpoints\n",nums);
}
