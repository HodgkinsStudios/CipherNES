// ROM-free digital expansion-port and NROM regression tests.
#include "bus.h"
#include "cartridge.h"
#include "ciphernes_core.h"
#include "Mappers/Mapper000.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <memory>

static void fixture(const char* path, uint8_t ramShift, uint8_t device) {
    std::vector<uint8_t> rom(16+32768+8192,0);
    rom[0]='N'; rom[1]='E'; rom[2]='S'; rom[3]=26; rom[4]=2; rom[5]=1;
    rom[7]=8; rom[10]=ramShift; rom[15]=device;
    std::ofstream f(path,std::ios::binary);
    f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
int main() {
    fixture("basic_fixture.nes",5,0x23); // 64 << 5 = 2 KiB
    auto c=std::make_shared<Cartridge>("basic_fixture.nes");
    assert(c->imageValid() && c->prgRamMem().size()==2048 && c->defaultsToFamilyKeyboard());
    Bus b; b.insertCartridge(c); b.reset();
    b.cpuWrite(0x6000,0x37);
    for(uint16_t a: {0x6000,0x6800,0x7000,0x7800}) assert(b.cpuRead(a)==0x37);
    b.cpuWrite(0x7FFF,0x62); assert(b.cpuRead(0x67FF)==0x62);
    b.cpuWrite(0x4016,5); assert((b.cpuRead(0x4017,true)&0x1E)==0x1E);
    b.familyKeyboard.keys[0]=0x81;
    assert((b.cpuRead(0x4017)&0x1E)==0x1C);
    b.cpuWrite(0x4016,6); assert((b.cpuRead(0x4017)&0x1E)==0x0E);
    b.cpuWrite(0x4016,4); assert(b.familyKeyboard.row==1);
    b.cpuWrite(0x4016,4); assert(b.familyKeyboard.row==1);
    for(int i=0;i<8;i++){b.cpuWrite(0x4016,6);b.cpuWrite(0x4016,4);}
    assert(b.familyKeyboard.row==9 && (b.cpuRead(0x4017)&0x1E)==0x1E);
    b.cpuWrite(0x4016,6);b.cpuWrite(0x4016,4); assert(b.familyKeyboard.row==0);
    b.cpuWrite(0x4016,0); assert((b.cpuRead(0x4017)&0x1E)==0);
    b.cpuWrite(0x4016,5); assert((b.cpuRead(0x4017,true)&0x1E)==0x1C);
    b.familyKeyboard.attach(false); assert((b.cpuRead(0x4017)&0x1E)==0);
    fixture("empty_fixture.nes",0,0);
    auto noRam=std::make_shared<Cartridge>("empty_fixture.nes");
    assert(noRam->imageValid() && noRam->prgRamMem().empty());
    uint8_t v=0; assert(!noRam->cpuRead(0x6000,v));
    b.insertCartridge(noRam); assert(!b.familyKeyboard.connected);
    Mapper000 m(2,1,4096); uint32_t mapped=0;
    assert(m.cpuMapRead(0x7234,mapped) && mapped==(Mapper::PRG_RAM_FLAG|0x234));
    auto h=ciphernes_create(); assert(ciphernes_load_rom(h,"basic_fixture.nes"));
    assert(ciphernes_set_family_keyboard_row(h,0,0x81));
    assert(!ciphernes_set_family_keyboard_row(h,9,1));
    const uint32_t cap=ciphernes_get_state_size(h); assert(cap>0);
    std::vector<uint8_t> st(cap); const auto n=ciphernes_save_state_transient(h,st.data(),cap); assert(n>12);
    assert(ciphernes_set_family_keyboard_connected(h,0));
    assert(!ciphernes_set_family_keyboard_row(h,0,1));
    assert(ciphernes_load_state(h,st.data(),n)); assert(ciphernes_set_family_keyboard_row(h,0,0x81));
    // The v14 extension is twelve bytes before the 36-byte v17 Zapper extension and 3-byte v18 video pipeline; old v13 defaults to the cartridge device.
    st.erase(st.begin()+8); st[4]=13; assert(ciphernes_load_state(h,st.data(),n-52-39-16-1)); assert(ciphernes_set_family_keyboard_row(h,0,1));
    ciphernes_destroy(h);
    std::puts("PASS NES2 2 KiB and 4 KiB mirroring, absent SRAM, keyboard bus and matrix, v14/v13 state and API");
}
