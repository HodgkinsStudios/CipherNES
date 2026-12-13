// Synthetic fixtures for the three documented Magic Card 4M Doctor Header
// layouts. No original game or disk bytes are embedded. Sources:
// https://www.nesdev.org/wiki/INES_Mapper_012
// https://www.nesdev.org/wiki/Game_Doctor/Magic_Card_FDS_Format
#include "cartridge.h"
#include "bus.h"
#include "cpu6502.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
#include <utility>

static uint8_t readCPU(Cartridge& c, uint16_t a) { uint8_t d=0; assert(c.cpuRead(a,d)); return d; }
static uint8_t readPPU(Cartridge& c, uint16_t a) { uint8_t d=0; assert(c.ppuRead(a,d)); return d; }
static uint8_t pattern(unsigned page, unsigned offset) { return uint8_t(0x80u+page+(offset&255u)); }
static void fixture(unsigned prgKiB,unsigned chrKiB) {
    const unsigned prg=prgKiB*1024, chr=chrKiB*1024, start=16+512;
    std::vector<uint8_t> b(start+prg+chr,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;
    b[4]=prg/16384;b[5]=chr/8192;b[6]=0xc7; // deliberately spurious battery bit
    b[7]=8;b[8]=0x10;
    for(unsigned i=0;i<prg/8192;++i) std::fill_n(b.begin()+start+i*8192,8192,uint8_t(0x10+i));
    for(unsigned i=0;i<chr;++i)b[start+prg+i]=pattern(i/8192,i);
    // Init at $7003: select physical page 32, set PPU address 0, then copy
    // 256 CHR bytes through CPU/PPU bus; restore initial bank and RTS.
    const uint8_t trainer[]={0xa9,0x20,0x8d,0x04,0x45,0xa9,0,0x8d,0x00,0x20,0x8d,0x01,0x20,0x8d,0x06,0x20,0x8d,0x06,0x20,0xa2,0,0xbd,0,0x80,0x8d,0x07,0x20,0xe8,0xd0,0xf7,0xa9,uint8_t(prg/8192-4),0x8d,0x04,0x45,0x60};
    std::copy(std::begin(trainer),std::end(trainer),b.begin()+19);
    const uint8_t mainCode[]={0xa9,0x5a,0x85,0x10,0x4c,0x04,0x81};
    std::copy(std::begin(mainCode),std::end(mainCode),b.begin()+start+prg-32768+0x100);
    b[start+prg-4]=0;b[start+prg-3]=0x81;
    std::ofstream f("layout.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
    for(auto layout: {std::pair<unsigned,unsigned>{128,256},{256,128},{256,256}}){
        const unsigned p=layout.first/8,c=layout.second/8;
        fixture(layout.first,layout.second);
        auto cart=std::make_shared<Cartridge>("layout.nes");assert(cart->imageValid()&&cart->isFfeMagicCard4m());
        Bus bus;CPU6502 cpu;bus.cpu=&cpu;cpu.connect(&bus);bus.insertCartridge(cart);bus.reset(true);
        assert(bus.ffe4mTrainerPending&&cpu.PC==0x7003);
        assert(cart->prgRamMem().size()==0x89000&&cart->chrMem().size()==32768);
        // Test both ends of every physical 8 KiB PRG page in all four slots.
        for(unsigned page=0;page<64;++page)for(unsigned slot=0;slot<4;++slot){
            assert(cart->cpuWrite(uint16_t(0x4504+slot),uint8_t(page|0xc0)));
            const unsigned a=0x8000+slot*8192;
            auto expected=[&](unsigned offset)->uint8_t {
                if(page>=32&&page<32+c)return pattern(page-32,offset);
                if(page<p)return uint8_t(0x10+page);
                return 0;
            };
            assert(readCPU(*cart,a)==expected(0));assert(readCPU(*cart,a+8191)==expected(8191));
        }
        // A fresh hard reset reestablishes the documented boot map.
        bus.reset(true);
        for(unsigned slot=0;slot<4;++slot)assert(readCPU(*cart,0x8000+8192*slot)==0x10+p-4+slot);
        for(unsigned i=0;i<50000;++i)bus.clock();
        assert(!bus.ffe4mTrainerPending&&bus.ram[0x10]==0x5a);
        for(unsigned i=0;i<256;++i)assert(readPPU(*cart,i)==pattern(0,i));
        assert(readPPU(*cart,256)==0);
        // Writable PRG and CHR are physical RAM, independent across pages.
        assert(cart->cpuWrite(0x4504,63)&&cart->cpuWrite(0x42fd,0x20)&&cart->cpuWrite(0x8000,0x39));
        assert(readCPU(*cart,0x8000)==0x39);
        assert(cart->cpuWrite(0x42ff,0x20)&&cart->cpuWrite(0x8000,0x18));assert(readCPU(*cart,0x8000)==0x39);
        auto state=std::vector<uint8_t>{};cart->saveState(state);cart->resetMapper(true);
        const uint8_t* q=state.data();assert(cart->loadState(q,q+state.size())&&q==state.data()+state.size());
        assert(readCPU(*cart,0x8000)==0x39);
        cart->resetMapper(true);assert(cart->cpuWrite(0x4504,63));assert(readCPU(*cart,0x8000)==(c==32?pattern(31,0):0));
        assert(readPPU(*cart,0)==0);
        std::printf("PASS %u+%u KiB layout, 256 PRG slot/page checks, executed trainer CHR copy, RAM protection and state\n",layout.first,layout.second);
    }
    std::remove("layout.nes");
}
