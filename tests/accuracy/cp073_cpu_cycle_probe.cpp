// Compare every opcode across register, addressing, and interrupt scenarios.
// Build separately against reference and candidate core objects; compare stdout.
#include "cpu6502.h"
#include "bus.h"
#include <cstdio>
#include <memory>
#include <vector>
static uint64_t digest=14695981039346656037ull;
static void byte(uint8_t v){digest=(digest^v)*1099511628211ull;}
static void word(uint64_t v){for(unsigned i=0;i<8;++i)byte(v>>(i*8));}
int main(){
 for(unsigned op=0;op<256;++op)for(unsigned variant=0;variant<8;++variant){
  auto bus=std::make_unique<Bus>(); CPU6502 cpu;cpu.connect(bus.get());bus->cpu=&cpu;cpu.reset();
  for(int n=0;n<8;++n)cpu.clock();
  uint32_t rng=0x9e3779b9u+variant;for(auto& x:bus->ram){rng=rng*1664525u+1013904223u;x=rng>>24;}
  cpu.A=uint8_t(variant*37);cpu.X=variant&1?0xff:1;cpu.Y=variant&2?0xfe:2;cpu.SP=uint8_t(0xfd-variant);cpu.P=uint8_t(0x20|(variant&1?0xc3:0)|(variant&2?4:0));
  cpu.PC=(variant&4)?0x02fe:0x0280;bus->ram[cpu.PC]=op;bus->ram[(cpu.PC+1)&0x7ff]=(variant&1)?0xff:0x10;bus->ram[(cpu.PC+2)&0x7ff]=0x01;
  word(op);word(variant);
  for(int cycle=0;cycle<16;++cycle){
   if(cycle==3 && (variant&4))cpu.nmi();if(cycle==5 && (variant&2))cpu.irq();
   if(cycle==2 && (variant&1))cpu.notifyDmaCycle();
   uint16_t address=0;bool wr=false;bool known=cpu.upcomingBusAccess(address,wr);word(address);byte(wr);byte(known);
   cpu.clock();std::vector<uint8_t> state;cpu.saveState(state);for(auto v:state)byte(v);for(auto v:bus->ram)byte(v);word(bus->cpuAddressBus);byte(bus->cpuOpenBus);byte(bus->cpuInternalBus);
  }
 }
 printf("256 opcodes x 8 scenarios x 16 cycles = 32768 comparisons; FNV-1a %016llx\n",(unsigned long long)digest);
}
