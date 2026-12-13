#include "cartridge.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static std::shared_ptr<Cartridge> fixture(const char* path, bool vs, unsigned hw, bool nes2=true){
    std::vector<uint8_t> b(16+8*16384,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=8;b[6]=0x20;
    b[7]=(nes2?8:0)|(vs?1:0);b[11]=7;b[13]=uint8_t((hw<<4)|11);
    for(unsigned i=0;i<8;i++) b[16+i*16384]=i;
    {std::ofstream f(path,std::ios::binary);f.write((const char*)b.data(),b.size());}
    auto c=std::make_shared<Cartridge>(path);assert(c->imageValid()==!(vs&&nes2&&hw>=5));return c;
}
// Explicit VRC1 Vs board: cartridge PRG/CHR banking plus dedicated 2 KiB
// motherboard RAM, RGB PPU and four independent nametables. No commercial data.
static std::shared_ptr<Cartridge> vrc1(const char* path,unsigned mapper,bool vs,unsigned hw,unsigned ram,bool nes2=true,unsigned ppu=4){
    std::vector<uint8_t> b(16+4*16384+8*8192,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=4;b[5]=8;
    b[6]=uint8_t((mapper&15)<<4);b[7]=uint8_t((mapper&0xf0)|(nes2?8:0)|(vs?1:0));
    b[10]=uint8_t(ram);b[13]=uint8_t((hw<<4)|ppu);
    for(unsigned i=0;i<8;i++) b[16+i*8192]=uint8_t(i);
    for(unsigned i=0;i<16;i++) b[16+65536+i*4096]=uint8_t(0x40+i);
    {std::ofstream f(path,std::ios::binary);f.write((const char*)b.data(),b.size());}
    auto c=std::make_shared<Cartridge>(path);assert(c->imageValid()==!(vs&&nes2&&hw>=5));return c;
}
static void checkVrc1(){
    for(unsigned mapper:{75u,151u}){
        auto v=vrc1("vs-vrc1.nes",mapper,true,0,5);
        assert(v->isVsUniSystem()&&v->vsPpuModel()==4&&v->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
        assert(v->prgRamMem().size()==2048);
        uint8_t d=0;
        for(unsigned i=0;i<2048;i++)assert(v->cpuWrite(uint16_t(0x6000+i),uint8_t(i^0x96)));
        for(unsigned i=0;i<8192;i++)assert(v->cpuRead(uint16_t(0x6000+i),d)&&d==uint8_t((i&2047)^0x96));
        assert(v->cpuWrite(0x8000,3)&&v->cpuRead(0x8000,d)&&d==3);
        assert(v->cpuWrite(0xa000,4)&&v->cpuRead(0xa000,d)&&d==4);
        assert(v->cpuWrite(0xc000,5)&&v->cpuRead(0xc000,d)&&d==5);
        assert(v->cpuRead(0xe000,d)&&d==7);
        assert(v->cpuWrite(0x9000,1)&&v->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
        assert(v->cpuWrite(0xe000,6)&&v->ppuRead(0,d)&&d==0x46);
        assert(v->cpuWrite(0xf000,7)&&v->ppuRead(0x1000,d)&&d==0x47);
        std::vector<uint8_t> state;v->saveState(state);
        v->resetMapper(false);assert(v->cpuRead(0x8000,d)&&d==0);
        const uint8_t* p=state.data();assert(v->loadState(p,p+state.size(),23)&&p==state.data()+state.size());
        assert(v->cpuRead(0x8000,d)&&d==3);assert(v->cpuRead(0x67ff,d)&&d==uint8_t(2047^0x96));
        assert(v->ppuRead(0x1000,d)&&d==0x47&&v->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
        auto home=vrc1("home-vrc1.nes",mapper,false,0,5);
        auto dual=vrc1("dual-vrc1.nes",mapper,true,5,5);
        auto prot=vrc1("protected-vrc1.nes",mapper,true,1,5);
        auto noRam=vrc1("no-ram-vrc1.nes",mapper,true,0,0);
        auto unknown=vrc1("unknown-ppu-vrc1.nes",mapper,true,0,5,true,15);
        auto legacy=vrc1("legacy-vrc1.nes",mapper,true,0,0,false);
        for(auto other:{home,dual,prot,noRam,unknown,legacy})assert(!other->isVsUniSystem()&&!other->cpuRead(0x6000,d));
    }
    puts("PASS explicit VS VRC1 75/151 RGB/four-screen, 16,384 mirrored motherboard RAM reads, PRG/CHR banking, state roundtrip, home/dual/protected/legacy isolation");
}
int main(){
    auto vs=fixture("vs-unrom.nes",true,0),home=fixture("home-unrom.nes",false,0),dual=fixture("dual-unrom.nes",true,5),legacy=fixture("legacy-unrom.nes",true,0,false);
    assert(vs->isVsUniSystem()&&vs->vsPpuModel()==11&&vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(!home->isVsUniSystem()&&!dual->isVsUniSystem()&&!legacy->isVsUniSystem());
    assert(home->mirroring()==Cartridge::Mirror::HORIZONTAL);
    uint8_t d=0;assert(vs->cpuRead(0xc000,d)&&d==7);assert(vs->cpuWrite(0x8000,3)&&vs->cpuRead(0x8000,d)&&d==3);
    Bus b;b.insertCartridge(vs);b.controller[0]=0x80;b.cpuWrite(0x4016,1);assert(b.controllerPortValue(0,0xe0)==1);
    std::vector<uint8_t> state;vs->saveState(state);vs->resetMapper(false);const uint8_t*p=state.data();assert(vs->loadState(p,p+state.size(),22)&&p==state.data()+state.size());assert(vs->cpuRead(0x8000,d)&&d==3&&vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    checkVrc1();
    puts("PASS VS UNROM board profile, fixed VRAM, RGB model, mapper banking, legacy/home/dual isolation and state");
}
