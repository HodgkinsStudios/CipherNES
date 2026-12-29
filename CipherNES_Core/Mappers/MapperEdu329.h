#pragma once
#include "Mapper.h"
#include "../state_io.h"
// Ordinary EDU2000 cartridge bank latch. No keyboard or external device simulation.
class MapperEdu329 final:public Mapper{
public:
 MapperEdu329():Mapper(64,0){}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
 void reset()override{r=0;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x8000){m=unsigned(r&31u)*32768u+(a&32767u);return true;}
  if(a>=0x6000){m=PRG_RAM_FLAG|(unsigned(r>>6)*8192u+(a&8191u));return true;}
  return false;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{if(a>=0x8000){r=d;m=0;return true;}return cpuMapRead(a,m);}
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=8192)return false;m=a;return true;}
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{return 3;}
 void saveState(std::vector<uint8_t>&o)const override{ciphernes_state::write_u8(o,r);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{return ciphernes_state::read_u8(p,e,r);}
private:uint8_t r=0;
};
