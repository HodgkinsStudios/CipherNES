#include "Mappers/Mapper163.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <fstream>
static void w(Mapper163& m,uint16_t a,uint8_t d){uint32_t p;assert(m.cpuMapWrite(a,p,d));}
static unsigned bank(Mapper163& m){uint32_t p;assert(m.cpuMapRead(0x8000,p));return p/0x8000u;}
static unsigned chr(Mapper163& m,uint16_t a){uint32_t p;assert(m.ppuMapRead(a,p));return p;}
int main(){
 Mapper163 m(128);assert(bank(m)==3);w(m,0x50aa,8);assert(bank(m)==11);w(m,0x53ff,4);assert(bank(m)==8);w(m,0x5200,2);assert(bank(m)==40);w(m,0x5300,5);w(m,0x5000,1);assert(bank(m)==34);w(m,0x5201,2);assert(bank(m)==18);
 uint8_t d=0xa3;assert(m.cpuReadDirect(0x5500,d)&&d==0xa7);w(m,0x5300,4);w(m,0x5102,5);d=0xff;assert(m.cpuReadDirect(0x5900,d)&&d==0xfb);w(m,0x5101,0);d=0;assert(m.cpuReadDirect(0x5d01,d)&&d==4);w(m,0x5101,0);d=0xff;assert(m.cpuReadDirect(0x5100,d)&&d==0xfb);assert(!m.cpuReadDirect(0x5400,d));
 w(m,0x5000,0x80);m.ppuAddressBus(0);m.ppuAddressBus(0x2200);assert(chr(m,0x0123)==0x1123&&chr(m,0x1123)==0x1123);m.ppuAddressBus(0x2000);assert(chr(m,0)==0x1000);m.ppuAddressBus(0x1000);m.ppuAddressBus(0x2000);assert(chr(m,0x1234)==0x234);w(m,0x5000,0);assert(chr(m,0x1234)==0x1234);
 uint32_t p;assert(m.cpuMapWrite(0x6123,p,0x42)&&p==(Mapper::PRG_RAM_FLAG|0x123));assert(m.cpuMapRead(0x6123,p)&&p==(Mapper::PRG_RAM_FLAG|0x123));assert(!m.cpuMapWrite(0x8000,p,0xff));
 Mapper163 one(64);w(one,0x5300,4);w(one,0x5200,1);assert(bank(one)==16);w(one,0x5200,2);assert(bank(one)==16);w(one,0x5200,3);assert(bank(one)==16);
 std::vector<uint8_t> st;m.saveState(st);auto*ptr=static_cast<const uint8_t*>(st.data());Mapper163 n(128);assert(n.loadState(ptr,ptr+st.size())&&ptr==st.data()+st.size());assert(bank(n)==bank(m)&&chr(n,0x1234)==chr(m,0x1234));st[4]=2;ptr=st.data();assert(!n.loadState(ptr,ptr+st.size()));assert(bank(n)==bank(m));
 // Full loader path for legacy and explicit NES 2.0 FC-001 layouts.
 for(unsigned nes2=0;nes2<2;++nes2){
  std::vector<uint8_t> image(16+32*16384,0);image[0]='N';image[1]='E';image[2]='S';image[3]=26;image[4]=32;image[6]=0x32;image[7]=nes2?0xa8:0xa0;
  if(nes2){image[10]=0x70;image[11]=7;}
  for(unsigned b=0;b<16;++b)image[16+b*32768]=uint8_t(b);
  {std::ofstream f("mapper163_fixture.nes",std::ios::binary);f.write((const char*)image.data(),image.size());}
  Cartridge c("mapper163_fixture.nes");assert(c.imageValid());assert(c.prgRamMem().size()==8192&&c.chrMem().size()==8192);uint8_t v=0;
  assert(c.cpuRead(0x8000,v)&&v==3);assert(c.cpuWrite(0x5300,4)&&c.cpuWrite(0x5000,5));assert(c.cpuRead(0x8000,v)&&v==5);assert(c.cpuWrite(0x6000,0x99)&&c.cpuRead(0x6000,v)&&v==0x99);assert(c.ppuWrite(0x1234,0x42)&&c.ppuRead(0x1234,v)&&v==0x42);
  if(nes2){image[8]=0x10;{std::ofstream f("mapper163_bad.nes",std::ios::binary);f.write((const char*)image.data(),image.size());}Cartridge bad("mapper163_bad.nes");assert(!bad.imageValid());}
 }
 std::remove("mapper163_fixture.nes");std::remove("mapper163_bad.nes");
 std::puts("Mapper 163 banking, feedback, PPU address latch, RAM and state PASS");
}
