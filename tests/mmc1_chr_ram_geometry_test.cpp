// ROM-free coverage of explicit volatile CHR-RAM sizes and MMC1 banking.
#include "cartridge.h"
#include "Mappers/Mapper001.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void serial(Mapper001& m, uint16_t a, unsigned v) {
    uint32_t off=0;
    for(unsigned i=0;i<5;i++){m.cpuClockEx(0,0,false,false);m.cpuClockEx(0,0,false,false);assert(m.cpuMapWrite(a,off,(v>>i)&1));}
}
int main(){
    for(unsigned size:{0u,256u,4096u,8192u,32768u,131072u}){
        Mapper001 m(8,0,0,false,0,0,size);uint32_t off=0;
        for(unsigned mode:{0u,16u}){
            serial(m,0x8000,12|mode);
            for(unsigned r=0;r<32;r++){
                serial(m,0xa000,r);serial(m,0xc000,31-r);
                for(uint16_t a:{0u,0x123u,0xfffu,0x1000u,0x1fffu}){
                    unsigned b=mode?(a&0x1000?31-r:r):((r&30)+(a>>12));
                    uint32_t want=size?(b*4096u+(a&4095))%size:Mapper::CHR_OPEN_BUS;
                    assert(m.ppuMapRead(a,off)&&off==want);
                    assert(m.ppuMapWrite(a,off,0)==bool(size));if(size)assert(off==want);
                }
            }
        }
    }
    for(unsigned shift:{0u,2u,7u,9u,11u}){
        std::vector<uint8_t> rom(16+32768,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[6]=0x10;rom[7]=8;rom[11]=uint8_t(shift);
        {std::ofstream f("mmc1_ram.nes",std::ios::binary);f.write((const char*)rom.data(),rom.size());}
        Cartridge c("mmc1_ram.nes");assert(c.imageValid());const size_t size=shift?64u<<shift:0u;assert(c.chrMem().size()==size);
        uint8_t d=0;assert(c.ppuRead(0x1437,d));if(!size){assert(d==0x37);assert(!c.ppuWrite(0x1437,0x7e));}else{assert(c.ppuWrite(0x1437,0x7e));assert(c.ppuRead(0x1437,d)&&d==0x7e);}
        std::vector<uint8_t> state;c.saveState(state);const uint8_t* p=state.data();assert(c.loadState(p,p+state.size(),22)&&p==state.data()+state.size());assert(c.chrMem().size()==size);
    }
    std::remove("mmc1_ram.nes");std::puts("PASS MMC1 explicit volatile CHR RAM geometry, banks, open bus and state");
}
