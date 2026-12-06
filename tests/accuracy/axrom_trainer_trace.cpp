#include "ciphernes_core.cpp"
#include <cstdio>
int main(int argc,char**argv){auto*h=ciphernes_create();if(argc!=2||!ciphernes_load_rom(h,argv[1]))return 3;auto&b=h->bus;auto&c=h->cpu;for(unsigned t=0;t<18000000;t++){if(c.PC>=0x7000&&c.PC<0x7200){printf("cycle=%u PC=%04x peek7000=%02x\n",t,c.PC,b.cpuRead(0x7000,true));ciphernes_destroy(h);return 0;}b.clock();}puts("no entry");ciphernes_destroy(h);return 1;}
