#pragma once
#include "Mapper.h"
#include "../state_io.h"

// Standard Waixing/GameStar mapper 178: FS305/NJ0430, documented at
// https://www.nesdev.org/wiki/INES_Mapper_178.
// No assumed legacy swapped dump ordering or unimplemented accessory modes.
class MapperEducation178 final:public Mapper {
public:
 MapperEducation178(uint16_t p,uint16_t c,uint32_t ram):Mapper(p,c),ramBytes(ram){}
 static bool geometry(uint16_t p,uint16_t c,uint32_t ram){
  return p>=2&&p<=2048&&!(p&(p-1u))&&c==0&&ram>=8192u&&ram<=2097152u&&!(ram&(ram-1u));
 }
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
 void reset()override{mode=low=high=ramBank=0;}
 void reset(bool hard)override{if(hard)reset();}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|((uint32_t(ramBank)*8192u+(a&0x1fffu))&(ramBytes-1u));return true;}
  if(a<0x8000)return false;
  const unsigned page=(a>>14)&1u;unsigned bank=(unsigned(high)<<3)|(low&7u);
  switch((mode>>1)&3u){
   case 0:bank=(bank&~1u)|page;break;
   case 1:if(page)bank|=7u;break;
   case 2:break;
   case 3:if(page)bank|=6u;break;
  }
  m=(bank&(prgBanks-1u))*16384u+(a&0x3fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  switch(a){case 0x4800:mode=d&7u;break;case 0x4801:low=d&7u;break;case 0x4802:high=d;break;case 0x4803:ramBank=d;break;
   default:if(a>=0x6000&&a<0x8000)return cpuMapRead(a,m);return false;}
  m=0;return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=a;return true;}
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{return mode&1u?0u:1u;}
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;write_u8(o,mode);write_u8(o,low);write_u8(o,high);write_u8(o,ramBank);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t m,l,h,r;if(!read_u8(p,e,m)||m>7||!read_u8(p,e,l)||l>7||!read_u8(p,e,h)||!read_u8(p,e,r))return false;
  mode=m;low=l;high=h;ramBank=r;return true;
 }
private:uint32_t ramBytes;uint8_t mode=0,low=0,high=0,ramBank=0;
};
