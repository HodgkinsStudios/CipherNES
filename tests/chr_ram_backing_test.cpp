// Real cartridge-path checks for exclusively RAM-backed CHR apertures.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void image(unsigned mapper,unsigned p,unsigned c) {
    std::vector<uint8_t> r(16+p*16384+c*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=p;r[5]=c;
    r[6]=(mapper&15)<<4;r[7]=mapper&240;
    for(unsigned b=0;b<p;b++)r[16+b*16384]=uint8_t(0x40+b);
    for(unsigned b=0;b<c*8;b++)r[16+p*16384+b*1024]=uint8_t(0x80+b);
    std::ofstream f("fixture.nes",std::ios::binary);f.write((const char*)r.data(),r.size());
}
static uint8_t read(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.ppuRead(a,d));return d;}
static uint8_t cpu(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.cpuRead(a,d));return d;}
static void restore(Cartridge& c,const std::vector<uint8_t>& s){const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),28)&&p==s.data()+s.size());}
int main(){
    image(111,32,0);{
        Cartridge c("fixture.nes");assert(c.imageValid()&&c.chrMem().size()==16384&&c.chrRamMem().empty());
        for(unsigned a:{0x5000u,0x5fffu,0x7000u,0x7fffu})for(unsigned v=0;v<256;++v){
            assert(c.cpuWrite(a,uint8_t(v)));assert(cpu(c,0x8000)==0x40+(v&15)*2);assert(cpu(c,0xc000)==0x41+(v&15)*2);
            assert(c.ppuWrite(0x17ab,uint8_t(0x30+((v>>4)&1))));assert(read(c,0x17ab)==0x30+((v>>4)&1));
            uint8_t d=0;assert(c.cpuRead(a,d,true,0x12)&&d==0x12);assert(cpu(c,0x8000)==0x40+(v&15)*2);
            assert(c.cpuRead(a,d,false,0x15)&&d==0x15);assert(cpu(c,0x8000)==0x4a);assert(read(c,0x17ab)==0x31||!(v&16));
        }
        for(unsigned bank=0;bank<2;++bank){assert(c.cpuWrite(0x5000,bank<<4));for(unsigned a=0;a<8192;++a)assert(c.ppuWrite(a,uint8_t(a^0x55^(bank*0xff))));}
        for(unsigned bank=0;bank<2;++bank){assert(c.cpuWrite(0x7000,bank<<4));for(unsigned a=0;a<8192;++a)assert(read(c,a)==uint8_t(a^0x55^(bank*0xff)));}
        for(unsigned bank=0;bank<2;++bank){assert(c.cpuWrite(0x5000,bank<<5));for(unsigned page=0;page<7;++page)assert(c.ppuWrite(0x2000+page*1024,uint8_t(0x60+bank*8+page)));}
        for(unsigned bank=0;bank<2;++bank){assert(c.cpuWrite(0x7000,bank<<5));for(unsigned page=0;page<7;++page)assert(read(c,0x2000+page*1024)==0x60+bank*8+page);}
        assert(c.cpuWrite(0x7abc,0x35));std::vector<uint8_t> s;c.saveState(s);assert(c.cpuWrite(0x5000,0));assert(c.ppuWrite(0,0));restore(c,s);assert(cpu(c,0x8000)==0x4a&&read(c,0)==0xaa&&read(c,0x2000)==0x68);
        assert(!c.cpuWrite(0x6000,0xff));assert(cpu(c,0x8000)==0x4a);
    }
    // Legacy mapper 111 is selected by CHR ROM; its direct registers and
    // ROM-only CHR are distinct and must not acquire GTROM's read effects.
    image(111,8,2);{Cartridge c("fixture.nes");assert(c.imageValid());assert(!c.cpuWrite(0x7000,0xff));uint8_t d=0;assert(!c.cpuRead(0x5000,d,false,0xff));assert(c.cpuWrite(0xa000,2));assert(read(c,0)==0x88);assert(!c.ppuWrite(0,0xff));}
    image(160,2,0);{Cartridge c("fixture.nes");assert(c.imageValid()&&c.chrMem().size()==8192&&c.chrRamMem().empty());for(unsigned a=0;a<8192;++a)assert(c.ppuWrite(a,uint8_t(a^0xa5)));assert(c.cpuWrite(0x4100,1));for(unsigned a=0;a<8192;++a)assert(read(c,a)==uint8_t(a^0xa5));}
    image(160,2,2);{Cartridge c("fixture.nes");assert(c.imageValid());assert(read(c,0)==0x80);assert(c.cpuWrite(0x4100,1));assert(read(c,0)==0x88);assert(!c.ppuWrite(0,0xff));}
    for(unsigned mapper:{90u,209u,211u}){
        image(mapper,8,0);Cartridge c("fixture.nes");assert(c.imageValid()&&c.chrMem().size()==8192&&c.chrRamMem().empty());
        assert(c.cpuWrite(0xd000,0x18)); // independent 1 KiB pattern slots
        for(unsigned b=0;b<8;++b){assert(c.cpuWrite(0x9000+b,b));assert(c.cpuWrite(0xa000+b,0));}
        for(unsigned a=0;a<8192;++a)assert(c.ppuWrite(a,uint8_t((a>>10)*17+(a&255))));
        for(unsigned b=0;b<8;++b)assert(c.cpuWrite(0x9000+b,7-b));
        for(unsigned a=0;a<8192;++a)assert(read(c,a)==uint8_t((7-(a>>10))*17+(a&255)));
        std::vector<uint8_t>s;c.saveState(s);assert(c.ppuWrite(0,0));restore(c,s);assert(read(c,0)==119);
    }
    std::remove("fixture.nes");std::puts("PASS GTROM latch read/write mirrors, two CHR banks, distinct nametables, state, legacy CHR ROM control; mapper 160/JY RAM fallback and ROM controls");
}
