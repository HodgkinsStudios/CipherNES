// Synthetic regression for a second legacy concatenated 32-game image.
// Its physical selection circuit is unknown; ordinary mapper 227 remains distinct.
#include "Mappers/MapperMulticart.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main() {
    MapperMulticart legacy(32,32,227,0,true), standard(64,0,227), unprofiled(32,32,227);
    constexpr uint8_t mirror[32]={1,1,1,1,1,1,1,0,0,1,0,0,1,0,0,1,0,0,1,0,1,0,1,1,1,0,1,1,1,1,1,0};
    uint32_t m=0;
    for(unsigned g=0;g<32;++g){
        assert(legacy.cpuMapRead(0x8000,m)&&m==g*0x4000u);
        assert(legacy.cpuMapRead(0xffff,m)&&m==g*0x4000u+0x3fffu);
        assert(legacy.ppuMapRead(0,m)&&m==((g+24u)&31u)*0x2000u);
        assert(legacy.ppuMapRead(0x1fff,m)&&m==((g+24u)&31u)*0x2000u+0x1fffu);
        assert(legacy.mirroringOverride()==mirror[g]);
        assert(!legacy.ppuMapWrite(0,m,0xff));
        assert(legacy.cpuMapWrite(0x8fff,m,0xff));
        assert(legacy.cpuMapRead(0x8000,m)&&m==g*0x4000u);
        std::vector<uint8_t> s; legacy.saveState(s); legacy.reset(true);
        const uint8_t*p=s.data();assert(legacy.loadState(p,p+s.size())&&p==s.data()+s.size());
        assert(legacy.cpuMapRead(0xc000,m)&&m==g*0x4000u);
        legacy.reset(false);
    }
    assert(legacy.cpuMapRead(0x8000,m)&&m==0);
    legacy.reset(false);legacy.reset(true);assert(legacy.cpuMapRead(0x8000,m)&&m==0);
    // Documented mapper 227 ROM banking and CHR-RAM write protect unaffected.
    assert(standard.cpuMapRead(0xc000,m)&&m==0);
    assert(standard.cpuMapWrite(0x8084,m,0));assert(standard.cpuMapRead(0x8000,m)&&m==0x4000);
    assert(standard.cpuMapRead(0xc000,m)&&m==0x4000);assert(!standard.ppuMapWrite(0,m,0x80));
    standard.reset(false);assert(standard.ppuMapWrite(0,m,0x80));
    assert(unprofiled.cpuMapRead(0xc000,m)&&m==0x4000);assert(unprofiled.ppuMapRead(0,m)&&m==0);
    std::vector<uint8_t> s;unprofiled.saveState(s);const uint8_t*p=s.data();assert(!legacy.loadState(p,p+s.size()));
    puts("PASS 32-slot mapper 227 legacy layout, reset and state round trips, generic board isolation");
}
