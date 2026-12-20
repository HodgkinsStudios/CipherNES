#include <array>
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <vector>
#define private public
#include "ppu2C02.h"
#undef private
#include "cartridge.h"
static void at(PPU2C02&p,int y,int x){for(int i=0;i<115000;i++){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}std::abort();}
static void init(PPU2C02&p,const std::shared_ptr<Cartridge>&c,int model){p.reset();p.connectCartridge(c);p.setTimingRegion(model==3?0:model);p.vsRgbTiming=model==3;p.setCompositeCapture(true);p.oam.fill(0xfe);for(int i=0;i<32;i++)p.ppuWrite(0x3f00+i,i%4?0x16:0x21);}
int main(){
 std::vector<uint8_t> rom(16+16384+8192);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;rom[5]=1;
 std::fill(rom.begin()+16+16384,rom.end(),0xff);
 auto path=std::filesystem::temp_directory_path()/("cipher-first-bg-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".nes");
 {std::ofstream s(path,std::ios::binary);s.write(reinterpret_cast<char*>(rom.data()),rom.size());if(!s)return 2;}
 auto c=std::make_shared<Cartridge>(path.string());std::filesystem::remove(path);if(!c->imageValid())return 2;
 unsigned cases=0,pixels=0,errors=0,otherErr=0,pipelineErr=0;
 for(int model=0;model<4;model++)for(int m:{0x0a,0x1e,0x08,0x1a,0x18,0x00,0x2b})for(int fine=0;fine<8;fine++){
   PPU2C02 p;init(p,c,model);
   for(int field=0;field<2;field++){
    at(p,245,100);p.cpuWrite(6,0);p.cpuWrite(6,0);p.cpuWrite(5,fine);p.cpuWrite(5,0);p.cpuWrite(1,m);
    at(p,p.preRenderLine(),339);
    // Preserve the real divider/skip and in-flight video output across a core save taken on either frame parity.
    std::vector<uint8_t> s;p.saveState(s);p.saveVideoPipeline(s);const uint8_t*cur=s.data();
    PPU2C02 q;init(q,c,model);if(!q.loadState(cur,s.data()+s.size())||!q.loadVideoPipeline(cur,s.data()+s.size(),true))return 3;
    q.restorePendingOddFrameSkip(p.pendingOddFrameSkip());
    at(p,2,0);at(q,2,0);
    for(int y=0;y<=1;y++)for(int x=0;x<256;x++){
      const bool ink=(m&8)&&(x>=8||(m&2))&&(model!=0||y>0||x>0);
      const int want=(ink?0x16:0x21)&((m&1)?0x30:0x3f);
      const auto code=p.getCompositeCodes()[256*y+x]&63;
      const bool palBlank=model==1&&(y==0||x<2||x>=254);
      const auto argb=palBlank?0xff000000u:p.palette_color_cache[ink?3:0];
      if(code!=want||p.getFrame()[256*y+x]!=argb){errors++;if(x||y||model)otherErr++;}
      if(code!=(q.getCompositeCodes()[256*y+x]&63)||p.getFrame()[256*y+x]!=q.getFrame()[256*y+x])pipelineErr++;
      pixels++;
    }cases++;
   }
 }
 // Direct-palette output in forced blank is a separate path. This reproduces the first pixel without rendering.
 PPU2C02 blank;init(blank,c,0);at(blank,245,0);blank.cpuWrite(6,0x3f);blank.cpuWrite(6,1);at(blank,1,0);
 if((blank.getCompositeCodes()[0]&63)!=0x16)otherErr++;
 std::printf("%u input/regional/parity cases, %u emitted raw+ARGB pixels; mismatches %u (outside measured NTSC top-left %u), restored mismatches %u.\n",cases,pixels,errors,otherErr,pipelineErr);
 return (errors||otherErr||pipelineErr)?1:0;
}
