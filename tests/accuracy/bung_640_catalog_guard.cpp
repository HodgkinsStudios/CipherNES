// External fixtures only. Pass pairs of original disk envelope and catalog-normalized view.
#include "Mappers/LegacyDiskCatalog.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <cstdio>
using Bytes=std::vector<uint8_t>;
static Bytes read(const char* f){std::ifstream a(f,std::ios::binary);return Bytes(std::istreambuf_iterator<char>(a),{});}
int main(int n,char**v){assert(n==7);for(int arg=1;arg<n;arg+=2){auto a=read(v[arg]),good=read(v[arg+1]);Bytes b;assert(a.size()==393872&&good.size()==393876&&legacy_catalog_disks::normalize(a.data(),a.size(),b)&&b==good);
assert(!legacy_catalog_disks::normalize(good.data(),good.size(),b));
for(size_t off:{size_t(4),size_t(16),size_t(655),size_t(656),a.size()-1}){auto copy=a;copy[off]^=1;assert(!legacy_catalog_disks::normalize(copy.data(),copy.size(),b));}
assert(!legacy_catalog_disks::normalize(a.data(),a.size()-1,b));auto ext=a;ext.push_back(0);assert(!legacy_catalog_disks::normalize(ext.data(),ext.size(),b));}
puts("PASS: three byte-exact catalog views; canonical/idempotent, header, trainer, program, tail, truncation, and extra-byte guards.");}
