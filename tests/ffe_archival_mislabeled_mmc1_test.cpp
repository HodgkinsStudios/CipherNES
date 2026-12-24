#include "cartridge.h"
#include "Mappers/LegacyFfeProfiles.h"
#include <array>
#include <cassert>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <vector>

int main(int argc, char** argv) {
    assert(argc == 2);
    std::ifstream source(argv[1], std::ios::binary);
    const std::vector<uint8_t> raw((std::istreambuf_iterator<char>(source)), {});
    assert(raw.size() == 16u + 512u + 10u * 16384u);
    assert(raw[4] == 8 && raw[5] == 4 && raw[6] == 0x14);
    std::array<uint8_t,16> view{};
    std::copy_n(raw.begin(),16,view.begin());
    assert(legacy_ffe_profiles::applyHeader(raw.data(),raw.size(),view.data()));
    const std::array<uint8_t,16> expected{0x4e,0x45,0x53,0x1a,10,0,0x64,8,0x10,0,0,0,0,0,0,0};
    assert(view == expected);
    auto edited=raw;
    for (auto index : {std::size_t(16), std::size_t(524), raw.size()-1}) {
        edited[index]^=1;
        assert(!legacy_ffe_profiles::additionalProfile(edited.data(),edited.size()));
        edited[index]^=1;
    }
    assert(!legacy_ffe_profiles::additionalProfile(raw.data(),raw.size()-1));
    Cartridge cart(argv[1]);
    assert(cart.imageValid());
    assert(cart.mapperId()==6);
    assert(cart.trainerBootAddress()==0x7000 && cart.prgBanks()==10 && cart.chrBanks()==0);
    cart.resetMapper(true);
    auto read=[&](uint16_t a){uint8_t v=0;assert(cart.cpuRead(a,v,true));return v;};
    for (auto offset : {0u,3u,6u,377u,511u}) assert(read(0x7000u+offset)==raw[16u+offset]);
    const unsigned payload = 16u + 512u;
    for (const auto bank : {8u,9u}) {
        assert(cart.cpuWrite(0x8000,uint8_t(bank<<2)));
        for (unsigned i=0;i<16384;++i) {
            assert(read(uint16_t(0x8000+i))==raw[payload+bank*16384+i]);
            assert(read(uint16_t(0xc000+i))==raw[payload+7u*16384+i]);
        }
    }
    assert(cart.ppuWrite(0x001b,0xa5));
    uint8_t data=0;assert(cart.ppuRead(0x001b,data) && data==0xa5);
}
