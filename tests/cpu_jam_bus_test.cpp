#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <vector>

static void checkTick(Bus& b, CPU6502& c, uint16_t expected) {
    uint16_t addr=0; bool write=true;
    assert(c.upcomingBusAccess(addr,write) && !write && addr==expected);
    c.clock();
    assert(b.cpuAddressBus==expected);
}
static std::vector<uint8_t> snapshot(const CPU6502& c) {
    std::vector<uint8_t> data;
    c.saveState(data);
    return data;
}
static void restore(CPU6502& c,const std::vector<uint8_t>& data) {
    const auto* p=data.data();
    assert(c.loadState(p,p+data.size()) && p==data.data()+data.size());
}
int main() {
    const std::array<uint8_t,12> ops{{0x02,0x12,0x22,0x32,0x42,0x52,0x62,0x72,0x92,0xb2,0xd2,0xf2}};
    const std::array<uint16_t,12> trace{{0x0200,0x0201,0xffff,0xfffe,0xfffe,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff,0xffff}};
    std::vector<uint8_t> bytes(16+0x4000+0x2000);
    bytes[0]='N';bytes[1]='E';bytes[2]='S';bytes[3]=0x1a;bytes[4]=bytes[5]=1;
    bytes[16]=0xe8; // INX at hard/soft reset destination
    bytes[16+0x3ffc]=0x00;bytes[16+0x3ffd]=0x80;
    bytes[16+0x3ffe]=0xa2;bytes[16+0x3fff]=0x5d;
    { std::ofstream f("fixture.nes",std::ios::binary); f.write(reinterpret_cast<char*>(bytes.data()),bytes.size()); assert(f.good()); }
    const auto cart=std::make_shared<Cartridge>("fixture.nes");
    assert(cart->imageValid());
    for (uint8_t op:ops) {
        Bus b; CPU6502 c;
        c.connect(&b);b.cpu=&c;b.connectBusCartridge(cart);
        c.reset(true);while(!c.complete())c.clock();
        c.PC=0x0200;c.A=0x5c;c.X=0x63;c.Y=0xa8;c.P=CPU6502::U;c.SP=0xa9;
        b.ram[0x200]=op;b.ram[0x201]=0xe8; // next opcode must not execute
        std::array<std::vector<uint8_t>,12> cuts;
        for(size_t i=0;i<trace.size();++i) {
            cuts[i]=snapshot(c);
            if(i>0) { c.irq();c.nmi(); }
            checkTick(b,c,trace[i]);
            assert(!c.complete() && c.PC==0x0201 && c.A==0x5c && c.X==0x63 && c.Y==0xa8 && c.P==CPU6502::U && c.SP==0xa9);
        }
        const auto jam=snapshot(c);
        for(size_t i=0;i<trace.size();++i){
            restore(c,cuts[i]);
            for(size_t j=i;j<trace.size();++j) checkTick(b,c,trace[j]);
            assert(snapshot(c)==jam);
        }
        // PPU/system continues as CPU remains frozen; it is not a global clock stop.
        const auto tick=b.systemClockCounter;
        for(int i=0;i<300;++i)b.clock();
        assert(b.systemClockCounter==tick+300 && c.PC==0x0201 && c.X==0x63 && c.SP==0xa9);
        // Bus state (including the CPU latch) round-trips without changing the legacy chunk size.
        std::vector<uint8_t> whole;
        b.saveState(whole);
        c.reset(false);assert(c.PC==0x8000 && c.X==0x63);
        while(!c.complete())c.clock();
        assert(c.step()==2 && c.X==0x64);
        const auto* ptr=whole.data();
        assert(b.loadState(ptr,ptr+whole.size(),28) && ptr==whole.data()+whole.size());
        checkTick(b,c,0xffff);
        assert(c.PC==0x0201 && c.X==0x63 && c.SP==0xa9 && !c.complete());
        // Debug stepping cannot hang the debugger on a halted opcode.
        assert(c.step()==1 && c.PC==0x0201);
    }
}
