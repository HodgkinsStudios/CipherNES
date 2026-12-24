// ROM-free Game Genie hardware overlay: synthetic firmware, cartridge and registers.
#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include "ciphernes_core.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>

int main(){
    // UxROM without bus conflicts: bank 0 holds $55/$66/$77; bank 1 $44.
    std::vector<uint8_t> rom(16+4*16384+8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=4;rom[5]=1;rom[6]=0x20;rom[7]=8;rom[8]=0x10;
    rom[16]=0x55;rom[17]=0x66;rom[18]=0x77;rom[16+16384]=0x44;rom[16+4*16384]=0xa5;
    {std::ofstream f("gg_target.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    auto cart=std::make_shared<Cartridge>("gg_target.nes");assert(cart->imageValid()&&cart->mapperId()==2);
    Bus b;CPU6502 cpu;cpu.connect(&b);b.cpu=&cpu;b.insertCartridge(cart);b.reset();
    b.patches={{0x8000,0x00,true,0x55}};b.rebuildPatchLookup();
    std::array<uint8_t,4096> fw{};for(unsigned i=0;i<fw.size();++i)fw[i]=uint8_t(i^0x41);
    assert(b.beginGenieBoot(fw.data()));assert(b.genieMenu&&b.genieSession&&!b.cartridge);
    assert(!b.beginGenieBoot(fw.data()));
    for(unsigned a=0xc000;a<=0xffff;++a)assert(b.cpuRead(uint16_t(a),true)==fw[a&0xfff]);
    b.cpuWrite(0x123,0x9c);assert(b.cpuRead(0x8000,true)==0x9c);
    for(unsigned a=0;a<0x2000;++a){
        unsigned n=(a&4)?(a>>4)&3:(a>>6)&3;
        uint8_t expected=uint8_t((n&1?0xf0:0)|(n&2?0x0f:0));
        assert(b.ppu.ppuRead(a)==expected);b.ppu.ppuWrite(a,0x33);assert(b.ppu.ppuRead(a)==expected);
    }
    // Menu forces the serial joypad path even with another selected device.
    b.powerPads[0].attach(true);b.controller[0]=0x80;b.controllerStrobe=true;assert(b.controllerPins(0)==1);
    b.controller[0]=0;assert(b.controllerPins(0)==0);
    // All three registers, including a compare byte of zero. Slot 2 compares
    // against a mismatching byte and slot 3 replaces without comparison.
    auto slot=[&](int i,uint16_t a,uint8_t cmp,uint8_t val){auto base=0x8001+4*i;b.cpuWrite(base,uint8_t(a>>8));b.cpuWrite(base+1,uint8_t(a));b.cpuWrite(base+2,cmp);b.cpuWrite(base+3,val);};
    slot(0,0x8000,0,0x12);slot(1,0x8001,0x99,0x34);slot(2,0x8002,0,0x56);
    b.cpuWrite(0x8000,0x06);assert(b.genieMenu); // no handoff until bit 0
    b.cpuWrite(0x8000,0x07);assert(!b.genieMenu&&b.genieSession&&b.cartridge==cart&&b.geniePatchCount==3);
    assert(b.cpuRead(0x8000)==0x12&&b.cpuRead(0x8001)==0x66&&b.cpuRead(0x8002)==0x56);
    assert(b.ppu.ppuRead(0)==0xa5);
    b.clearPatches();assert(b.geniePatchCount==3&&b.cpuRead(0x8000)==0x55);
    b.patches={{0x8000,0,false,0}};b.rebuildPatchLookup();assert(b.cpuRead(0x8000)==0x12);
    // Writes after handoff reach the mapper, not the Genie register file.
    b.clearPatches();b.cpuWrite(0x8000,1);assert(b.cpuRead(0x8000)==0x44);
    b.cpuWrite(0x8000,0);assert(b.cpuRead(0x8000)==0x55&&b.geniePatchCount==3);
    // Only the old persistent-patch list is serialized, not the boot firmware,
    // temporary registers, patches or session flag.
    // These bare Bus snapshots contain no version header or in-flight M2 write trailer.
    assert(!b.pendingBoardWrite);
    constexpr uint32_t quiescentStateVersion=28u;
    std::vector<uint8_t> state1,state2;b.saveState(state1);b.geniePatchCount=0;b.saveState(state2);assert(state1==state2);b.geniePatchCount=3;
    const uint8_t* ptr=state1.data();assert(b.loadState(ptr,state1.data()+state1.size(),quiescentStateVersion));assert(b.geniePatchCount==3&&b.cpuRead(0x8002)==0x56);
    b.reset(false);assert(b.geniePatchCount==3&&b.cpuRead(0x8002)==0x56);
    b.insertCartridge(cart);assert(!b.genieMenu&&!b.genieSession&&b.geniePatchCount==0&&b.cpuRead(0x8002)==0x77);
    assert(b.beginGenieBoot(fw.data()));slot(0,0x8000,0,0x21);slot(1,0x8000,0,0x43);slot(2,0x8001,0,0x65);
    b.cpuWrite(0x8000,0x41);assert(b.geniePatchCount==1&&b.cpuRead(0x8000)==0x21&&b.cpuRead(0x8001)==0x66);
    b.insertCartridge(cart);assert(b.beginGenieBoot(fw.data()));b.cpuWrite(0x8000,0x71);assert(!b.genieMenu&&b.geniePatchCount==0);
    auto h=ciphernes_create();assert(ciphernes_load_rom(h,"gg_target.nes"));
    std::vector<uint8_t> bogus(24592,0);bogus[0]='N';bogus[1]='E';bogus[2]='S';bogus[3]=26;
    assert(!ciphernes_validate_game_genie_boot_rom(bogus.data(),bogus.size()));assert(!ciphernes_begin_game_genie_boot(h,bogus.data(),bogus.size()));assert(ciphernes_game_genie_boot_stage(h)==0);
    assert(!ciphernes_validate_game_genie_boot_rom(nullptr,24592));assert(!ciphernes_validate_game_genie_boot_rom(bogus.data(),bogus.size()-1));
    ciphernes_destroy(h);
    std::puts("PASS Game Genie: 16,384 firmware mirrors, 8,192 CHR gate addresses, register/compare/duplicate/layer semantics, mapper passthrough, ephemeral state and invalid import");
}
