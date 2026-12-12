#include "cartridge.h"
#include <fstream>
#include <cstdio>
int main(int argc,char**argv){for(int k=1;k<argc;k++){std::ifstream f(argv[k],std::ios::binary);unsigned char h[16],t[512];f.read((char*)h,16);if(!(h[6]&4))continue;f.read((char*)t,512);Cartridge c(argv[k]);if(!c.imageValid()){printf("INVALID %s\n",argv[k]);continue;}c.resetMapper(true);unsigned matches=0;for(unsigned i=0;i<512;i++){uint8_t d=0;if(c.cpuRead(0x7000+i,d)&&d==t[i])matches++;}printf("%u/512 %s\n",matches,argv[k]);}}
