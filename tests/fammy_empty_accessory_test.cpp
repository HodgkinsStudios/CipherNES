#include "Mappers/Mapper020.h"
#include <cassert>
#include <cstring>
#include <cstdio>
int main(){
 std::vector<uint8_t> disk(65500,0);disk[0]=1;std::memcpy(disk.data()+1,"*NINTENDO-HVC*",14);disk[56]=2;
 Mapper020 d(1,0,disk,"",false);uint8_t x=0;uint32_t a=0;
 assert(d.diskSideCount()==1&&d.saveStateVersion()==2);assert(!d.cpuReadDirect(0x5000,x)&&!d.cpuWriteDirect(0x5000,0x43)&&!d.cpuWriteDirect(0x4c00,0));
 std::vector<uint8_t> strict;d.saveState(strict);d.selectEmptyFammy(true);assert(d.saveStateVersion()==4);
 const uint8_t*p=strict.data();assert(!d.loadState(p,p+strict.size()));assert(!d.cpuReadDirect(0x4c00,x));
 assert(d.cpuWriteDirect(0x5000,0x5a)&&d.cpuWriteDirect(0x5fff,0xa5)&&d.cpuReadDirect(0x5000,x)&&x==0x5a&&d.cpuReadDirect(0x5fff,x)&&x==0xa5);
 assert(!d.cpuReadDirect(0x4fff,x)&&!d.cpuReadDirect(0x6000,x));
 assert(d.cpuWriteDirect(0x4dff,0x90)&&d.debugText().find("LED=1")!=std::string::npos);assert(d.ppuMapWrite(0x1200,a,0x4f)&&a==Mapper::CHR_OPEN_BUS);assert(d.cpuWriteDirect(0x8000,0x2e));
 std::vector<uint8_t> s;d.saveState(s);d.reset(true);assert(d.cpuReadDirect(0x5000,x)&&x==0x5a&&d.debugText().find("LED=0")!=std::string::npos&&d.ppuMapWrite(0x1200,a,0x4f)&&a==0x1200);
 p=s.data();assert(d.loadState(p,p+s.size())&&d.cpuReadDirect(0x5fff,x)&&x==0xa5&&d.debugText().find("LED=1")!=std::string::npos);
 d.selectEmptyFammy(false);assert(d.saveStateVersion()==2&&!d.cpuReadDirect(0x5000,x));p=s.data();assert(!d.loadState(p,p+s.size()));p=strict.data();assert(d.loadState(p,p+strict.size()));
 d.selectEmptyFammy(true);assert(d.cpuReadDirect(0x5000,x)&&x==0);assert(d.cpuWriteDirect(0x4c00,0x84)&&d.debugText().find("alternate mapping unsupported")!=std::string::npos);
 std::puts("Fammy empty accessory physical window and latch, documented write inhibit, LED, reset and optional-state isolation; ordinary FDS remains unchanged");
}
