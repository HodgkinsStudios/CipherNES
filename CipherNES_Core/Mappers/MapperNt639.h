#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
// BMC-NT-639 (NES 2.0 mapper 291): two 128 KiB PRG windows,
// two 256 KiB CHR windows, and a separate 32 KiB PRG selection path.
// Physical board identity and register model documented by MAME's NT639
// device and its NES software list. No program-specific dispatch.
// https://github.com/mamedev/mame/blob/master/src/devices/bus/nes/mmc3_clones.cpp
class MapperNt639 final : public Mapper {
public:
 MapperNt639():Mapper(16,64),mmc3(8,32,0){reset();}
 uint32_t capabilities() const override {
  return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;
 }
 void reset() override {reset(true);}
 void reset(bool hard) override {
  mmc3.reset(hard);
  // The published board model starts with the last 16K mirrored into
  // the lower window and the first eight CHR banks; physical power-on
  // behavior has not yet been bench measured.
  uint32_t ignored;
  for(unsigned reg=0;reg<8;++reg) {
   constexpr uint8_t initial[]{0,2,4,5,6,7,14,15};
   mmc3.cpuMapWrite(0x8000,ignored,uint8_t(reg));
   mmc3.cpuMapWrite(0x8001,ignored,initial[reg]);
  }
  mmc3.cpuMapWrite(0x8000,ignored,0);
  prgOuter=chrOuter=select=wideBank=0;wide=false;
 }
 bool cpuMapRead(uint16_t a,uint32_t& m) override {
  if(a<0x8000)return false;
  if(wide){m=uint32_t(wideBank)*32768u+(a&0x7fffu);return true;}
  uint32_t inner;
  if(!mmc3.cpuMapRead(a,inner))return false;
  m=uint32_t(prgOuter)*131072u+inner;return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d) override {
  if(a>=0x6000&&a<0x8000){
   chrOuter=(d>>6)&1u;
   wide=(d&0x20u)!=0;
   if(wide)wideBank=uint8_t((chrOuter<<2)|((d>>1)&3u));
   else prgOuter=chrOuter;
   m=0;return true;
  }
  if((a&0xe001u)==0x8000u){
   if((select^d)&0x40u)wide=false;
   select=d;
  } else if((a&0xe001u)==0x8001u && (select&7u)>=6u)wide=false;
  return mmc3.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m) override {
  uint32_t inner;if(a>=0x2000||!mmc3.ppuMapRead(a,inner))return false;
  m=uint32_t(chrOuter)*262144u+inner;return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t) override{return false;}
 uint8_t mirroringOverride()const override{return mmc3.mirroringOverride();}
 bool irqState()const override{return mmc3.irqState();}
 void irqClear()override{mmc3.irqClear();}
 void ppuAddressBus(uint16_t a)override{mmc3.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;write_u8(o,prgOuter);write_u8(o,chrOuter);write_u8(o,select);write_u8(o,wideBank);write_bool(o,wide);mmc3.saveState(o);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t po,co,s,b;bool w;
  if(!read_u8(p,e,po)||!read_u8(p,e,co)||!read_u8(p,e,s)||!read_u8(p,e,b)||!read_bool(p,e,w)||po>1||co>1||b>7||!mmc3.loadState(p,e))return false;
  prgOuter=po;chrOuter=co;select=s;wideBank=b;wide=w;return true;
 }
private:
 Mapper004 mmc3;uint8_t prgOuter=0,chrOuter=0,select=0,wideBank=0;bool wide=false;
};
