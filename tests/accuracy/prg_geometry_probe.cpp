#include "cartridge.h"
#include <fstream>
#include <iterator>
#include <iostream>
#include <algorithm>
int main(int argc,char**argv){if(argc!=2)return 9;std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t>b((std::istreambuf_iterator<char>(f)),{});if(b.size()<16||(b[7]&12)==8)return 8;size_t off=16+512*bool(b[6]&4),prg=b[4]*16384u,chr=b[5]*8192u;Cartridge c(argv[1]);bool ok=c.imageValid()&&b.size()==off+prg+chr&&c.prgRom().size()==prg&&std::equal(c.prgRom().begin(),c.prgRom().end(),b.begin()+off)&&(!chr||(c.chrMem().size()==chr&&std::equal(c.chrMem().begin(),c.chrMem().end(),b.begin()+off+prg)));std::cout<<c.mapperId()<<' '<<prg<<' '<<chr<<' '<<ok<<'\n';return ok?0:1;}
