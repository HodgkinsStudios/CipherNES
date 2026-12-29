#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>
// Documented discrete cartridge PCB families, including explicit UNIF
// names recorded in https://www.nesdev.org/wiki/UNIF_to_NES_2.0_Mapping.
// Physical address/data latches only; no guest program modifications.
class MapperUnifDiscrete final:public Mapper{
public:
 MapperUnifDiscrete(uint16_t p,uint16_t c,unsigned board,bool archival319=false):Mapper(p,c),id(board),old319(archival319){reset();}
 static bool geometry(unsigned id,unsigned p,unsigned c,unsigned sub){
  if(sub)return false;
  switch(id){case 236:return (p==8&&c==8)||(p==16&&c==16)||(p==32&&!c);
   case 289:return p==128&&!c;case 290:return p==32&&c==32;case 299:return p==8&&c==16;
   case 300:return p==8&&c==8;
   case 314:return p==64&&c==64;case 319:return p==8&&c==8;
   case 331:return p==32&&c==64;default:return false;}
 }
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|((id==289||id==314||id==319)?MAPPER_CAP_CPU_DIRECT:0u)|(id==331?MAPPER_CAP_PPU_ADDRESS_BUS:0u);}
 void reset()override{reset(true);}
 void reset(bool hard)override{
   (void)hard;reg.fill(0);latch=0;ppuA12=0;half=0;
   if(id==314){reg[0]=0x80;reg[1]=0x43;}
 }
 bool cpuPeekDirect(uint16_t a,uint8_t&d)const override{
  if((id==289&&a>=0x6000&&a<0x8000)||(id==314&&a>=0x5000&&a<0x6000)||(id==319&&!old319&&a>=0x5000&&a<0x6000)){
   d=0;return true; // default physically unbridged solder pads, not reset-cycled.
  }return false;
 }
 bool cpuReadDirect(uint16_t a,uint8_t&d)override{return cpuPeekDirect(a,d);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;
  const unsigned hi=(a>>14)&1u;unsigned bank=0,offset=a&0x3fffu;
  switch(id){
   case 236:{unsigned p=chrBanks?(reg[1]&15u):((reg[0]&7u)<<3)|(reg[1]&7u);
    const unsigned mode=(reg[1]>>4)&3u;
    if(mode<2){bank=p|(hi?7u:0u);if(mode==1)offset&=~15u;}
    else if(mode==2)bank=(p&~1u)|hi;else bank=p;break;}
   case 289:bank=(reg[0]&2u)?((reg[1]&~7u)|(hi?7u:latch&7u)):(reg[0]&1u)?((reg[1]&~1u)|hi):reg[1];break;
   case 290:bank=((latch>>10)&30u)|((latch&0x80u)?((latch>>6)&1u):hi);break;
   case 299:bank=((latch>>4)&7u)*2u+hi;break;
   case 300:bank=(latch>>2)&7u;break;
   case 314:{unsigned p=((reg[0]&1u)<<7)|((reg[1]&0x3fu)<<1)|((reg[1]>>6)&1u);
    if(reg[0]&0x80u)bank=(reg[1]&0x80u)?((p&~1u)|hi):p;
    else bank=(p&~7u)|(hi?7u:reg[3]&7u);break;}
   case 319:if(old319){unsigned p=(reg[1]>>3)&7u,mask=(reg[1]&0x40u)?4u:0u;bank=(p&~mask)|(hi?mask:0u);}
    else{unsigned p=((reg[1]>>2)&6u)|((reg[1]>>5)&1u);bank=(reg[1]&0x40u)?(p&~1u)|hi:p;}break;
   case 331:{unsigned outer=(reg[2]&3u)*8u;
    bank=(reg[2]&8u)?outer|(reg[ppuA12]&6u)|hi:outer|(hi?7u:reg[0]&7u);break;}
   default:return false;
  }
  m=(bank&(prgBanks-1u))*16384u+offset;return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  m=0;
  switch(id){
   case 236:if(a<0x8000)return false;reg[(a>>14)&1u]=uint8_t(a);return true;
   case 289:if(a>=0x8000)latch=d;else if(a>=0x6000)reg[a&1u]=d;else return false;return true;
   case 290:case 300:if(a<0x8000)return false;latch=a;return true;
   case 299:if(a<0x8000)return false;latch=d;return true;
   case 314:if(a>=0x8000)reg[3]=d;else if(a>=0x5000&&a<0x6000)reg[a&3u]=d;else return false;return true;
   case 319:if(old319){if((a&0x6000u)!=0x6000u)return false;reg[(a>>2)&1u]=d;}
    else if(a>=0x8000)latch=d;else if(a>=0x6000)reg[(a>>2)&1u]=d;else return false;return true;
   case 331:if(a<0xa000)return false;reg[(a-0xa000u)>>13]=d;return true;
   default:return false;
  }
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x2000)return false;
  if(!chrBanks){m=a;return true;}
  unsigned bank=0;
  switch(id){case 236:bank=reg[0]&15u;break;
   case 290:bank=((latch>>5)&24u)|(latch&7u);break;
   case 299:bank=(((latch>>4)&7u)<<2)|(latch&3u);break;
   case 300:bank=(latch>>2)&7u;break;
   case 314:bank=(reg[2]<<2)|((reg[0]>>1)&3u);break;
   case 319:if(old319)bank=((reg[0]>>4)&7u)&~(((reg[0]&1u)<<2)|(reg[0]&2u));else bank=((reg[0]>>4)&15u&~((reg[0]&1u)<<2))|((latch&reg[0]&1u)<<2);break;
   case 331:bank=((reg[2]&3u)*32u)|(reg[a>>12]>>3);m=(bank&(chrBanks*2u-1u))*4096u+(a&4095u);return true;
  }
  m=(bank&(chrBanks-1u))*8192u+a;return true;
 }
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return !chrBanks&&!(id==289&&(reg[0]&4u))&&ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{
  switch(id){case 236:return (reg[0]&0x20u)?0u:1u;case 289:return (reg[0]&8u)?0u:1u;
   case 290:return (latch&0x400u)?0u:1u;case 299:return (latch&0x80u)?1u:0u;
   case 300:return (latch&1u)?0u:1u;case 314:return (reg[0]&0x20u)?0u:1u;
   case 319:return (reg[1]&0x80u)?1u:0u;case 331:return (reg[2]&4u)?0u:1u;default:return 0xffu;}
 }
 void ppuAddressBus(uint16_t a)override{if(a<0x2000)ppuA12=(a>>12)&1u;}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;for(auto n:reg)write_u8(o,n);write_u16(o,latch);write_u8(o,half);write_u8(o,ppuA12);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;std::array<uint8_t,4>r;uint16_t l;uint8_t h,a;
  for(auto&n:r)if(!read_u8(p,e,n))return false;
  if(!read_u16(p,e,l)||!read_u8(p,e,h)||h>1||!read_u8(p,e,a)||a>1)return false;
  reg=r;latch=l;half=h;ppuA12=a;return true;
 }
private:const unsigned id;const bool old319;std::array<uint8_t,4> reg{};uint16_t latch=0;uint8_t half=0,ppuA12=0;
};
