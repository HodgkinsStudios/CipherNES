#include "cartridge.h"
#include "Mappers/MapperFdsConversion.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void make(unsigned mapper,unsigned sub,unsigned prg,unsigned chr,bool nes2,bool vertical){
    std::vector<uint8_t> r(16+prg*16384+chr*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=prg;r[5]=chr;r[6]=uint8_t((mapper<<4)|(vertical?1:0));r[7]=uint8_t((mapper&0xf0)|(nes2?8:0));
    if(nes2){r[8]=uint8_t((sub<<4)|(mapper>>8));r[10]=mapper==103?8:0;r[11]=chr?0:7;}
    for(unsigned b=0;b<prg*2;b++) std::fill_n(r.begin()+16+b*8192,8192,uint8_t(b));
    for(unsigned b=0;b<chr;b++) std::fill_n(r.begin()+16+prg*16384+b*8192,8192,uint8_t(0x80+b));
    std::ofstream f("conversion.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());
}
static uint8_t read(Cartridge& c,uint16_t a){uint8_t d=255;assert(c.cpuRead(a,d));return d;}
static uint8_t chr(Cartridge& c,uint16_t a){uint8_t d=255;assert(c.ppuRead(a,d));return d;}
static void restore(Cartridge& c,std::vector<uint8_t>& s){const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),27)&&p==s.data()+s.size());}
int main(){
    make(40,0,4,1,false,false);{Cartridge c("conversion.nes");assert(c.imageValid()&&c.prgRamMem().empty()&&!c.isDiskSystem());assert(read(c,0x6000)==6&&read(c,0x8000)==4&&read(c,0xa000)==5&&read(c,0xe000)==7);for(unsigned b=0;b<8;b++){assert(c.cpuWrite(0xffff,b));assert(read(c,0xc000)==b);}assert(c.cpuWrite(0xa123,0));for(unsigned i=0;i<4095;i++)c.cpuClock();assert(!c.irqState());std::vector<uint8_t>s;c.saveState(s);c.cpuClock();assert(c.irqState());assert(c.cpuWrite(0x8000,0)&&!c.irqState());restore(c,s);assert(!c.irqState());c.cpuClock();assert(c.irqState());}
    make(103,0,8,0,false,false);{Cartridge c("conversion.nes");assert(c.imageValid()&&c.prgRamMem().size()==16384);assert(read(c,0x8000)==12&&read(c,0xb7ff)==13&&read(c,0xd800)==14&&read(c,0xffff)==15);assert(c.cpuWrite(0x6000,0x41)&&c.cpuWrite(0x7fff,0x42)&&c.cpuWrite(0xb800,0x43)&&c.cpuWrite(0xd7ff,0x44));assert(read(c,0x6000)==0x41&&read(c,0x7fff)==0x42&&read(c,0xb800)==0x43&&read(c,0xd7ff)==0x44);assert(c.cpuWrite(0x8001,3)&&c.cpuWrite(0xf123,0x10));assert(read(c,0x6000)==3&&read(c,0xb800)==13&&read(c,0xd7ff)==14);assert(c.cpuWrite(0xb800,0x55));assert(c.cpuWrite(0xe000,0)&&c.mirroring()==Cartridge::Mirror::VERTICAL);std::vector<uint8_t>s;c.saveState(s);c.resetMapper(false);assert(read(c,0x6000)==3);assert(c.cpuWrite(0xf000,0)&&read(c,0xb800)==0x55);restore(c,s);assert(read(c,0x6000)==3);assert(c.cpuWrite(0xf000,0)&&read(c,0xb800)==0x55);assert(c.ppuWrite(0x1fff,0x75)&&chr(c,0x1fff)==0x75);}
    for(bool nes2:{false,true})for(unsigned sub=1;sub<=4;sub++){
        unsigned n=sub==2?4:sub==4?2:0;make(108,sub,4,n,nes2,sub==3);Cartridge c("conversion.nes");assert(c.imageValid()&&c.prgRamMem().empty()&&read(c,0x8000)==4&&read(c,0xffff)==7);
        assert(c.cpuWrite(0x8000,1));assert(read(c,0x6000)==(sub==4?7:sub==3?1:0));if(n)assert(chr(c,0)==(sub==4?0x81:0x80));
        assert(c.cpuWrite(0xe000,2));assert(read(c,0x6000)==(sub==4?7:sub==1?0:2));if(n)assert(chr(c,0)==(sub==4?0x80:0x82));
        assert(c.cpuWrite(0xf000,3));assert(read(c,0x6000)==(sub==4?7:3));if(n)assert(chr(c,0)==(sub==4?0x81:0x83));else assert(c.ppuWrite(0x1234,0x55)&&chr(c,0x1234)==0x55);
        std::vector<uint8_t>s;c.saveState(s);assert(c.cpuWrite(0xf000,0));restore(c,s);assert(read(c,0x6000)==(sub==4?7:3));
    }
    make(40,1,4,1,true,false);{Cartridge c("conversion.nes");assert(!c.imageValid());}
    make(108,5,4,1,true,false);{Cartridge c("conversion.nes");assert(!c.imageValid());}
    make(103,0,4,0,true,false);{Cartridge c("conversion.nes");assert(!c.imageValid());}
    std::remove("conversion.nes");std::puts("PASS FDS conversions: 40 IRQ/state; 103 RAM overlay/write-through; 108 four variants and legacy selection; malformed geometry rejection");
}
