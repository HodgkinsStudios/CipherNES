#include "Mappers/LegacyFixedMirroring.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
using namespace legacy_fixed_mirroring;
int main() {
    unsigned checks=0;
    for (const auto& p:profiles) {
        auto match=[&](unsigned prg,unsigned chr,uint8_t f6,uint8_t f7,size_t size,uint32_t payload,uint32_t image){++checks;return vertical(prg,chr,f6,f7,size,payload,image);};
        assert(match(p.prg,p.chr,p.flags6,p.flags7,p.size,p.payloadCrc,p.imageCrc));
        for(unsigned f=0;f<256;++f) {
            if(f!=p.flags6) assert(!match(p.prg,p.chr,uint8_t(f),p.flags7,p.size,p.payloadCrc,p.imageCrc));
            if(f!=p.flags7) assert(!match(p.prg,p.chr,p.flags6,uint8_t(f),p.size,p.payloadCrc,p.imageCrc));
        }
        for(unsigned bit=0;bit<32;++bit) {
            assert(!match(p.prg,p.chr,p.flags6,p.flags7,p.size,p.payloadCrc^(1u<<bit),p.imageCrc));
            assert(!match(p.prg,p.chr,p.flags6,p.flags7,p.size,p.payloadCrc,p.imageCrc^(1u<<bit)));
        }
        assert(!match(p.prg,p.chr,p.flags6,p.flags7,p.size-1,p.payloadCrc,p.imageCrc));
        assert(!match(p.prg,p.chr,p.flags6,p.flags7,p.size+1,p.payloadCrc,p.imageCrc));
        assert(!match(p.prg+1,p.chr,p.flags6,p.flags7,p.size,p.payloadCrc,p.imageCrc));
        assert(!match(p.prg,p.chr+1,p.flags6,p.flags7,p.size,p.payloadCrc,p.imageCrc));
    }
    // Same candidate geometry with unrelated synthetic bytes must obey header.
    for(unsigned mapper:{0u,3u}) for(unsigned v:{0u,1u}) for(unsigned nes2:{0u,8u}) {
        unsigned chr=mapper?4:1;
        std::vector<uint8_t> rom(16+32768+8192*chr,0);
        rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=chr;
        rom[6]=uint8_t((mapper<<4)|v);rom[7]=uint8_t(nes2);
        const char* path="unrelated.nes"; {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
        Cartridge c(path);assert(c.imageValid() && c.mapperId()==mapper);assert(c.mirroring()==(v?Cartridge::Mirror::VERTICAL:Cartridge::Mirror::HORIZONTAL));++checks;std::remove(path);
    }
    std::printf("PASS legacy fixed mirroring identity gates and unrelated header preservation: %u checks\n",checks);
}
