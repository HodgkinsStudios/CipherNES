#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
// GN-45 multicart address latch around standard AX5202P/MMC3-like mapper.
// Published board interface: https://www.nesdev.org/wiki/NES_2.0_Mapper_366
class MapperGn366 final:public Mapper{
public:
 MapperGn366():Mapper(32,64),inner(32,64,8192){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{reg=ctrl=0;inner.reset();}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&8191u);return true;}
  uint32_t n;if(a<0x8000||!inner.cpuMapRead(a,n))return false;
  const auto bank=((n>>13)&15u)|(reg&0xf0u);m=(bank&63u)*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x6000&&a<0x8000){m=0;if(!(ctrl&64u)){if(!(reg&128u))reg=uint8_t(a);m=PRG_RAM_FLAG|(a&8191u);}return true;}
  if(a<0x8000)return false;if((a&0xe001)==0xa001)ctrl=d;return inner.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!inner.ppuMapRead(a,n))return false;
  const auto bank=((n>>10)&127u)|((unsigned(reg)<<3)&~127u);m=(bank&511u)*1024u+(a&1023u);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return inner.mirroringOverride();}
 bool irqState()const override{return inner.irqState();}
 void irqClear()override{inner.irqClear();}
 void ppuAddressBus(uint16_t a)override{inner.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{ciphernes_state::write_u8(o,reg);ciphernes_state::write_u8(o,ctrl);inner.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{return ciphernes_state::read_u8(p,e,reg)&&ciphernes_state::read_u8(p,e,ctrl)&&inner.loadState(p,e);}
private:Mapper004 inner;uint8_t reg=0,ctrl=0;
};
