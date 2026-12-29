#pragma once
#include "Mapper.h"
#include "../state_io.h"
// BMC-GS-2004 and GS-2013 use a fixed $6000 8KiB executable window
// (separate 8KiB chip on GS-2004), and a 32 KiB PRG-select latch.
// The loader preserves both UNIF chip boundaries without changing files.
class MapperTetris283 final:public Mapper{
public:
 explicit MapperTetris283(uint16_t p):Mapper(p,0){}
 void reset()override{bank=0;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x6000)return false;
  if(a<0x8000){m=uint32_t(prgBanks==17?32u:31u)*8192u+(a&8191u);return true;}
  unsigned n=bank&7u;if(prgBanks==20u&&bank&8u)n=8u|(bank&1u);
  m=n*32768u+(a&32767u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{if(a<0x8000)return false;bank=d;m=0;return true;}
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=a;return true;}
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 void saveState(std::vector<uint8_t>&o)const override{ciphernes_state::write_u8(o,bank);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{return ciphernes_state::read_u8(p,e,bank);}
private:uint8_t bank=0;
};
