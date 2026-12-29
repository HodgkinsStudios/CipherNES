#include "Mappers/MapperUnifDiscrete.h"
#include "Mappers/MapperCommonBoards.h"
#include <cassert>
#include <vector>
static uint32_t p(Mapper&m,uint16_t a){uint32_t v;assert(m.cpuMapRead(a,v));return v;}
static uint32_t c(Mapper&m,uint16_t a){uint32_t v;assert(m.ppuMapRead(a,v));return v;}
static void w(Mapper&m,uint16_t a,uint8_t d=0){uint32_t v;assert(m.cpuMapWrite(a,v,d));}
int main(){
 MapperUnifDiscrete a(8,8,236);w(a,0x8025);w(a,0xc022);assert(p(a,0x8000)==2u*16384u&&p(a,0xc000)==3u*16384u&&c(a,0)==5u*8192u&&a.mirroringOverride()==0);
 w(a,0xc011);assert(p(a,0x800b)==16384u&&p(a,0xc00f)==7*16384u);
 MapperUnifDiscrete b(128,0,289);w(b,0x6000,2);w(b,0x6001,0x10);w(b,0x8000,3);assert(p(b,0x8000)==19u*16384u&&p(b,0xc000)==23u*16384u);uint32_t v;assert(b.ppuMapWrite(0x100,v,0));w(b,0x6000,6);assert(!b.ppuMapWrite(0x100,v,0));
 MapperUnifDiscrete d(32,32,290);w(d,0xc285);assert(p(d,0x8000)==16u*16384u&&p(d,0xc000)==16u*16384u&&c(d,0)==21u*8192u);
 MapperUnifDiscrete e(8,16,299);w(e,0x8000,0xa3);assert(p(e,0x8000)==4u*16384u&&c(e,0)==11u*8192u&&e.mirroringOverride()==1);
 MapperUnifDiscrete f(8,8,300);w(f,0x8015);assert(p(f,0xc000)==5u*16384u&&c(f,0)==5u*8192u);
 MapperUnifDiscrete h(64,64,314);assert(p(h,0x8000)==7u*16384u&&p(h,0xc000)==7u*16384u);w(h,0x5000,0);w(h,0x5003,2);assert(p(h,0x8000)==2u*16384u&&p(h,0xc000)==7u*16384u);
 MapperUnifDiscrete i(8,8,319,true);w(i,0x6004,0x58);assert(p(i,0x8000)==3u*16384u&&p(i,0xc000)==7u*16384u);
 MapperUnifDiscrete j(32,64,331);w(j,0xa000,0x0b);w(j,0xc000,0x1d);w(j,0xe000,1);assert(p(j,0x8000)==11u*16384u&&p(j,0xc000)==15u*16384u&&c(j,0)==33u*4096u&&c(j,0x1000)==35u*4096u);

 MapperCommonBoards k(32,0,242);assert(p(k,0x8000)==0&&p(k,0xc000)==0&&p(k,0xfffc)==0x3ffcu);w(k,0x8081);assert(p(k,0xc000)==16384u);w(k,0x820c);assert(p(k,0x8000)==3u*16384u&&p(k,0xc000)==7u*16384u);k.reset();assert(p(k,0xc000)==0);
 std::vector<uint8_t> s;j.saveState(s);j.reset();auto* q=static_cast<const uint8_t*>(s.data());assert(j.loadState(q,s.data()+s.size())&&p(j,0x8000)==11u*16384u);
}
