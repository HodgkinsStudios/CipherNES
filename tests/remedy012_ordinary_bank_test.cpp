#include "Mappers/MapperTec126.h"
#include "Mappers/MapperCoolboy268.h"
#include "Mappers/MapperParty369.h"
#include "Mappers/MapperEdu329.h"
#include <cassert>
#include <vector>
static uint32_t p(Mapper&m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static uint32_t c(Mapper&m,uint16_t a){uint32_t v;assert(m.ppuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t v=0;assert(m.cpuMapWrite(a,v,d));}
static void state(Mapper&m,Mapper&n){std::vector<uint8_t>v;m.saveState(v);const uint8_t*q=v.data();assert(n.loadState(q,q+v.size())&&q==v.data()+v.size());for(auto a:{0x6000,0x8000,0xa000,0xc000,0xe000}){uint32_t x=0,y=0;assert(m.cpuMapRead(a,x)==n.cpuMapRead(a,y)&&x==y);}for(unsigned a=0;a<8192;a+=1024)assert(c(m,a)==c(n,a));}
int main(){
 MapperTec126 old(128,128,true),canonical(128,128,false);
 assert(c(old,0)==(c(canonical,0)^0x40000u));
 w(old,0x6000,2);assert(p(old,0x8000)==0);
 w(old,0xa001,0x80);w(old,0x6000,2);assert(p(old,0x8000)==32u*8192u);
 w(old,0x8000,6);w(old,0x8001,7);assert(p(old,0x8000)==39u*8192u);
 MapperTec126 restored(128,128,true);state(old,restored);
 MapperTec126 opt(128,128,true,true);w(opt,0x6000,2);assert(p(opt,0x8000)==32u*8192u);
 MapperCoolboy268 cool,cool2;
 w(cool,0xa001,0x80);assert(p(cool,0x6000)==Mapper::PRG_RAM_FLAG);
 w(cool,0x8000,2);w(cool,0x8001,0x7f);assert(c(cool,0x1000)==0x7fu*1024u);
 uint32_t x;assert(cool.ppuMapWrite(0x1000,x,3)&&x==c(cool,0x1000));state(cool,cool2);
 MapperParty369 party,party2;assert(p(party,0xe000)==3u*8192u);
 w(party,0x4100,1);assert(p(party,0x8000)==4u*8192u&&c(party,0)==8u*1024u);
 w(party,0x4100,0x13);assert(p(party,0x6000)==14u*8192u&&p(party,0xe000)==15u*8192u);
 w(party,0xe000,4);assert(p(party,0xc000)==12u*8192u);
 w(party,0xa000,0);for(unsigned i=0;i<4095;++i)party.cpuClock();assert(!party.irqState());party.cpuClock();assert(party.irqState());w(party,0x8000,0);assert(!party.irqState());
 w(party,0x4100,0x37);assert(p(party,0x6000)==Mapper::PRG_RAM_FLAG&&p(party,0xe000)==31u*8192u);
 w(party,0x4100,0xff);assert(p(party,0xe000)==63u*8192u);state(party,party2);
 MapperEdu329 edu,edu2;w(edu,0x8000,0xc5);assert(p(edu,0x8000)==5u*32768u&&p(edu,0x6000)==(Mapper::PRG_RAM_FLAG|24576u));assert(edu.mirroringOverride()==3u);state(edu,edu2);
}
