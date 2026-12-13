#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <algorithm>
using Side=VsDualLink::Side;
static void fixture(const char* name,bool secondary,bool vs=true){
    std::vector<uint8_t> b(16+32768+16384,0xea);
    std::fill_n(b.begin(),16,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=2;b[6]=0x30;b[7]=vs?0x61:0x60;
    // Test program: primary writes a message and releases RAM to secondary.
    // Secondary acknowledges using its IRQ handler. Both mask APU IRQs.
    const std::vector<uint8_t> main={0x78,0xa9,0x40,0x8d,0x17,0x40,0xa9,2,0x8d,0x16,0x40,0xa9,0x42,0x8d,0x00,0x60,0xa9,0,0x8d,0x16,0x40,0x58,0x4c,0x16,0x80};
    const std::vector<uint8_t> sub={0x78,0xa9,0x40,0x8d,0x17,0x40,0xa9,2,0x8d,0x16,0x40,0x58,0x4c,0x0c,0x80};
    const std::vector<uint8_t> mainIrq={0xa9,2,0x8d,0x16,0x40,0xad,1,0x60,0x85,2,0x40};
    const std::vector<uint8_t> subIrq={0xad,0,0x60,0x85,1,0xa9,0x99,0x8d,1,0x60,0xa9,0,0x8d,0x16,0x40,0x4c,0x0f,0x81};
    auto& code=secondary?sub:main;auto& irq=secondary?subIrq:mainIrq;
    std::copy(code.begin(),code.end(),b.begin()+16);std::copy(irq.begin(),irq.end(),b.begin()+16+0x100);
    b[16+0x7ffc]=0;b[16+0x7ffd]=0x80;b[16+0x7ffe]=0;b[16+0x7fff]=0x81;
    std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
    fixture("main.nes",false);fixture("sub.nes",true);fixture("home.nes",false,false);
    Bus a,b; CPU6502 ca,cb;a.cpu=&ca;b.cpu=&cb;ca.connect(&a);cb.connect(&b);
    auto primary=std::make_shared<Cartridge>("main.nes"),secondary=std::make_shared<Cartridge>("sub.nes");
    auto home=std::make_shared<Cartridge>("home.nes");assert(primary->imageValid()&&secondary->imageValid()&&home->imageValid());
    a.insertCartridge(primary);b.insertCartridge(secondary);
    auto link=std::make_shared<VsDualLink>();assert(a.attachVsDualLink(link,Side::Primary)&&b.attachVsDualLink(link,Side::Secondary));
    assert(a.cpuRead(0x4016,true)==0&&b.cpuRead(0x4016,true)==0x80);
    for(unsigned av=0;av<2;++av)for(unsigned bv=0;bv<2;++bv){
        a.cpuWrite(0x4016,av*2);b.cpuWrite(0x4016,bv*2);
        assert(link->ownsRam(Side::Primary)==bool(av)&&link->ownsRam(Side::Secondary)==!av);
        assert(link->irqAsserted(Side::Primary)==!bv&&link->irqAsserted(Side::Secondary)==!av);
        Bus& owner=av?a:b;Bus& other=av?b:a;
        for(unsigned i=0;i<2048;++i){owner.cpuWrite(0x6000+i,uint8_t(i^0xa5));other.cpuWrite(0x6000+i,0x11);}
        for(unsigned i=0;i<8192;++i){assert(owner.cpuRead(0x6000+i,true)==uint8_t(i^0xa5));other.cpuOpenBus=0x67;assert(other.cpuRead(0x6000+i,true)==0x67);}
    }
    // RAM handoff and mapper latch coexist on the same $4016 write.
    a.cpuWrite(0x4016,7);assert(link->ownsRam(Side::Primary)&&a.controllerStrobe);a.cpuWrite(0x6123,0x42);
    b.cpuWrite(0x4016,0);assert(link->ownsRam(Side::Primary));a.cpuWrite(0x4016,0);assert(!a.controllerStrobe&&b.cpuRead(0x7923,true)==0x42);
    link->resetLines();assert(b.cpuRead(0x6123,true)==0x42);
    // An ordinary single-bus snapshot must never restore the paired board.
    std::vector<uint8_t> state;a.saveState(state);auto p=static_cast<const uint8_t*>(state.data());assert(!a.loadState(p,p+state.size(),23));
    a.reset(true);b.reset(true);link->resetLines();
    // Run two real cores one master dot at a time. This is a lab harness,
    // not a complete cabinet scheduler or a claim of same-dot arbitration.
    for(unsigned i=0;i<20000&&a.ram[2]!=0x99;++i){a.clock();b.clock();}
    fprintf(stderr,"round trip a=%02x b=%02x PC=%04x/%04x P=%02x/%02x ticks=%llu\n",a.ram[2],b.ram[1],ca.PC,cb.PC,ca.P,cb.P,(unsigned long long)a.systemClockCounter);
    assert(b.ram[1]==0x42&&a.ram[2]==0x99);
    assert(a.systemClockCounter==b.systemClockCounter);
    assert(a.ppu.currentScanline()==b.ppu.currentScanline()&&a.ppu.currentCycle()==b.ppu.currentCycle());
    a.insertCartridge(home);assert(!a.attachVsDualLink(link,Side::Primary));a.cpuOpenBus=0xe0;assert(a.cpuRead(0x4016,true)==0xe0);
    b.detachVsDualLink();assert((b.cpuRead(0x4016,true)&0x80)==0);
    for(auto f:{"main.nes","sub.nes","home.nes"})std::remove(f);
    puts("PASS dual shared RAM ownership/mirroring, open bus, bidirectional IRQ, side bit, CPU message round trip, dot alignment, state/session isolation");
}
