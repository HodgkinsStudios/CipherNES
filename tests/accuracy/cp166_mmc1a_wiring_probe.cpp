#include "Mappers/Mapper001.h"
#include <cassert>
#include <cstdint>
#include <cstdio>

static void serial(Mapper001& m, uint8_t value) {
    for(unsigned i=0;i<5;i++){
        m.cpuClockEx(0,0,false,false);
        m.cpuClockEx(0,0,false,false);
        uint32_t ignored=0;
        assert(m.cpuMapWrite(0xFFFFu,ignored,(value>>i)&1u));
    }
}
int main(){
    for(bool mmc1a:{false,true}) for(unsigned ram:{0u,8192u}){
        Mapper001 m(8,16,0,mmc1a,ram,0);
        uint32_t mapped=0;
        assert(m.cpuMapRead(0x6123,mapped)==(ram!=0));
        if(ram) assert(mapped==(Mapper::PRG_RAM_FLAG|0x123u));
        serial(m,0x14);
        const bool conducts=mmc1a&&ram;
        assert(m.cpuMapRead(0x6123,mapped)==conducts);
        assert(m.cpuMapWrite(0x6123,mapped,0x5A));
        assert((mapped&Mapper::PRG_RAM_FLAG)!=0?conducts:!conducts);
        if(conducts) assert(mapped==(Mapper::PRG_RAM_FLAG|0x123u));
        serial(m,0x04);
        assert(m.cpuMapRead(0x6123,mapped)==(ram!=0));
    }
    std::puts("PASS MMC1A vs standard bit-4 WRAM gating for populated and absent SRAM");
}
