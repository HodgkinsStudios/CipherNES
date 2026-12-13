// Synthetic NES 2.0 Magic Card 4M image: no third-party ROM data.
#include "cartridge.h"
#include "bus.h"
#include "cpu6502.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <algorithm>
static void fixture(const char* path, uint8_t sub, bool trainer, unsigned prg=4, unsigned chr=2){
    const unsigned off=16+(trainer?512:0);std::vector<uint8_t>b(off+prg*16384+chr*8192);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=prg;b[5]=chr;b[6]=0xc1|(trainer?4:0);b[7]=8;b[8]=sub<<4;
    for(unsigned i=0;i<prg*2;++i)std::fill_n(b.begin()+off+i*8192,8192,uint8_t(0x10+i));
    for(unsigned i=0;i<chr;++i)std::fill_n(b.begin()+off+prg*16384+i*8192,8192,uint8_t(0xa0+i));
    if(trainer){const uint8_t code[]={0xa9,0,0x8d,0x07,0x45,0x60};std::copy(code,code+6,b.begin()+19);}
    // Last initial bank vector is $9000, but the trainer changes the last
    // bank to 0. Its reset vector is $8100, where synthetic code writes a marker.
    b[off+0x1ffc]=0;b[off+0x1ffd]=0x81;
    b[off+prg*16384-4]=0;b[off+prg*16384-3]=0x90;
    const uint8_t target[]={0xa9,0xab,0x85,0x10,0x4c,0x04,0x81};
    if(prg>=2)std::copy(target,target+7,b.begin()+off+(prg*2-4)*8192+0x100);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
static uint8_t rd(Cartridge&c,uint16_t a){uint8_t d=0;assert(c.cpuRead(a,d));return d;}
static uint8_t chr(Cartridge&c,uint16_t a){uint8_t d=0;assert(c.ppuRead(a,d));return d;}
int main(){
    fixture("four.nes",1,true);fixture("huang.nes",0,false);fixture("bad.nes",1,false,17);fixture("largechr.nes",1,false,4,33);
    auto c=std::make_shared<Cartridge>("four.nes");Cartridge ordinary("huang.nes"),bad("bad.nes"),large("largechr.nes");
    assert(c->imageValid()&&c->mapperId()==12&&c->isFfeMagicCard4m());
    assert(ordinary.imageValid()&&!ordinary.isFfeMagicCard4m());assert(!bad.imageValid()&&!large.imageValid());
    c->resetMapper(true);assert(c->trainerBootAddress()==0x7000&&rd(*c,0x7003)==0xa9);
    assert(c->prgRamMem().size()==0x89000&&c->chrMem().size()==32768);
    for(unsigned i=0;i<4;++i)assert(rd(*c,0x8000+8192*i)==0x14+i);
    assert(c->mirroring()==Cartridge::Mirror::VERTICAL&&chr(*c,0)==0&&chr(*c,0x1fff)==0);
    assert(c->cpuWrite(0x4504,32)&&rd(*c,0x8000)==0xa0);
    assert(c->cpuWrite(0x4504,33)&&rd(*c,0x8000)==0xa1);
    assert(c->cpuWrite(0x4504,34)&&rd(*c,0x8000)==0);
    assert(c->cpuWrite(0x43fc,3)&&c->ppuWrite(0x123,0x42)&&chr(*c,0x123)==0x42);
    assert(c->cpuWrite(0x43fc,0)&&chr(*c,0x123)==0);assert(c->cpuWrite(0x43fc,3)&&chr(*c,0x123)==0x42);
    // 32 KiB physical CHR aperture: no fictitious extra 224 KiB of storage.
    assert(c->cpuWrite(0x4500,0x47)&&c->cpuWrite(0x4510,24)&&chr(*c,0x123)==0x42);
    assert(c->cpuWrite(0x4510,56)&&chr(*c,0x123)==0x42);
    assert(c->cpuWrite(0x4502,0xff)&&c->cpuWrite(0x4503,0xff));c->cpuClock();assert(c->irqState());
    std::vector<uint8_t>s;c->saveState(s);c->resetMapper(true);const uint8_t*p=s.data();assert(c->loadState(p,p+s.size(),23)&&p==s.data()+s.size());assert(chr(*c,0x123)==0x42&&c->irqState());
    // Old incorrect mapper-12 states cannot be mistaken for a 4M state.
    std::vector<uint8_t>old;ordinary.saveState(old);p=old.data();assert(!c->loadState(p,p+old.size(),23));
    // Run actual trainer instructions and RTS with a changed reset-vector bank.
    Bus bus;CPU6502 cpu;bus.cpu=&cpu;cpu.connect(&bus);bus.insertCartridge(c);bus.reset(true);
    assert(bus.ffe4mTrainerPending&&cpu.PC==0x7003&&cpu.SP==0xfb);
    std::vector<uint8_t>pending;bus.saveState(pending);
    for(unsigned i=0;i<3000;++i)bus.clock();assert(!bus.ffe4mTrainerPending&&bus.ram[0x10]==0xab);
    bus.reset(true);p=pending.data();assert(bus.loadState(p,p+pending.size(),23)&&p==pending.data()+pending.size());
    for(unsigned i=0;i<3000;++i)bus.clock();assert(!bus.ffe4mTrainerPending&&bus.ram[0x10]==0xab);
    bus.reset(false);assert(!bus.ffe4mTrainerPending);bus.insertCartridge(std::make_shared<Cartridge>("huang.nes"));assert(!bus.ffe4mTrainerPending);
    for(auto f:{"four.nes","huang.nes","bad.nes","largechr.nes"})std::remove(f);
    puts("PASS Magic Card 4M metadata, PRG/CHR preload, physical CHR banking, IRQ, reset, trainer RTS changed vector and save-state isolation");
}
