#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
// NES2 215.1, UNL-8237A. Three outer ROM bank pins rather than the
// 8237's separate two-bit selects. https://www.nesdev.org/wiki/INES_Mapper_215
class Mapper8237A final:public Mapper{
public:
 Mapper8237A(uint16_t p,uint16_t c):Mapper(p,c),core(p,c,0){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{mode=pattern=0;outer=0x0f;core.reset();}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return false;uint32_t n;
  if(mode&128u){unsigned p=mode&15u;if(mode&32u)p=(p&~1u)|((a>>14)&1u);n=(p*2u+((a>>13)&1u))*8192u;}
  else if(!core.cpuMapRead(a,n))return false;
  unsigned bank=(n>>13)&31u;
  if(mode&64u)bank=(bank&15u)|(outer&16u);
  bank|=((outer&3u)|((outer>>1)&4u))*32u;
  m=(bank&(prgBanks*2u-1u))*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  m=0;switch(a&0xf007u){case 0x5000:mode=d;return true;case 0x5001:outer=d;return true;case 0x5007:pattern=d&7u;return true;}
  if(a<0x8000)return false;
  const unsigned slot=((a>>12)&6u)|(a&1u);
  // Independent documented lookup transformation: actual address wiring
  // selects one of eight MMC3 ports; $8000 index pins are also switched.
  static constexpr uint8_t port[5][8]={{0,1,2,3,4,5,6,7},{3,2,0,4,1,5,6,7},{0,1,2,3,4,5,6,7},{5,0,1,2,3,7,6,4},{3,1,0,4,2,5,6,7}};
  static constexpr uint8_t index[5][8]={{0,1,2,3,4,5,6,7},{0,2,6,1,7,3,4,5},{0,5,4,1,7,2,6,3},{0,6,3,7,5,2,4,1},{0,2,5,3,6,1,7,4}};
  const unsigned sel=pattern<5?pattern:0, r=port[sel][slot];
  if(!r)d=uint8_t((d&0xc0u)|index[sel][d&7u]);
  return core.cpuMapWrite(uint16_t(0x8000u|((r&6u)<<12)|(r&1u)),m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!core.ppuMapRead(a,n))return false;
  unsigned bank=(n>>10)&255u;if(mode&64u)bank=(bank&127u)|((outer&32u)<<2);
  bank|=((outer>>1)&7u)*256u;m=(bank&(chrBanks*8u-1u))*1024u+(a&1023u);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;write_u8(o,mode);write_u8(o,outer);write_u8(o,pattern);core.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;uint8_t a,b,c;if(!read_u8(p,e,a)||!read_u8(p,e,b)||!read_u8(p,e,c)||c>7||!core.loadState(p,e))return false;mode=a;outer=b;pattern=c;return true;}
private:Mapper004 core;uint8_t mode=0,outer=15,pattern=0;
};
