// ROM-free: all logical tint transitions, NTSC/PAL plus unchanged Dendy/Vs
// behavior. Includes grey, open-bus bits, both output paths, and migration of
// in-flight legacy mask fields. Generated Vs file contains only zero padding.
#include "cartridge.h"
#include "ppu2C02.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static unsigned indexAt(int x) {return 2u*256u+unsigned(x);}
static void at(PPU2C02& p,int dot){for(int i=0;i<200000;++i){if(p.currentScanline()==2&&p.currentCycle()==dot)return;p.clock();}assert(false);}
static void setup(PPU2C02& p, int reg, const std::shared_ptr<Cartridge>& board){p.setTimingRegion(reg==3?0:uint8_t(reg));if(reg==3)p.connectCartridge(board);p.reset();p.setCompositeCapture(true);p.ppuWrite(0x3f00,0x21);}
static void take(PPU2C02& p,std::vector<uint8_t>& s){p.saveState(s);p.saveVideoPipeline(s);}
static void load(PPU2C02& p,const std::vector<uint8_t>& s){const uint8_t* start=s.data();const uint8_t* end=start+s.size();assert(p.loadState(start,end)&&p.loadVideoPipeline(start,end,true)&&start==end);}
int main(){
 std::vector<uint8_t> cartFile(16+32768+8192,0);cartFile[0]='N';cartFile[1]='E';cartFile[2]='S';cartFile[3]=26;cartFile[4]=2;cartFile[5]=1;cartFile[6]=0x30;cartFile[7]=0x69;cartFile[13]=2;
 {std::ofstream s("edge_vs_test.nes",std::ios::binary);s.write(reinterpret_cast<const char*>(cartFile.data()),cartFile.size());}
 auto board=std::make_shared<Cartridge>("edge_vs_test.nes");assert(board->imageValid()&&board->isVsUniSystem());std::remove("edge_vs_test.nes");
 unsigned checks=0,restores=0;
 for(int region=0;region<4;region++){
  unsigned shades[16]{};
  for(int steady=0;steady<16;++steady){PPU2C02 p;setup(p,region,board);p.cpuWrite(1,uint8_t((steady/2<<5)|(steady&1)));at(p,40);p.clock();shades[steady]=p.getFrame()[indexAt(36)];}
  for(unsigned from=0;from<8;from++)for(unsigned to=0;to<8;to++)for(unsigned gray=0;gray<2;gray++)for(unsigned snapshot=0;snapshot<4;snapshot++){
   PPU2C02 p;setup(p,region,board);p.cpuWrite(1,(from<<5)|(1-gray));
   at(p,40);p.cpuWrite(1,(to<<5)|gray);
   assert(p.cpuRead(0)==((to<<5)|gray)); // normal CPU read sees driven I/O bus
   std::unique_ptr<PPU2C02> restored, legacy;
   for(unsigned elapsed=0;elapsed<6;elapsed++){
    if(elapsed==snapshot){
     std::vector<uint8_t> s;take(p,s);restored.reset(new PPU2C02);setup(*restored,region,board);load(*restored,s);
     if(region<2&&snapshot<3){s[1]=uint8_t((s[1]&0x1f)|(from<<5));legacy.reset(new PPU2C02);setup(*legacy,region,board);load(*legacy,s);}
     ++restores;
    }
    unsigned newTint=(region<2?((to&4)|((elapsed+1)*8>=15?to&3:from&3)):(elapsed>=3?to:from)); // PAL 19/10 has same integral boundary
    p.clock();unsigned i=indexAt(36+elapsed);unsigned raw=p.getCompositeCodes()[i];
    assert(((raw>>6)&7)==newTint);assert((raw&63)==(gray?0x20:0x21));
    assert(p.getFrame()[i]==shades[newTint*2+gray]);
    for(PPU2C02*q:{restored.get(),legacy.get()})if(q){q->clock();assert((q->getCompositeCodes()[i]&511)==(raw&511));assert(q->getFrame()[i]==p.getFrame()[i]);}
    ++checks;
   }
  }
 }
 std::printf("PASS %u visible raw/ARGB samples; %u state cutpoints; NTSC/PAL split, Vs/Dendy unchanged; RGB and palette, grayscale, mid-write migration, open bus.\n",checks,restores);
}
