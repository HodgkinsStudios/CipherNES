#include "Mappers/LegacyBankRotation.h"
#include <fstream>
#include <iterator>
#include <cassert>
#include <cstdio>
using B=std::vector<uint8_t>;
static B read(const char* n){std::ifstream f(n,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
int main(int n,char**a){if(n!=3)return 2;auto r=read(a[1]),ref=read(a[2]);B out={17};assert(legacy_bank_rotation::normalize(r.data(),r.size(),out)&&out==ref);
auto reject=[&](const B&v){const B before=out;assert(!legacy_bank_rotation::normalize(v.data(),v.size(),out));assert(before==out);};reject(ref);auto m=r;m[0x18004]^=1;reject(m);m=r;m.push_back(0);reject(m);m=r;m[7]|=8;reject(m);std::puts("PASS exact canonical full file reconstructed using only supplied input; byte/length/explicit NES2/sibling guards");}
