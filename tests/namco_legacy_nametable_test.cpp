#include "Mappers/Mapper019.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 Mapper019 fixed(8,16,Mapper019::LegacyFixedVerticalNametables), normal(8,16);
 uint32_t mapped=0;uint8_t value=0;
 assert(fixed.nametableWrite(0x2000,0x11));assert(fixed.nametableWrite(0x2400,0x22));
 assert(fixed.nametableRead(0x2800,value)&&value==0x11);
 assert(fixed.nametableRead(0x2c00,value)&&value==0x22);
 assert(!normal.nametableRead(0x2000,value));
 assert(normal.cpuMapWrite(0xc000,mapped,0xe1));assert(normal.nametableWrite(0x2000,0x33));
 assert(fixed.cpuMapWrite(0xc000,mapped,0x01));assert(fixed.nametableRead(0x2000,value)&&value==0x11);
 assert(fixed.cpuMapWrite(0x8000,mapped,3));assert(fixed.ppuMapRead(0,mapped)&&mapped==3072);
 for(auto*m:{&fixed,&normal}){assert(m->cpuMapWrite(0x5000,mapped,0xfe));assert(m->cpuMapWrite(0x5800,mapped,0xff));m->cpuClock();assert(m->irqState());}
 std::vector<uint8_t>s;fixed.saveState(s);fixed.reset();const uint8_t*p=s.data();assert(fixed.loadState(p,p+s.size())&&p==s.data()+s.size());assert(fixed.nametableRead(0x2800,value)&&value==0x11);
 puts("PASS fixed vertical nametable compatibility, generic N163 isolation, pattern bank, IRQ and state");
}
