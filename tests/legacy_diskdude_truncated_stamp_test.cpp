#include "cartridge.h"
#include <cassert>
#include <cstdint>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdio>
#include <cstring>
using Bytes=std::vector<uint8_t>;
static constexpr uint8_t A=0x10;
static Bytes fixture(uint8_t port,size_t trailer=0,bool trainer=false) {
 Bytes x(16+32768+8192+trailer+(trainer ? 512 : 0));
 x[0]='N';x[1]='E';x[2]='S';x[3]=0x1a;x[4]=2;x[5]=1;x[6]=A|(trainer?4:0);x[7]=port;
 x[16+(trainer?512:0)]=0x4c; x[17+(trainer?512:0)]=0x00;x[18+(trainer?512:0)]=0x80;
 x[16+32768+(trainer?512:0)-3]=0x80;
 return x;
}
static void test(Bytes x,unsigned expected,bool accept=true) {
 const std::string name="legacy-diskdude-synthetic-fixture.nes";
 { std::ofstream out(name,std::ios::binary);out.write(reinterpret_cast<const char*>(x.data()),x.size());assert(out); }
 {
  Cartridge c(name);
  if(c.imageValid()!=accept||c.mapperId()!=expected)
   std::fprintf(stderr,"expected %u/%d, got %u/%d for bytes %zu flags %02x\n",expected,accept,c.mapperId(),c.imageValid(),x.size(),x[7]);
  assert(c.imageValid()==accept && c.mapperId()==expected);
 }
 std::remove(name.c_str());
}
int main() {
 constexpr char stamp[]="DiskDude!";
 for(size_t count=1;count<=9;++count) {
  auto q=fixture(0,0);
  std::copy_n(stamp,count,q.begin()+7);
  test(q,1);
 }
 for(size_t count: {std::size_t(1),std::size_t(4),std::size_t(8)}) {
  auto q=fixture(0,128);
  std::copy_n(stamp,count,q.begin()+7);
  test(q,1);
 }
 // A valid nonstamped mapper-65 header, legacy or explicit NES2, remains 65.
 test(fixture(0x40),65);
 test(fixture(0x48),65);
 auto ordinary=fixture(0x00);test(ordinary,1);
 // If the recognized leading D is followed by an unrelated payload it is
 // not a prefix. No title or valid high mapper is guessed on this object.
 auto notPrefix=fixture(0x44);notPrefix[8]='X';test(notPrefix,65);
 // Truncation cannot be normalized into a playable cartridge; the observed
 // original declaration, including the low mapper bits, is still diagnosed.
 auto clipped=fixture(0x44);clipped.pop_back();test(clipped,65,false);
 auto t=fixture(0x44,0,true);test(t,1);
 std::puts("PASS 18 header/payload controls: exact truncated stamps, authored trailers, genuine high mappers, unrelated marker, geometry, trainer");
}
