#include "cartridge.h"
#include "Mappers/Mapper018.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
int main(){
  for(unsigned shift:{0u,2u,5u,7u}) {
    std::vector<uint8_t> rom(16+32768+8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[6]=0x20;rom[7]=0x18;rom[10]=shift;
    {std::ofstream f("m18.nes",std::ios::binary);f.write((const char*)rom.data(),rom.size());}
    Cartridge c("m18.nes");assert(c.imageValid());unsigned bytes=shift?64u<<shift:0;assert(c.prgRamMem().size()==bytes);
    uint8_t d=0;assert(c.cpuWrite(0x9ffe,3));assert(c.cpuWrite(0x602a,0x57)==bool(bytes));
    if(bytes){assert(c.cpuRead(0x602a,d)&&d==0x57);if(bytes<8192)assert(c.cpuRead(0x602a+bytes,d)&&d==0x57);}
    else assert(!c.cpuRead(0x602a,d));
    for(unsigned control:{0u,2u,1u,3u}){
      assert(c.cpuWrite(0x9002,control));bool enabled=bytes&&(control&1);
      assert(c.cpuRead(0x602a,d)==enabled);assert(c.cpuWrite(0x602a,0x67)==enabled);
      if(enabled)assert(c.cpuRead(0x602a,d)&&d==(control==3?0x67:0x57));
      std::vector<uint8_t> state;c.saveState(state);assert(c.cpuWrite(0x9002,0));const uint8_t*p=state.data();assert(c.loadState(p,p+state.size(),22)&&p==state.data()+state.size());assert(c.cpuRead(0x602a,d)==enabled);
    }
  }
  for(unsigned mode=0;mode<4;++mode){
    Mapper018 m(2,1);uint32_t a=0;unsigned masks[]={65535,4095,255,15};
    for(unsigned count:{0u,1u,2u,masks[mode]}){
      m.reset();for(unsigned n=0;n<4;++n)m.cpuMapWrite(0xe000+n,a,uint8_t(count>>(4*n)));
      m.cpuMapWrite(0xf000,a,0);m.cpuMapWrite(0xf001,a,uint8_t(1|(mode?1u<<mode:0u)));
      for(unsigned n=0;n<count;++n){m.cpuClock();assert(!m.irqState());}
      m.cpuClock();assert(m.irqState());m.cpuMapWrite(0xf001,a,0);assert(!m.irqState());m.cpuClock();assert(!m.irqState());
    }
  }
  Mapper018 old(2,1);std::vector<uint8_t> state;old.saveState(state);state[17]=0; // old untagged IRQ size byte
  Mapper018 restored(2,1);const uint8_t*p=state.data();assert(restored.loadState(p,p+state.size())&&p==state.data()+state.size());uint32_t a=0;assert(restored.cpuMapWrite(0x6000,a,9)&&a==Mapper::PRG_RAM_FLAG);
  std::remove("m18.nes");std::puts("PASS mapper18: 4 RAM geometries, all protect states, register mirrors, save migration, 4 IRQ widths and borrow timing");
}
