#include "apu2A03.h"
#include <cstdio>

// Digital DAC contract, independent of host filtering and sample rate.
// Hardware measurements and author tests: https://forums.nesdev.org/viewtopic.php?t=10056
// Documented overflow, negate, and write behavior: https://www.nesdev.org/wiki/APU_Sweep
struct Test { unsigned period; uint8_t sweep; bool audible; const char* name; };
int main() {
    constexpr Test cases[]={
        {0x007,0x08,false,"raw period below eight"},
        {0x008,0x09,true, "negate result below eight; valid raw period"},
        {0x3ff,0x00,true, "disabled/zero shift: target $7fe"},
        {0x400,0x00,false,"disabled/zero shift: target $800"},
        {0x400,0x80,false,"enabled/zero shift: target $800"},
        {0x555,0x01,true, "disabled/nonzero shift: target $7ff"},
        {0x556,0x01,false,"disabled/nonzero shift: target $801"},
        {0x556,0x81,false,"enabled/nonzero shift: target $801"},
        {0x7ff,0x08,true, "disabled/negate/zero shift: saturate"},
        {0x7ff,0x88,true, "enabled/negate/zero shift: saturate"},
    };
    unsigned checks=0, failures=0;
    for (uint8_t region:{0,1,2}) for (int ch:{0,1}) {
        const uint16_t reg=uint16_t(0x4000+4*ch);
        const uint8_t bit=uint8_t(1u<<ch);
        auto expect=[&](bool ok,const char* name) {
            ++checks;
            if (!ok){++failures;std::printf("FAIL region=%u pulse=%d %s\n",region,ch+1,name);}
        };
        auto setup=[&](APU2A03& a,unsigned period,uint8_t sweep){
            a.setTimingRegion(region);a.reset();a.setAudioEnabled(false);
            a.cpuWrite(0x4015,bit);
            a.cpuWrite(reg,0xbf); // constant 15, length hold, 50% duty
            a.cpuWrite(reg+1,sweep);
            a.cpuWrite(reg+2,uint8_t(period));
            a.cpuWrite(reg+3,uint8_t(period>>8));
        };
        for (const auto& t:cases) {
            APU2A03 a; setup(a,t.period,t.sweep);
            bool audible=false;
            for (unsigned i=0;i<4098;++i) {a.clock(); if(a.channelLevel(ch))audible=true;}
            expect(audible==t.audible,t.name);
            expect((a.cpuRead(0x4015,true)&bit)!=0,"muting does not disable length");
        }
        APU2A03 a; setup(a,0x400,0x08);
        for (int i=0;i<2;++i) a.clock(); // begin high duty step
        expect(a.channelLevel(ch)==15,"known high duty before write");
        a.cpuWrite(reg+1,0);
        expect(a.channelLevel(ch)==0,"overflow mutes without a frame or timer tick");
        a.cpuWrite(reg+1,8);
        expect(a.channelLevel(ch)==15,"negation clears mute without losing duty phase");
        a.cpuWrite(reg+1,1);
        expect(a.channelLevel(ch)==15,"period/shift target back in range");
        a.cpuWrite(reg+3,6);
        for (int i=0;i<2;++i) a.clock(); // writing high timer restarts duty.
        bool audible=false;
        for (int i=0;i<3500;++i) {a.clock(); audible|=a.channelLevel(ch)!=0;}
        expect(!audible,"period write above overflow boundary mutes again");
    }
    std::printf("APU sweep digital checks: %u/%u passed (%u failed)\n",checks-failures,checks,failures);
    return failures!=0;
}
