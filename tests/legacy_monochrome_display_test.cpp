// ROM-free exact profile display primitive. Verify ordinary bus-driven values,
// physical grayscale behavior, opt-in isolation, and reset/cartridge cleanup.
#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
#include <memory>
static void at(PPU2C02& p,int dot){for(unsigned i=0;i<200000;i++){if(p.currentScanline()==2&&p.currentCycle()==dot)return;p.clock();}assert(false);}
static unsigned output(PPU2C02& p,bool permissive,uint8_t mask){p.reset();p.setLegacyIgnoreMonochrome(permissive);p.setCompositeCapture(true);p.ppuWrite(0x3f00,0x07);p.cpuWrite(1,mask);assert(p.cpuRead(0)==mask);at(p,40);p.clock();return p.getCompositeCodes()[2u*256u+36u]&63u;}
int main(){PPU2C02 p;assert(output(p,false,1)==0);assert(output(p,true,1)==7);assert(output(p,false,0)==7);assert(output(p,true,0)==7);p.reset();p.setCompositeCapture(true);p.ppuWrite(0x3f00,7);p.cpuWrite(1,1);at(p,40);p.clock();assert((p.getCompositeCodes()[2u*256u+36u]&63u)==0);p.setLegacyIgnoreMonochrome(true);p.connectCartridge(std::shared_ptr<Cartridge>());p.reset();p.setCompositeCapture(true);p.ppuWrite(0x3f00,7);p.cpuWrite(1,1);at(p,40);p.clock();assert((p.getCompositeCodes()[2u*256u+36u]&63u)==0);std::puts("Strict monochrome, selected output override, original CPU data latch, reset and cartridge isolation PASS");}
