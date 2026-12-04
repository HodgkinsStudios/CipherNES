// ROM-free regression for UxROM RAM population and explicit bus-conflict submappers.
#include "cartridge.h"
#include "Mappers/Mapper002.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

static void fixture(const char* path, uint8_t ramShift, uint8_t submapper) {
    std::vector<uint8_t> rom(16+128*1024,0xFF);
    for (unsigned i=0;i<16;++i) rom[i]=0;
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=8;
    rom[6]=0x20;rom[7]=8;rom[8]=uint8_t(submapper<<4);rom[10]=ramShift;
    for (unsigned bank=0;bank<8;++bank) rom[16+bank*16384]=uint8_t(bank);
    // In bank zero, write to $8000 sees ROM D0-D7 = zero.
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
int main() {
    fixture("unrom_no_ram.nes",0,2);
    Cartridge c("unrom_no_ram.nes");
    assert(c.imageValid() && c.mapperId()==2 && c.prgRamMem().empty());
    uint8_t data=0; assert(!c.cpuRead(0x6000,data));assert(!c.cpuWrite(0x6000,0x55));
    assert(c.cpuRead(0xC000,data) && data==7);
    assert(c.cpuWrite(0x8000,5));assert(c.cpuRead(0x8000,data) && data==0);
    assert(c.cpuWrite(0x8001,5));assert(c.cpuRead(0x8000,data) && data==5);
    assert(c.cpuRead(0xC000,data) && data==7);
    fixture("uxrom_ram.nes",5,1);Cartridge r("uxrom_ram.nes");
    assert(r.imageValid() && r.prgRamMem().size()==2048);
    assert(r.cpuWrite(0x67FF,0x53));assert(r.cpuRead(0x7FFF,data) && data==0x53);
    assert(r.cpuWrite(0x8000,5));assert(r.cpuRead(0x8000,data) && data==5);
    fixture("uxrom_unknown.nes",0,0);Cartridge u("uxrom_unknown.nes");
    assert(u.imageValid() && u.prgRamMem().empty());
    assert(u.cpuWrite(0x8000,5));assert(u.cpuRead(0x8000,data) && data==5);
    std::remove("uxrom_unknown.nes");
    std::puts("PASS UxROM absent SRAM, 2KiB mirrors, explicit bus conflict and legacy submapper default");
    std::remove("unrom_no_ram.nes");std::remove("uxrom_ram.nes");
}
