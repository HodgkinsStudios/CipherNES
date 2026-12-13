#include "Mappers/Mapper099.h"
#include "cartridge.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static void image(const char* name,bool vs) {
    std::vector<uint8_t> b(16+32768+8192,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=1;b[6]=0x30;b[7]=vs?0x61:0x60;
    std::ofstream f(name,std::ios::binary);f.write((const char*)b.data(),b.size());
}
int main(){
    uint32_t a=0;
    Mapper099 m(3,2,true);
    for(unsigned i=0;i<4;++i){assert(m.cpuMapRead(0x8000+i*0x2000,a));assert(a==i*0x2000);}
    assert(m.cpuMapWrite(0x4016,a,4));assert(m.cpuMapRead(0x8000,a)&&a==0x8000);
    for(unsigned i=1;i<4;++i){assert(m.cpuMapRead(0x8000+i*0x2000,a));assert(a==i*0x2000);}
    assert(m.ppuMapRead(0x123,a)&&a==0x2123);m.reset();assert(m.ppuMapRead(0x123,a)&&a==0x123);
    Mapper099 sparse(1,1);assert(sparse.cpuMapRead(0xa000,a)&&a==0x2000);assert(!sparse.cpuMapRead(0xc000,a));assert(!sparse.cpuMapRead(0xe000,a));
    assert(sparse.cpuMapWrite(0x4016,a,4));assert(sparse.ppuMapRead(0x123,a)&&a==Mapper::CHR_OPEN_BUS);
    Mapper099 missingFirst(2,1,true,true); assert(!missingFirst.cpuMapRead(0x8000,a)); assert(!missingFirst.cpuMapRead(0x9fff,a));
    assert(missingFirst.cpuMapRead(0xa000,a)&&a==0x2000);assert(missingFirst.cpuMapRead(0xffff,a)&&a==0x7fff);
    Mapper099 normalFirst(2,1,true);assert(normalFirst.cpuMapRead(0x8000,a)&&a==0);
    puts("PASS fixed PRG sockets, padded alternate bank, absent sockets and CHR latch");
    image("vs.nes",true);image("home.nes",false);
    auto vs=std::make_shared<Cartridge>("vs.nes");auto home=std::make_shared<Cartridge>("home.nes");
    assert(vs->imageValid()&&vs->isVsUniSystem()&&vs->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(home->imageValid()&&!home->isVsUniSystem()&&home->mirroring()==Cartridge::Mirror::HORIZONTAL);
    assert(vs->prgRamMem().size()==2048);assert(vs->cpuWrite(0x6123,0x42));uint8_t d=0;
    for(unsigned i=0;i<4;++i){assert(vs->cpuRead(0x6123+i*2048,d)&&d==0x42);}
    assert(!home->cpuRead(0x6123,d));assert(!home->cpuWrite(0x6123,0x42));
    assert(vs->cpuWrite(0x4016,4));assert(vs->ppuRead(0x123,d)&&d==0x23);
    std::vector<uint8_t> state;vs->saveState(state);vs->resetMapper(false);const uint8_t* p=state.data();assert(vs->loadState(p,p+state.size(),22));assert(vs->ppuRead(0x123,d)&&d==0x23);
    Bus bus;bus.insertCartridge(vs);bus.controller[0]=0x80;bus.cpuWrite(0x4016,1);assert(bus.controllerPortValue(0,0xe0)==1);assert(bus.controllerPortValue(1,0xe0)==0);
    bus.insertCartridge(home);bus.controller[0]=0x80;bus.cpuWrite(0x4016,1);assert(bus.controllerPortValue(0,0xe0)==0xe1);
    puts("PASS Vs. header isolation, four-screen, dedicated mirrored RAM, state, idle port bits and home NES control");
}
