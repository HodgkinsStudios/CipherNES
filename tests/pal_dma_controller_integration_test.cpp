#include "bus.h"
#include "cpu6502.h"
#include <cassert>
#include <cstdio>
// Real CPU instruction stream in internal RAM, 1024 controller reads of
// eight bits each while DMC repeatedly fetches samples and OAM DMA runs.
// No ROM-dependent shortcuts. Expected pad pattern is externally supplied.
static void check(unsigned port) {
    Bus b; CPU6502 c; c.connect(&b); b.cpu=&c;b.setPalTiming(true);b.reset();
    // OAMDMA $02; strobe; eight LDA $4016/7, LSR, ROL; compare $A5;
    // increment trial counter, repeat to 1024, then loop at $0330.
    uint8_t code[]={0xa9,0x02,0x8d,0x14,0x40,0xa9,0x01,0x8d,0x16,0x40,0xa9,0x00,0x8d,0x16,0x40,0xa2,0x08,0x85,0x20,0xad,0x16,0x40,0x4a,0x26,0x20,0xca,0xd0,0xf7,0xa5,0x20,0xc9,0xa5,0xf0,0x02,0xe6,0x21,0xe6,0x22,0xd0,0xd8,0xe6,0x23,0xa5,0x23,0xc9,0x04,0xd0,0xd0,0x4c,0x30,0x03};
    code[20]=uint8_t(0x16+port);
    for(unsigned i=0;i<sizeof(code);++i)b.ram[0x300+i]=code[i];
    c.PC=0x300;b.controller[port]=0xA5;
    b.cpuWrite(0x4010,0x4F); b.cpuWrite(0x4012,0); b.cpuWrite(0x4013,0xFF);b.cpuWrite(0x4015,0x10);
    unsigned fetched=0,overlap=0,trials=0,bad=0;uint8_t last=b.ram[0x22];
    for(unsigned i=0;i<4000000 && b.ram[0x23]<4;++i){
        const auto addr=b.apu.dmcDmaAddress();const bool oam=b.dmaTransfer;b.clock();
        if(b.apu.dmcDmaAddress()!=addr){++fetched;if(oam)++overlap;}
        if(last!=b.ram[0x22]){last=b.ram[0x22];++trials;if(b.ram[0x20]!=0xA5)++bad;}
    }
    std::printf("PAL port %u: %u reports, %u corrupt, %u sample fetches, %u during OAM DMA\n",port+1,trials,bad,fetched,overlap);
    assert(trials==1024 && bad==0 && b.ram[0x21]==0 && fetched>100 && overlap>100);
}
int main(){check(0);check(1);std::puts("PASS PAL controller reports with overlapping DMC and OAM DMA");}
