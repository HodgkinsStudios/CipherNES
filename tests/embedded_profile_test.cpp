#include "Mappers/LegacyEmbeddedProfiles.h"
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iterator>
#include <iostream>
#include <string>
#include <vector>
int main(int argc,char**argv){
 using namespace legacy_embedded_profiles;
 std::vector<uint8_t> output{0xA5};
 assert(!normalize(nullptr,0,output)); assert(output==std::vector<uint8_t>{0xA5});
 for(const auto&e:entries){
  std::vector<uint8_t> fake(e.size,0);std::copy(e.original,e.original+16,fake.begin());
  assert(!normalize(fake.data(),fake.size(),output));assert(output==std::vector<uint8_t>{0xA5});
  if(argc==2){std::ifstream in(std::string(argv[1])+"/"+e.sha+".nes",std::ios::binary);std::vector<uint8_t>b((std::istreambuf_iterator<char>(in)),{});
   assert(b.size()==e.size);assert(normalize(b.data(),b.size(),output));assert(output.size()==16+e.payloadBytes);assert(std::equal(e.canonical,e.canonical+16,output.begin()));assert(std::equal(b.begin()+e.offset,b.begin()+e.offset+e.payloadBytes,output.begin()+16));
   output={0xA5};for(size_t i:{size_t(6),size_t(16),e.offset,e.offset+e.payloadBytes-1,b.size()-1}){b[i]^=1;assert(!normalize(b.data(),b.size(),output));assert(output==std::vector<uint8_t>{0xA5});b[i]^=1;}assert(!normalize(b.data(),b.size()-1,output));
  }
 }
 std::cout<<sizeof(entries)/sizeof(entries[0])<<" embedded profiles; negatives PASS; original checks "<<(argc==2?"PASS":"not requested")<<'\n';
}
