#include "bus.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

// A debugger peek is not a CPU bus transaction: it cannot clock the N163
// auto-incrementing sound RAM address. Actual reads must still increment,
// stopping at $7F, and all $800-byte mirrors must expose the same port.
int main() {
    std::vector<uint8_t> rom(16+32768+8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;
    rom[4]=2;rom[5]=1;rom[6]=0x30;rom[7]=0x18;
    {std::ofstream f("n163_peek.nes",std::ios::binary); f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    Bus b; auto c=std::make_shared<Cartridge>("n163_peek.nes");
    assert(c->imageValid());b.insertCartridge(c);b.reset();
    b.cpuWrite(0xe000,0x40); // disable sound synthesis for deterministic RAM
    for(unsigned i=0;i<128;++i){b.cpuWrite(0xf800,i);b.cpuWrite(0x4800,i^0xa5);}
    unsigned checks=0;
    for(unsigned i=0;i<128;++i){
        b.cpuWrite(0xf800,i|0x80);
        std::vector<uint8_t> before,after;c->saveState(before);
        for(unsigned a=0x4800;a<0x5000;++a){assert(b.cpuRead(a,true)==(i^0xa5));++checks;}
        c->saveState(after);assert(before==after);
        assert(b.cpuRead(0x4fff)==(i^0xa5));
        assert(b.cpuRead(0x4800,true)==((i<127?i+1:127)^0xa5));
    }
    b.cpuWrite(0xf800,0x23);assert(b.cpuRead(0x4800)==(0x23^0xa5));
    assert(b.cpuRead(0x4fff)==(0x23^0xa5));
    b.cpuWrite(0x5000,0xfe);b.cpuWrite(0x5800,0xff);c->cpuClock();assert(c->irqState());
    for(unsigned a=0x5000;a<0x6000;++a){assert(b.cpuRead(a,true)==0xff);assert(c->irqState());++checks;}
    assert(b.cpuRead(0x5000)==0xff&&c->irqState());
    b.cpuWrite(0x5000,0);assert(!c->irqState());
    std::remove("n163_peek.nes");
    std::printf("PASS Namco 163 non-mutating peeks, %u mirrored data/IRQ port checks, real read increment/saturation, state stability and IRQ acknowledge\n",checks);
}
