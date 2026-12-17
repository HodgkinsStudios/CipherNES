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
 if(argc==4 && std::string(argv[1])=="--embedded-exact") {
  std::ifstream in(argv[2],std::ios::binary);
  std::vector<uint8_t> b((std::istreambuf_iterator<char>(in)),{}),out;
  bool layout=true;
  assert(normalize(b.data(),b.size(),out,&layout)&&!layout);
  assert(ciphernes_image::sha256(out.data(),out.size())==argv[3]);
  const auto good=out;
  for(size_t i:{size_t(5),size_t(16),b.size()/2,b.size()-1}) {
   b[i]^=1; assert(!normalize(b.data(),b.size(),out,&layout)&&!layout&&out==good);b[i]^=1;
  }
  assert(!normalize(b.data(),b.size()-1,out,&layout)&&!layout&&out==good);
  std::cout<<"embedded exact view and mutations PASS\n";return 0;
 }
 if(argc==4 && std::string(argv[1])=="--archival-banks") {
  std::ifstream in(argv[2],std::ios::binary);
  std::vector<uint8_t> b((std::istreambuf_iterator<char>(in)),{}),out;
  bool layout=false;
  assert(normalize(b.data(),b.size(),out,&layout)&&layout);
  assert(ciphernes_image::sha256(out.data(),out.size())==argv[3]);
  const auto good=out;
  for(size_t i:{size_t(5),size_t(16),b.size()/2,b.size()-1}) {
   b[i]^=1; assert(!normalize(b.data(),b.size(),out,&layout)&&!layout&&out==good);b[i]^=1;
  }
  assert(!normalize(b.data(),b.size()-1,out,&layout)&&!layout&&out==good);
  std::cout<<"archival bank order exact view and mutations PASS\n";return 0;
 }
 std::vector<uint8_t> fakeVegas(245776,0),bankGuard{0xA5};
 const uint8_t hdrVegas[16]={0x4e,0x45,0x53,0x1a,15,0,0x13,0,0,0,0,0,0,0,0,0};
 std::copy(hdrVegas,hdrVegas+16,fakeVegas.begin());
 assert(!selectArchivalBankOrder(fakeVegas.data(),fakeVegas.size(),bankGuard));
 assert(bankGuard==std::vector<uint8_t>{0xA5});
 if(argc==4 && std::string(argv[1])=="--archival-chr") {
  auto read=[](const char* path){std::ifstream in(path,std::ios::binary);return std::vector<uint8_t>((std::istreambuf_iterator<char>(in)),{});};
  auto b=read(argv[2]),ref=read(argv[3]);std::vector<uint8_t> out;
  bool normalized=false;
  assert(normalize(b.data(),b.size(),out,&normalized)&&normalized&&out==ref);
  for(size_t i:{size_t(5),size_t(16),size_t(16)+size_t(b[4])*16384u,b.size()-1}) {
   b[i]^=1; assert(!normalize(b.data(),b.size(),out,&normalized)&&!normalized&&out==ref); b[i]^=1;
  }
  assert(!normalize(b.data(),b.size()-1,out,&normalized)&&!normalized&&out==ref);
  assert(!normalize(ref.data(),ref.size(),out,&normalized)&&!normalized&&out==ref);
  std::cout<<"archival CHR exact view and mutations PASS\n";return 0;
 }
 if(argc==4 && std::string(argv[1])=="--interleaved184") {
  auto read=[](const char* path){std::ifstream in(path,std::ios::binary);return std::vector<uint8_t>((std::istreambuf_iterator<char>(in)),{});};
  auto b=read(argv[2]),ref=read(argv[3]);std::vector<uint8_t> out;
  assert(selectInterleavedChr184(b.data(),b.size(),out));assert(out==ref);
  for(size_t i:{size_t(5),size_t(16),size_t(32784),b.size()-1}){b[i]^=1;assert(!selectInterleavedChr184(b.data(),b.size(),out));assert(out==ref);b[i]^=1;}
  assert(!selectInterleavedChr184(b.data(),b.size()-1,out));assert(!selectInterleavedChr184(ref.data(),ref.size(),out));
  std::cout<<"interleaved184 exact view and mutations PASS\n";return 0;
 }
 std::vector<uint8_t> fake184(163856,0),guard184{0xA5};
 const uint8_t hdr184[16]={0x4e,0x45,0x53,0x1a,2,16,0x81,0xb0,0,0,0,0,0,0,0,0};
 std::copy(hdr184,hdr184+16,fake184.begin());
 assert(!selectInterleavedChr184(fake184.data(),fake184.size(),guard184));assert(guard184==std::vector<uint8_t>{0xA5});
 std::vector<uint8_t> fake10(204816,0),guard10{0xA5};
 const uint8_t hdr10[16]={0x4e,0x45,0x53,0x1a,8,9,0xa0,0,0,0,0,0,0,0,0,0};
 std::copy(hdr10,hdr10+16,fake10.begin());
 assert(!selectArchivalChr(fake10.data(),fake10.size(),guard10)&&guard10==std::vector<uint8_t>{0xA5});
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
