#include "ciphernes_core.cpp"
#include <cstdio>
#include <map>
#include <tuple>
int main(int argc,char**argv){if(argc!=2)return 2;auto*h=ciphernes_create(); if(!ciphernes_load_rom(h,argv[1]))return 3;auto&b=h->bus;auto&c=h->cpu;std::map<std::tuple<unsigned,unsigned,unsigned>,unsigned> counts;for(unsigned t=0;t<5000000;t++){uint16_t a=0;bool wr=false;bool valid=b.cpuClockDivider==0&&c.upcomingBusAccess(a,wr);uint16_t pc=c.PC;b.clock();if(valid&&wr&&a>=0x8000){counts[{a,b.cpuOpenBus,pc}]++;if(t<350000)printf("%u PC=%04x W %04x=%02x\n",t,pc,a,b.cpuOpenBus);}}for(auto&kv:counts){auto[a,v,pc]=kv.first;printf("COUNT %04x %02x PC=%04x %u\n",a,v,pc,kv.second);}ciphernes_destroy(h);}
