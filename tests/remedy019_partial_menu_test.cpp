#include "Mappers/MapperExtraLatches.h"
#include <cassert>
#include <cstdio>
int main(){
 Mapper212 a(1,1,true);uint32_t m=0;uint8_t d=0x70;
 assert(!Mapper212::geometry(1,1));
 assert(a.cpuMapRead(0xc000,m)&&m==0);
 assert(a.ppuMapRead(0x1234,m)&&m==0x1234);
 for(unsigned bank=1;bank<8;++bank){
  assert(a.cpuMapWrite(uint16_t(0x8000+bank),m,0));
  assert(!a.cpuMapRead(0x8000,m)&&!a.cpuMapRead(0xc000,m));
  assert(a.ppuMapRead(0x0123,m)&&m==Mapper::CHR_OPEN_BUS);
 }
 assert(a.cpuMapWrite(0xc000,m,0));assert(a.cpuMapRead(0x8000,m)&&m==0);assert(!a.cpuMapRead(0xc000,m));
 assert(a.cpuReadDirect(0x6000,d)&&d==0xf0);
 assert(a.cpuMapWrite(0x8008,m,0));assert(a.mirroringOverride()==0);assert(a.cpuMapRead(0xc000,m)&&m==0);
 a.reset(true);assert(a.mirroringOverride()==1);assert(a.cpuMapRead(0xc000,m)&&m==0);
 Mapper212 b(8,8);assert(Mapper212::geometry(8,8));
 assert(b.cpuMapWrite(0x8005,m,0));assert(b.cpuMapRead(0xc000,m)&&m==5*16384u);assert(b.ppuMapRead(0,m)&&m==5*8192u);
 std::puts("PASS exact partial menu board unmapped missing banks and unmodified full mapper geometry");
}
