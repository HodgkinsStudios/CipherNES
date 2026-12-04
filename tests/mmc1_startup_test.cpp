// ROM-free check of the deterministic MMC1 startup profile and serial banking.
#include "Mappers/Mapper001.h"
#include <cassert>
#include <cstdio>
static void serial(Mapper001& m, uint16_t addr, uint8_t value) {
    uint32_t off=0;
    for (unsigned i=0;i<5;++i) {
        m.cpuClockEx(0,0,false,false);
        m.cpuClockEx(0,0,false,false);
        assert(m.cpuMapWrite(addr,off,(value>>i)&1));
    }
}
int main(){
    for (unsigned chr : {0u,1u,4u}) {
        Mapper001 m(8,chr,0,false,8192,0);
        uint32_t off=0;
        assert(m.cpuMapRead(0x8000,off)&&off==0);
        assert(m.cpuMapRead(0xC000,off)&&off==7*16384);
        assert(m.ppuMapRead(0,off)&&off==0);
        assert(m.ppuMapRead(0x1000,off)&&off==0x1000);
        serial(m,0x8000,0x1C);
        assert(m.ppuMapRead(0x1000,off)&&off==0);
        serial(m,0xC000,1);
        assert(m.ppuMapRead(0x1000,off)&&off==0x1000);
        // A serial D7 reset must not alter the programmed CHR mode or banks.
        assert(m.cpuMapWrite(0x8000,off,0x80));
        assert(m.ppuMapRead(0x1000,off)&&off==0x1000);
        serial(m,0xC000,0);
        assert(m.ppuMapRead(0x1000,off)&&off==0);
        m.reset();
        assert(m.ppuMapRead(0x1000,off)&&off==0x1000);
    }
    std::puts("PASS MMC1 deterministic contiguous startup, split banking, serial reset, mapper reset");
}
