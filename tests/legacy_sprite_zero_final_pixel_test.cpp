#include "ppu2C02.h"
#include "cartridge.h"
#include <memory>
#include <vector>
#include <cassert>
#include <cstdio>
#include <algorithm>
static void at(PPU2C02&p,int y,int x){for(int i=0;i<120000;i++){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}std::abort();}
static bool sample(int x,bool enable,bool bg,bool sprite,uint8_t mask=0x1e){
 std::vector<uint8_t>b(16+16384+8192);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=1;b[5]=1;
 for(unsigned r=0;r<8;r++)b[16+16384+16+r]=bg?255:0;
 b[16+16384+32+7]=sprite?1:0;
 auto c=std::make_shared<Cartridge>(b,"original-synthetic-edge.nes",Cartridge::MetadataMode::Strict);assert(c->imageValid());PPU2C02 p;p.reset();p.connectCartridge(c);p.setLegacyRightEdgeSpriteHit(enable);p.oam.fill(0xfe);p.oam[0]=23;p.oam[1]=2;p.oam[2]=0x20;p.oam[3]=uint8_t(x);
 for(unsigned a=0x2000;a<0x3000;a++) p.ppuWrite(a,1);
 at(p,245,40);p.cpuWrite(0,0);p.cpuWrite(5,0);p.cpuWrite(5,0);p.cpuWrite(1,mask);at(p,31,300);return (p.cpuRead(2,true)&0x40)!=0;
}
int main(){assert(!sample(248,false,true,true));assert(sample(248,true,true,true));assert(sample(247,false,true,true));assert(sample(247,true,true,true));assert(!sample(248,true,false,true));assert(!sample(248,true,true,false));assert(!sample(248,true,true,true,0x0e));assert(!sample(248,true,true,true,0x16));assert(!sample(249,true,true,true));std::puts("Final pixel opt-in only; requires opaque sprite zero and background, both render enables; x254 normal and x256 absent");}
