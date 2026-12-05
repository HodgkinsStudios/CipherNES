#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
    PPU2C02 p; p.reset(); p.ppuWrite(0x3f00,0x21);
    while(p.currentCycle()<4) p.clock();
    assert(p.getFrame()[0]==0); // dot 1 selected pixel, no emission until dot 4
    p.clock();const uint32_t color=p.getFrame()[0];assert(color!=0);
    p.cpuWrite(0x2001,1);p.clock();const uint32_t gray=p.getFrame()[1];assert(gray!=color);
    p.cpuWrite(0x2001,0);p.clock();assert(p.getFrame()[2]==color);
    // The final three pixels drain after dot 256.
    while(p.currentCycle()<257)p.clock();assert(p.getFrame()[253]==0);p.clock();assert(p.getFrame()[253]==color);p.clock();p.clock();assert(p.getFrame()[255]==color);
    // Forced-blanking palette address is selected in the pixel mux and retained
    // for the video pipeline, even if the CPU changes the palette address.
    PPU2C02 a;a.reset();a.ppuWrite(0x3f00,0x21);a.ppuWrite(0x3f01,0x30);
    a.cpuWrite(0x2006,0x3f);a.cpuWrite(0x2006,1);
    while(a.currentCycle()<12)a.clock();
    std::vector<uint8_t> saved;a.saveState(saved);a.saveVideoPipeline(saved);
    PPU2C02 b; b.reset();const uint8_t* ptr=saved.data();assert(b.loadState(ptr,saved.data()+saved.size()));assert(b.loadVideoPipeline(ptr,saved.data()+saved.size(),true));assert(ptr==saved.data()+saved.size());
    for(unsigned i=0;i<8;i++){a.clock();b.clock();}
    for(unsigned x=8;x<16;x++)assert(a.getFrame()[x]==b.getFrame()[x]);
    std::puts("PASS NTSC video output dot 4, grayscale at output, last 3 pixels, pipeline state");
}
