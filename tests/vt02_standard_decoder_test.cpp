#include "Mappers/MapperVt02.h"
#include <cassert>
#include <cstdio>
int main(){MapperVt02 m(512);uint32_t x=0;assert(MapperVt02::geometry(512,0)&&!MapperVt02::geometry(511,0)&&!MapperVt02::geometry(512,1));
 assert(m.cpuMapRead(0xe000,x)&&x==63u*8192u);assert(m.cpuMapRead(0x8000,x)&&x==0);assert(!m.cpuMapRead(0x6000,x));
 m.cpuWriteDirect(0x4100,0x21);m.cpuWriteDirect(0x410b,7);m.cpuWriteDirect(0x4107,0x93);assert(m.cpuMapRead(0x8123,x)&&x==((2u*256u+0x93u)*8192u+0x123u));assert(m.cpuMapRead(0xe000,x)&&x==767u*8192u);
 m.cpuWriteDirect(0x410b,0x43);m.cpuWriteDirect(0x410a,0xb8);m.cpuWriteDirect(0x4109,0x3f);assert(m.cpuMapRead(0xc000,x)&&x==((512u+0xbfu)*8192u));
 m.cpuWriteDirect(0x4105,0x40);assert(m.cpuMapRead(0x8000,x)&&x==((512u+0xbfu)*8192u));
 m.cpuMapWrite(0x8000,x,0);m.cpuMapWrite(0x8001,x,0x20);m.cpuWriteDirect(0x2018,0x30);m.cpuWriteDirect(0x201a,0x04|0xe0);assert(m.ppuMapRead(0,x)&&x==((2048u+768u+224u)*1024u));assert(m.ppuMapRead(0x400,x)&&x==((2048u+768u+225u)*1024u));
 m.cpuMapWrite(0x8000,x,0x80);assert(m.ppuMapRead(0x1000,x)&&x==((2048u+768u+224u)*1024u));assert(m.ppuMapWrite(0x123,x,0x42)&&x==Mapper::CHR_OPEN_BUS);
 m.cpuWriteDirect(0x4106,0);assert(m.mirroringOverride()==1);m.cpuMapWrite(0xa000,x,1);assert(m.mirroringOverride()==0);
 m.cpuWriteDirect(0x410b,0x08);assert(m.cpuMapWrite(0x8000,x,7)&&m.cpuMapWrite(0x8001,x,0x45));m.cpuWriteDirect(0x410b,0x10);assert(!m.cpuMapRead(0x8000,x));
 m.cpuWriteDirect(0x410b,0);m.cpuWriteDirect(0x4101,2);m.cpuWriteDirect(0x4102,0);m.cpuWriteDirect(0x4104,0);m.ppuAddressBus(0x1000);m.ppuAddressBus(0);assert(!m.irqState());m.ppuAddressBus(0x1000);m.ppuAddressBus(0);assert(m.irqState());m.cpuWriteDirect(0x4103,0);assert(!m.irqState());
 std::vector<uint8_t>s;m.saveState(s);m.reset();const uint8_t*p=s.data();assert(m.loadState(p,p+s.size()));m.cpuWriteDirect(0x2010,0x86);assert(m.ppuMapRead(0,x)&&x==Mapper::CHR_OPEN_BUS);assert(m.debugText().find("unsupported writes=1")!=std::string::npos);
 MapperVt02 swap(512,true);swap.cpuWriteDirect(0x4107,5);assert(swap.cpuMapRead(0xa000,x)&&x==5u*8192u);swap.cpuMapWrite(0x8000,x,7);swap.cpuMapWrite(0x8001,x,4);assert(swap.cpuMapRead(0x8000,x)&&x==4u*8192u);
 std::puts("VT02 normal mode shared physical address decoding, masks, register forwarding/inhibition, IRQ selection and state tests passed; enhanced modes not claimed");}
