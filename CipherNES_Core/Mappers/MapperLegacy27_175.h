#pragma once
#include "Mapper.h"
#include "../state_io.h"
// CC-27 Míhúnchē board (historically conflicting iNES numbers).
// https://www.nesdev.org/wiki/Talk:INES_Mapper_027; pinned physical-board
// reference mihunche.c confirms a 4 KiB CHR bank duplicated into both tiles.
class MapperCC27 final:public Mapper{
public:
 MapperCC27():Mapper(2,1){}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
 void reset()override{latch=0;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{if(a<0x8000)return false;m=a&0x7fffu;return true;}
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{if(a<0x8000)return false;latch=uint8_t((a==0x8000?d:a)&1u);m=0;return true;}
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=latch*4096u+(a&0xfffu);return true;}
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return latch?4u:3u;}
 void saveState(std::vector<uint8_t>&o)const override{ciphernes_state::write_u8(o,latch);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{uint8_t b;if(!ciphernes_state::read_u8(p,e,b)||b>1)return false;latch=b;return true;}
private:uint8_t latch=0;
};

// KS-122 delayed reset-vector commit, documented by independently
// observed mapper175 reference. An actual bus read of $FFFC commits both
// 16 KiB windows; debugger peeks must never invoke that observation.
class MapperKaiser175 final:public Mapper{
public:
 MapperKaiser175(uint16_t p,uint16_t c):Mapper(p,c){}
 uint32_t capabilities()const override{return MAPPER_CAP_CPU_OBSERVE|MAPPER_CAP_MIRRORING;}
 void reset()override{selected=committed=mirror=0;}
 void reset(bool hard)override{if(hard)reset();}
 void beforeCpuRead(uint16_t a)override{if(a==0xfffc)committed=selected;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;const unsigned slot=(a>>13)&3u;
  const unsigned page=(slot==3?selected:committed)*2u+(slot&1u);
  m=(page&(prgBanks*2u-1u))*8192u+(a&0x1fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a==0x8000)mirror=(d>>2)&1u;
  else if(a==0xa000)selected=d&15u;
  else return false;m=0;return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=(selected&(chrBanks-1u))*8192u+a;return true;}
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return mirror?0u:1u;}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;write_u8(o,selected);write_u8(o,committed);write_u8(o,mirror);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t a,b,c;if(!read_u8(p,e,a)||a>15||!read_u8(p,e,b)||b>15||!read_u8(p,e,c)||c>1)return false;selected=a;committed=b;mirror=c;return true;
 }
private:uint8_t selected=0,committed=0,mirror=0;
};
