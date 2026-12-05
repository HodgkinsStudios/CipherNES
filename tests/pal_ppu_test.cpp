#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
static void at(PPU2C02&p,int y,int x){for(int i=0;i<110000;++i){if(p.currentScanline()==y && p.currentCycle()==x)return;p.clock();}assert(false);}
static uint32_t color(bool pal,uint8_t mask){PPU2C02 p;p.setPalTiming(pal);p.reset();p.ppuWrite(0x3f00,0x21);p.cpuWrite(1,mask);at(p,1,13);return p.getFrame()[256+8];}
int main(){
 PPU2C02 p;p.setPalTiming(true);p.reset();p.oam.fill(0xA5);at(p,264,100);p.cpuWrite(3,0x20);p.cpuWrite(4,0x56);assert(p.oam[0x20]==0x56);
 at(p,265,0);p.cpuWrite(3,0);const auto before=p.oam;for(int i=0;i<5;++i)p.clock();assert(p.cpuRead(3,true)==2);p.dmaWriteOam(0x7a);assert(p.oam==before);p.cpuWrite(3,0x20);p.cpuWrite(4,0x43);assert(p.oam==before);
 at(p,310,300);p.cpuWrite(3,0x44);p.dmaWriteOam(0x42);assert(p.oam==before);
 at(p,311,0);p.cpuWrite(3,0x44);p.dmaWriteOam(0x42);assert(p.oam[0x44]==0x42); // forced refresh ends, rendering disabled
 assert(color(false,0x20)==color(true,0x40));assert(color(false,0x40)==color(true,0x20));assert(color(false,0x80)==color(true,0x80));assert(color(false,0)==color(true,0));assert(color(true,0x20)!=color(true,0x40));
 std::puts("PASS PAL late-vblank OAM refresh range, port restrictions, address stepping, red/green emphasis swap");
}
