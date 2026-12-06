// ROM-free KS-7058 (MMC1 submapper 7) hardwired CIRAM and normal banking.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(unsigned mapper,unsigned sub,bool vertical) {
    std::vector<uint8_t> r(16+4*16384+4*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=4;r[5]=4;
    r[6]=uint8_t((mapper&15)*16+vertical);r[7]=uint8_t((mapper&240)|8);r[8]=uint8_t(sub<<4);
    for(unsigned b=0;b<4;++b) for(unsigned i=0;i<16384;++i)r[16+b*16384+i]=uint8_t(b);
    for(unsigned b=0;b<8;++b) for(unsigned i=0;i<4096;++i)r[16+4*16384+b*4096+i]=uint8_t(b);
    std::ofstream f("fixture.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());
}
static void serial(Cartridge& c,uint16_t addr,uint8_t v){
    for(unsigned i=0;i<5;++i){c.cpuClockEx(0,0,false,false);c.cpuClockEx(0,0,false,false);assert(c.cpuWrite(addr,(v>>i)&1));}
}
int main(){
    using M=Cartridge::Mirror;
    unsigned checks=0;
    for(unsigned mapper:{1u,155u})for(unsigned sub:{0u,7u})for(bool vertical:{false,true}){
        fixture(mapper,sub,vertical);Cartridge c("fixture.nes");assert(c.imageValid());
        const M wired=vertical?M::VERTICAL:M::HORIZONTAL;
        const M dynamic[]={M::ONE_SCREEN_LO,M::ONE_SCREEN_HI,M::VERTICAL,M::HORIZONTAL};
        assert(c.hasDynamicMirroring()==(sub==0));
        assert(c.mirroring()==(sub==7?wired:dynamic[0]));
        for(unsigned ctrl=0;ctrl<32;++ctrl){
            serial(c,0x8000,ctrl);assert(c.mirroring()==(sub==7?wired:dynamic[ctrl&3]));++checks;
            serial(c,0xA000,2);serial(c,0xC000,5);serial(c,0xE000,1);
            uint8_t d=0;assert(c.ppuRead(0,d)&&d==2);assert(c.ppuRead(0x1000,d)&&d==((ctrl&16)?5:3));
            unsigned mode=(ctrl>>2)&3;
            assert(c.cpuRead(0x8000,d)&&d==(mode==3?1:0));
            assert(c.cpuRead(0xC000,d)&&d==(mode==3?3:1));
            checks+=4;
        }
        std::vector<uint8_t>s;c.saveState(s);serial(c,0x8000,0);const uint8_t*p=s.data();assert(c.loadState(p,s.data()+s.size()));assert(c.mirroring()==(sub==7?wired:M::HORIZONTAL));++checks;
        c.cpuClockEx(0,0,false,false);c.cpuClockEx(0,0,false,false);assert(c.cpuWrite(0x8000,0x80));assert(c.mirroring()==(sub==7?wired:M::HORIZONTAL));++checks;
        c.resetMapper(true);assert(c.mirroring()==(sub==7?wired:M::ONE_SCREEN_LO));++checks;
    }
    std::remove("fixture.nes");std::printf("PASS %u MMC1 hardwired/dynamic mirror, PRG/CHR, state and reset checks\n",checks);
}
