// Cartridge-level MMC2/MMC4 PRG RAM population and address-line mirroring.
// https://www.nesdev.org/wiki/MMC2 , https://www.nesdev.org/wiki/MMC4
#include "cartridge.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <memory>
#include <string>
static const char* fixture="mmc_ram_fixture.nes";
static void make(unsigned mapper,bool nes2,uint8_t ram,bool trainer=false,bool battery=false) {
    const size_t payload=16+(trainer?512:0);
    std::vector<uint8_t> r(payload+8*16384+16*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=8;r[5]=16;
    r[6]=uint8_t((mapper<<4)|(trainer?4:0)|(battery?2:0));
    if(nes2){r[7]=8;r[10]=ram;}else r[8]=ram;
    if(trainer)for(unsigned i=0;i<512;++i)r[16+i]=uint8_t(i^0x5a);
    for(unsigned i=0;i<16;++i)r[payload+i*8192]=uint8_t(0x80+i);
    std::ofstream out(fixture,std::ios::binary);out.write(reinterpret_cast<const char*>(r.data()),r.size());
}
static unsigned busChecks=0;
static void run(unsigned mapper,bool nes2,uint8_t ram,unsigned bytes,bool trainer=false,bool battery=false){
    make(mapper,nes2,ram,trainer,battery);
    auto c=std::make_shared<Cartridge>(fixture);assert(c->imageValid()&&c->mapperId()==mapper);
    c->resetMapper(true);Bus bus;bus.insertCartridge(c);
    uint8_t value=0;
    if(trainer){assert(c->cpuRead(0x7000,value)&&value==0x5a);assert(c->cpuRead(0x71ff,value)&&value==uint8_t(0xff^0x5a));}
    for(unsigned a=0x6000;a<=0x7fff;++a){
        uint16_t address=uint16_t(a);uint8_t data=uint8_t((a>>8)^a^0xa5);
        if(!bytes){
            assert(!c->cpuWrite(address,data));assert(!c->cpuRead(address,value));
            bus.cpuWrite(0x0010,data);assert(bus.cpuRead(address)==data);
        }else{
            assert(c->cpuWrite(address,data));assert(c->cpuRead(address,value)&&value==data);
            unsigned base=(a-0x6000)%bytes;
            for(unsigned alias=base;alias<8192;alias+=bytes){assert(c->cpuRead(uint16_t(0x6000+alias),value)&&value==data);++busChecks;}
        }
        ++busChecks;
    }
    // Same mapper-register serialization and backing-vector layout. An old
    // state may contain bytes in undriven RAM; those must not enable a chip.
    std::vector<uint8_t> state;c->saveState(state);
    if(bytes)assert(c->cpuWrite(0x6000,0x33));
    const uint8_t* pos=state.data();assert(c->loadState(pos,state.data()+state.size(),22)&&pos==state.data()+state.size());
    if(bytes){assert(c->cpuRead(0x6000,value)&&value==uint8_t(((0x6000+8192-bytes)>>8)^0xa5));}
    else {assert(!c->cpuRead(0x6000,value));}
    // PRG register decoding unaffected.
    assert(c->cpuWrite(0xa000,2));assert(c->cpuRead(0x8000,value)&&value==(mapper==9?0x82:0x84));
    assert(c->cpuRead(0xe000,value)&&value==0x8f);
    c.reset();std::remove(fixture);
}
int main(){
    for(unsigned mapper:{9u,10u}){
        run(mapper,true,0,0);
        run(mapper,true,5,2048);
        run(mapper,true,7,8192);
        run(mapper,false,0,mapper==9?0:8192);
        run(mapper,false,1,8192);
        run(mapper,false,0,8192,true);
        run(mapper,false,0,8192,false,true);
    }
    std::printf("PASS %u MMC2/MMC4 PRG-RAM decode/mirror checks, open bus, trainer, PRG and state\n",busChecks);
}
