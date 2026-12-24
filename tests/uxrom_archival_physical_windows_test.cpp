#include "cartridge.h"
#include "Mappers/LegacyEmbeddedProfiles.h"
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iterator>
#include <vector>
int main(int argc,char**argv){
 assert(argc==2);
 std::ifstream f(argv[1],std::ios::binary);
 const std::vector<uint8_t> original((std::istreambuf_iterator<char>(f)),{}); assert(original.size()==270352);
 std::vector<uint8_t> view;
 using legacy_embedded_profiles::normalize;
 assert(normalize(original.data(),original.size(),view));
 assert(view.size()==16+128u*1024u);
 assert(ciphernes_image::sha256(view.data(),view.size())=="6afef0b6451ecd40b6812ac8b25dc676eb9089eb3c1b76940dfcc8a872cb12af");
 for(unsigned i=0;i<8;++i){
  const auto start=original.begin()+16+32768*i;
  assert(std::equal(start,start+16384,view.begin()+16+16384*i));
 }
 for (const unsigned off: {6u,12022u,27555u,270351u}){
  auto altered=original;altered[off]^=1;
  std::vector<uint8_t> o{0xD5}; assert(!normalize(altered.data(),altered.size(),o));
  assert(o.size()==1&&o.front()==0xD5);
 }
 Cartridge c(argv[1]); assert(c.imageValid() && c.mapperId()==2 && c.prgBanks()==8 && c.chrBanks()==0);
 assert(c.mirroring()==Cartridge::Mirror::VERTICAL);
 uint8_t val=0;
 assert(c.ppuWrite(0x0039,0x92) && c.ppuRead(0x0039,val) && val==0x92);
 assert(c.ppuWrite(0x1fff,0x19) && c.ppuRead(0x1fff,val) && val==0x19);
 assert(!c.cpuWrite(0x6000,0xc1));
 std::ifstream again(argv[1],std::ios::binary);
 const std::vector<uint8_t> after((std::istreambuf_iterator<char>(again)),{}); assert(after==original);
}
