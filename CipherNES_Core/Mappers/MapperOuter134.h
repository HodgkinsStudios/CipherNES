#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>

// T4A54A/WX-KB4K/BS-5652. Board register data, pinned reference
// FCEUmm mapper134 and NESdev: independent native MMC3 + outer latches.
class MapperOuter134 final:public Mapper {
public:
 MapperOuter134(uint16_t p,uint16_t c,uint32_t ram):Mapper(p,c),core(p,c,ram){reset();}
 static bool geometry(uint16_t p,uint16_t c,uint32_t r){
  return p>=8&&p<=64&&!(p&(p-1u))&&c>=8&&c<=128&&!(c&(c-1u))&&(r==0||r==8192);
 }
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS|MAPPER_CAP_CPU_DIRECT;}
 void reset()override{outer.fill(0);index=inner6=0;core.reset();}
 bool cpuPeekDirect(uint16_t a,uint8_t&d)const override{if(a<0x8000||!(outer[0]&0x40u))return false;d=0;return true;}
 bool cpuReadDirect(uint16_t a,uint8_t&d)override{return cpuPeekDirect(a,d);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return core.cpuMapRead(a,m);
  const unsigned mask=outer[1]&4u?15u:31u;
  const unsigned high=((unsigned(outer[1])&3u)<<4)|((unsigned(outer[0])&0x10u)<<2);
  unsigned page;
  if(outer[1]&0x80u){
   const unsigned nmask=outer[1]&8u?1u:3u;
   page=(inner6&~nmask)|((a>>13)&nmask);
  }else{uint32_t x;if(!core.cpuMapRead(a,x))return false;page=x>>13;}
  m=(((page&mask)|(high&~mask))&(prgBanks*2u-1u))*8192u+(a&0x1fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x6000&&a<0x8000){
   const unsigned i=a&3u;
   if(!(outer[0]&0x80u))outer[i]=d;
   else if(i==2u)outer[2]=uint8_t((outer[2]&~3u)|(d&3u));
   // Actual WRAM still responds only according to MMC3 enable/protect lines.
   if(!core.cpuMapWrite(a,m,d))m=0;
   return true;
  }
  if((a&0xe001u)==0x8000u)index=d&7u;
  if((a&0xe001u)==0x8001u&&index==6u)inner6=d;
  return core.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x2000)return false;
  unsigned mask=outer[1]&0x40u?127u:255u;
  unsigned high=((unsigned(outer[1])&0x30u)<<3)|((unsigned(outer[0])&0x20u)<<4);
  unsigned page;
  if(outer[0]&8u)page=unsigned(outer[2])*8u+(a>>10);
  else{uint32_t x;if(!core.ppuMapRead(a,x))return false;page=x>>10;}
  m=(((page&mask)|(high&~mask))&(chrBanks*8u-1u))*1024u+(a&0x3ffu);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;for(auto n:outer)write_u8(o,n);write_u8(o,index);write_u8(o,inner6);core.saveState(o);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;std::array<uint8_t,4> a{};uint8_t i,n;for(auto&v:a)if(!read_u8(p,e,v))return false;
  if(!read_u8(p,e,i)||i>7||!read_u8(p,e,n)||!core.loadState(p,e))return false;outer=a;index=i;inner6=n;return true;
 }
private:Mapper004 core;std::array<uint8_t,4> outer{};uint8_t index=0,inner6=0;
};
