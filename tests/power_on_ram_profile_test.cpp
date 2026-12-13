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
 if(argc==2) {
  std::ifstream in(std::string(argv[1])+"/"+terminator2Sha+".nes",std::ios::binary);
  std::vector<uint8_t> original((std::istreambuf_iterator<char>(in)),{});
  assert(original.size()==terminator2Size && usesZero(original.data(),original.size()));
  original.back()^=1;assert(!usesZero(original.data(),original.size()));original.back()^=1;
  original[6]^=1;assert(!usesZero(original.data(),original.size()));original[6]^=1;
  assert(!usesZero(original.data(),original.size()-1));
  assert(usesZero(original.data(),original.size()));
 }
 std::cout<<"Terminator 2 exact RAM profile and negative identity checks PASS\n";
}
