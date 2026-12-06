// Explicit trainer-backed AxROM conversions and NES 2.0 declared work RAM.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path,bool nes2,bool trainer,unsigned ram=0) {
    const size_t off=16+(trainer?512:0);
    std::vector<uint8_t> r(off+32768,0xEA);
    for(unsigned i=0;i<16;++i)r[i]=0;
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=2;r[6]=0x70|(trainer?4:0);
    if(nes2){r[7]=8;r[10]=ram;r[11]=7;}
    if(trainer){for(unsigned i=0;i<512;++i)r[16+i]=uint8_t(i^0x69);r[16]=0xA9;r[17]=0x42;r[18]=0x85;r[19]=0x10;r[20]=0x60;}
    r[off]=0x20;r[off+1]=0;r[off+2]=0x70;r[off+3]=0x4C;r[off+4]=3;r[off+5]=0x80;
    r[off+0x7FFC]=0;r[off+0x7FFD]=0x80;
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());
}
int main(){
    uint8_t d=0;
    fixture("trainer.nes",false,true);Cartridge c("trainer.nes");assert(c.imageValid());c.resetMapper(true);
    assert(c.cpuRead(0x7000,d)&&d==0xA9);
    for(unsigned i=5;i<512;++i)assert(c.cpuRead(uint16_t(0x7000+i),d)&&d==uint8_t(i^0x69));
    assert(c.cpuWrite(0x7000,0x55));c.resetMapper(false);assert(c.cpuRead(0x7000,d)&&d==0x55);
    std::vector<uint8_t> s;c.saveState(s);assert(c.cpuWrite(0x7000,0x99));const uint8_t*p=s.data();assert(c.loadState(p,s.data()+s.size())&&p==s.data()+s.size());assert(c.cpuRead(0x7000,d)&&d==0x55);
    c.resetMapper(true);assert(c.cpuRead(0x7000,d)&&d==0xA9);
    fixture("plain.nes",false,false);Cartridge a("plain.nes");assert(a.imageValid());assert(!a.cpuRead(0x7000,d)&&!a.cpuWrite(0x7000,0x55));
    fixture("explicit.nes",true,false,5);Cartridge b("explicit.nes");assert(b.imageValid());assert(b.cpuWrite(0x6000,0x33)&&b.cpuRead(0x7800,d)&&d==0x33);
    fixture("absent.nes",true,false);Cartridge e("absent.nes");assert(e.imageValid()&&!e.cpuRead(0x7000,d)&&!e.cpuWrite(0x7000,0x55));
    fixture("explicit_trainer.nes",true,true,7);Cartridge t("explicit_trainer.nes");assert(t.imageValid());t.resetMapper(true);assert(t.cpuRead(0x7000,d)&&d==0xA9);
    fixture("contradiction.nes",true,true,0);Cartridge k("contradiction.nes");assert(k.imageValid());k.resetMapper(true);assert(!k.cpuRead(0x7000,d));
    for(const char*f:{"trainer.nes","plain.nes","explicit.nes","absent.nes","explicit_trainer.nes","contradiction.nes"})std::remove(f);
    puts("PASS AxROM trainer preload, hard/soft reset, state, explicit RAM mirroring and absent RAM");
}
