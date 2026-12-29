#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"

// Nintendo Campus Challenge reproduction PCB, catalogued NES2 555.0.
// MMC3 inner address/IRQ logic, two outer registers, timer readback and
// separate work/character RAM. Independently documented reproduction
// circuit and catalog checksums; default DIP count corresponds to zero
// switch bits. No score/network hardware is synthesized.
class MapperEvent2_555 final:public Mapper{
public:
 MapperEvent2_555():Mapper(32,32),core(32,32,0){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS|MAPPER_CAP_CPU_DIRECT;}
 bool usesCpuClock()const override{return true;}
 void reset()override{selector=secondary=0;count=0;expired=false;core.reset();}
 void cpuClock()override{
  if(!(selector&8u)){count=0;expired=false;}
  else if(++count==0x20000000u)expired=true;
 }
 bool cpuPeekDirect(uint16_t a,uint8_t&v)const override{
  if(a>=0x5800&&a<0x6000){v=uint8_t(0x5cu|(expired?0x80u:0u));return true;}return false;
 }
 bool cpuReadDirect(uint16_t a,uint8_t&v)override{return cpuPeekDirect(a,v);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x5000&&a<0x5800){m=PRG_RAM_FLAG|0x2000u|(a&0x7ffu);return true;}
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&0x1fffu);return true;}
  uint32_t n;if(a<0x8000||!core.cpuMapRead(a,n))return false;
  const unsigned mask=((selector&3u)<<3)|7u,base=(selector&4u)<<3;
  m=(base|((n>>13)&mask))*8192u+(a&0x1fffu);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x5800&&a<0x6000){if(a&0x400u)secondary=d;else selector=d;m=0;return true;}
  if(a>=0x5000&&a<0x5800){m=PRG_RAM_FLAG|0x2000u|(a&0x7ffu);return true;}
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&0x1fffu);return true;}
  return core.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!core.ppuMapRead(a,n))return false;
  const unsigned v=n>>10,base=(selector&4u)<<5;
  if((selector&6u)==2u&&(v&0x40u)){m=CHR_RAM_FLAG|((v&7u)*1024u+(a&1023u));}
  else{unsigned bank=(selector&6u)==2u?(base|v):(base|(v&127u));m=bank*1024u+(a&1023u);}
  return true;
 }
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m)&&(m&CHR_RAM_FLAG);}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;write_u8(o,selector);write_u8(o,secondary);write_u32(o,count);write_bool(o,expired);core.saveState(o);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t a,b;uint32_t c;bool d;
  if(!read_u8(p,e,a)||!read_u8(p,e,b)||!read_u32(p,e,c)||!read_bool(p,e,d)||!core.loadState(p,e))return false;
  selector=a;secondary=b;count=c;expired=d;return true;
 }
private:Mapper004 core;uint8_t selector=0,secondary=0;uint32_t count=0;bool expired=false;
};
