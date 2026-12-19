
#include "Mappers/Mapper001.h"
#include "vs_ppu.h"
#include "ciphernes_core.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
static void serial(Mapper001& m,uint16_t addr,uint8_t value){
    uint32_t o=0;
    for(unsigned bit=0;bit<5;++bit){
        assert(m.cpuMapWrite(addr,o,(value>>bit)&1));
        m.cpuClockEx(0,addr,true,false);
        m.cpuClockEx(0,addr,false,false);
    }
}
int main(int argc,char**argv){
    assert(vs_ppu::color(4,0,0)==0xffb600ffu);
    assert(vs_ppu::color(4,9,0)==0xff000000u);
    Mapper001 arcade(4,4,0,false,2048,0,0,true),home(4,4,0,false,8192,0,0);
    uint32_t o=0,a=0;
    assert(!(arcade.capabilities()&MAPPER_CAP_MIRRORING));
    assert(home.capabilities()&MAPPER_CAP_MIRRORING);
    serial(arcade,0x8000,0x1e); serial(home,0x8000,0x1e);
    assert(arcade.mirroringOverride()==0xff && home.mirroringOverride()==1);
    serial(arcade,0xa000,6); serial(arcade,0xc000,5);
    assert(arcade.ppuMapRead(0x0444,o) && o==0x6444);
    assert(arcade.ppuMapRead(0x1fed,o) && o==0x5fed);
    serial(arcade,0xe000,0x12);
    serial(home,0xe000,0x12);
    assert(arcade.cpuMapRead(0x8444,o)&&o==0x8444);
    assert(arcade.cpuMapRead(0xc444,o)&&o==0xc444);
    assert(!home.cpuMapRead(0x6123,a));
    for(unsigned window=0;window<4;++window){
        const unsigned addr=0x6123u+window*2048u;
        assert(arcade.cpuMapRead(addr,o)&&o==(Mapper::PRG_RAM_FLAG|0x123u));
        assert(arcade.cpuMapWrite(addr,o,0x42)&&o==(Mapper::PRG_RAM_FLAG|0x123u));
    }
    for(int i=1;i<argc;++i){
        Cartridge c(argv[i]);assert(c.imageValid() && c.isVsUniSystem() && c.mapperId()==1 && c.vsPpuModel()==4);
        assert(c.mirroring()==Cartridge::Mirror::FOUR_SCREEN && c.prgRamMem().size()==2048);
        std::ifstream file(argv[i],std::ios::binary);
        std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(file),{}); assert(bytes.size()==98320);
        assert(std::equal(c.prgRom().begin(),c.prgRom().end(),bytes.begin()+16));
        assert(std::equal(c.chrMem().begin(),c.chrMem().end(),bytes.begin()+65552));
        for(auto offset : {6u,7u,15u,16u,65552u,98319u}){
            bytes[offset]^=1;assert(!vs_ppu::legacyVsMmc1(bytes.data(),bytes.size()));bytes[offset]^=1;
        }
        assert(!vs_ppu::legacyVsMmc1(bytes.data(),bytes.size()-1));
        bytes.push_back(0);assert(!vs_ppu::legacyVsMmc1(bytes.data(),bytes.size()));
        auto*h=ciphernes_create();assert(h && ciphernes_load_rom(h,argv[i]));
        assert(ciphernes_set_vs_cabinet_inputs(h,0x07,1,0));ciphernes_destroy(h);
    }
    puts("PASS Vs. MMC1: RGB entries, four-screen bypass, serial PRG/CHR and independent mirrored cabinet RAM");
}
