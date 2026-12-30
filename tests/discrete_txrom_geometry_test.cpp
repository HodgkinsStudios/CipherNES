#include "cartridge.h"
#include <cassert>
#include <iostream>
using Bytes=std::vector<uint8_t>;
static Bytes fixture(unsigned m,unsigned s,unsigned p,unsigned c,unsigned w,unsigned cr,bool nes2=true){
    Bytes v(16+p*16384+c*8192,0xff);
    std::fill(v.begin(),v.begin()+16,0);
    v[0]='N';v[1]='E';v[2]='S';v[3]=26;v[4]=p;v[5]=c;v[6]=(m&15)<<4;v[7]=(m&240)|(nes2?8:0);
    if(nes2){v[8]=(s<<4)|(m>>8);v[10]=w;v[11]=cr;}
    return v;
}
static uint8_t read(Cartridge&c,unsigned a){uint8_t d=0;assert(c.ppuRead(a,d));return d;}
static void state(Cartridge&c){std::vector<uint8_t> s;c.saveState(s);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),28)&&p==s.data()+s.size());}
int main(){
  for(unsigned m:{11u,78u})for(unsigned sh:{7u,9u,11u}){
    unsigned banks=1u<<(sh-7);
    auto v=fixture(m,m==78?3:0,8,0,0,sh);
    Cartridge c(v,"synthetic.nes",Cartridge::MetadataMode::Strict);
    assert(c.imageValid()&&c.chrMem().size()==banks*8192);
    for(unsigned b=0;b<banks;++b){assert(c.cpuWrite(0x8000,b<<4));for(unsigned addr=0;addr<8192;addr+=19)assert(c.ppuWrite(addr,uint8_t((addr&255)^b)));}
    for(unsigned b=0;b<16;++b){assert(c.cpuWrite(0x8000,b<<4));for(unsigned addr=0;addr<8192;addr+=19)assert(read(c,addr)==uint8_t((addr&255)^(b%banks)));}
    state(c);assert(read(c,19)==uint8_t(19^(15%banks)));
  }
  for(unsigned w:{0u,5u,7u}){
    auto v=fixture(118,0,8,8,w,0);Cartridge c(v,"synthetic.nes",Cartridge::MetadataMode::Strict);
    unsigned size=w?64u<<w:0u;assert(c.imageValid()&&c.prgRamMem().size()==size);
    uint8_t d=0;assert(c.cpuRead(0x6000,d)==(size!=0));
    if(size){assert(c.cpuWrite(0x6000,0x71));assert(c.cpuRead(0x6000+size-1,d)&&d==0);assert(c.cpuRead(0x6000,d)&&d==0x71);if(size<8192)assert(c.cpuRead(0x6000+size,d)&&d==0x71);}
    else assert(!c.cpuWrite(0x6000,0x71));state(c);
  }
  auto v=fixture(118,0,8,8,0,0,false);Cartridge legacy(v,"synthetic.nes",Cartridge::MetadataMode::Strict);assert(legacy.imageValid()&&legacy.prgRamMem().size()==8192);
  std::cout<<"Discrete CHR RAM pin banking, wrapping, state; NES2 TxSROM absent/present WRAM and legacy population PASS\n";
}
