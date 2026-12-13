// Explicit NES2 images preload physical RAM; ambiguous legacy behavior remains.
#include "cartridge.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(unsigned mapper,unsigned mode,unsigned prg,unsigned chr,bool legacy=false){
    std::vector<uint8_t>b(16+prg*16384+chr*8192,0); b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=prg;b[5]=chr;b[6]=uint8_t(mapper<<4|1);b[7]=legacy?0:8;b[8]=uint8_t(mode<<4);
    for(unsigned i=0;i<prg*2;++i)std::fill_n(b.begin()+16+i*8192,8192,uint8_t(0x20+i));
    for(unsigned i=0;i<chr;++i)std::fill_n(b.begin()+16+prg*16384+i*8192,8192,uint8_t(0x90+i));
    std::ofstream f("geometry.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
static uint8_t read(Cartridge&c,uint16_t a){uint8_t d=0;assert(c.cpuRead(a,d));return d;}
static uint8_t chr(Cartridge&c){uint8_t d=0;assert(c.ppuRead(0,d));return d;}
static void bank(Cartridge&c,unsigned b){assert(c.cpuWrite(0x8000,uint8_t(b*4))&&c.cpuWrite(0x43fe,0));}
static void set32(std::vector<uint8_t>&s,size_t i,uint32_t v){for(unsigned b=0;b<4;++b)s[i+b]=uint8_t(v>>(8*b));}
int main(){
    for(unsigned mode=0;mode<8;++mode){fixture(6,mode,2,1);Cartridge c("geometry.nes");assert(c.imageValid());c.resetMapper(true);const unsigned banks=mode>=1&&mode<=3?16:8;
        assert(c.prgRamMem().size()==8192+banks*16384);assert(c.cpuWrite(0x42ff,0x20));bank(c,banks*2-1);assert(read(c,0x8000)==0);assert(c.cpuWrite(0x42fd,0x20)&&c.cpuWrite(0x8000,0x7b));
        assert(c.cpuWrite(0x42ff,0x20));bank(c,0);assert(read(c,0x8000)==0x20);bank(c,banks*2-1);assert(read(c,0x8000)==0x7b);
        // Every physical CHR page is independent even with just 8 KiB preloaded.
        for(unsigned i=0;i<4;++i){assert(c.cpuWrite(0x43fe,i));assert(chr(c)==(i?0:0x90));assert(c.ppuWrite(0,0xb0+i));}
        for(unsigned i=0;i<4;++i){assert(c.cpuWrite(0x43fe,i));assert(chr(c)==0xb0+i);}
        std::vector<uint8_t>state;c.saveState(state);c.resetMapper(true);const auto*p=state.data();assert(c.loadState(p,p+state.size())&&p==state.data()+state.size());assert(chr(c)==0xb3);
        // Simulate v25 payload-sized PRG vector; newly exposed pages zero-fill.
        auto old=state;old.erase(old.begin()+12+8192+2*16384,old.begin()+12+8192+banks*16384);set32(old,8,8192+2*16384);c.resetMapper(true);p=old.data();assert(c.loadState(p,p+old.size(),25)&&p==old.data()+old.size());bank(c,banks*2-1);assert(read(c,0x8000)==0&&chr(c)==0xb0);
        c.resetMapper(true);p=old.data();assert(!c.loadState(p,p+old.size(),26));assert(c.prgRamMem().size()==8192+banks*16384);c.resetMapper(true);bank(c,banks*2-1);assert(read(c,0x8000)==0);
    }
    for(bool legacy:{false,true}){fixture(8,0,2,1,legacy);Cartridge c("geometry.nes");assert(c.imageValid());c.resetMapper(true);assert(c.prgRamMem().size()==8192+(legacy?2:8)*16384);bank(c,5);assert(read(c,0x8000)==(legacy?0x21:0));assert(c.cpuWrite(0x43fe,3));assert(chr(c)==(legacy?0x90:0));}
    fixture(6,0,12,4);{Cartridge c("geometry.nes");assert(c.imageValid()&&c.prgRamMem().size()==8192+16*16384);}
    for(auto v:std::vector<std::vector<unsigned>>{{6,8,2,1},{8,1,2,1},{6,1,17,1},{6,1,2,5}}){fixture(v[0],v[1],v[2],v[3]);Cartridge c("geometry.nes");assert(!c.imageValid());}
    std::remove("geometry.nes");puts("PASS explicit Magic Card 1M/2M memory capacities, independent PRG/CHR pages, reset, state migration, legacy isolation, invalid geometry");
}
