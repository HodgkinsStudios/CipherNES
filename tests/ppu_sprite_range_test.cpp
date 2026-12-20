#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <vector>
// A white-box native unit fixture constructs previously retained OAM2
// fields without pretending they are all reachable from one game. External
// addresses and data are checked independently of the FIFO admission result.
#define private public
#include "ppu2C02.h"
#undef private
#include "cartridge.h"
static uint8_t byteAt(uint16_t a){return uint8_t(1u+((a*13u+(a>>8)*29u+19u)%255));}
static uint8_t rev8(uint8_t z){unsigned r=0;for(int j=0;j<8;j++)r=(r<<1)|((z>>j)&1);return r;}
int main() {
  std::vector<uint8_t> mem(16+16384+8192,0);mem[0]='N';mem[1]='E';mem[2]='S';mem[3]=26;mem[4]=1;mem[5]=1;
  for(unsigned a=0;a<8192;a++)mem[16+16384+a]=byteAt(a);
  auto path=std::filesystem::temp_directory_path()/("cipher-sprite-range-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".nes");
  {std::ofstream f(path,std::ios::binary);f.write((const char*)mem.data(),mem.size());assert(f.good());}auto c=std::make_shared<Cartridge>(path.string());std::filesystem::remove(path);assert(c->imageValid());
  unsigned cases=0,correct=0,admit=0,suppress=0,edge=0,other=0;
  for(int region=0;region<4;region++){
    PPU2C02 p;p.reset();p.connectCartridge(c);p.setTimingRegion(region==1?1:region==2?2:0);p.vsRgbTiming=region==3;p.mask.reg=0x1e;
    for(int sl : {-1,0,5,8,16,127,128,159,223,239}) for(int y=0;y<256;y++) for(int large=0;large<=1;large++) for(int fl=0;fl<4;fl++) for(int slot=0;slot<8;slot++){
     p.scanline=sl<0?p.preRenderLine():sl;
     const unsigned id=(slot*23u+unsigned(y)*37u+fl)&255;auto &s=p.sprite_scanline[slot];s.y=y;s.id=id;s.x=(y&1)?255:23;s.attr=(fl<<6);
     p.control.reg=(large?32:0)|((slot&1)?8:0);const int evalV=sl<0?5:sl;const unsigned H=large?16:8;
     const int dist=evalV-y;const bool yes=region || (dist>=0&&dist<int(H));unsigned row=unsigned(dist)&(H-1);if(fl&2)row=H-1-row;
     uint16_t addr=large?uint16_t((id&1)*4096+((id&254)+row/8)*16+row%8):uint16_t((slot&1)*4096+id*16+row);
     // Drive actual eight bus phases, including output on both reads even
     // when the input to the shifter was zeroed. No real ROM is shipped.
     for(unsigned i=0;i<8;i++){p.cycle=257+slot*8+i;p.clockPpuDataBus(sl);if(i==4||i==6)assert(p.ppu_address_bus==addr+(i==6?8:0));
       if(i==5||i==7)assert(uint8_t(p.ppu_address_bus)==byteAt(addr+(i==7?8:0)));}
     auto lo=yes?byteAt(addr):0,hi=yes?byteAt(addr+8):0;
     if(fl&1){lo=rev8(lo);hi=rev8(hi);}
     ++cases;if(p.sprite_shifter_pattern_lo[slot]==lo && p.sprite_shifter_pattern_hi[slot]==hi)++correct;
     if(region)++other;else if(yes){++admit;if(s.x==255)++edge;}else ++suppress;
    }
  }
  unsigned edgeCases=0,restores=0;
  for(int slot=0;slot<8;slot++)for(int y:{48,49,55,56,57})for(int e=256;e<=260;e++)for(bool reverse:{false,true}){
    const int firstDot=257+8*slot,transition=e+8*slot,sl=64; const bool fetchBig=(e<=258)^reverse;
    const int dy=sl-y;const bool accepted=dy>=0 && dy<(fetchBig?16:8);
    for(int saveAt:{1,3,5,7}) {
       PPU2C02 p,q;p.reset();q.reset();p.connectCartridge(c);q.connectCartridge(c);p.mask.reg=0x1e;p.scanline=sl;
       auto& o=p.sprite_scanline[slot];o.y=y;o.id=0x31;o.attr=0;o.x=0xff;bool cloned=false;
       for(int phase=0;phase<8;phase++){
          const int current=firstDot+phase;const bool big=(current>=transition)^reverse;
          p.cycle=current;p.control.reg=big?32:0;p.clockPpuDataBus(sl);
          if(cloned){q.cycle=current;q.control.reg=big?32:0;q.clockPpuDataBus(sl);assert(q.ppu_address_bus==p.ppu_address_bus);}
          if(phase==saveAt){
             std::vector<uint8_t> state;p.saveState(state);auto ptr=static_cast<const uint8_t*>(state.data());assert(q.loadState(ptr,ptr+state.size()));cloned=true;
          }
       }
       assert(accepted==bool(p.sprite_shifter_pattern_lo[slot]));
       assert(accepted==bool(p.sprite_shifter_pattern_hi[slot]));
       assert(p.sprite_shifter_pattern_lo==q.sprite_shifter_pattern_lo && p.sprite_shifter_pattern_hi==q.sprite_shifter_pattern_hi);
       ++restores;
    }
    ++edgeCases;
  }
  // Forced blank neither fetches nor wipes the currently loaded shifters.
  PPU2C02 blank;blank.reset();blank.connectCartridge(c);blank.mask.reg=0;blank.scanline=64;blank.sprite_shifter_pattern_lo.fill(0xa5);blank.sprite_shifter_pattern_hi.fill(0x5a);
  for(int dot=257;dot<=320;dot++){blank.cycle=dot;blank.clockPpuDataBus(64);}
  for(unsigned n=0;n<8;n++){assert(blank.sprite_shifter_pattern_lo[n]==0xa5&&blank.sprite_shifter_pattern_hi[n]==0x5a);}
  std::printf("%u intact dynamic-size cases agree with complete unmodified RP2C02G HBlank; %u mid-slot save/restore cases; forced-blank control passed.\n",edgeCases,restores);
  std::printf("sprite range %u/%u shifter pairs; %u NTSC admitted (%u at x=255), %u suppressed, %u untouched PAL/Dendy/Vs controls; every lower/upper external address and returned byte checked independently\n",correct,cases,admit,edge,suppress,other);
  return correct==cases?0:1;
}
