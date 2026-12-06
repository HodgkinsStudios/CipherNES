#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>

// NESdev PPU scrolling: during rendering $2007 clocks both scroll counters,
// regardless of PPUCTRL bit 2. A coincident normal counter pulse is modeled
// as one increment. Use serialized register setup to isolate the counters.
static unsigned checks=0;
static std::vector<uint8_t> state(PPU2C02& p) {
    std::vector<uint8_t> s; p.saveState(s); return s;
}
static void restore(PPU2C02& p,const std::vector<uint8_t>& s) {
    const uint8_t* q=s.data(); assert(p.loadState(q,q+s.size())); assert(q==s.data()+s.size());
}
static uint16_t addr(PPU2C02& p) {auto s=state(p);return uint16_t(s[6]|s[7]<<8);}
static void expect(PPU2C02& p,uint16_t v) {
    if(addr(p)!=v) {std::fprintf(stderr,"scanline %d dot %d got %04x expected %04x\n",p.currentScanline(),p.currentCycle(),addr(p),v);std::abort();} ++checks;
}
static uint16_t xstep(uint16_t v) {
    return (v&31)==31 ? (v&~31)^0x400 : v+1;
}
static uint16_t ystep(uint16_t v) {
    if((v&0x7000)!=0x7000)return v+0x1000;
    unsigned y=(v>>5)&31;v&=~0x73e0;
    if(y==29)return v^0x800;
    return v|((y==31?0:y+1)<<5);
}
static void wait(PPU2C02& p,int sl,int dot) {
    for(unsigned i=0;i<220000;++i){if(p.currentScanline()==sl&&p.currentCycle()==dot)return;p.clock();}assert(false);
}
static void seed(std::vector<uint8_t>& s,uint16_t v,uint8_t mask,uint8_t ctrl) {
    s[0]=ctrl;s[1]=s[2]=mask;s[3]=0;s[6]=v&255;s[7]=v>>8;
}
int main(){
    for(bool pal:{false,true})for(int sl:{20,240, pal?311:261})for(bool write:{false,true})
    for(int target:{104,105,108,111,112,248,255,256,264,272,328,336}) {
        int delay=write?5:3;
        // Avoid horizontal/vertical reload windows; those races need a separate test.
        PPU2C02 p;p.setPalTiming(pal);p.reset();wait(p,sl,target-delay);auto fixture=state(p);
        for(uint8_t mask:{0,8,16,24})for(uint8_t ctrl:{0,4})
        for(uint16_t v:{0x211f,0x73bf,0x7bff,0x041e,0x17a0,0x0000}) {
            auto s=fixture;seed(s,v,mask,ctrl);restore(p,s);
            const bool active=mask && sl!=240;
            uint16_t expected=v;
            if(write)p.cpuWrite(7,0xA5);else (void)p.cpuRead(7);
            for(int dot=target-delay;dot<=target;++dot) {
                bool io=dot==target;
                if(active) {
                    bool nx=((dot>=1&&dot<=256)||(dot>=321&&dot<=336))&&dot%8==0;
                    if(nx||io) expected=xstep(expected);
                    if(dot==256||io) expected=ystep(expected);
                }else if(io)expected=uint16_t(expected+(ctrl?32:1));
                p.clock();expect(p,expected);
            }
        }
    }
    // Consecutive reads at the existing half-cycle catch-up boundary (DMA
    // retrigger); no ordinary X/Y pulse coincides with the first catch-up.
    for(bool pal:{false,true}) {
        PPU2C02 p;p.setPalTiming(pal);p.reset();wait(p,20,108);auto s=state(p);
        seed(s,0x73bf,24,4);restore(p,s);
        p.cpuRead(7);for(int n=0;n<3;++n)p.clock();expect(p,0x73bf);
        p.cpuRead(7);uint16_t v=ystep(xstep(0x73bf));expect(p,v);
        for(int dot=111;dot<=114;++dot){if(dot==112||dot==114)v=xstep(v);if(dot==114)v=ystep(v);p.clock();expect(p,v);}
    }
    std::printf("PASS $2007 scroll increment: %u register checks\n",checks);
}
