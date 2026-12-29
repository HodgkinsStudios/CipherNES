#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
// F-15, 811120-C and 830118C boards bind an MMC3's physical address
// outputs to separate outer latch logic. Documented UNIF board identities
// and independently pinned reference register behavior; strict native
// MMC3 A12/IRQ path remains unchanged.
class MapperUnifMmc3 final:public Mapper{
public:
 MapperUnifMmc3(uint16_t p,uint16_t c,unsigned board):Mapper(p,c),id(board),core(p,c,board==259?0:8192){reset();}
 static bool geometry(unsigned id,unsigned p,unsigned c,unsigned sub){return !sub&&((id==259&&p==16&&c==32)||((id==287||id==348)&&p==32&&c==64));}
 uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{reset(true);}
 void reset(bool hard)override{
  const auto prev=resetMode;outer=0;enabled=false;resetMode=(!hard&&id==287)?uint8_t(prev^4u):0;core.reset(hard);
 }
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x8000)return core.cpuMapRead(a,m);
  uint32_t n; if(!core.cpuMapRead(a,n))return false;
  unsigned bank=n>>13;
  switch(id){
   case 259:{unsigned b=outer&15u;if(outer&8u)b=(b&~1u)|((a>>14)&1u);bank=b*2u+((a>>13)&1u);break;}
   case 287:if(outer&(8u|resetMode))bank=((outer&3u)*16u+((outer>>4)&3u)*4u)+((a>>13)&3u);
    else bank=(outer&3u)*16u+(bank&15u);break;
   case 348:{const unsigned outerBank=(outer&12u)*4u;unsigned slot=(a>>13)&3u;
    if((outer&12u)==12u&&slot>=2){uint32_t low;if(!core.cpuMapRead(uint16_t(a-0x4000u),low))return false;bank=((low>>13)&15u)|0x32u;}
    else bank=outerBank|(bank&15u);break;}
  }
  m=(bank&(prgBanks*2u-1u))*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(id==259&&a>=0x6000&&a<0x8000){if(enabled)outer=d&15u;m=0;return true;}
  if(id==287&&a>=0x6000&&a<0x8000){outer=uint8_t(a);m=0;return true;}
  if(id==348&&a>=0x6800&&a<=0x68ff){outer=d;m=0;return true;}
  if((a&0xe001u)==0xa001u)enabled=(d&128u)!=0;
  return core.cpuMapWrite(a,m,d);
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  uint32_t n;if(a>=0x2000||!core.ppuMapRead(a,n))return false;
  unsigned bank=n>>10;
  if(id==287)bank|=(outer&3u)*128u;
  if(id==348)bank=(bank&127u)|((outer&12u)*32u);
  m=(bank&(chrBanks*8u-1u))*1024u+(a&1023u);return true;
 }
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{return core.mirroringOverride();}
 bool irqState()const override{return core.irqState();}
 void irqClear()override{core.irqClear();}
 void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
 void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;write_u8(o,outer);write_u8(o,resetMode);write_bool(o,enabled);core.saveState(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint8_t a,b;bool c;if(!read_u8(p,e,a)||!read_u8(p,e,b)||(b!=0&&b!=4)||!read_bool(p,e,c)||!core.loadState(p,e))return false;outer=a;resetMode=b;enabled=c;return true;
 }
private:const unsigned id;Mapper004 core;uint8_t outer=0,resetMode=0;bool enabled=false;
};
