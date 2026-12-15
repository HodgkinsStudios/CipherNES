#include "cartridge.h"
#include "Mappers/MapperLegacy100.h"
#include "Mappers/LegacyMmc3ConversionProfiles.h"
#include <cassert>
#include <fstream>
#include <algorithm>
#include <cstdio>
static void write(unsigned mapper,bool trainer,bool nes2=false){
 std::vector<uint8_t>b(16+(trainer?512:0)); b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=8;b[5]=8;b[6]=uint8_t((mapper<<4)|(trainer?4:0));b[7]=uint8_t((mapper&240)|(nes2?8:0));if(trainer)std::fill(b.begin()+16,b.end(),0x5a);
 for(unsigned i=0;i<16;i++)b.insert(b.end(),8192,uint8_t(i));for(unsigned i=0;i<64;i++)b.insert(b.end(),1024,uint8_t(i));std::ofstream f("legacy100.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());assert(!legacy_mmc3_conversion::matches(b.data(),b.size()));
}
static uint8_t prg(Cartridge&c,unsigned a){uint8_t v;assert(c.cpuRead(a,v));return v;}
static uint8_t chr(Cartridge&c,unsigned a){uint8_t v;assert(c.ppuRead(a,v));return v;}
static void bank(Cartridge&c,unsigned i,unsigned v){assert(c.cpuWrite(0x8000,i));assert(c.cpuWrite(0x8001,v));}
int main(){write(100,true);Cartridge c("legacy100.nes");assert(c.imageValid()&&c.mapperId()==100);c.resetMapper(true);assert(prg(c,0x7000)==0x5a);assert(prg(c,0xe000)==15);
 bank(c,0,12);bank(c,0x80,20);bank(c,0x82,5);bank(c,2,8);assert(chr(c,0)==5&&chr(c,0x400)==13&&chr(c,0x1000)==8&&chr(c,0x1400)==21);bank(c,6,3);bank(c,0x46,9);bank(c,0x47,7);assert(prg(c,0x8000)==3&&prg(c,0xa000)==7&&prg(c,0xc000)==9&&prg(c,0xe000)==15);
 std::vector<uint8_t>s;c.saveState(s);bank(c,0x46,5);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),27)&&p==s.data()+s.size());assert(prg(c,0xc000)==9);assert(!c.ppuWrite(0,42));
 write(4,true);Cartridge normal("legacy100.nes");assert(normal.imageValid()&&normal.mapperId()==4);write(4,false);Cartridge trainerless("legacy100.nes");assert(trainerless.imageValid()&&trainerless.mapperId()==4);write(100,false);assert(!Cartridge("legacy100.nes").imageValid());write(100,true,true);assert(!Cartridge("legacy100.nes").imageValid());std::remove("legacy100.nes");std::puts("PASS legacy independent banks, trainer, state, normal MMC3 isolation, format rejection");}
