#include "Mappers/MapperWaixing162.h"
#include "Mappers/MapperAdditionalBoards.h"
#include "Mappers/MapperPegasus104.h"
#include <cassert>
#include <vector>
static uint32_t prg(Mapper&m,uint16_t a){uint32_t v=0;assert(m.cpuMapRead(a,v));return v;}
static uint32_t chr(Mapper&m,uint16_t a){uint32_t v=0;assert(m.ppuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t x=0;assert(m.cpuMapWrite(a,x,d));}
int main(){
 MapperWaixing162 x(128);assert(prg(x,0x8000)==2u*32768u);
 w(x,0x5100,2);assert(prg(x,0x8000)==3u*32768u);
 w(x,0x5300,4);assert(prg(x,0x8000)==1u*32768u);
 w(x,0x5000,0x86);assert(prg(x,0x8000)==7u*32768u);
 w(x,0x5300,5);assert(prg(x,0x8000)==6u*32768u);
 w(x,0x5200,2);assert(prg(x,0x8000)==38u*32768u);
 assert(chr(x,0x1123)==0x123);
 x.ppuAddressBus(0x2200);assert(chr(x,0x0123)==0x1123&&chr(x,0x1123)==0x1123);
 x.ppuAddressBus(0x2000);assert(chr(x,0x0123)==0x1123);
 x.ppuAddressBus(0x0000);x.ppuAddressBus(0x2000);assert(chr(x,0x1123)==0x0123);
 x.ppuAddressBus(0);x.ppuAddressBus(0x2200);
 std::vector<uint8_t>b;x.saveState(b);assert(b.size()==52);
 MapperWaixing162 y(128);const uint8_t*p=b.data();assert(y.loadState(p,p+b.size())&&p==b.data()+b.size()&&prg(y,0x8000)==prg(x,0x8000)&&chr(y,0)==chr(x,0));
 MapperAdditionalBoards old(128,0,162);w(old,0x5300,5);w(old,0x5000,4);w(old,0x5200,1);std::vector<uint8_t>v;old.saveState(v);assert(v.size()==b.size());p=v.data();assert(y.loadState(p,p+v.size())&&prg(y,0x8000)==20u*32768u);
 MapperPegasus104 peg;w(peg,0xc000,5);assert(prg(peg,0x8000)==5u*16384u);w(peg,0x8000,12); assert(prg(peg,0xc000)==15u*16384u);
}
