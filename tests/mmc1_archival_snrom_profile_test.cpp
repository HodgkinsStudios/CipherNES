#include "cartridge.h"
#include "Mappers/LegacyPayloadProfiles.h"
#include <array>
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
int main(int argc,char** argv) {
    assert(argc == 2);
    std::ifstream f(argv[1],std::ios::binary);
    const std::vector<uint8_t> original((std::istreambuf_iterator<char>(f)),{});
    assert(original.size() == 16 + 256 * 1024);
    constexpr uint8_t canonical[]={0x4e,0x45,0x53,0x1a,0x10,0,0x12,0x08,0,0,0x70,0x07,0,0,0,0};
    using legacy_payload_profiles::apply;
    uint8_t corrected[16]{};
    assert(apply(original.data(), original.size(), corrected));
    assert(std::equal(std::begin(corrected),std::end(corrected),std::begin(canonical)));
    auto altered=original;
    altered[12345]^=1;
    assert(!apply(altered.data(), altered.size(), corrected));
    altered=original;
    altered[7]=0x08;
    assert(!apply(altered.data(), altered.size(), corrected));
    altered=original;
    altered.push_back(0);
    assert(!apply(altered.data(), altered.size(), corrected));
    constexpr const char* identity="snrom-controlled-sram-slot.nes";
    {
        Cartridge c(argv[1],identity);
        assert(c.imageValid() && c.mapperId()==1 && c.prgBanks()==16 && c.chrBanks()==0);
        uint8_t value=0;
        assert(c.cpuRead(0xfffc,value,true) && value==0xd8);
        assert(c.cpuRead(0xfffd,value,true) && value==0xff);
        assert(c.ppuWrite(0x0057,0xc7) && c.ppuRead(0x0057,value) && value==0xc7);
        assert(c.cpuWrite(0x6000,0x31) && c.cpuRead(0x6000,value,true) && value==0x31);
        assert(c.cpuWrite(0x7fff,0x92) && c.cpuRead(0x7fff,value,true) && value==0x92);
        c.flushSave();
    }
    {
        Cartridge c(argv[1],identity);
        uint8_t value=0;
        assert(c.imageValid());
        assert(c.cpuRead(0x6000,value,true) && value==0x31);
        assert(c.cpuRead(0x7fff,value,true) && value==0x92);
    }
    std::ifstream again(argv[1],std::ios::binary);
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(again)),{});
    assert(bytes == original);
}
