#include "Mappers/Mapper113.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
int main() {
    Mapper113 m(1,2); uint32_t a=0;
    assert(m.cpuMapRead(0x8000,a)&&a==0);
    assert(m.cpuMapRead(0xC000,a)&&a==0);
    assert(m.cpuMapRead(0xFFFF,a)&&a==0x3FFF);
    assert(m.cpuMapWrite(0x4100,a,0xBF));
    assert(m.cpuMapRead(0xFFFF,a)&&a==0x3FFF);
    assert(m.mirroringOverride()==1);
    Mapper113 large(4,2);
    assert(large.cpuMapWrite(0x4100,a,8));
    assert(large.cpuMapRead(0xFFFF,a)&&a==0xFFFF);
    // An unrelated serialized mapper must not change the installed board.
    std::vector<uint8_t> rom(16+16384+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;rom[5]=1;rom[6]=0x10;rom[7]=0x70;
    const char* file="mapper113_fixture.nes";
    {std::ofstream f(file,std::ios::binary); f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    Cartridge c(file);assert(c.imageValid()&&c.mapperId()==113);
    std::vector<uint8_t> state;c.saveState(state);assert(state.size()>3);state[1]=79;state[2]=0;
    const uint8_t* p=state.data();assert(!c.loadState(p,state.data()+state.size(),17));assert(c.mapperId()==113);
    std::remove(file);std::puts("PASS mapper 113 PRG mirror and state board mismatch rejection");
}
