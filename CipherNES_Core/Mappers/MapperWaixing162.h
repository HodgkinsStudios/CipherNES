#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>
// Waixing FS304 (162), documented CPU bank equations and physical PPU
// A9 latched on PPU A13 rise. https://www.nesdev.org/wiki/INES_Mapper_162
class MapperWaixing162 final:public Mapper{
public:
 explicit MapperWaixing162(uint16_t p):Mapper(p,0){reset();}
 uint32_t capabilities()const override{return MAPPER_CAP_PPU_ADDRESS_BUS;}
 void reset()override{r.fill(0);half=0;lastA13=false;}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&8191u);return true;}
  if(a<0x8000)return false;m=(bank()%(prgBanks/2u))*32768u+(a&32767u);return true;
 }
 bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
  if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&8191u);return true;}
  if((a&0xfc00u)!=0x5000u)return false;r[(a>>8)&3u]=d;m=0;return true;
 }
 bool ppuMapRead(uint16_t a,uint32_t&m)override{
  if(a>=8192)return false;m=(r[0]&128u)?(a&4095u)|(unsigned(half)<<12):a;return true;
 }
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 void ppuAddressBus(uint16_t a)override{bool a13=(a&0x2000u)!=0;if(a13&&!lastA13)half=(a>>9)&1u;lastA13=a13;}
 // Preserve the earlier AdditionalBoards state shape. Formerly unused regs
 // 4/5 now store physical CHR latch/A13 state; old states have zero there.
 void saveState(std::vector<uint8_t>&o)const override{
  using namespace ciphernes_state;for(unsigned i=0;i<4;++i)write_u16(o,uint16_t((bank()%(prgBanks/2u))*4u+i));
  for(unsigned i=0;i<8;++i)write_u16(o,uint16_t((r[0]&128u)?(half*4u+(i&3u)):i));
  for(auto v:r)write_u8(o,v);write_u8(o,half);write_bool(o,lastA13);write_u8(o,0);write_u8(o,0);
  write_u8(o,0xff);write_u16(o,0);write_u8(o,0);for(unsigned i=0;i<3;++i)write_bool(o,false);
  for(unsigned i=0;i<5;++i)write_u8(o,0);write_u16(o,0);write_bool(o,false);write_bool(o,true);
  write_u8(o,0);write_bool(o,false);write_bool(o,false);write_bool(o,false);
 }
 bool loadState(const uint8_t*&p,const uint8_t*e)override{
  using namespace ciphernes_state;uint16_t v;for(unsigned i=0;i<12;++i)if(!read_u16(p,e,v))return false;
  std::array<uint8_t,4>a{};for(auto&x:a)if(!read_u8(p,e,x))return false;
  uint8_t h,b;bool n;if(!read_u8(p,e,h)||h>1||!read_bool(p,e,n)||!read_u8(p,e,b)||!read_u8(p,e,b)||!read_u8(p,e,b)||!read_u16(p,e,v)||!read_u8(p,e,b))return false;
  bool old;for(unsigned i=0;i<3;++i)if(!read_bool(p,e,old))return false;for(unsigned i=0;i<5;++i)if(!read_u8(p,e,b))return false;
  if(!read_u16(p,e,v)||!read_bool(p,e,old)||!read_bool(p,e,old)||!read_u8(p,e,b)||!read_bool(p,e,old)||!read_bool(p,e,old)||!read_bool(p,e,old))return false;
  r=a;half=h;lastA13=n;return true;
 }
private:
 unsigned bank()const{const unsigned a16=(r[3]&4u)?(r[0]&2u):2u;
  const unsigned a15=(r[3]&1u)?((r[3]&4u)?(r[0]&1u):1u):((r[1]>>1)&1u);
  return ((r[2]&3u)<<4)|(r[0]&12u)|a16|a15;
 }
 std::array<uint8_t,4>r{};uint8_t half=0;bool lastA13=false;
};
