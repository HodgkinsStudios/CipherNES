#include "cartridge.h"
#include "bus.h"
#include "cpu6502.h"
#include "Mappers/MapperNamco108.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

// Artificial board fixture: each bank has its own distinguishing byte.
static std::shared_ptr<Cartridge> fixture(const char* name, uint8_t console=1, uint8_t hw=0, uint8_t expansion=7) {
    std::vector<uint8_t> b(16+131072+65536,0);
    b[0]='N'; b[1]='E'; b[2]='S'; b[3]=26; b[4]=8; b[5]=8;
    b[6]=0xe8; b[7]=uint8_t(0xc8|console); b[10]=5; b[13]=uint8_t((hw<<4)|2); b[15]=expansion;
    for(unsigned i=0;i<16;++i) b[16+i*8192]=i;
    for(unsigned i=0;i<64;++i) b[16+131072+i*1024]=i;
    { std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size()); }
    return std::make_shared<Cartridge>(name);
}
static uint8_t readByte(Bus& bus, uint16_t addr) {
    uint8_t result=0;
    for(unsigned i=0;i<8;++i) {
        result=uint8_t(result|(bus.cpuRead(addr)&1u)<<i);
        for(int j=0;j<12;++j) bus.clock();
    }
    return result;
}
int main() {
    auto cart=fixture("vs.nes");assert(cart->imageValid()&&cart->mapperId()==206&&cart->usesVsZapper());
    assert(cart->isVsUniSystem()&&cart->vsPpuModel()==2&&cart->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(cart->prgRamMem().size()==2048&&!cart->canAssertIrq());
    uint8_t d=0;
    for(unsigned i=0;i<4;++i) assert(cart->cpuRead(0x8000+i*8192,d)&&d==12+i);
    for(unsigned i=0;i<8;++i) assert(cart->ppuRead(i*1024,d)&&d==i);
    // Low three select bits; no MMC3 mode inversion. A0 mirrors in $8000-$9FFF.
    assert(cart->cpuWrite(0x9ffe,0xc6));assert(cart->cpuWrite(0x9fff,5));
    assert(cart->cpuRead(0x8000,d)&&d==5);assert(cart->cpuRead(0xc000,d)&&d==14);
    assert(cart->cpuWrite(0x8000,0));assert(cart->cpuWrite(0x8001,0x25));
    assert(cart->ppuRead(0,d)&&d==0x24);assert(cart->ppuRead(0x400,d)&&d==0x25);
    assert(!cart->cpuWrite(0xa000,7));assert(!cart->cpuWrite(0xc001,7));assert(!cart->cpuWrite(0xe001,7));
    assert(cart->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(cart->cpuWrite(0x6123,0x4c));for(unsigned i=0;i<4;++i)assert(cart->cpuRead(0x6123+i*2048,d)&&d==0x4c);
    assert(!fixture("home.nes",0)->imageValid());assert(!fixture("dual.nes",1,5)->imageValid());
    assert(!fixture("joystick.nes",1,0,4)->imageValid());
    std::vector<uint8_t> state;cart->saveState(state);cart->resetMapper(false);const uint8_t* p=state.data();
    assert(cart->loadState(p,p+state.size(),23)&&p==state.data()+state.size());assert(cart->cpuRead(0x8000,d)&&d==5);
    Bus bus;CPU6502 cpu;bus.cpu=&cpu;cpu.connect(&bus);bus.insertCartridge(cart);bus.reset();
    // Stop CPU instructions interfering with the externally driven I/O fixture.
    bus.cpu=nullptr;
    bus.controller[0]=0xff;bus.controller[1]=0xff;
    bus.zappers[0].attach(true);bus.zappers[0].input(50,50,true);bus.zappers[0].lightUntil=100000;
    bus.cpuWrite(0x4016,1);assert(bus.controllerPortValue(0,0xff)==0);bus.cpuWrite(0x4016,0);
    // Alarm=bit4, HIT=bit6, trigger=bit7; report is stored MSB-first.
    assert(bus.controllerState[0]==0x0b&&bus.controllerState[1]==0);
    assert(bus.controllerPortValue(0,0xff)==0&&bus.controllerPortValue(1,0xff)==0);
    assert(readByte(bus,0x4016)==0xd0);assert(readByte(bus,0x4016)==0);assert(readByte(bus,0x4017)==0);
    // A fresh falling edge samples changed trigger and expired light.
    bus.zappers[0].input(50,50,false);bus.zappers[0].lightUntil=0;
    bus.cpuWrite(0x4016,1);bus.cpuWrite(0x4016,0);assert(bus.controllerState[0]==0x08);
    assert(readByte(bus,0x4016)==0x10);assert(readByte(bus,0x4016)==0);
    // Verify four independent nametables using cartridge-backed PPU mapping.
    for(unsigned i=0;i<4;++i)bus.ppu.ppuWrite(0x2000+i*1024,0x20+i);
    for(unsigned i=0;i<4;++i)assert(bus.ppu.ppuRead(0x2000+i*1024)==0x20+i);
    puts("PASS VS Namco108 banking, arcade RAM, metadata isolation, RGB/four-screen, state and serial gun report");
}
