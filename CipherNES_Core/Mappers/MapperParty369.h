#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>
// N49C-300: https://www.nesdev.org/wiki/NES_2.0_Mapper_369
// Documented register values select standard NROM, 2722 and MMC3 apertures.
class MapperParty369 final:public Mapper{
public:
 MapperParty369():Mapper(32,48),inner(32,48,8192){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{mode=bank=0;ram=true;counter=0;enabled=cycleIrq=false;inner.reset();inner.setMmc3AlternateIrqRevision(true);sync();}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=ram?(PRG_RAM_FLAG|(a&8191u)):(14u*8192u+(a&8191u));return true;}
  if(a<0x8000)return false;
  m=unsigned(prg[(a>>13)&3])*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x4100&&a<0x5000&&(a&0xc100)==0x4100){mode=d;sync();m=0;return true;}
  if(a>=0x6000&&a<0x8000){if(!ram)return false;m=PRG_RAM_FLAG|(a&8191u);return true;}
  if(a<0x8000)return false;
  m=0;
  if(mode==0x13){
   switch(a&0xe000){case 0x8000:counter=0;enabled=cycleIrq=false;inner.irqClear();break;
    case 0xa000:enabled=true;break;case 0xe000:bank=d&7u;sync();break;}
   return true;
  }
  if((a&0xe001)==0xe000)cycleIrq=false;
  inner.cpuMapWrite(a,m,d);sync();return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;const auto bank=chr[a>>10];m=bank<384u?unsigned(bank)*1024u+(a&1023u):CHR_OPEN_BUS;return true;}
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return inner.mirroringOverride();}
 bool usesCpuClock()const override{return true;}
 void cpuClock()override{if(mode==0x13 && enabled && ++counter>=4096u){enabled=false;cycleIrq=true;}}
 bool irqState()const override{return cycleIrq||inner.irqState();}
 void irqClear()override{cycleIrq=false;inner.irqClear();}
 void ppuAddressBus(uint16_t a)override{if(mode!=0x13)inner.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;write_u8(o,mode);write_u8(o,bank);write_u16(o,counter);write_bool(o,ram);write_bool(o,enabled);write_bool(o,cycleIrq);for(auto n:prg)write_u8(o,n);for(auto n:chr)write_u16(o,n);inner.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;if(!read_u8(p,e,mode)||!read_u8(p,e,bank)||bank>7||!read_u16(p,e,counter)||counter>4096||!read_bool(p,e,ram)||!read_bool(p,e,enabled)||!read_bool(p,e,cycleIrq))return false;for(auto&n:prg)if(!read_u8(p,e,n)||n>=64)return false;for(auto&n:chr)if(!read_u16(p,e,n)||n>=512)return false;return inner.loadState(p,e);}
private:
 void sync(){
  if(mode==0||mode==1||mode==0x13){
   if(mode==0x13){ram=false;prg={12,13,uint8_t(8u|bank),15};}
   else for(unsigned i=0;i<4;++i)prg[i]=uint8_t(4u*mode+i);
   for(unsigned i=0;i<8;++i)chr[i]=uint16_t((mode&3u)*8u+i);
  }else if(mode==0x37||mode==0xff){
   ram=true;uint32_t n=0;
   for(unsigned i=0;i<4;++i){inner.cpuMapRead(uint16_t(0x8000u+i*8192u),n);prg[i]=uint8_t((mode==0x37?0x10u:0x20u)|((n>>13)&(mode==0x37?15u:31u)));}
   for(unsigned i=0;i<8;++i){inner.ppuMapRead(uint16_t(i*1024u),n);chr[i]=uint16_t((mode==0x37?0x80u:0x100u)|((n>>10)&(mode==0x37?127u:255u)));}
  }
 }
 Mapper004 inner;uint8_t mode=0,bank=0;uint16_t counter=0;bool ram=true,enabled=false,cycleIrq=false;
 std::array<uint8_t,4>prg{};std::array<uint16_t,8>chr{};
};
