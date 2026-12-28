#include "Mappers/Mapper001.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
int main(){
 unsigned long long count=0;
 for(auto [chr,ram]:std::array<std::pair<uint16_t,uint32_t>,11>{{
     {0,0},{0,128},{0,2048},{0,4096},{0,8192},{0,16384},{0,3000},{0,5000},{1,0},{3,0},{64,0}}}){
   Mapper001 m(32,chr,0,false,8192,0,ram);
   const uint32_t bytes=chr?uint32_t(chr)*8192u:ram;
   for(unsigned mode:{0u,16u})for(unsigned a=0;a<256;a+=7)for(unsigned b=0;b<256;b+=11){
     std::vector<uint8_t> state{0x10,0,uint8_t(mode|12),uint8_t(a),uint8_t(b),0,0xff,1,0};
     const uint8_t*p=state.data();assert(m.loadState(p,p+state.size()));
     for(unsigned addr=0;addr<8192;addr+=67){
       uint32_t v=0,w=0;
       const unsigned bank=mode?(addr>=4096?b:a):(a&30u)+(addr>>12);
       const uint32_t expect=bytes?((bank*4096u+(addr&4095u))%bytes):Mapper::CHR_OPEN_BUS;
       assert(m.ppuMapRead(uint16_t(addr),v)&&v==expect);
       const bool wrote=m.ppuMapWrite(uint16_t(addr),w,0);
       assert(wrote==(!chr&&ram!=0));if(wrote)assert(w==expect);
       ++count;
     }
     uint32_t v=0;assert(!m.ppuMapRead(0x2000,v)&&!m.ppuMapWrite(0x2000,v,0));
   }
   // Standard serial write/reset must refresh derived windows too.
   m.reset();uint32_t v=0;assert(m.ppuMapRead(0x1fff,v)&&v==(bytes?8191u%bytes:Mapper::CHR_OPEN_BUS));
   for(unsigned bit=0;bit<5;++bit){uint32_t dummy=0;m.cpuClockEx(0,0,0,0);m.cpuClockEx(0,0,0,0);m.cpuMapWrite(0xa000,dummy,uint8_t((6u>>bit)&1u));}
   assert(m.ppuMapRead(0x1001,v)&&v==(bytes?((7u*4096+1)%bytes):Mapper::CHR_OPEN_BUS));
 }
 printf("PASS %llu exact read/write CHR-window comparisons incl. unusual geometry, state load, reset and register writes\n",count);
}
