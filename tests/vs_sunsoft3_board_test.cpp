#include "cartridge.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static std::shared_ptr<Cartridge> image(const char* name, bool vs, unsigned profile=0) {
    std::vector<uint8_t> b(16+32768+8192,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=1;b[6]=0x30;
    b[7]=0x48 | (vs?1:0);b[13]=uint8_t((profile<<4)|2);
    {std::ofstream f(name,std::ios::binary);f.write((const char*)b.data(),b.size());}
    return std::make_shared<Cartridge>(name);
}
int main(){
    auto vs=image("vs.nes",true), home=image("home.nes",false), dual=image("dual.nes",true,5);
    assert(vs->imageValid()&&home->imageValid()&&!dual->imageValid());
    assert(vs->isVsUniSystem()&&vs->vsPpuModel()==2);
    assert(!home->isVsUniSystem()&&!dual->isVsUniSystem());
    assert(vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    for(unsigned i=0;i<4;++i){assert(vs->cpuWrite(0xe800,i));assert(vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);}
    assert(home->cpuWrite(0xe800,0)&&home->mirroring()==Cartridge::Mirror::VERTICAL);
    assert(home->cpuWrite(0xe800,1)&&home->mirroring()==Cartridge::Mirror::HORIZONTAL);
    uint8_t data=0;assert(!vs->cpuRead(0x6000,data));assert(vs->prgRamMem().empty());
    Bus bus;bus.insertCartridge(vs);bus.controller[0]=0x80;bus.cpuWrite(0x4016,1);assert(bus.controllerPortValue(0,0xe0)==1);
    std::vector<uint8_t> state;vs->saveState(state);vs->resetMapper(false);const uint8_t* p=state.data();assert(vs->loadState(p,p+state.size(),22));assert(vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    puts("PASS VS Sunsoft-3 motherboard profile, mirroring isolation, RGB, idle input and state");
}
