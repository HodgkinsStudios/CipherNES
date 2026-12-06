// ROM-free checks for the documented 512 KiB AxROM-compatible latch.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path,unsigned banks,bool nes2) {
    std::vector<uint8_t> r(16+banks*32768,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=banks*2;r[6]=0x70;
    if(nes2){r[7]=8;r[8]=0x10;r[11]=7;}
    for(unsigned b=0;b<banks;++b)for(unsigned i=0;i<32768;++i)r[16+b*32768+i]=uint8_t(b);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());
}
int main(){
    unsigned checks=0;
    for(bool nes2:{false,true})for(unsigned banks:{2u,4u,8u,16u}){
        fixture("axrom.nes",banks,nes2);Cartridge c("axrom.nes");assert(c.imageValid());
        for(unsigned value=0;value<256;++value){
            uint8_t d=0;assert(c.cpuWrite(0x8000,uint8_t(value)));
            const unsigned expected=(value&(banks>8?15u:7u))%banks;
            for(uint16_t a:{0x8000,0xBFFF,0xC000,0xFFFF}){assert(c.cpuRead(a,d)&&d==expected);++checks;}
            assert(c.mirroring()==((value&16)?Cartridge::Mirror::ONE_SCREEN_HI:Cartridge::Mirror::ONE_SCREEN_LO));
        }
        assert(c.cpuWrite(0x8000,15));std::vector<uint8_t> s;c.saveState(s);assert(c.cpuWrite(0x8000,0));const uint8_t*p=s.data();assert(c.loadState(p,s.data()+s.size()));uint8_t d=0;assert(c.cpuRead(0x8000,d)&&d==15%banks);
        c.resetMapper(true);assert(c.cpuRead(0x8000,d)&&d==0);
    }
    std::remove("axrom.nes");std::printf("PASS %u AxROM extended-bank reads; mirroring, state and reset\n",checks);
}
