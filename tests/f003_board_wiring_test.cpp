#include "Mappers/MapperMmc3Variant.h"
#include "cartridge.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>
#include <cstdio>
// Board-independent pin model from the F003 wiring diagram: PA12 to GND;
// PA11/PA10 select the MMC3 lower-half CHR output; CHR A11 is PRG A19.
// CHR-RAM connects directly to PPU A12..A0. No commercial ROM is required.
static void wr(MapperMmc3Variant& m,uint16_t a,uint8_t d){uint32_t v=0;m.cpuMapWrite(a,v,d);}
static uint32_t rd(MapperMmc3Variant& m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static void setreg(MapperMmc3Variant&m,uint8_t mode,unsigned reg,uint8_t v){wr(m,0x8000,uint8_t(mode|reg));wr(m,0x8001,v);}
static unsigned bankExpected(unsigned cm,unsigned pm,unsigned ppu,unsigned slot,const std::array<unsigned,8>& regs,unsigned count){
 unsigned reg=cm?2+((ppu>>10)&3):((ppu>>11)&1);
 unsigned outer=(regs[reg]&2)?64:0;
 unsigned inner=slot==3?63:slot==1?regs[7]&63:((slot==0)^bool(pm))?(regs[6]&63):62;
 return (outer|inner)%count;
}
static void edge(MapperMmc3Variant&m){for(unsigned j=0;j<16;++j)m.ppuAddressBus(0);for(unsigned j=0;j<16;++j)m.ppuAddressBus(0x1000);}
static void enable0(MapperMmc3Variant&m){wr(m,0xc000,0);wr(m,0xc001,0);wr(m,0xe001,0);}
int main(int argc,char**argv){
 unsigned checked=0,stateChecks=0,chrChecks=0,fixtureChecks=0;
 for(bool explicitBoard:{false,true})for(unsigned pages:{32u,128u}){
  if(!explicitBoard && pages!=128)continue;
  MapperMmc3Variant m(pages/2,0,245,explicitBoard);
  for(unsigned cm=0;cm<2;cm++)for(unsigned pm=0;pm<2;pm++)for(unsigned mask=0;mask<64;mask++){
   m.reset();std::array<unsigned,8>r{};
   for(unsigned q=0;q<6;q++)r[q]=unsigned(((mask>>q)&1)*2)|((q*41+mask*13)&0xFD);
   r[6]=(mask*17+11)&255;r[7]=(mask*13+39)&255;
   const unsigned mode=cm*128+pm*64;
   for(unsigned q=0;q<8;q++)setreg(m,mode,q,uint8_t(r[q]));
   for(unsigned ppu:{0u,0x400u,0x800u,0xc00u,0x1000u,0x1400u,0x1800u,0x1c00u,0x2000u,0x2c00u,0x3fffu}){
    m.ppuAddressBus(uint16_t(ppu));
    for(unsigned j=0;j<4;j++){
     unsigned a=0x8000+j*8192+0x1537;
     assert(rd(m,uint16_t(a))==bankExpected(cm,pm,ppu,j,r,pages)*8192+0x1537);checked++;
    }
    if(ppu<0x2000){for(unsigned a=ppu;a<ppu+1024;a+=127){uint32_t x,y;assert(m.ppuMapRead(a,x)&&x==a&&m.ppuMapWrite(a,y,0x99)&&y==a);chrChecks+=2;}}
    std::vector<uint8_t>s;m.saveState(s);MapperMmc3Variant n(pages/2,0,245,explicitBoard);const uint8_t*p=s.data();assert(n.loadState(p,s.data()+s.size())&&p==s.data()+s.size());
    for(unsigned j=0;j<4;j++){const uint16_t a=uint16_t(0x8000+j*8192);assert(rd(m,a)==rd(n,a));stateChecks++;}
   }
   enable0(m);for(int k=0;k<6;++k){edge(m);assert(!m.irqState());checked++;}
  }
 }
 // Smaller legacy assignments retain original MMC3 A12 behavior; explicit
 // NES2 declaration of the same physical F003 geometry does not.
 MapperMmc3Variant legacy(16,0,245);enable0(legacy);edge(legacy);assert(legacy.irqState());checked++;
 // Generate synthetic page-index observable files through the real cartridge loader.
 for(bool nes2:{false,true})for(unsigned prg:{16u,64u}){
  std::vector<uint8_t>b(16+prg*16384,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=uint8_t(prg);b[6]=0x50;b[7]=uint8_t(0xf0|(nes2?8:0));if(nes2){b[10]=0x70;b[11]=7;}
  for(unsigned i=0;i<prg*2;i++)std::fill(b.begin()+16+i*8192,b.begin()+16+(i+1)*8192,uint8_t(i));
  const auto f=std::filesystem::temp_directory_path()/("cn-f003-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".nes");
  {std::ofstream x(f,std::ios::binary);x.write(reinterpret_cast<const char*>(b.data()),b.size());}
  Cartridge c(f.string());std::filesystem::remove(f);assert(c.imageValid()&&c.mapperId()==245);uint8_t v;
  assert(c.cpuWrite(0x8000,0));assert(c.cpuWrite(0x8001,0));assert(c.cpuWrite(0x8000,1));assert(c.cpuWrite(0x8001,2));c.ppuAddressBus(0x800);assert(c.cpuRead(0xe000,v));assert(v==uint8_t(prg==64?127:31));fixtureChecks++;
  c.ppuAddressBus(0);assert(c.cpuRead(0xe000,v));assert(v==uint8_t(prg==64?63:31));fixtureChecks++;
  for(uint16_t a:{0u,0x1234u,0x1fffu}){assert(c.ppuWrite(a,uint8_t(a>>4))&&c.ppuRead(a,v)&&v==uint8_t(a>>4));fixtureChecks++;}
 }
 if(argc==2){std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t>b(std::istreambuf_iterator<char>(f),{});const uint8_t*p=b.data();MapperMmc3Variant m(64,0,245);assert(m.loadState(p,b.data()+b.size())&&p==b.data()+b.size());assert(!m.irqState());assert(rd(m,0xe000)==63*8192);for(int j=0;j<4;j++){edge(m);assert(!m.irqState());}++stateChecks; }
 printf("F003 checks: %u PRG/IRQ, %u CHR RAM, %u serialized PRG, %u normal loader. Legacy small-board IRQ unchanged.\n",checked,chrChecks,stateChecks,fixtureChecks);
}
