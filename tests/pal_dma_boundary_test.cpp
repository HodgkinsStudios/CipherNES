#include "bus.h"
#include "cpu6502.h"
#include <cassert>
#include <cstdio>
// Synthetic RAM program repeatedly reads side-effect registers while the DMC
// requests sample bytes. A PAL DMC fetch must not halt mid-instruction.
static void check(bool pal) {
    Bus b; CPU6502 c; c.connect(&b); b.cpu=&c; b.setPalTiming(pal); b.reset();
    c.PC=0x0000;
    const uint8_t code[]={0xAD,0x16,0x40,0xAD,0x07,0x20,0xAD,0x02,0x20,0x4C,0x00,0x00};
    for(unsigned i=0;i<sizeof(code);++i)b.ram[i]=code[i];
    b.cpuWrite(0x4010,0x4F); b.cpuWrite(0x4012,0); b.cpuWrite(0x4013,0xFF); b.cpuWrite(0x4015,0x10);
    unsigned fetched=0,mid=0,queuedMid=0;
    for(unsigned i=0;i<500000;++i){
        auto addr=b.apu.dmcDmaAddress(); bool boundary=c.complete();
        if(!boundary && b.apu.hasDmcDmaRequest())++queuedMid;
        b.clock();
        if(b.apu.dmcDmaAddress()!=addr){++fetched;if(!boundary)++mid;}
    }
    assert(fetched>100 && queuedMid>0);
    if(pal)assert(mid==0);else assert(mid>0);
    std::printf("%s: %u sample fetches, %u mid-instruction, %u queued-mid dots\n",pal?"PAL":"NTSC",fetched,mid,queuedMid);
}
int main(){check(false);check(true);std::puts("PASS 2A07 DMC instruction-boundary arbitration, 2A03 unchanged");}
