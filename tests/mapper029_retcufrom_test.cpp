#include "cartridge.h"
#include "Mappers/Mapper029.h"
#include <cassert>
#include <vector>
#include <cstdint>

static std::vector<uint8_t> image(){
 std::vector<uint8_t>b(16+8*16384);b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=8;b[6]=0xd1;b[7]=0x18;b[10]=7;b[11]=9;
 for(unsigned i=0;i<8;++i){b[16+i*16384]=uint8_t(0x80+i);b[16+i*16384+16383]=uint8_t(0xa0+i);}return b;
}
int main(){
 auto b=image();Cartridge c(b,"synthetic.nes",Cartridge::MetadataMode::Strict);assert(c.imageValid()&&c.mapperId()==29&&c.prgRamMem().size()==8192);uint8_t d=0;
 assert(c.cpuRead(0x8000,d)&&d==0x80&&c.cpuRead(0xffff,d)&&d==0xa7);
 assert(!c.cpuWrite(0x5fff,0x1f));
 // The entire data-latch truth table, address mirroring, no bus conflict,
 // fixed bank, ordinary SRAM, and four independent CHR-RAM pages.
 for(unsigned n=0;n<4;++n){assert(c.cpuWrite(0x8000,n)&&c.ppuWrite(0x1234,uint8_t(0x20+n)));}
 for(unsigned n=0;n<256;++n){
  assert(c.cpuWrite(uint16_t(0x8000+n*127),uint8_t(n)));
  assert(c.cpuRead(0x8000,d)&&d==0x80+((n>>2)&7));assert(c.cpuRead(0xbfff,d)&&d==0xa0+((n>>2)&7));assert(c.cpuRead(0xc000,d)&&d==0x87);assert(c.cpuRead(0xffff,d)&&d==0xa7);assert(c.ppuRead(0x1234,d)&&d==0x20+(n&3));assert(c.mirroring()==Cartridge::Mirror::VERTICAL);
 }
 assert(c.cpuWrite(0x6000,0x53)&&c.cpuWrite(0x7fff,0xe1));assert(c.cpuRead(0x6000,d)&&d==0x53&&c.cpuRead(0x7fff,d)&&d==0xe1);
 c.cpuWrite(0xf000,0x16);std::vector<uint8_t>s;c.saveState(s);c.resetMapper(false);assert(c.cpuRead(0x8000,d)&&d==0x85);c.resetMapper(true);assert(c.cpuRead(0x8000,d)&&d==0x80);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),26));assert(c.cpuRead(0x8000,d)&&d==0x85&&c.ppuRead(0x1234,d)&&d==0x22&&c.cpuRead(0x6000,d)&&d==0x53);
 for(unsigned i=0;i<4;++i){auto bad=b;bad[i==0?6:i==1?10:i==2?11:8]=i==0?0xd0:i==1?6:i==2?8:0x10;Cartridge x(bad,"synthetic-bad.nes",Cartridge::MetadataMode::Strict);assert(!x.imageValid());}
 auto legacy=b;legacy[7]=0x10;legacy[10]=legacy[11]=0;Cartridge l(legacy,"synthetic-legacy.nes",Cartridge::MetadataMode::Strict);assert(l.imageValid()&&l.mapperId()==29);
}
