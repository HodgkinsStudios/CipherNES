#include "Mappers/MapperEducation178.h"
#include "Mappers/MapperHP260.h"
#include "Mappers/MapperArchivalMulticarts.h"
#include <cassert>
#include <vector>
static unsigned p(Mapper&m,uint16_t a){uint32_t x;assert(m.cpuMapRead(a,x));return x;}
static unsigned c(Mapper&m,uint16_t a){uint32_t x;assert(m.ppuMapRead(a,x));return x;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t x;assert(m.cpuMapWrite(a,x,d));}
int main(){
 MapperEducation178 e(64,0,32768); assert(p(e,0x8000)==0&&p(e,0xc000)==16384);
 w(e,0x4802,2);w(e,0x4801,3);assert(p(e,0x8000)==18*16384u&&p(e,0xc000)==19*16384u);
 w(e,0x4800,3);assert(p(e,0x8000)==19*16384u&&p(e,0xc000)==23*16384u&&e.mirroringOverride()==0);
 w(e,0x4800,4);assert(p(e,0xc000)==19*16384u);w(e,0x4800,6);w(e,0x4801,2);assert(p(e,0xc000)==22*16384u);
 w(e,0x4803,3);assert(p(e,0x6123)==(Mapper::PRG_RAM_FLAG|0x6123u));assert(c(e,0x1fff)==0x1fff);
 std::vector<uint8_t>s;e.saveState(s);e.reset();auto it=s.data();const uint8_t*q=it;assert(e.loadState(q,it+s.size())&&q==it+s.size());assert(p(e,0x6123)==(Mapper::PRG_RAM_FLAG|0x6123u));
 MapperArchivalMulticarts t(64,0,265,0);assert(p(t,0x8000)==0&&p(t,0xc000)==7*16384u);
 w(t,0x8062,3);assert(p(t,0x8000)==27*16384u&&p(t,0xc000)==31*16384u&&t.mirroringOverride()==0);
 w(t,0xa080,2);assert(p(t,0x8000)==2*16384u&&p(t,0xc000)==2*16384u);
 w(t,0x8060,5);assert(p(t,0x8000)==5*16384u&&p(t,0xc000)==5*16384u);
 MapperArchivalMulticarts elf(16,16,261,0);w(elf,0x81e5,0);assert(p(elf,0x8000)==6*16384u&&p(elf,0xc000)==7*16384u&&c(elf,0x123)==5*8192u+0x123u);
 MapperArchivalMulticarts a(32,0,285,0);w(a,0x8000,0x2b);assert(p(a,0x8000)==11*16384u&&p(a,0xc000)==15*16384u&&a.mirroringOverride()==0);
 w(a,0x8000,0x54);assert(p(a,0x8000)==20*16384u&&p(a,0xc000)==21*16384u);
 MapperArchivalMulticarts bs(8,8,286,0);assert(p(bs,0x8000)==15*8192u);w(bs,0xa414,0xff);assert(p(bs,0xa000)==4*8192u);
 w(bs,0xa425,0xff);assert(p(bs,0xa000)==4*8192u);w(bs,0x8806,0);assert(c(bs,0x1000)==6*2048u);assert(bs.mirroringOverride()==1);
 MapperHP260 hp(64,128,8192);w(hp,0x5000,4);w(hp,0x5001,5);assert(p(hp,0x8000)==5*16384u&&p(hp,0xc000)==5*16384u);
 w(hp,0x5002,3);assert(c(hp,0x1000)==3*8192u+0x1000u);
 w(hp,0x5000,0x84);w(hp,0x5001,8);assert(p(hp,0x8000)==5*16384u);
}
