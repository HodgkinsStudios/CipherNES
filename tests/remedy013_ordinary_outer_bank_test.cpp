#include "Mappers/MapperJY.h"
#include "Mappers/MapperGn366.h"
#include "Mappers/MapperPegasus104.h"
#include <cassert>
#include <vector>
static uint32_t prg(Mapper&m,uint16_t a){uint32_t v=0;assert(m.cpuMapRead(a,v));return v;}
static uint32_t chr(Mapper&m,uint16_t a){uint32_t v=0;assert(m.ppuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t x=0;assert(m.cpuMapWrite(a,x,d));}
int main(){
 MapperJY jy(32,64,281);assert(prg(jy,0xe000)==31u*8192u);
 w(jy,0xd003,1);assert(prg(jy,0xe000)==63u*8192u&&chr(jy,0)==256u*1024u);
 w(jy,0xd000,0x82);w(jy,0x8003,0x22);assert(prg(jy,0x6000)==34u*8192u);
 w(jy,0xd000,0x18);w(jy,0x9000,5);assert(chr(jy,0)==261u*1024u);
 w(jy,0xd000,0x60);w(jy,0xb000,0x80);assert(chr(jy,0x2000)==384u*1024u);
 MapperGn366 gn;assert(prg(gn,0xe000)==15u*8192u);
 w(gn,0x6010,0);assert(prg(gn,0xe000)==31u*8192u&&chr(gn,0)==128u*1024u);
 w(gn,0x6030,0);assert(prg(gn,0xe000)==63u*8192u);w(gn,0x6080,0);assert(prg(gn,0xe000)==15u*8192u);w(gn,0x6010,0);assert(prg(gn,0xe000)==15u*8192u);
 gn.reset();w(gn,0xa001,64);w(gn,0x6010,0);assert(prg(gn,0xe000)==15u*8192u);
 MapperPegasus104 peg;assert(prg(peg,0xc000)==15u*16384u);
 w(peg,0x8927,12);assert(prg(peg,0xc000)==15u*16384u);
 for(unsigned i=0;i<MapperPegasus104::NominalPowerHold;++i)peg.cpuClock();
 w(peg,0x8000,4);w(peg,0xc000,2);assert(prg(peg,0x8000)==66u*16384u&&prg(peg,0xc000)==79u*16384u);
 w(peg,0x8000,9);w(peg,0x8000,2);assert(prg(peg,0xc000)==31u*16384u);
 peg.reset(false);assert(prg(peg,0xc000)==31u*16384u);std::vector<uint8_t>state;peg.saveState(state);MapperPegasus104 other;const uint8_t*p=state.data();assert(other.loadState(p,p+state.size())&&prg(other,0xc000)==31u*16384u);
}
