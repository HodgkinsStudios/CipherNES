// External original-image integration; no ROM bytes distributed.
#include "cartridge.h"
#include "image_identity.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
static std::vector<uint8_t> read(const char* name) {
    std::ifstream f(name,std::ios::binary); return {std::istreambuf_iterator<char>(f),{}};
}
static void write(const char* name,const std::vector<uint8_t>& b) {
    std::ofstream f(name,std::ios::binary); f.write(reinterpret_cast<const char*>(b.data()),b.size()); assert(f.good());
}
static void check(Cartridge& c) {
    assert(c.imageValid()&&c.mapperId()==240); c.resetMapper(true);
    const auto& chr=c.chrMem(); assert(chr.size()==32768);
    uint16_t a=0; while(a<8192 && chr[a]==chr[a+8192]) ++a; assert(a<8192);
    uint8_t v=0; assert(c.ppuRead(a,v)&&v==chr[a]);
    assert(c.cpuWrite(0x4810,1)); assert(c.ppuRead(a,v)&&v==chr[a+8192]);
    std::vector<uint8_t> s; c.saveState(s); c.resetMapper(true);
    const uint8_t* p=s.data(); assert(c.loadState(p,p+s.size())); assert(c.ppuRead(a,v)&&v==chr[a+8192]);
    c.resetMapper(false); assert(c.cpuWrite(0x4810,1)); assert(c.ppuRead(a,v)&&v==chr[a+8192]);
}
int main(int argc,char** argv) {
    assert(argc==3); auto b=read(argv[1]),c=read(argv[2]);
    assert(b.size()==65552&&ciphernes_image::sha256(b.data(),b.size())=="e19760b325cd45dcad55236571ac86707ac783007d7ea75bb99e7592150608f8");
    assert(c.size()==b.size()); unsigned differences=0;
    for(size_t i=16;i<b.size();i++) if(b[i]!=c[i]) { assert(i<16+32768); differences++; }
    assert(differences==2); Cartridge original(argv[1]); check(original); puts("PASS exact image, expansion latch, state restore and reset");
    write("renamed.nes",b); Cartridge renamed("renamed.nes"); check(renamed); puts("PASS renamed image");
    b.back()^=1; write("mutated.nes",b); Cartridge changed("mutated.nes"); assert(changed.imageValid()&&changed.mapperId()==3); puts("PASS one-byte negative");
    b.back()^=1; b[7]=(b[7]&0xF3)|8; write("explicit.nes",b); Cartridge explicitMapper("explicit.nes"); assert(explicitMapper.imageValid()&&explicitMapper.mapperId()==3); puts("PASS explicit NES2 negative");
    Cartridge control(argv[2]); assert(control.imageValid()&&control.mapperId()==3); puts("PASS ordinary CNROM negative");
    std::remove("renamed.nes");std::remove("mutated.nes");std::remove("explicit.nes");
}
