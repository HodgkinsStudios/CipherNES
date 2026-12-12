// Synthetic cartridge tests: no copyrighted ROM required.
#include "cartridge.h"
#include "Mappers/Mmc5BoardDatabase.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <string>
#include <sys/stat.h>
static void image(const std::string& p, unsigned shift, unsigned battery, bool nes2=true, bool dirty=false) {
    std::vector<uint8_t> bytes(16+16384+8192,0);
    bytes[0]='N'; bytes[1]='E'; bytes[2]='S'; bytes[3]=26; bytes[4]=1;bytes[5]=1;
    bytes[6]=0x50|(battery?2:0); bytes[7]=nes2?8:0; bytes[10]=uint8_t(shift|(battery<<4));
    if(dirty) { const char sig[]="DiskDude!";for(int i=0;i<9;++i) bytes[7+i]=sig[i]; }
    std::ofstream out(p,std::ios::binary);out.write((char*)bytes.data(),bytes.size());
}
static void bank(Cartridge& c,unsigned b){assert(c.cpuWrite(0x5113,b));}
static void unlock(Cartridge& c){assert(c.cpuWrite(0x5102,2));assert(c.cpuWrite(0x5103,1));}
static void put(Cartridge& c,unsigned b,unsigned char v){bank(c,b);assert(c.cpuWrite(0x6123,v));}
static void get(Cartridge& c,unsigned b,int expected){bank(c,b);uint8_t d=0xA7;bool driven=c.cpuRead(0x6123,d);if(expected<0){assert(!driven);assert(d==0xA7);}else{assert(driven);assert(d==expected);}}
int main(){
    image("el.nes",0,0);{Cartridge c("el.nes");assert(c.imageValid());assert(c.prgRamMem().empty());unlock(c);for(int b=0;b<8;b++){put(c,b,0x53);get(c,b,-1);}}
    puts("PASS ELROM absent SRAM/open bus");
    image("ek.nes",0,7);{Cartridge c("ek.nes");assert(c.prgRamMem().size()==8192);put(c,0,0x55);get(c,0,0);unlock(c);put(c,1,0x81);for(int i=0;i<4;i++)get(c,i,0x81);for(int i=4;i<8;i++)get(c,i,-1);}
    puts("PASS EKROM 8KiB aliases, missing chip, write protection");
    image("et.nes",7,7);{Cartridge c("et.nes");assert(c.prgRamMem().size()==16384);unlock(c);put(c,0,0x61);put(c,4,0x92);for(int i=0;i<4;i++)get(c,i,0x61);for(int i=4;i<8;i++)get(c,i,0x92);c.cpuWrite(0x5100,1);c.cpuWrite(0x5115,4);uint8_t d;assert(c.cpuRead(0x8123,d)&&d==0x92);assert(c.cpuRead(0xA123,d)&&d==0x92);c.cpuWrite(0x5104,2);c.cpuWrite(0x5C00,0x43);c.flushSave();}
    {Cartridge c("et.nes");get(c,0,0x61);get(c,4,0);uint8_t d;c.cpuWrite(0x5104,2);assert(c.cpuRead(0x5C00,d)&&d==0x43);std::ifstream f("Saves/et.SAV",std::ios::ate|std::ios::binary);assert(f.tellg()==9216);}
    puts("PASS ETROM chip select, 16K windows, SRAM and ExRAM persistence; volatile RAM cleared");
    image("ew.nes",0,9);{Cartridge c("ew.nes");assert(c.prgRamMem().size()==32768);unlock(c);for(int b=0;b<4;b++)put(c,b,0x30+b);for(int b=0;b<4;b++)get(c,b,0x30+b);for(int b=4;b<8;b++)get(c,b,-1);}
    puts("PASS EWROM 32KiB bank independence and open bus");
    image("mixed.nes",9,7);{Cartridge c("mixed.nes");assert(c.prgRamMem().size()==40960);unlock(c);put(c,0,0x66);for(int b=0;b<4;b++)get(c,b,0x66);for(int b=4;b<8;b++)put(c,b,0x10+b);for(int b=4;b<8;b++)get(c,b,0x10+b);}
    puts("PASS NES2 mixed 8K NVRAM+32K volatile");
    image("legacy.nes",0,0,false,true);{Cartridge c("legacy.nes");assert(c.imageValid()&&c.mapperId()==5);assert(c.prgRamMem().size()==8192);}
    puts("PASS exact DiskDude signature repair");
    image("old.nes",0,9);{std::vector<uint8_t> v(9216,0x45);v[8192]=0xE7;std::ofstream f("Saves/old.SAV",std::ios::binary);f.write((char*)v.data(),v.size());}
    {Cartridge c("old.nes");get(c,0,0x45);get(c,1,0);uint8_t d;c.cpuWrite(0x5104,2);assert(c.cpuRead(0x5C00,d)&&d==0xE7);unlock(c);put(c,3,0x27);c.flushSave();std::ifstream f("Saves/old.SAV",std::ios::ate|std::ios::binary);assert(f.tellg()==33792);}
    puts("PASS migration of 8K+ExRAM save into 32K layout");
    assert(mmc5LegacyBoard(0x26533405u)==Mmc5Board::ETROM);
    assert(mmc5LegacyBoard(0x9C18762Bu)==Mmc5Board::ETROM);
    for(unsigned bit=0;bit<32;++bit)
        assert(mmc5LegacyBoard(0x26533405u^(uint32_t(1)<<bit))==Mmc5Board::Unknown);
    puts("PASS CP032 exact alternate ETROM identity, 32 single-bit CRC near-matches rejected");
    puts("8/8 synthetic test groups passed");
}
