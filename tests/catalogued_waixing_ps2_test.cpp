#include "cartridge.h"
#include "image_identity.h"
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
static void make(const char* f,const std::vector<uint8_t>& b) {
    std::ofstream o(f,std::ios::binary); assert(o);
    o.write(reinterpret_cast<const char*>(b.data()),b.size()); assert(o.good());
}
static bool workMapped(Cartridge& c) {
    uint8_t p=0;
    return c.cpuWrite(0x6032,0xc1) && c.cpuRead(0x6032,p,true) && p==0xc1;
}
static bool chrWritableAtReset(Cartridge& c) {
    uint8_t p=0;
    return c.ppuWrite(0x1230,0x7c) && c.ppuRead(0x1230,p) && p==0x7c;
}
int main(int argc,char** argv) {
    if(argc!=2) return 2;
    std::ifstream f(argv[1],std::ios::binary); assert(f);
    const std::vector<uint8_t> original((std::istreambuf_iterator<char>(f)),{});
    assert(original.size()==16+524288 &&
        ciphernes_image::sha256(original.data(),original.size())=="84d39ba74395ff55e066b5d338fde021c67178e0e616380ed20631b06dcc2ecc");
    {
        Cartridge card(argv[1],"isolated-card-a.nes"); assert(card.imageValid() && card.mapperId()==15);
        assert(card.prgRom().size()==524288&&card.chrMem().size()==8192&&card.prgRamMem().size()==8192);
        assert(workMapped(card) && chrWritableAtReset(card));
        assert(card.cpuWrite(0x7fff,0x36)); card.flushSave();
    }
    {
        Cartridge card(argv[1],"isolated-card-a.nes"); assert(card.imageValid());
        uint8_t p=0; assert(card.cpuRead(0x7fff,p,true)&&p==0x36);
    }
    size_t tested=0;
    for(size_t ix:{size_t(17),size_t(2048),size_t(65535),size_t(131072),size_t(262144),size_t(524303)}){
        auto m=original; m[ix]^=1; make("different-identity.bin",m);
        Cartridge card("different-identity.bin","other-identity.nes");
        assert(card.imageValid() && card.mapperId()==15);
        assert(!workMapped(card) && !chrWritableAtReset(card)); ++tested;
    }
    auto m=original; m[7]=8; m[11]=7; make("explicit-strict-nes2.bin",m);
    Cartridge strict("explicit-strict-nes2.bin","explicit-strict.nes");
    assert(strict.imageValid()&&!workMapped(strict)&&!chrWritableAtReset(strict)); ++tested;
    m[10]=7; make("explicit-work-only-nes2.bin",m);
    Cartridge trusted("explicit-work-only-nes2.bin","explicit-work-only.nes");
    assert(trusted.imageValid()&&workMapped(trusted)&&!chrWritableAtReset(trusted)); ++tested;
    m=original; m.push_back(0); make("extra-byte.bin",m);
    Cartridge extra("extra-byte.bin","extra-byte.nes");
    assert(extra.imageValid()&&!workMapped(extra)&&!chrWritableAtReset(extra)); ++tested;
    std::cout<<"Exact independent board profile; mapped WRAM, CHR writes, persistent save; "<<tested<<" independent legacy/NES2 guards\n";
}
