#include "Mappers/Mapper8237A.h"
#include "Mappers/MapperRugby528.h"
#include "Mappers/MapperTetris283.h"
#include <cassert>
#include <vector>
static uint32_t p(Mapper&m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t v;assert(m.cpuMapWrite(a,v,d));}
int main(){
 Mapper8237A a(128,256);w(a,0x5000,0xa2);w(a,0x5001,0x0a);assert(p(a,0x8000)==196u*8192u&&p(a,0xc000)==198u*8192u);
 w(a,0x5000,0);w(a,0x5001,0);w(a,0x8000,6);w(a,0x8001,7);assert(p(a,0x8000)==7u*8192u);w(a,0x5001,8);assert(p(a,0x8000)==135u*8192u);
 MapperRugby528 b;assert(p(b,0xe000)==15u*8192u);w(b,0xc009,5);assert(p(b,0x8000)==21u*8192u&&p(b,0xe000)==47u*8192u);w(b,0xc008,1);assert(p(b,0x6000)==Mapper::PRG_RAM_FLAG);
 w(b,0xc00f,0xfe);w(b,0xc00d,6);b.cpuClock();assert(!b.irqState());b.cpuClock();assert(b.irqState());w(b,0xc00e,0);assert(!b.irqState());
 MapperTetris283 e(17),f(20);assert(p(e,0x6000)==32u*8192u&&p(f,0x6000)==31u*8192u);w(e,0x8000,7);assert(p(e,0x8000)==7u*32768u);w(f,0x8000,9);assert(p(f,0x8000)==9u*32768u);
}
