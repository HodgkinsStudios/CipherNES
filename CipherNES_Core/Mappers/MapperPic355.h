#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include "../image_identity.h"
#include <cstring>
#include <array>
#include <vector>

// PIC16C54 baseline (12-bit Harvard instructions, 512 words, two-level stack).
// Microchip DS30453E, instruction set table 10-2 and sections 5-8:
// https://ww1.microchip.com/downloads/en/DeviceDoc/30453E.pdf
// Cartridge pin routing https://www.nesdev.org/wiki/NES_2.0_Mapper_355
// The exact supplied Misc. ROM is executed, never a host-side game/IRQ hack.
class Pic16C54 {
public:
 bool loadProgram(const uint8_t* p,size_t n){
  if(!p||n!=1024)return false;
  for(unsigned i=0;i<512;++i){uint16_t v=p[2*i]|uint16_t(p[2*i+1])<<8;if(v>0xfffu)return false;program[i]=v;}
  identity=ciphernes_image::sha256(p,n);reset(true);return true;
 }
 void reset(bool hard){
  if(hard){file.fill(0);stack.fill(0);w=0;porta=portb=0;}
  pc=511;status=0x18;fsr=0;trisA=15;trisB=255;option=255;tmr=prescaler=0;tmrDelay=0;delay=0;phase=0;sleep=false;address=0;
 }
 void clock(uint16_t a){
  address=a;
  if(++phase<4)return;phase=0;
  // Internal timer uses PIC instruction clock if T0CS=0. No external
  // T0CKI transition is wired to this mapper's address monitor.
  if(tmrDelay) --tmrDelay;
  else if(!(option&0x20u)){
   if(option&8u)++tmr;
   else if(++prescaler>=(2u<<(option&7u))){prescaler=0;++tmr;}
  }
  if(delay){--delay;return;}if(sleep)return;
  execute();
 }
 bool irq()const{return !(trisA&1u)&&!(porta&1u);}
 uint16_t programCounter()const{return pc;}
 uint8_t accumulator()const{return w;}
 void save(std::vector<uint8_t>&o)const{
  using namespace ciphernes_state;write_bytes(o,identity.data(),identity.size());write_u16(o,pc);for(auto n:stack)write_u16(o,n);for(auto n:file)write_u8(o,n);
  for(auto n:{w,status,fsr,porta,portb,trisA,trisB,option,tmr,tmrDelay,delay,phase})write_u8(o,n);
  write_u16(o,prescaler);write_u16(o,address);write_bool(o,sleep);
 }
 bool restore(const uint8_t*&p,const uint8_t*e){
  using namespace ciphernes_state;if(identity.size()!=64u||size_t(e-p)<64u||std::memcmp(p,identity.data(),64u))return false;p+=64u;uint16_t x;if(!read_u16(p,e,x)||x>511)return false;pc=x;
  for(auto&n:stack)if(!read_u16(p,e,n)||n>511)return false;for(auto&n:file)if(!read_u8(p,e,n))return false;
  for(auto*n:{&w,&status,&fsr,&porta,&portb,&trisA,&trisB,&option,&tmr,&tmrDelay,&delay,&phase})if(!read_u8(p,e,*n))return false;
  return fsr<32&&porta<16&&trisA<16&&phase<4&&delay<2&&tmrDelay<3&&read_u16(p,e,prescaler)&&read_u16(p,e,address)&&read_bool(p,e,sleep);
 }
private:
 std::string identity;std::array<uint16_t,512>program{};std::array<uint16_t,2>stack{};std::array<uint8_t,32>file{};
 uint16_t pc=511,prescaler=0,address=0;uint8_t w=0,status=0x18,fsr=0,porta=0,portb=0,trisA=15,trisB=255,option=255,tmr=0,tmrDelay=0,delay=0,phase=0;bool sleep=false;
 uint8_t portAInputs()const{return uint8_t(1u|((address>>5)&2u)|((address>>3)&4u)|((address>>1)&8u));}
 uint8_t portBInputs()const{return uint8_t(((address>>12)&1u)|((address>>6)&2u)|((address>>8)&4u)|((address>>8)&8u)|((address>>5)&16u)|((address>>3)&32u)|((address>>7)&64u)|((address>>7)&128u));}
 uint8_t read(unsigned f)const{
  if(!f){f=fsr;if(!f)return 0;}
  switch(f){case 1:return tmr;case 2:return uint8_t(pc);case 3:return status;case 4:return fsr|0xe0u;
   case 5:return uint8_t((porta&~trisA)|(portAInputs()&trisA));case 6:return uint8_t((portb&~trisB)|(portBInputs()&trisB));default:return file[f&31u];}
 }
 void write(unsigned f,uint8_t v){
  if(!f){f=fsr;if(!f)return;}
  switch(f){case 1:tmr=v;tmrDelay=2;if(!(option&8u))prescaler=0;break;
   case 2:pc=v;delay=1;break;case 3:status=uint8_t((status&0x18u)|(v&0xe7u));break;
   case 4:fsr=v&31u;break;case 5:porta=v&15u;break;case 6:portb=v;break;default:file[f&31u]=v;break;}
 }
 void setFlag(uint8_t bit,bool b){if(b)status|=bit;else status&=uint8_t(~bit);}
 void z(uint8_t a){setFlag(4,a==0);}
 void skip(){pc=(pc+1)&511u;delay=1;}
 void execute(){
  const unsigned op=program[pc];pc=(pc+1)&511u;
  if(op==0)return;
  if(op==2){option=w;prescaler=0;return;}
  if(op==3){sleep=true;status=uint8_t((status|0x10u)&~8u);return;}
  if(op==4){status|=0x18u;if(option&8u)prescaler=0;return;}
  if(op==5){trisA=w&15u;return;}if(op==6){trisB=w;return;}
  if((op&0xfe0u)==0x020u){write(op&31u,w);return;}
  if(op==0x040u){w=0;z(w);return;}
  if((op&0xfe0u)==0x060u){write(op&31u,0);z(0);return;}
  const unsigned top=op>>8,k=op&255u,f=op&31u;
  if(top>=4u&&top<=7u){
   const unsigned bit=(op>>5)&7u;uint8_t v=read(f),mask=uint8_t(1u<<bit);
   if(top==4u)write(f,uint8_t(v&~mask));else if(top==5u)write(f,uint8_t(v|mask));
   else if((top==6u&&!(v&mask))||(top==7u&&(v&mask)))skip();
   return;
  }
  if(top==8u){w=uint8_t(k);pc=stack[1];stack[1]=stack[0];delay=1;return;}
  if(top==9u){stack[0]=stack[1];stack[1]=pc;pc=k;delay=1;return;}
  if((op&0xe00u)==0xa00u){pc=op&511u;delay=1;return;}
  if(top==12u){w=k;return;}
  if(top==13u){w|=k;z(w);return;}if(top==14u){w&=k;z(w);return;}if(top==15u){w^=k;z(w);return;}
  const unsigned group=op>>6;uint8_t a=read(f),r=0;bool setZ=false,doSkip=false;
  switch(group){
   case 2:r=uint8_t(a-w);setFlag(1,a>=w);setFlag(2,(a&15u)>=(w&15u));setZ=true;break;
   case 3:r=uint8_t(a-1);setZ=true;break;
   case 4:r=a|w;setZ=true;break;case 5:r=a&w;setZ=true;break;case 6:r=a^w;setZ=true;break;
   case 7:{unsigned n=unsigned(a)+w;r=n;setFlag(1,n>255u);setFlag(2,(a&15u)+(w&15u)>15u);setZ=true;break;}
   case 8:r=a;setZ=true;break;case 9:r=uint8_t(~a);setZ=true;break;case 10:r=uint8_t(a+1);setZ=true;break;
   case 11:r=uint8_t(a-1);doSkip=r==0;break;
   case 12:{bool carry=status&1u;setFlag(1,a&1u);r=uint8_t((a>>1)|(carry?128u:0u));break;}
   case 13:{bool carry=status&1u;setFlag(1,a&128u);r=uint8_t((a<<1)|(carry?1u:0u));break;}
   case 14:r=uint8_t((a<<4)|(a>>4));break;case 15:r=uint8_t(a+1);doSkip=r==0;break;
   default:return;
  }
  if(op&0x20u)write(f,r);else w=r;if(setZ)z(r);if(doSkip)skip();
 }
};

class MapperPic355 final:public Mapper{
public:
 MapperPic355(const uint8_t*data,size_t n):Mapper(2,0),valid(pic.loadProgram(data,n)){}
 bool imageValid()const{return valid;}
 uint32_t capabilities()const override{return MAPPER_CAP_IRQ;}
 bool usesCpuClock()const override{return true;}
 void cpuClockEx(uint64_t,uint16_t addr,bool,bool)override{pic.clock(addr);}
 bool irqState()const override{return pic.irq();}
 void reset(bool hard)override{pic.reset(hard);}
 void reset()override{pic.reset(true);}
 bool cpuMapRead(uint16_t a,uint32_t&m)override{if(a<0x8000)return false;m=a&0x7fffu;return true;}
 bool cpuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
 bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=a;return true;}
 bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
 void saveState(std::vector<uint8_t>&o)const override{pic.save(o);}
 bool loadState(const uint8_t*&p,const uint8_t*e)override{return pic.restore(p,e);}
private:Pic16C54 pic;bool valid;
};
