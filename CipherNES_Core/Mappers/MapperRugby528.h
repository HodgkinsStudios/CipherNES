#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>
// UNL-831128C, documented two physical PRG populations 128 + 256 KiB,
// two 256 KiB CHR regions; FME7-like bank register addressing and VRC IRQ.
class MapperRugby528 final:public Mapper{
public:
 MapperRugby528():Mapper(24,64){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_IRQ|MAPPER_CAP_MIRRORING;}
 void reset()override{game=mir=mode=count=latch=low=loBank=0;hiBank=1;scale=341;irq=false;for(unsigned i=0;i<8;++i)chr[i]=i;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a<0x6000)return false;const unsigned mask=game?31u:15u,base=game?16u:0u;unsigned n;
  if(a<0x8000){if(low==1u){m=PRG_RAM_FLAG|(a&8191u);return true;}n=(low&mask)+game;}
  else{unsigned slot=(a>>13)&3u;n=base+(slot==0?(loBank&mask):slot==1?(hiBank&mask):slot==2?mask-1u:mask);}
  m=n*8192u+(a&8191u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x6000&&a<0x8000&&low==1u){m=PRG_RAM_FLAG|(a&8191u);return true;}
  if((a&0xf000u)!=0xa000u&&(a&0xf000u)!=0xc000u)return false;
  m=0;game=(a>>14)&1u;unsigned r=a&15u;if(r<8)chr[r]=d;else switch(r){
   case 8:low=d;break;case 9:loBank=d;break;case 10:hiBank=d;break;
   case 12:mir=d&3u;break;case 13:mode=d&7u;scale=341;if(mode&2u)count=latch;irq=false;break;
   case 14:mode=uint8_t((mode&~2u)|((mode&1u)<<1));irq=false;break;
   case 15:latch=d;break;
  }return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=(unsigned(game)*256u+chr[a>>10])*1024u+(a&1023u);return true;}
 bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 uint8_t mirroringOverride()const override{constexpr uint8_t v[]={1,0,3,4};return v[mir];}
 bool usesCpuClock()const override{return true;}
 bool irqState()const override{return irq;}
 void irqClear()override{irq=false;}
 void cpuClock()override{
  if(!(mode&2u))return;bool tick=mode&4u;
  if(!tick){scale-=3;if(scale<=0){scale+=341;tick=true;}}
  if(tick){if(count==255u){count=latch;irq=true;}else ++count;}
 }
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;for(auto n:{game,mir,mode,count,latch,low,loBank,hiBank})write_u8(o,n);for(auto n:chr)write_u8(o,n);write_u16(o,uint16_t(scale));write_bool(o,irq);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;for(auto*n:{&game,&mir,&mode,&count,&latch,&low,&loBank,&hiBank})if(!read_u8(p,e,*n))return false;
  for(auto&n:chr)if(!read_u8(p,e,n))return false;uint16_t s;if(!read_u16(p,e,s)||s>341||!s||game>1||mir>3||mode>7||!read_bool(p,e,irq))return false;scale=s;return true;
 }
private:std::array<uint8_t,8>chr{};uint8_t game=0,mir=0,mode=0,count=0,latch=0,low=0,loBank=0,hiBank=1;int scale=341;bool irq=false;
};
