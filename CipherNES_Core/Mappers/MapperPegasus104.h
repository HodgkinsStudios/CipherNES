#pragma once
#include "Mapper.h"
#include "../state_io.h"
// Pegasus Golden Five (104). The PCB has a power-on RC reset hold;
// reverse-engineering reports a disabled outer latch at M2 cycle 101077.
// Model the outer latch held in power-on reset for nominal 120000 M2 ticks (not a claimed
// measured release threshold; the physical component tolerances vary).
// https://www.nesdev.org/wiki/INES_Mapper_104
class MapperPegasus104 final:public Mapper{
public:
 static constexpr uint32_t NominalPowerHold=120000;
 MapperPegasus104():Mapper(80,0){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
 void reset()override{outer=inner=0;locked=false;hold=NominalPowerHold;}
 void reset(bool hard)override{if(hard)reset();}
 bool usesCpuClock()const override{return true;}
 void cpuClock()override{if(hold)--hold;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&8191u);return true;}
  if(a<0x8000||outer>=5)return false;
  m=(unsigned(outer)*16u+(a<0xc000?inner:15u))*16384u+(a&16383u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a<0x8000)return cpuMapRead(a,m);
  m=0;if(a<0xc000){if(!hold&&!locked){outer=d&7u;locked=(d&8u)!=0;}}else inner=d&15u;return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=8192)return false;m=a;return true;}
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{return 1;}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;write_u8(o,outer);write_u8(o,inner);write_bool(o,locked);write_u32(o,hold);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;return read_u8(p,e,outer)&&outer<8&&read_u8(p,e,inner)&&inner<16&&read_bool(p,e,locked)&&read_u32(p,e,hold)&&hold<=NominalPowerHold;}
private:uint8_t outer=0,inner=0;bool locked=false;uint32_t hold=0;
};
