// ROM-free regression: mapper 2's full 8-bit bank select, including NES 2.0 4 MiB.
#include "cartridge.h"
#include "Mappers/Mapper002.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

int main() {
    for (unsigned banks : {2u, 4u, 8u, 16u, 32u, 64u, 128u, 256u}) {
        for (unsigned submapper : {0u, 1u, 2u}) {
            Mapper002 mapper(banks, 0, submapper, 0);
            uint32_t mapped = 0;
            assert(mapper.cpuMapRead(0x8000, mapped) && mapped == 0);
            for (unsigned data = 0; data < 256; ++data) {
                assert(mapper.cpuMapWrite(0x9000, mapped, uint8_t(data)));
                assert(mapper.cpuMapRead(0x8123, mapped) && mapped == (data % banks)*16384u+0x123u);
                assert(mapper.cpuMapRead(0xD234, mapped) && mapped == (banks-1)*16384u+0x1234u);
            }
            std::vector<uint8_t> state; mapper.saveState(state);
            assert(state.size()==1); Mapper002 restored(banks,0,submapper,0);
            auto p=static_cast<const uint8_t*>(state.data());
            assert(restored.loadState(p,state.data()+state.size()) && p==state.data()+state.size());
            assert(restored.cpuMapRead(0x8000,mapped)&&mapped==(255%banks)*16384u);
            assert(bool(mapper.capabilities() & MAPPER_CAP_BUS_CONFLICT)==(submapper==2));
        }
    }
    for (unsigned banks : {64u,128u,256u}) {
        for (unsigned submapper : {1u,2u}) {
            std::vector<uint8_t> rom(16+size_t(banks)*16384,0xff);
            std::fill(rom.begin(),rom.begin()+16,0);
            rom[0]='N'; rom[1]='E'; rom[2]='S'; rom[3]=0x1a;
            rom[4]=uint8_t(banks); rom[6]=0x20; rom[7]=8;
            rom[8]=uint8_t(submapper<<4); rom[9]=uint8_t(banks>>8); rom[11]=7;
            for(unsigned b=0;b<banks;++b) { rom[16+b*16384]=uint8_t(b); rom[16+b*16384+2]=0x0f; }
            const char* name="uxrom_extended_fixture.nes";
            {std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
            Cartridge cart(name);assert(cart.imageValid()&&cart.mapperId()==2);
            uint8_t d=0;
            for(unsigned bank=0;bank<banks;++bank){
                assert(cart.cpuWrite(0x8001,uint8_t(bank))); // FF on ROM bus
                assert(cart.cpuRead(0x8000,d)&&d==bank);
                assert(cart.cpuRead(0xC000,d)&&d==banks-1);
            }
            assert(cart.cpuWrite(0x8002,0xff)&&cart.cpuRead(0x8000,d));
            assert(d==(submapper==2?15:banks-1));
            assert(cart.ppuWrite(0x1fff,0x5a)&&cart.ppuRead(0x1fff,d)&&d==0x5a);
            std::remove(name);
        }
    }
    std::puts("PASS UxROM: all 6144 latch cases (8 geometries x 3 submappers x 256 writes), 1/2/4 MiB NES2 cartridge loads, bus conflicts and one-byte state");
}
