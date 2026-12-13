#include "cartridge.h"
#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <memory>
static void fixture(const char*path,bool vs,bool explicit2){
 std::vector<uint8_t>b(16+32768+8192,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=1;b[6]=0x30;b[7]=0x60|(vs?1:0)|(explicit2?8:0);b[13]=explicit2?2:0;
 std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
 fixture("home.nes",false,false);fixture("legacyvs.nes",true,false);fixture("explicitvs.nes",true,true);
 for(auto name:{"home.nes","legacyvs.nes","explicitvs.nes"}){
  auto cart=std::make_shared<Cartridge>(name);assert(cart->imageValid());PPU2C02 p;p.connectCartridge(cart);p.reset();p.cpuWrite(1,0x18);
  if(cart->isVsUniSystem()){p.restorePendingOddFrameSkip(true);assert(!p.pendingOddFrameSkip());}
  auto frame=[&](){p.frame_complete=false;unsigned n=0;while(!p.frame_complete){p.clock();assert(++n<=89342);}return n;};
  frame();unsigned a=frame(),b=frame();
  printf("%s %u %u\n",name,a,b);
  if(cart->isVsUniSystem())assert(a==89342&&b==89342);
  else assert((a==89341&&b==89342)||(a==89342&&b==89341));
 }
 for(auto f:{"home.nes","legacyvs.nes","explicitvs.nes"})std::remove(f);
 puts("PASS recognized RGB boards maintain full frame length regardless of known palette; home odd-frame shortening preserved");
}
