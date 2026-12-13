// Isolated bank-address translation benchmark (not whole-emulator FPS).
#include "Mappers/Mapper001.h"
#include "Mappers/Mapper004.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
static void serial(Mapper001& m, uint16_t addr, uint8_t value){uint32_t off=0;for(unsigned i=0;i<5;++i){m.cpuClockEx(0,0,false,false);m.cpuClockEx(0,0,false,false);m.cpuMapWrite(addr,off,(value>>i)&1);}}
__attribute__((noinline)) static uint64_t run(Mapper& m,unsigned iterations){
    uint64_t sum=0;uint32_t rng=0x6502;uint32_t off=0;
    for(unsigned n=0;n<iterations;++n){rng=rng*1664525u+1013904223u;uint16_t addr=uint16_t(0x8000u|(rng>>17));if((n&31u)==0)m.ppuAddressBus((rng>>12)&0x1000u);if(m.cpuMapRead(addr,off))sum+=off;}
    return sum;
}
int main(int argc,char**argv){unsigned count=argc>2?std::strtoul(argv[2],nullptr,10):20000000u;bool mmc1=argc<2||std::string(argv[1])=="mmc1";Mapper001 a(32,0,0,false,32768);Mapper004 b(32,16);serial(a,0x8000,0x1c);serial(a,0xa000,0x10);serial(a,0xc000,0);serial(a,0xe000,6);uint32_t off;b.cpuMapWrite(0x8000,off,6);b.cpuMapWrite(0x8001,off,17);Mapper& m=mmc1?static_cast<Mapper&>(a):static_cast<Mapper&>(b);auto t=std::chrono::steady_clock::now();auto sum=run(m,count);auto ns=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count();std::printf("%s %.6f ns/read %llu\n",mmc1?"MMC1":"MMC3",ns/count,static_cast<unsigned long long>(sum));}
