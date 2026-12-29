#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>

// Discrete multicart ASIC wiring, independently documented UNIF→NES 2.0
// board associations and actual bank/register observations. No guest data,
// reset-sequence guessing, forced menus, or filename dispatch.
// https://www.nesdev.org/wiki/UNIF_to_NES_2.0_Mapping
// https://www.nesdev.org/wiki/NES_2.0_Mapper_285
// https://www.nesdev.org/wiki/NES_2.0_Mapper_286
class MapperArchivalMulticarts final:public Mapper{
public:
 MapperArchivalMulticarts(uint16_t p,uint16_t c,uint16_t id,uint8_t sub):Mapper(p,c),id(id),sub(sub){reset();}
 static bool geometry(uint16_t p,uint16_t c,uint16_t id,uint8_t sub){
  if(!p||(p&(p-1u))||(c&&(c&(c-1u))))return false;
  switch(id){
   case 261:return sub==0&&p<=64&&p>=2&&c&&c<=16;
   case 265:return sub==0&&p>=8&&p<=128&&!c;
   case 285:return sub<=1&&p>=8&&p<=32&&!c;
   case 286:return sub==0&&p==8&&(c==8||c==16);
   default:return false;
  }
 }
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|(id==285?MAPPER_CAP_CPU_DIRECT:0u);}
 void reset()override{address=0;data=0;prg.fill(15);chr.fill(0);}
 void reset(bool hard)override{if(hard||id==265||id==286||id==285||id==261)reset();}
 bool cpuPeekDirect(uint16_t a,uint8_t&d)const override{if(id!=285||a<0x5000||a>=0x6000)return false;d=0;return true;} // fixed physical DIP zero
 bool cpuReadDirect(uint16_t a,uint8_t&d)override{return cpuPeekDirect(a,d);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;
  if(id==286){unsigned slot=(a>>13)&3u;m=(prg[slot]&(prgBanks*2u-1u))*8192u+(a&0x1fffu);return true;}
  unsigned page=(a>>14)&1u,bank=0;
  if(id==261){unsigned base=(address>>7)*2u;bank=base|((address&0x40)?page:(address>>5)&1u);}
  else if(id==265){
   // Physical latch A13 inhibits later address changes, not the data latch.
   const unsigned base=((address&0x300u)>>3)|((address&0x60u)>>2);
   bank=base|(page&&!(address&0x80u)?7u:data&7u);
  } else if(id==285){
   const unsigned outer=sub?((data>>1)&0x18u):(data&0x18u);
   if(data&0x40u)bank=outer|(data&6u)|page;
   else bank=outer|(page?7u:data&7u);
  }
  m=(bank&(prgBanks-1u))*16384u+(a&0x3fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a<0x8000)return false;m=0;
  if(id==286){const unsigned s=(a>>10)&3u;
   if((a&0xe000u)==0x8000u)chr[s]=a&31u;
   else if((a&0xe000u)==0xa000u&&(a&0x10u))prg[s]=a&15u;
   return true;
  }
  if(id==265){if(!(address&0x2000u))address=a;data=d&7u;}
  else if(id==285)data=d;
  else address=a;
  return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x2000)return false;
  if(id==286){const unsigned b=chr[a>>11]&(chrBanks*4u-1u);m=b*2048u+(a&0x7ffu);}
  else if(id==261)m=((address&15u)&(chrBanks-1u))*8192u+a;
  else m=a;
  return true;
 }
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return !chrBanks&&ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{
    if(id==286)return 1u;
    if(id==261)return address&0x10u?0u:1u;
    if(id==265)return address&2u?0u:1u;
    if(id==285){if(data&0x80u)return data&0x20u?4u:3u;return data&(sub?8u:32u)?0u:1u;}
    return 0xffu;
 }
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;write_u16(o,address);write_u8(o,data);for(auto n:prg)write_u8(o,n);for(auto n:chr)write_u8(o,n);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint16_t a;uint8_t d;std::array<uint8_t,4> q{},c{};
  if(!read_u16(p,e,a)||!read_u8(p,e,d))return false;
  for(auto&n:q)if(!read_u8(p,e,n)||n>15)return false;
  for(auto&n:c)if(!read_u8(p,e,n)||n>31)return false;
  address=a;data=d;prg=q;chr=c;return true;
 }
private:uint16_t id,address=0;uint8_t sub,data=0;std::array<uint8_t,4>prg{},chr{};
};
