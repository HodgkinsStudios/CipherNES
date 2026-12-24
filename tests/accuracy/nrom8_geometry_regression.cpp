#include "cartridge.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <vector>
#include <fstream>
#include <string>
using V=std::vector<uint8_t>;
static V img(bool small, bool trainer=false){
 V v(16,0);v[0]='N';v[1]='E';v[2]='S';v[3]=0x1a;v[4]=small?52:1;v[5]=1;v[6]=trainer?5:1;v[7]=8;v[9]=small?15:0;
 if(trainer)v.insert(v.end(),512,0xdf);
 for(int i=0;i<(small?8192:16384);i++)v.push_back((i*31+(i>>8)+(i>>12)*13)&255);
 for(int i=0;i<8192;i++)v.push_back((i*11+(i>>9)+61)&255);
 return v;
}
static std::string fixture(V const &a){const char*name="generated-nrom8-fixture.nes";std::ofstream(name,std::ios::binary).write((const char*)a.data(),a.size());return name;}
int main(){
 for(bool small:{false,true})for(bool tr:{false,true}){
  auto v=img(small,tr);Cartridge cart(fixture(v));assert(cart.imageValid()&&cart.mapperId()==0);
  assert(!cart.loadDiagnostic().code);
  int off=16+(tr?512:0),n=small?8192:16384;
  for(unsigned a=0x8000;a<0x10000;++a){uint8_t data=0;assert(cart.cpuRead(uint16_t(a),data,true,0x3c)&&data==v[off+(a%n)]);}
  for(unsigned a=0;a<8192;++a){uint8_t data=0;assert(cart.ppuRead(uint16_t(a),data)&&data==v[off+n+a]);}
  v.pop_back();Cartridge shorty(fixture(v));assert(!shorty.imageValid()&&shorty.loadDiagnostic().requiredBytes==v.size()+1);
 }
 for(int i=0;i<5;++i){auto v=img(true);if(i==0)v[4]=48;if(i==1)v[4]=53;if(i==2)v[6]|=0x10;if(i==3)v[8]=0x10;if(i==4)v[7]|=1;Cartridge bad(fixture(v));assert(!bad.imageValid());}
 puts("PASS: all 131072 CPU + 32768 CHR chip-address checks across 8/16 KiB NROM, with/without trainer; exact payload boundary rejection in four geometries and five unrelated header negatives.");
}
