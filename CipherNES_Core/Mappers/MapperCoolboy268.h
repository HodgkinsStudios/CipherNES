#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>
// AA6023 original submapper 1: registers at $5000, normal MMC3/PRG+CHR
// banking and 256 KiB CHR-RAM. Hardware documentation:
// https://www.nesdev.org/wiki/COOLBOY (0/1 revision, no extra devices).
class MapperCoolboy268 final:public Mapper{
public:
 MapperCoolboy268():Mapper(128,0),core(128,0,8192,false,false,262144){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_IRQ|MAPPER_CAP_MIRRORING|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{r.fill(0);mmc.fill(0);sel=latch=flags=0;irq=false;core.reset();core.setMmc3AlternateIrqRevision(true);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){if(!(flags&0xa0u))return false;m=PRG_RAM_FLAG|(a&8191u);return true;}
  if(a>=0x5000&&a<0x6000&&(flags&0x20u)){m=PRG_RAM_FLAG|(a&8191u);return true;}
  uint32_t n;if(a<0x8000||!core.cpuMapRead(a,n))return false;
  unsigned innerMask=((r[3]&16u)?0u:15u)|((r[0]&64u)?0u:16u)|((r[1]&128u)?0u:32u)|((r[1]&64u)?64u:0u)|((r[1]&32u)?128u:0u);
  unsigned directMask=(r[3]&16u)?((r[1]&2u)?3u:1u):0u;
  unsigned base=(r[3]&14u)|((unsigned(r[0])<<4)&0x70u)|((unsigned(r[1])<<3)&0x80u)|
     ((unsigned(r[1])<<6)&0x300u)|((unsigned(r[0])<<6)&0xc00u)|((unsigned(~r[1])&1u)<<12);
  base&=~(innerMask|directMask);unsigned bank=n>>13;
  if((r[3]&64u)&&!(sel&64u)&&a>=0xc000)bank=0; // documented unusual MMC3 mode
  m=((base|(bank&innerMask)|((a>>13)&directMask))&255u)*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x5000&&a<0x6000){
   unsigned k=a&7u;if(k<6u&&(!(r[3]&128u)||(r[3]&16u)||k==2u)){
    if(k==2u){if(r[2]&128u)d=(d&15u)|(r[2]&0xf0u);d&=uint8_t(0xf1u|(~(r[2]>>3)&14u));}r[k]=d;
   }
   m=(flags&32u)?(PRG_RAM_FLAG|(a&8191u)):0u;return true;
  }
  if(a>=0x6000&&a<0x8000){if(((flags&128u)&&!(flags&64u))||(flags&32u)){m=PRG_RAM_FLAG|(a&8191u);return true;}return false;}
  if(a<0x8000)return false;
  switch(a&0xe001u){
   case 0x8000:sel=d;break;
   case 0x8001:mmc[sel&7u]=d;break;
   case 0xa001:flags=d;break;
   case 0xc000:latch=d;break;
   case 0xe000:irq=false;break;
  }return core.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!core.ppuMapRead(a,n))return false;
  unsigned mask=(r[3]&16u)?0u:(r[0]&128u)?127u:255u,direct=(r[3]&16u)?7u:0u;
  unsigned base=((unsigned(r[0])<<9)&0xc00u)|((unsigned(r[0])<<4)&0x380u)|((unsigned(r[2])<<3)&0x78u);
  base&=~(mask|direct);unsigned bank=n>>10;
  if(r[3]&64u){unsigned slot=(a>>10)^((sel&128u)?4u:0u);if(slot<4u)bank=(slot&1u)?0u:mmc[slot>>1];}
  m=((base|(bank&mask)|((a>>10)&direct))&255u)*1024u+(a&1023u);return true;
 }
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 bool irqState()const override{return irq;}
 void irqClear()override{irq=false;core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);if(latch&&core.irqState())irq=true;else if(!latch)core.irqClear();}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;for(auto n:r)write_u8(o,n);for(auto n:mmc)write_u8(o,n);for(auto n:{sel,latch,flags})write_u8(o,n);write_bool(o,irq);core.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;for(auto&n:r)if(!read_u8(p,e,n))return false;for(auto&n:mmc)if(!read_u8(p,e,n))return false;return read_u8(p,e,sel)&&read_u8(p,e,latch)&&read_u8(p,e,flags)&&read_bool(p,e,irq)&&core.loadState(p,e);}
private:Mapper004 core;std::array<uint8_t,6>r{};std::array<uint8_t,8>mmc{};uint8_t sel=0,latch=0,flags=0;bool irq=false;
};
