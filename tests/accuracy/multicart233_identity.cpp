// Private integration: exact original, renamed copy, mutation negative control.
#include "cartridge.h"
#include "image_identity.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <cstdio>
#include <vector>
int main(int argc,char**argv){assert(argc==2);std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t> b{std::istreambuf_iterator<char>(f),{}};
    assert(b.size()==786448u && ciphernes_image::sha256(b.data(),b.size())=="87f5111d08640ab2aa4b59a04b733ad2579208e65cd9f34fe5c9f82156729a83");
    auto write=[&](const char* name){std::ofstream o(name,std::ios::binary);o.write(reinterpret_cast<const char*>(b.data()),b.size());assert(o.good());};
    auto check=[&](const char* name){Cartridge c(name);assert(c.imageValid()&&c.mapperId()==233);c.resetMapper(true);uint8_t v=0;for(unsigned g=0;g<32;++g){
        for(unsigned a=0;a<16384;a+=101){assert(c.cpuRead(uint16_t(0x8000+a),v)&&v==b[16+g*16384+a]);assert(c.cpuRead(uint16_t(0xc000+a),v)&&v==b[16+g*16384+a]);}
        for(unsigned a=0;a<8192;a+=53)assert(c.ppuRead(uint16_t(a),v)&&v==b[16+524288+((g+24)&31)*8192+a]);
        std::vector<uint8_t>s;c.saveState(s);c.resetMapper(true);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),28)&&p==s.data()+s.size());assert(c.cpuRead(0x8000,v)&&v==b[16+g*16384]);c.resetMapper(false);
    }};
    check(argv[1]);write("unrelated-name.nes");check("unrelated-name.nes");b.back()^=1;write("mutated.nes");Cartridge bad("mutated.nes");assert(bad.imageValid());bad.resetMapper(true);uint8_t v=0;bool differs=false;for(unsigned a=0;a<16384;a+=101){assert(bad.cpuRead(uint16_t(0xc000+a),v));if(v!=b[16+a])differs=true;}assert(differs);std::remove("unrelated-name.nes");std::remove("mutated.nes");puts("PASS exact identity, renamed original, mutation negative, mapped bytes and state restoration in all 32 slots");
}
