// ROM-free CRAM read/write overlap: the n+1 forced-blank colour pulse on a
// 2C02 is one pixel, not four. Snapshot between every pair of affected dots.
// Includes mirror, wrap, same-value, non-CRAM, tint, grey and domain controls.
#include "ppu2C02.h"
#include "cartridge.h"
#include <array>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <cassert>
#include <memory>
static void at(PPU2C02 &p,int y,int x){for(int i=0;i<100000;i++){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}std::abort();}
static void init(PPU2C02&p,int kind,const std::shared_ptr<Cartridge>&b){p.setTimingRegion(kind==3?0:static_cast<uint8_t>(kind));if(kind==3)p.connectCartridge(b);p.reset();p.setCompositeCapture(true);}
static void beamWrite(PPU2C02&p,int t,int reg,int data){at(p,4,t+1);p.cpuWrite(reg,static_cast<uint8_t>(data));}
static void address(PPU2C02&p,int t,int v){beamWrite(p,t,6,v>>8);beamWrite(p,t+12,6,v&255);}
static uint32_t steady(int kind,const std::shared_ptr<Cartridge>&b,int colour,int mask){PPU2C02 p;init(p,kind,b);p.ppuWrite(0x3F00,colour);p.cpuWrite(1,mask);at(p,4,145);return p.getFrame()[4*256+130];}
static void frozen(PPU2C02&p,std::vector<uint8_t>&s){p.saveState(s);p.saveVideoPipeline(s);}
static void restore(PPU2C02&p,const std::vector<uint8_t>&s){const uint8_t*q=s.data();const uint8_t*e=q+s.size();assert(p.loadState(q,e)&&p.loadVideoPipeline(q,e,true)&&q==e);}
int main(){
 std::vector<uint8_t> cart(16+32768+8192,0);cart[0]='N';cart[1]='E';cart[2]='S';cart[3]=26;cart[4]=2;cart[5]=1;cart[6]=0x30;cart[7]=0x69;cart[13]=2;
 {std::ofstream f("cram_synth_vs.bin",std::ios::binary);f.write(reinterpret_cast<char*>(cart.data()),cart.size());}
 auto board=std::make_shared<Cartridge>("cram_synth_vs.bin");std::remove("cram_synth_vs.bin");assert(board->imageValid()&&board->isVsUniSystem());
 const int targets[]={0x3f00,0x3f01,0x3f04,0x3f0f,0x3f10,0x3f14,0x3f1f,0x3f20,0x3f3e,0x3fff,0x2000};
 unsigned wrong=0,restoredWrong=0,samples=0,cuts=0,edgeFailures=0;
 for(int kind=0;kind<4;kind++)for(int i=0;i<144;i++){
  const int target=targets[i%11],inc=(i/11)&1,old=std::array<int,3>{0x12,0x26,0x07}[i%3];
  const int neo=(i>=132 && i%2)?old:std::array<int,3>{0x31,0x15,0x2b}[i%3],mono=(i/22)&1,tint=(i/3)%8,mask=tint*32+mono,wh=155+i%3;
  const auto oldRGB=steady(kind,board,old,mask),newRGB=steady(kind,board,neo,mask);
  auto p=std::make_unique<PPU2C02>();init(*p,kind,board);
  beamWrite(*p,0,0,inc*4);beamWrite(*p,12,1,mask);address(*p,24,0x3f00);beamWrite(*p,48,7,old);address(*p,60,target);beamWrite(*p,84,7,old);beamWrite(*p,96,7,old);address(*p,108,target);beamWrite(*p,wh,7,neo);
  std::array<std::unique_ptr<PPU2C02>,7> states{};
  for(int k=0;k<20;k++){
   if(k<int(states.size())){std::vector<uint8_t>s;frozen(*p,s);auto&r=states[k];r=std::make_unique<PPU2C02>();init(*r,kind,board);restore(*r,s);++cuts;}
   const int x=p->currentCycle()-1-PPU2C02::VideoOutputDelay;assert(x>=0&&x<256);
   p->clock();const int idx=4*256+x;const uint16_t obs=p->getCompositeCodes()[idx]&511;const auto rgb=p->getFrame()[idx];
   bool painted=target!=0x2000 && x>=wh+(kind==0?5:2) && ((inc&&target!=0x3fff)||x<wh+6);
   const int colour=painted?neo:old;
   if(obs!=unsigned((mono?(colour&0x30):colour)|(tint<<6))||rgb!=(painted?newRGB:oldRGB)){
    if(!wrong)std::fprintf(stderr,"at region=%d case=%d x=%d actual=%03x expected=%03x RGB=%08x wanted=%08x\n",kind,i,x,obs,(mono?(colour&0x30):colour)|(tint<<6),rgb,painted?newRGB:oldRGB);
    ++wrong;
   }
   for(auto&r:states)if(r){r->clock();if((r->getCompositeCodes()[idx]&511)!=obs||r->getFrame()[idx]!=rgb)++restoredWrong;}
   ++samples;
  }
 }
 PPU2C02 p; std::array<uint8_t,3> tags{0,31,11};
 auto allowed=[&](){const uint8_t*s=tags.data();return p.loadVideoPipeline(s,s+tags.size(),true);};
 for(int byte=0;byte<256;++byte){tags[2]=static_cast<uint8_t>(byte);bool ok=(byte<32||(byte>=128&&byte<192));if(allowed()!=ok)++edgeFailures;}
 std::printf("%u raw/ARGB samples, %u state cuts: %u direct or RGB mismatches, %u post-restore mismatches, %u invalid-tag/migration mismatches. NTSC/PAL/Dendy/VS.\n",samples,cuts,wrong,restoredWrong,edgeFailures);return (wrong||restoredWrong||edgeFailures)?1:0;
}
