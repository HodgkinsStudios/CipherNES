#pragma once
#include "Mapper.h"
#include "Mapper001.h"
#include "Mapper004.h"
#include "Mapper023.h"
#include "../state_io.h"

// Gouder Huang-1 PAL selects three independent native mapper ASIC states.
// https://www.nesdev.org/wiki/INES_Mapper_116
// Submappers 0/1 only; Huang-2 and reset multicarts have distinct topology.
class MapperSomari116 final:public Mapper {
public:
 MapperSomari116(uint16_t p,uint16_t c,uint8_t sub):Mapper(p,c),sub(sub),mmc1(p,c,0,false,0,0),mmc3(p,c,0),vrc(p,c,23,3,0,false){reset();}
 static bool geometry(uint16_t p,uint16_t c,uint8_t sub){
  return sub<=1&&p>=2&&p<=16&&!(p&(p-1u))&&c>=1&&c<=64&&!(c&(c-1u));
 }
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 bool usesCpuClock()const override{return true;}
 void cpuClockEx(uint64_t a,uint16_t b,bool w,bool d)override{mmc1.cpuClockEx(a,b,w,d);}
 void reset()override{
  mode=1;mmc1.reset();mmc3.reset();vrc.reset();
  uint32_t unused;
  for(unsigned page=0xb;page<=0xe;++page)for(unsigned n=0;n<4;++n)vrc.cpuMapWrite(uint16_t((page<<12)|n),unused,15);
 }
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;return selected().cpuMapRead(a,m);
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if((a&0xe100u)==0x4100u){
   const uint8_t old=mode;mode=d&7u;
   if((mode&3u)>=2u && ((old^mode)&3u) && sub==0)mmc1.cpuMapWrite(0x8000,m,0x80);
   m=0;return true;
  }
  if(a<0x8000)return false;
  if((mode&3u)==0)a&=0xf003u; // VRC2 low-bit decode permits register mirrors.
  return selected().cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(!selected().ppuMapRead(a,m))return false;
  const unsigned mask=chrBanks*8192u-1u;
  m=((unsigned(mode&4u)<<16)|(m&0x3ffffu))&mask;return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return selected().mirroringOverride();}
 bool irqState()const override{return (mode&3u)==1u&&mmc3.irqState();}
 void irqClear()override{if((mode&3u)==1u)mmc3.irqClear();}
 void ppuAddressBus(uint16_t a)override{if((mode&3u)==1u)mmc3.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{
  ciphernes_state::write_u8(o,mode);mmc1.saveState(o);mmc3.saveState(o);vrc.saveState(o);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  uint8_t v;if(!ciphernes_state::read_u8(p,e,v)||v>7||!mmc1.loadState(p,e)||!mmc3.loadState(p,e)||!vrc.loadState(p,e))return false;
  mode=v;return true;
 }
private:
 uint8_t sub,mode=1;Mapper001 mmc1;Mapper004 mmc3;Mapper023 vrc;
 Mapper& selected(){return (mode&3u)==0?static_cast<Mapper&>(vrc):(mode&3u)==1?static_cast<Mapper&>(mmc3):static_cast<Mapper&>(mmc1);}
 const Mapper& selected()const{return (mode&3u)==0?static_cast<const Mapper&>(vrc):(mode&3u)==1?static_cast<const Mapper&>(mmc3):static_cast<const Mapper&>(mmc1);}
};
