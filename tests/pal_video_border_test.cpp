#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
static void check(bool pal) {
    PPU2C02 p; p.setPalTiming(pal); p.reset();
    p.ppuWrite(0x3f00,0x21);
    while(p.currentScanline()!=2 || p.currentCycle()!=0) p.clock();
    const auto& f=p.getFrame(); const auto base=f[256+128];
    assert(base!=0xff000000u && base!=0u);
    for(int y=0;y<2;++y)for(int x=0;x<256;++x){
        bool blank=pal && (y==0 || x<2 || x>=254);
        assert(f[y*256+x]==(blank ? 0xff000000u : base));
    }
}
int main(){check(false);check(true);std::puts("PASS 2C07 fixed black top/side border; NTSC unaffected");}
