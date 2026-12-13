// ROM-free synthetic tests for FFE latch modes and Super Magic Card play mode.
#include "cartridge.h"
#include "Mappers/Mapper006.h"
#include "Mappers/Mapper017.h"
#include "Mappers/FfeLatch.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
static void fixture(const char* path, unsigned mapper, unsigned sub, bool trainer=false, unsigned prgOverride=0, bool legacy=false) {
    const unsigned prg=prgOverride?prgOverride:(mapper==17?32:16), chr=mapper==17?32:4;
    const unsigned off=16+(trainer?512:0);
    std::vector<uint8_t> rom(off+prg*16384+chr*8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=prg;rom[5]=chr;
    rom[6]=uint8_t((mapper<<4)|1|(trainer?4:0));rom[7]=uint8_t((mapper&0xF0)|(legacy?0:8));rom[8]=uint8_t(sub<<4);
    if(trainer) for(unsigned i=0;i<512;i++) rom[16+i]=uint8_t(i^0xA5);
    for(unsigned i=0;i<prg*2;i++) std::fill(rom.begin()+off+i*8192,rom.begin()+off+(i+1)*8192,uint8_t(i));
    for(unsigned i=0;i<chr*8;i++) std::fill(rom.begin()+off+prg*16384+i*1024,rom.begin()+off+prg*16384+(i+1)*1024,uint8_t(i));
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
static uint8_t read(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.cpuRead(a,d));return d;}
static uint8_t ppu(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.ppuRead(a,d));return d;}
int main(){
    const uint8_t expected[][3]={{3,7,0},{12,7,3},{3,15,0},{15,3,3},{6,7,3},{6,7,3},{6,7,1},{6,7,0}};
    for(unsigned m=0;m<8;m++){auto b=ffeLatchBanks(m,0x33);assert(b.lo==expected[m][0]&&b.hi==expected[m][1]&&b.chr==expected[m][2]);}
    fixture("ffe8.nes",8,0);Cartridge g("ffe8.nes");assert(g.imageValid());g.resetMapper(true);
    assert(read(g,0x8000)==0&&read(g,0xC000)==2);assert(g.cpuWrite(0x8000,0x32));
    assert(read(g,0x8000)==12&&read(g,0xC000)==14&&ppu(g,0)==16);assert(!g.ppuWrite(0,0x99));
    fixture("ffe6.nes",6,1);Cartridge l("ffe6.nes");assert(l.imageValid());l.resetMapper(true);
    assert(l.cpuWrite(0x8000,0x3F));assert(read(l,0x8000)==30&&read(l,0xC000)==14&&ppu(l,0)==24);
    assert(l.ppuWrite(0,0x99)&&ppu(l,0)==0x99);l.resetMapper(true);assert(l.cpuWrite(0x8000,0x3F)&&ppu(l,0)==24);
    assert(l.cpuWrite(0x42FF,0x40)&&l.cpuWrite(0x8000,0x0E)&&read(l,0x8000)==28&&read(l,0xC000)==30);
    assert(l.cpuWrite(0x42FE,0x10)&&l.mirroring()==Cartridge::Mirror::ONE_SCREEN_HI);
    fixture("ffe17.nes",17,0,true);Cartridge s("ffe17.nes");assert(s.imageValid()&&s.prgRamMem().size()==0x89000);s.resetMapper(true);
    assert(read(s,0x8000)==60&&read(s,0xE000)==63&&read(s,0x7000)==0xA5&&read(s,0x71FF)==0x5A);
    assert(s.cpuWrite(0x6000,0xA1)&&s.cpuWrite(0x4500,0x77)&&s.cpuWrite(0x6000,0xD3));
    assert(s.cpuWrite(0x4500,0x47)&&read(s,0x6000)==0xA1&&s.cpuWrite(0x4500,0x77)&&read(s,0x6000)==0xD3);
    assert(s.cpuWrite(0x4500,0x47)&&s.cpuWrite(0x4504,6)&&read(s,0x8000)==6);
    assert(s.cpuWrite(0x8000,0x15)&&read(s,0x8000)==6&&s.cpuWrite(0x43FE,1)&&read(s,0x8000)==5);
    assert(s.cpuWrite(0x4504,0x26)&&read(s,0x8000)==9&&s.cpuWrite(0x43FC,0)&&read(s,0x8000)==6);
    assert(s.cpuWrite(0x42FF,0x40)&&s.cpuWrite(0x43FF,0)&&s.cpuWrite(0x8000,3)&&read(s,0x8000)==6&&read(s,0xC000)==30);
    assert(s.cpuWrite(0x4500,0x45)&&s.cpuWrite(0x4518,24)&&ppu(s,0x2000)==24);
    assert(s.ppuWrite(0x2000,0xEF)&&ppu(s,0x2000)==0xEF);
    assert(s.cpuWrite(0x4500,0x47)&&s.cpuWrite(0x4510,24)&&ppu(s,0)==0xEF);
    assert(s.cpuWrite(0x4510,0x08)&&s.cpuWrite(0x4512,0x10)&&s.cpuWrite(0x4500,0x43));
    assert(ppu(s,0)==16); (void)ppu(s,0x0FD8);assert(ppu(s,0)==8);(void)ppu(s,0x0FE8);assert(ppu(s,0)==16);
    assert(s.cpuWrite(0x4500,0x4F)&&s.cpuWrite(0x4502,0xFE)&&s.cpuWrite(0x4503,0xFF));
    s.cpuClock();assert(!s.irqState());s.ppuAddressBus(0);s.ppuAddressBus(0x1000);assert(!s.irqState());
    s.ppuAddressBus(0x1000);assert(!s.irqState());s.ppuAddressBus(0);s.ppuAddressBus(0x1000);assert(s.irqState());
    assert(s.cpuWrite(0x4501,0)&&!s.irqState());
    assert(s.cpuWrite(0x4500,0x77)&&read(s,0x6000)==0xD3);
    std::vector<uint8_t> state;s.saveState(state);s.resetMapper(true);assert(read(s,0x6000)==0);
    const uint8_t*p=state.data();assert(s.loadState(p,p+state.size())&&p==state.data()+state.size()&&read(s,0x6000)==0xD3);
    // DRAM and WRAM are physically separate. Two high slots alias
    // the same physical DRAM page; the low play-mode window stays WRAM.
    s.resetMapper(true);
    assert(s.cpuWrite(0x6000,0xAA));
    assert(s.cpuWrite(0x4504,11)&&s.cpuWrite(0x4507,11));
    assert(s.cpuWrite(0x42FD,0x20));
    assert(read(s,0x6000)==0xAA&&read(s,0x8000)==11);
    assert(s.cpuWrite(0x8000,0xC7)&&read(s,0xE000)==0xC7);
    assert(s.cpuWrite(0xE001,0xD8)&&read(s,0x8001)==0xD8);
    assert(s.cpuWrite(0x42FF,0x20)&&read(s,0x6000)==0xAA);
    assert(s.cpuWrite(0x8000,0x44)&&read(s,0x8000)==0xC7);
    // PPU and APU writes remain unclaimed by the mapper, but are cached.
    assert(!s.cpuWrite(0x2008,0x8C)&&read(s,0x5800)==0x8C);
    assert(!s.cpuWrite(0x4003,0x35)&&read(s,0x5003)==0x35);
    assert(s.cpuWrite(0x4510,0x9A)&&read(s,0x5510)==0x9A);
    state.clear();s.saveState(state);s.resetMapper(true);
    assert(read(s,0x8000)==60);p=state.data();
    assert(s.loadState(p,p+state.size())&&p==state.data()+state.size());
    assert(read(s,0x8000)==0xC7&&read(s,0x8001)==0xD8&&read(s,0x6000)==0xAA);
    assert(read(s,0x5800)==0x8C&&read(s,0x5003)==0x35&&read(s,0x5510)==0x9A);
    s.resetMapper(true);assert(s.cpuWrite(0x4504,11)&&read(s,0x8000)==11);
    // Simulate the v15 cartridge vector layout (same mapper register tail).
    state.clear();s.cpuWrite(0x6000,0xB2);s.saveState(state);
    state.resize(state.size()-5); // v15 lacked the FDS byte-clock state.
    const size_t lengthOffset=8, payloadOffset=12;
    state.erase(state.begin()+payloadOffset+0x9000,state.begin()+payloadOffset+0x89000);
    uint32_t oldSize=0x9000;std::memcpy(state.data()+lengthOffset,&oldSize,4);
    s.resetMapper(true);p=state.data();assert(s.loadState(p,p+state.size(),15)&&p==state.data()+state.size());
    assert(read(s,0x6000)==0xB2&&read(s,0x8000)==11);
    // FFE 6/8: protected writes bank-switch; unprotected writes address
    // DRAM through the current bank without changing the latch. WRAM is separate.
    for (Cartridge* c : {&l,&g}) {
        c->resetMapper(true);
        assert(c->cpuWrite(0x6000,0xB4));
        assert(c->cpuWrite(0x42FC,0xC0)); // mode 6, unprotected
        const auto original=read(*c,0x8000);
        assert(c->cpuWrite(0x8000,0xD3)&&read(*c,0x8000)==0xD3);
        assert(c->cpuWrite(0xC001,0xEA)&&read(*c,0xC001)==0xEA);
        assert(read(*c,0x6000)==0xB4);
        assert(c->cpuWrite(0x42FE,0xC0)); // protect without changing mode
        assert(c->cpuWrite(0x8000,1)&&read(*c,0x8000)==0xD3);
        state.clear();c->saveState(state);c->resetMapper(true);
        assert(c->cpuWrite(0x42FC,0xC0)&&read(*c,0x8000)==original);
        p=state.data();assert(c->loadState(p,p+state.size())&&p==state.data()+state.size());
        assert(read(*c,0x8000)==0xD3&&read(*c,0xC001)==0xEA&&read(*c,0x6000)==0xB4);
        // Soft reset resets the mapper latch but must retain DRAM and WRAM.
        c->resetMapper(false);
        assert(c->cpuWrite(0x42FC,0xC0));
        assert(read(*c,0x8000)==0xD3&&read(*c,0xC001)==0xEA&&read(*c,0x6000)==0xB4);
        // Old cartridge vectors contain no PRG DRAM; preload from original image.
        state.erase(state.begin()+12+0x2000,state.begin()+12+c->prgRamMem().size());
        uint32_t old=0x2000;std::memcpy(state.data()+8,&old,4);
        c->resetMapper(true);p=state.data();
        assert(c->loadState(p,p+state.size(),25)&&p==state.data()+state.size());
        assert(read(*c,0x8000)==original&&read(*c,0x6000)==0xB4);
    }
    // FDS byte IRQ: 150,149,149 CPU-cycle intervals, acknowledgement
    // independent of the SMC counter. Test write-mode and state phase.
    l.resetMapper(true);assert(l.cpuWrite(0x4025,0xE3));
    for(int i=0;i<149;i++)l.cpuClock();assert(!l.irqState());
    l.cpuClock();assert(l.irqState()&&l.cpuWrite(0x4024,0)&&!l.irqState());
    for(int i=0;i<148;i++)l.cpuClock();assert(!l.irqState());
    l.cpuClock();assert(l.irqState()&&l.cpuWrite(0x4024,0));
    state.clear();l.saveState(state);l.resetMapper(true);p=state.data();
    assert(l.loadState(p,p+state.size())&&p==state.data()+state.size());
    for(int i=0;i<148;i++)l.cpuClock();assert(!l.irqState());
    l.cpuClock();assert(l.irqState());
    assert(l.cpuWrite(0x4025,0x63)&&!l.irqState());
    assert(l.cpuWrite(0x4025,0xE3)&&l.irqState());
    assert(l.cpuWrite(0x4024,0)&&!l.irqState());
    s.resetMapper(true);assert(s.cpuWrite(0x4025,0xE3));
    for(int i=0;i<150;i++)s.cpuClock();assert(s.irqState());
    assert(s.cpuWrite(0x4501,0)&&s.irqState());
    assert(s.cpuWrite(0x4024,0)&&!s.irqState());
    fixture("ffe17_small.nes",17,0,false,8,false);
    fixture("ffe17_legacy.nes",17,0,false,8,true);
    for(bool legacy:{false,true}) {
        Cartridge small(legacy?"ffe17_legacy.nes":"ffe17_small.nes");
        assert(small.imageValid());small.resetMapper(true);
        assert(small.cpuWrite(0x4504,1)&&small.cpuWrite(0x4505,17));
        assert(read(small,0x8000)==1&&read(small,0xA000)==(legacy?1:0));
        assert(small.cpuWrite(0x42FD,0x20)&&small.cpuWrite(0xA000,0xCD));
        assert(read(small,0xA000)==0xCD&&read(small,0x8000)==1);
        small.resetMapper(true);assert(small.cpuWrite(0x4505,17));
        assert(read(small,0xA000)==(legacy?1:0));
    }
    for(auto file:{"ffe8.nes","ffe6.nes","ffe17.nes","ffe17_small.nes","ffe17_legacy.nes"})std::remove(file);
    std::puts("PASS FFE eight latch modes, GNROM/UN1ROM, mirror/CHR protection, trainer placement, 4 WRAM banks, 2M/4M registers, CHR nametables, MMC4 latches, PA12 IRQ, independent DRAM, register shadows, state migration and FDS byte IRQ");
}
