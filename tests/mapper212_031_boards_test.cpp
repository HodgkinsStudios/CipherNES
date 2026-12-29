#include "cartridge.h"
#include "Mappers/MapperExtraLatches.h"
#include <cassert>
#include <fstream>
#include <vector>

static std::shared_ptr<Cartridge> create(const char* name,unsigned mapper,uint8_t p,uint8_t c){
   std::vector<uint8_t> image(16u+p*16384u+c*8192u);
   image[0]='N';image[1]='E';image[2]='S';image[3]=0x1a;image[4]=p;image[5]=c;
   image[6]=(mapper&15u)<<4;image[7]=(mapper&0xf0u)|8u;image[11]=c?0:7;
   const unsigned block=mapper==31?4096:16384;
   for(unsigned n=0;n<p*16384u/block;++n) image[16+n*block]=n;
   for(unsigned n=0;n<c;++n)image[16+p*16384u+n*8192u]=n;
   {std::ofstream f(name,std::ios::binary);f.write((const char*)image.data(),image.size());}
   return std::make_shared<Cartridge>(name);
}
int main(){
   uint8_t d=0;
   auto multi=create("multi.nes",212,8,8);assert(multi->imageValid()&&multi->prgRamMem().empty());
   for(unsigned a=0;a<16;++a)for(unsigned mode=0;mode<2;++mode){
      assert(multi->cpuWrite(0x8000|(mode<<14)|a,0x00));
      unsigned low=mode?(a&6u):(a&7u),high=mode?(low|1u):low;
      assert(multi->cpuRead(0x8000,d)&&d==low);assert(multi->cpuRead(0xc000,d)&&d==high);
      assert(multi->ppuRead(0,d)&&d==(a&7u));
      assert(multi->mirroring()==((a&8u)?Cartridge::Mirror::HORIZONTAL:Cartridge::Mirror::VERTICAL));
   }
   uint32_t m=0;Mapper212 direct(8,8);
   for(unsigned i=0;i<256;++i){d=i;assert(direct.cpuPeekDirect(0x6000,d)&&d==((i&0x70)|0x80));d=i;assert(direct.cpuReadDirect(0x6010,d)&&d==(i&0x70));}
   multi->cpuWrite(0xc003,0xff);std::vector<uint8_t>s;multi->saveState(s);
   multi->resetMapper(true);assert(multi->cpuRead(0xc000,d)&&d==0);
   const uint8_t* p=s.data();assert(multi->loadState(p,p+s.size(),23));assert(multi->cpuRead(0xc000,d)&&d==3);
   auto thirtyone=create("31.nes",31,4,0);assert(thirtyone->imageValid()&&thirtyone->prgRamMem().empty());
   assert(thirtyone->cpuRead(0xf000,d)&&d==15);
   for(unsigned slot=0;slot<8;slot++)for(unsigned bank=0;bank<256;++bank){
     assert(thirtyone->cpuWrite(0x5ff8+slot,bank));assert(thirtyone->cpuRead(0x8000+slot*4096,d)&&d==(bank&15));
   }
   assert(thirtyone->cpuWrite(0x5001,12));thirtyone->resetMapper(false);assert(thirtyone->cpuRead(0x9000,d)&&d==12);
   assert(!thirtyone->cpuRead(0x6000,d));
   assert(thirtyone->ppuWrite(0x1234,0x92)&&thirtyone->ppuRead(0x1234,d)&&d==0x92);
   assert(!create("bad31.nes",31,4,4)->imageValid());
   assert(!create("bad212.nes",212,16,8)->imageValid());
}
