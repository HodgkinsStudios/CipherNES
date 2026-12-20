#include "ppu2C02.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <memory>
// ROM-free: a PPU with no CHR backing supplies zero on every pattern read.
// Every nametable byte has high bits set. A false pattern-plane read from
// CIRAM therefore lights pixels which are physically impossible on this bus.
static void at(PPU2C02 &p,int y,int x){for(unsigned n=0;n<110000;n++){if(p.currentScanline()==y && p.currentCycle()==x)return;p.clock();}std::abort();}
static void init(PPU2C02 &p,int region){p.reset();p.setTimingRegion(region);p.setCompositeCapture(true);}
int main(){
 unsigned wrong=0,total=0,restoredWrong=0,episodes=0,controlPixels=0;
 for(int region: {0,1})for(int pattern: {0,1})for(int group: {0,5,15,23,29,30,31,40,41})
 for(int phase: {4,6})for(int crop: {0,1,2,3}){
  const int readDot=2+group*8+phase;                 // phases 4,6 = low/high CHR read
  PPU2C02 p;init(p,region);p.oam.fill(0xfe);
  for(unsigned a=0x2000;a<0x3000;a++)p.ppuWrite(a,0xff);
  p.ppuWrite(0x20fb,0xdf);
  for(unsigned j=0;j<32;j++)p.ppuWrite(0x3f00+j,j%4?0x20:0x0f);
  at(p,66,0);p.cpuWrite(0,pattern?0x10:0);
  at(p,66,5);p.cpuWrite(1,0x0a);
  at(p,68,325); p.cpuWrite(6,0x20);
  at(p,69,readDot-2); p.cpuWrite(6,0xff);             // actual guest-timed transfer
  for(int k=0;k<crop;k++)p.clock();
  std::vector<uint8_t>s;p.saveState(s);const uint8_t*cur=s.data();PPU2C02 restored;init(restored,region);
  if(!restored.loadState(cur,s.data()+s.size()))return 3;
  at(p,71,0);at(restored,71,0);
  // Compare pixels after the save point, including the two prefetch groups reaching y70.
  int py=group<32?69:70;
  int x0=group<32?group*8+15:(group-40)*8; 
  if(group==30||group==31) x0=249; // last two fetch slots only if their data reaches visible picture
  // Framebuffers are not part of the save state; check only pixels subsequently emitted.
  const int first=(py==69)?std::max({2,x0-9,readDot-2+crop}):std::max(2,x0-9);
  for(int x=first;x<std::min(254,x0+13);++x){
   auto pi=py*256+x;auto v=p.getCompositeCodes()[pi]&63;
   if(v!=0x0f)wrong++;if((restored.getCompositeCodes()[pi]&63)!=0x0f)restoredWrong++;++total;
  }++episodes;
 }
 std::printf("%u combined NTSC/PAL low/high BG-read episodes; %u raw pixels checked; impossible CIRAM-coloured pixels %u / restored %u.\n",episodes,total,wrong,restoredWrong);return wrong||restoredWrong;
}
