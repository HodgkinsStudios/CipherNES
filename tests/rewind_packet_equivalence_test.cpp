#include "rewind_history.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>
static std::vector<uint8_t> original(const uint8_t* p,size_t n){
 std::vector<uint8_t> out;
 for(size_t i=0;i<n;){
  const size_t s=i++;
  while(i<n&&i-s<128&&bool(p[i])==bool(p[s]))++i;
  out.push_back(uint8_t((p[s]?0:128)|(i-s-1)));
  if(p[s])out.insert(out.end(),p+s,p+i);
 }
 return out;
}
int main(){
 std::vector<uint8_t> in(640),decoded;unsigned cases=0;
 auto verify=[&](size_t offset,size_t n){
  auto got=ciphernes_rewind::pack(in.data()+offset,n);
  assert(got==original(in.data()+offset,n));
  assert(ciphernes_rewind::unpack(got,decoded,n));
  assert(std::equal(decoded.begin(),decoded.end(),in.begin()+offset));
  ++cases;
 };
 for(size_t offset=0;offset<8;++offset)for(size_t length=0;length<=260;++length){
  std::fill(in.begin(),in.end(),0xff);verify(offset,length);
  std::fill(in.begin(),in.end(),0);verify(offset,length);
  for(size_t zero=0;zero<length;++zero){
   std::fill(in.begin(),in.end(),0x01);
   in[offset+zero]=0;verify(offset,length);
  }
 }
 std::mt19937 rng(0x38);
 for(unsigned n=0;n<10000;++n){
  for(auto&x:in)x=rng()%10<n%10?0:uint8_t(1+rng()%255);
  verify(n%8,n%600);
 }
 printf("PASS %u exact original packet and round-trip cases\n",cases);
}
