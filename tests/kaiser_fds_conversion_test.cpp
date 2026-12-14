#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
static void writeFile(const char* path,const std::vector<uint8_t>& data){std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(data.data()),data.size());}
static std::vector<uint8_t> payload(unsigned prg=8){std::vector<uint8_t>b(prg*16384);for(unsigned i=0;i<b.size()/2048;i++)std::fill_n(b.begin()+i*2048,2048,uint8_t(i));return b;}
static void fixture(unsigned id,unsigned prg=8,unsigned sub=0,unsigned ram=255,unsigned chr=0,unsigned chrRam=7,bool legacy=false){std::vector<uint8_t>b(16);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=prg;b[5]=chr;b[6]=uint8_t(id<<4);b[7]=uint8_t((id&0xf0)|(legacy?0:8));b[8]=uint8_t((id>>8)|(sub<<4));b[10]=legacy?0:ram==255?(id==125?7:0):ram;b[11]=legacy?0:chrRam;auto p=payload(prg);b.insert(b.end(),p.begin(),p.end());b.resize(b.size()+chr*8192);writeFile("kaiser.nes",b);}
static void chunk(std::vector<uint8_t>& b,const char* id,const std::vector<uint8_t>& d){b.insert(b.end(),id,id+4);for(int i=0;i<4;i++)b.push_back(uint8_t(d.size()>>(8*i)));b.insert(b.end(),d.begin(),d.end());}
static void unif(const char* board,bool battery=false,unsigned prg=8){std::vector<uint8_t>b(32);b[0]='U';b[1]='N';b[2]='I';b[3]='F';b[4]=7;std::string n(board);std::vector<uint8_t> name(n.begin(),n.end());name.push_back(0);chunk(b,"MAPR",name);if(battery)chunk(b,"BATR",{});chunk(b,"PRG0",payload(prg));writeFile("kaiser.unif",b);}
static uint8_t read(Cartridge&c,uint16_t a){uint8_t v=255;assert(c.cpuRead(a,v));return v;}
static void wr(Cartridge&c,uint16_t a,uint8_t v){assert(c.cpuWrite(a,v));}
static void state(Cartridge&c,uint16_t a,uint8_t expect,uint16_t reg,uint8_t d){std::vector<uint8_t>s;c.saveState(s);wr(c,reg,d);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),27)&&p==s.data()+s.size());assert(read(c,a)==expect);}
static void chr(Cartridge&c){uint8_t v=0;assert(c.ppuWrite(0x1fff,0x5a));assert(c.ppuRead(0x1fff,v)&&v==0x5a);}
int main(){
 for(bool legacy:{false,true}){fixture(125,8,0,255,0,7,legacy);Cartridge c("kaiser.nes");assert(c.imageValid()&&c.mapperId()==125&&c.prgRamMem().size()==8192);assert(c.mirroring()==Cartridge::Mirror::VERTICAL);assert(read(c,0x8000)==48&&read(c,0xa000)==52&&read(c,0xe000)==60&&read(c,0xffff)==63);for(unsigned i=0;i<16;i++){wr(c,0x7fff,i|0xf0);assert(read(c,0x6000)==4*i);}wr(c,0xc000,0x55);wr(c,0xdfff,0x77);assert(read(c,0xc000)==0x55&&read(c,0xdfff)==0x77);state(c,0x6000,60,0x6000,0);chr(c);}
 fixture(302);{Cartridge c("kaiser.nes");assert(c.imageValid()&&c.prgRamMem().empty());for(unsigned i=0;i<8;i++){unsigned reg=0xb000+((i+4)%8/2)*0x1000+((i+4)%2)*2;wr(c,reg,0xf0|i);wr(c,reg+1,0xf2);assert(read(c,0x6000+i*0x800)==32+i);}assert(read(c,0xa000)==52&&read(c,0xbfff)==55&&read(c,0xc000)==56&&read(c,0xffff)==63);wr(c,0x9fff,1);assert(c.mirroring()==Cartridge::Mirror::VERTICAL);wr(c,0x8000,0);assert(c.mirroring()==Cartridge::Mirror::HORIZONTAL);state(c,0x8000,36,0xb000,0);chr(c);}
 for(unsigned size:{2u,4u,8u,16u,32u}){fixture(305,size);Cartridge c("kaiser.nes");assert(c.imageValid()&&c.prgRamMem().empty()&&c.mirroring()==Cartridge::Mirror::VERTICAL);for(unsigned i=0;i<16;i++)assert(read(c,0x8000+i*0x800)==15-i);for(unsigned i=0;i<4;i++){wr(c,0xc000+i*0x800,0xfe - i);assert(read(c,0x6000+i*0x800)==((0xfe - i)&(size*8-1)));}state(c,0x6000,0xfe&(size*8-1),0x8000,0);chr(c);}
 fixture(306);{Cartridge c("kaiser.nes");assert(c.imageValid()&&c.prgRamMem().empty()&&c.mirroring()==Cartridge::Mirror::VERTICAL);for(unsigned mode=0;mode<2;mode++)for(unsigned i=0;i<16;i++){wr(c,0xd903|(mode<<6)|(i<<2),0xa5);unsigned bank=mode?i:8|(i&3);if(bank>=12)bank=11;assert(read(c,0x6000)==4*bank);}assert(read(c,0x8000)==48&&read(c,0xffff)==63);assert(!c.cpuWrite(0xd902,0));assert(read(c,0x6000)==44);state(c,0x6000,44,0xd943,0);chr(c);}
 for(auto p:{std::pair<const char*,unsigned>{"UNL-LH32",125},{"UNL-KS7057",302},{"KS7031",305},{"UNL-KS7016",306}}){unif(p.first,p.second==305);Cartridge c("kaiser.unif");assert(c.imageValid()&&c.mapperId()==p.second);chr(c);}
 fixture(302,4);assert(!Cartridge("kaiser.nes").imageValid());fixture(305,3);assert(!Cartridge("kaiser.nes").imageValid());fixture(306,8,1);assert(!Cartridge("kaiser.nes").imageValid());fixture(125,8,0,0);assert(!Cartridge("kaiser.nes").imageValid());fixture(302,8,0,0,1);assert(!Cartridge("kaiser.nes").imageValid());fixture(302,8,0,0,0,6);assert(!Cartridge("kaiser.nes").imageValid());unif("UNL-KS7057",true);assert(!Cartridge("kaiser.unif").imageValid());std::remove("kaiser.nes");std::remove("kaiser.unif");std::puts("PASS 125/302/305/306 banks, aliases, RAM, mirroring, state, UNIF and invalid geometries");
}
