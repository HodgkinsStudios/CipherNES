#include "cartridge.h"
#include "Mappers/Mapper000.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

int main() {
    unsigned count=0;
    for (unsigned banks : {1u,2u,3u}) {
        std::vector<uint8_t> image(16+banks*16384+8192);
        image[0]='N';image[1]='E';image[2]='S';image[3]=0x1a;
        image[4]=uint8_t(banks);image[5]=1;
        for(unsigned i=0;i<banks*16384;++i)
            image[16+i]=uint8_t((i*29u)^(i>>7)^(i>>14));
        const char* path="nrom-prg-window.nes";
        { std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(image.data()),image.size()); }
        Cartridge cart(path);
        assert(cart.imageValid()&&cart.prgBanks()==banks);
        Mapper000 original(uint8_t(banks),1,uint32_t(cart.prgRamMem().size()),8192);
        for(unsigned addr=0x8000;addr<=0xffff;++addr) {
            uint32_t offset=0;assert(original.cpuMapRead(uint16_t(addr),offset));
            assert(offset<cart.prgRom().size());
            for(bool peek:{false,true}) {
                uint8_t byte=0;assert(cart.cpuRead(uint16_t(addr),byte,peek));
                assert(byte==cart.prgRom()[offset]);++count;
            }
        }
        // NROM PRG is immutable, even after mapped writes, reset or state restore.
        uint8_t before=0,after=0;assert(cart.cpuRead(0x8000,before));
        cart.cpuWrite(0x8000,uint8_t(~before));cart.resetMapper(false);
        assert(cart.cpuRead(0x8000,after)&&before==after);
        std::remove(path);
    }
    std::printf("PASS %u fixed or fallback NROM PRG read/peek comparisons\n",count);
}
