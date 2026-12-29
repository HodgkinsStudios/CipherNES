#include "Mappers/MapperUnifMmc3.h"
#include <cassert>
static uint32_t p(Mapper&m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static uint32_t c(Mapper&m,uint16_t a){uint32_t v;assert(m.ppuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d=0){uint32_t v;assert(m.cpuMapWrite(a,v,d));}
int main(){
 MapperUnifMmc3 a(16,32,259);w(a,0x6000,9);assert(p(a,0x8000)==0);w(a,0xa001,0x80);w(a,0x6000,9);assert(p(a,0x8000)==16*8192u&&p(a,0xc000)==18*8192u);
 w(a,0x8000,2);w(a,0x8001,0x90);assert(c(a,0x1000)==0x90*1024u);
 MapperUnifMmc3 b(32,64,287);w(b,0x6002);w(b,0x8000,6);w(b,0x8001,3);assert(p(b,0x8000)==35*8192u);
 w(b,0x6039);assert(p(b,0x8000)==28*8192u&&p(b,0xe000)==31*8192u);b.reset(false);w(b,0x6024);assert(p(b,0x8000)==8*8192u);
 MapperUnifMmc3 d(32,64,348);w(d,0x6800,4);w(d,0x8000,6);w(d,0x8001,5);assert(p(d,0x8000)==21*8192u);
 w(d,0x6800,12);assert(p(d,0x8000)==53*8192u&&p(d,0xc000)==55*8192u);
}
