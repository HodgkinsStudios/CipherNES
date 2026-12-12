// ROM-free NES 2.0 board selection and override/reset contract.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, int sub) {
    std::vector<uint8_t> rom(16+32768+8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[6]=0x40;
    if(sub>=0){rom[7]=8;rom[8]=uint8_t(sub<<4);rom[10]=sub==1?4:7;}
    std::ofstream f(path,std::ios::binary);f.write((const char*)rom.data(),rom.size());
}
static void edge(Cartridge& c) {
    for(int i=0;i<10;++i)c.ppuAddressBus(0);
    for(int i=0;i<10;++i)c.ppuAddressBus(0x1000);
}
static void check(Cartridge& c,bool alternate) {
    assert(c.cpuWrite(0xe000,0));assert(c.cpuWrite(0xc000,0));
    assert(c.cpuWrite(0xc001,0));assert(c.cpuWrite(0xe001,0));
    edge(c);assert(c.irqState()); // explicit reload asserts on both
    assert(c.cpuWrite(0xe000,0));assert(c.cpuWrite(0xe001,0));
    edge(c);assert(c.irqState()!=alternate);
}
int main(){
    for(int sub:{-1,0,1,2,4,5}) {
        fixture("profile.nes",sub);Cartridge c("profile.nes");assert(c.imageValid());
        const bool alternate=sub==1||sub==4;
        check(c,alternate);
        c.resetMapper(false);check(c,alternate);
        c.resetMapper(true);check(c,alternate);
        assert(c.setMmc3AlternateIrqRevision(!alternate));c.resetMapper(true);check(c,!alternate);
        assert(c.setMmc3AlternateIrqRevision(alternate));c.resetMapper(false);check(c,alternate);
        // A fresh cartridge restores metadata instead of inheriting an override.
        assert(c.setMmc3AlternateIrqRevision(!alternate));Cartridge fresh("profile.nes");check(fresh,alternate);
    }
    std::remove("profile.nes");
    puts("PASS MMC3 legacy/default, explicit MMC6 and NEC metadata, fixed-mirror/T9552, both overrides, warm/cold reset and fresh cartridge isolation");
}
