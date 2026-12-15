#include "power_on_ram_profiles.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
int main(int argc,char** argv) {
 using namespace power_on_ram_profiles;
 assert(!usesZero(nullptr,0));
 std::vector<uint8_t> fake(terminator2Size,0);
 assert(!usesZero(fake.data(),fake.size()));
 assert(!usesZero(fake.data(),fake.size()-1));
 std::vector<uint8_t> yyFake(yySmb2Size,0);
 assert(!usesZero(yyFake.data(),yyFake.size()));
 if(argc==2) {
  std::ifstream in(std::string(argv[1])+"/"+terminator2Sha+".nes",std::ios::binary);
  bool verified=false;
  if(in) {
  std::vector<uint8_t> original((std::istreambuf_iterator<char>(in)),{});
  assert(original.size()==terminator2Size && usesZero(original.data(),original.size()));
  original.back()^=1;assert(!usesZero(original.data(),original.size()));original.back()^=1;
  original[6]^=1;assert(!usesZero(original.data(),original.size()));original[6]^=1;
  assert(!usesZero(original.data(),original.size()-1));
  assert(usesZero(original.data(),original.size()));
  verified=true;
  }
  std::ifstream yy(std::string(argv[1])+"/"+yySmb2Sha+".nes",std::ios::binary);
  if(yy) {
   std::vector<uint8_t> y((std::istreambuf_iterator<char>(yy)),{});
   assert(y.size()==yySmb2Size && usesZero(y.data(),y.size()));
   y.back()^=1; assert(!usesZero(y.data(),y.size())); y.back()^=1;
   assert(!usesZero(y.data(),y.size()-1));
   y[6]^=1; assert(!usesZero(y.data(),y.size()));
   verified=true;
  }
  assert(verified);
 }
 std::cout<<"Exact RAM profile and negative identity checks PASS\n";
}
