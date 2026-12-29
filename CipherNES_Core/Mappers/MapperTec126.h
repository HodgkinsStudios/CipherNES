#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>
// TEC9719 (mapper 126, ordinary PRG/CHR bank and MMC3 IRQ circuitry).
// Physical pins/modes: https://www.nesdev.org/wiki/NES_2.0_Mapper_534
class MapperTec126 final:public Mapper{
public:
 MapperTec126(uint16_t p,uint16_t c,bool archival,bool legacyLatch=false):Mapper(p,c),oldOrder(archival),alwaysLatch(legacyLatch),core(p,c,8192){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{outer.fill(0);mirror=selected=b6=0;enabled=false;core.reset();
  // The published TEC9719 reference chooses sequential startup inner
  // banks for a stable power-on model. Guest writes remain unmodified.
  constexpr uint8_t defaults[]={0,2,4,5,6,7,0,1};uint32_t out=0;
  for(uint8_t i=0;i<8;++i){core.cpuMapWrite(0x8000,out,i);core.cpuMapWrite(0x8001,out,defaults[i]);}
  core.cpuMapWrite(0x8000,out,0);
 }
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&8191u);return true;}if(a<0x8000)return false;
  const unsigned slot=(a>>13)&3u,mode=outer[3]&15u;
  const unsigned innerSlot=slot&((mode&13u)==13u?2u:(mode&1u)?0u:3u);
  uint32_t n;if(!core.cpuMapRead(uint16_t(0x8000u+innerSlot*8192u),n))return false;unsigned v=n>>13;
  if(mode&8u)switch(mode&3u){
   case 0:v=(v&3u)|((v<<1)&~3u);break;
   case 1:v=(slot&3u)|((v<<1)&~1u);break;
   case 2:v=(v&3u)|((v<<2)&~3u);break;
   case 3:v=(slot&3u)|((v<<2)&~3u);break;
  }else if(mode&1u){v=(slot&1u)|(v&~1u);if(mode&2u)v=(slot&2u)|(v&~2u);}
  const unsigned mask=(outer[0]&64u)?15u:31u;
  const unsigned base=(((unsigned(outer[0])<<4)&0x70u)|(((unsigned(outer[0])^32u)<<3)&0x180u))&~mask;
  unsigned offset=a&8191u;if(outer[1]&1u)offset&=~1u; // default SL0 solder pad open
  m=((base|(v&mask))&(prgBanks*2u-1u))*8192u+offset;return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x6000&&a<0x8000){
   m=PRG_RAM_FLAG|(a&8191u); // physical RAM itself is not gated by A001
   if(enabled||alwaysLatch){unsigned k=a&3u;if(k==2){
    unsigned mask=0xffu&~((outer[2]&128u)?0xf0u:0u)&~((outer[2]>>3)&14u);
    outer[2]=uint8_t((outer[2]&~mask)|(d&mask));
   }else if(!(outer[3]&128u))outer[k]=d;}return true;
  }
  if(a<0x8000)return false;unsigned mode=outer[3]&15u;uint16_t target=a;
  if((mode&9u)==9u)target=0x8001u;else if(mode&8u)target|=1u;
  switch(target&0xe001u){case 0xa000:mirror=d&3u;break;case 0xa001:enabled=(d&128u)&&!(d&64u);break;case 0x8000:selected=d&7u;break;case 0x8001:if(selected==6)b6=d;break;}
  return core.cpuMapWrite(target,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!core.ppuMapRead(a,n))return false;
  const unsigned mask=outer[0]&128u?127u:255u;
  const unsigned base=(((unsigned(outer[0])<<4)&0x80u)|(((unsigned(outer[0])^32u)<<3)&0x100u)|((unsigned(outer[0])<<5)&0x200u))&~mask;
  unsigned v=(outer[3]&16u)?((outer[2]&15u)*8u+(a>>10)):(n>>10);
  unsigned bank=(base|(v&mask));if(oldOrder)bank^=0x100u;
  m=(bank&(chrBanks*8u-1u))*1024u+(a&1023u);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{
  if(outer[3]&32u)return (b6&16u)?4u:3u;
  constexpr uint8_t v[]={1,0,3,4};return v[mirror&((outer[1]&2u)?3u:1u)];
 }
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;for(auto n:outer)write_u8(o,n);write_u8(o,mirror);write_u8(o,selected);write_u8(o,b6);write_bool(o,enabled);core.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;for(auto&n:outer)if(!read_u8(p,e,n))return false;return read_u8(p,e,mirror)&&mirror<4&&read_u8(p,e,selected)&&selected<8&&read_u8(p,e,b6)&&read_bool(p,e,enabled)&&core.loadState(p,e);}
private:const bool oldOrder,alwaysLatch;Mapper004 core;std::array<uint8_t,4>outer{};uint8_t mirror=0,selected=0,b6=0;bool enabled=false;
};
