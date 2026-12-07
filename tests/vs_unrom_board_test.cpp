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
    auto c=std::make_shared<Cartridge>(path);assert(c->imageValid());return c;
}
int main(){
    auto vs=fixture("vs-unrom.nes",true,0),home=fixture("home-unrom.nes",false,0),dual=fixture("dual-unrom.nes",true,5),legacy=fixture("legacy-unrom.nes",true,0,false);
    assert(vs->isVsUniSystem()&&vs->vsPpuModel()==11&&vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(!home->isVsUniSystem()&&!dual->isVsUniSystem()&&!legacy->isVsUniSystem());
    assert(home->mirroring()==Cartridge::Mirror::HORIZONTAL);
    uint8_t d=0;assert(vs->cpuRead(0xc000,d)&&d==7);assert(vs->cpuWrite(0x8000,3)&&vs->cpuRead(0x8000,d)&&d==3);
    Bus b;b.insertCartridge(vs);b.controller[0]=0x80;b.cpuWrite(0x4016,1);assert(b.controllerPortValue(0,0xe0)==1);
    std::vector<uint8_t> state;vs->saveState(state);vs->resetMapper(false);const uint8_t*p=state.data();assert(vs->loadState(p,p+state.size(),22)&&p==state.data()+state.size());assert(vs->cpuRead(0x8000,d)&&d==3&&vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    puts("PASS VS UNROM board profile, fixed VRAM, RGB model, mapper banking, legacy/home/dual isolation and state");
}
