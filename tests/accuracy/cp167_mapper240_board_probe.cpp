#include "Mappers/MapperMulticart.h"
#include "cartridge.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    // Public discrete board behavior; no commercial assets required.
    MapperMulticart m(2,4,240), wide(32,16,240);
    uint32_t o=0;
    for (unsigned i=0;i<4;++i) {
        assert(m.cpuMapWrite(0x4810,o,i));
        assert(m.ppuMapRead(0x08f0,o) && o==i*8192u+0x08f0u);
        assert(m.cpuMapRead(0x8012,o) && o==0x0012u);
        assert(m.cpuMapRead(0xc012,o) && o==0x4012u);
    }
    assert(!wide.cpuMapWrite(0x401f,o,0));
    assert(!wide.cpuMapWrite(0x6000,o,0));
    assert(!wide.cpuMapWrite(0x8000,o,0));
    for (const auto addr : {0x4020u,0x4810u,0x5fffu}) {
        assert(wide.cpuMapWrite(addr,o,0x7e));
        assert(wide.cpuMapRead(0x8012,o) && o==7u*32768u+0x12u);
        assert(wide.ppuMapRead(0x1023,o) && o==14u*8192u+0x1023u);
    }
    if (argc==4) {
        Cartridge original(argv[1]);
        assert(original.imageValid() && original.mapperId()==240);
        assert(original.mirroring()==Cartridge::Mirror::VERTICAL);
        assert(original.prgBanks()==2 && original.chrBanks()==4);
        std::ifstream in(argv[1],std::ios::binary);
        std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(in),{});
        assert(bytes.size()==65552u);
        assert(std::equal(original.prgRom().begin(),original.prgRom().end(),bytes.begin()+16));
        assert(std::equal(original.chrMem().begin(),original.chrMem().end(),bytes.begin()+32784));
        const auto withoutProfile=[&](const std::vector<uint8_t>& data){
            const auto name=std::string(argv[3])+"/mapper240-negative.tmp.nes";
            std::ofstream f(name,std::ios::binary);
            f.write(reinterpret_cast<const char*>(data.data()),data.size());
            f.close();
            Cartridge negative(name); assert(!negative.imageValid() || negative.mapperId()!=240);
            assert(std::remove(name.c_str())==0);
        };
        for (const auto off : {0u,6u,7u,9u,15u,16u,32783u,32784u,65551u}) {
            bytes[off]^=1;withoutProfile(bytes);bytes[off]^=1;
        }
        const auto last=bytes.back();bytes.pop_back();withoutProfile(bytes);
        bytes.push_back(last);bytes.push_back(0);withoutProfile(bytes);
        Cartridge stock(argv[2]);assert(stock.imageValid() && stock.mapperId()==3);
        std::puts("Exact profile, original byte preservation, native CNROM and 11 altered identities PASS");
    }
    assert(argc==1 || argc==4);
    std::puts("Mapper 240 expansion-window aperture, separate PRG and CHR latch, unchanged CNROM control PASS");
}
