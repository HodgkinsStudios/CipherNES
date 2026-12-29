#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>

// Kǎshèng A9461 MMC3-clone: separate extended register decode and
// outer 128 KiB bank pins. https://www.nesdev.org/wiki/INES_Mapper_219
class MapperA9461_219 final:public Mapper{
public:
 MapperA9461_219(uint16_t p,uint16_t c):Mapper(p,c),core(p,c,0){reset();}
 static bool geometry(uint16_t p,uint16_t c,uint8_t sub){return sub==0&&p>=8&&p<=32&&!(p&(p-1u))&&c>=16&&c<=64&&!(c&(c-1u));}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{outer=3;mode=index=latch=0;prg={0,1,14,15};chr={0,1,2,3,4,5,6,7};core.reset();}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;unsigned b;
  if(mode&0x20u)b=prg[(a>>13)&3u];
  else{uint32_t x;if(!core.cpuMapRead(a,x))return false;b=x>>13;}
  m=(((unsigned(outer)*16u)|(b&15u))&(prgBanks*2u-1u))*8192u+(a&0x1fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x5000&&a<0x8000){
   if((a&0x5003u)==0x5002u)outer=uint8_t((outer&2u)|(d&1u));
   else if((a&0x5003u)==0x5003u)outer=uint8_t((outer&1u)|((d>>4)&2u));
   else return false;
   m=0;return true;
  }
  if(a<0x8000)return false;
  if((a&0xe003u)==0x8002u){mode=d;index=d&0x3fu;if(!(mode&0x20u))core.cpuMapWrite(0x8000,m,d);m=0;return true;}
  if((a&0xe003u)==0x8000u){index=d&0x3fu;if(!(mode&0x20u))core.cpuMapWrite(0x8000,m,d);m=0;return true;}
  if((a&0xe001u)==0x8001u&&mode&0x20u){
    if(index>=0x23u&&index<=0x26u){unsigned v=(d>>2)&15u,rev=0;for(unsigned i=0;i<4;++i)rev|=((v>>i)&1u)<<(3-i);prg[6u-(index&7u)]=uint8_t(rev);}
    else if(index>=8u&&index<=0x1eu&&!(index&1u))latch=d&7u;
    else if(index>=9u&&index<=0x0fu&&(index&1u)){
      const unsigned slot=(index-9u)>>1;
      chr[slot]=uint8_t(((d>>1)|((index>>1)&1u)|(latch<<4))&0x7fu);
    }else if(index>=0x11u&&index<=0x1fu&&(index&1u)){
      const unsigned slot=4u+((index>>2)&3u);
      chr[slot]=uint8_t(((d>>1)|(latch<<4))&0x7fu);
    }
    m=0;return true;
  }
  return core.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x2000)return false;unsigned b;
  if(mode&0x20u)b=chr[a>>10];
  else{uint32_t x;if(!core.ppuMapRead(a,x))return false;b=x>>10;}
  m=(((unsigned(outer)*128u)|(b&127u))&(chrBanks*8u-1u))*1024u+(a&0x3ffu);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;write_u8(o,outer);write_u8(o,mode);write_u8(o,index);write_u8(o,latch);for(auto n:prg)write_u8(o,n);for(auto n:chr)write_u8(o,n);core.saveState(o);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t a,b,c,d;std::array<uint8_t,4> x{};std::array<uint8_t,8> y{};
  if(!read_u8(p,e,a)||a>3||!read_u8(p,e,b)||!read_u8(p,e,c)||c>63||!read_u8(p,e,d)||d>7)return false;
  for(auto&n:x)if(!read_u8(p,e,n)||n>15)return false;for(auto&n:y)if(!read_u8(p,e,n)||n>127)return false;
  if(!core.loadState(p,e))return false;outer=a;mode=b;index=c;latch=d;prg=x;chr=y;return true;
 }
private:
 Mapper004 core;uint8_t outer=3,mode=0,index=0,latch=0;
 std::array<uint8_t,4>prg{};std::array<uint8_t,8>chr{};
};
