// Synthetic regression for the legacy reset-selected 32-game image layout.
#include "Mappers/MapperMulticart.h"
#include "Mappers/LegacyGxromProfiles.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
    MapperMulticart collection(32,32,233,0,true), standard(64,0,233);
    uint32_t m=0;
    constexpr uint8_t mirror[32]={0,0,1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,1,1,1,0,1,0,0,0,0,0,1,1,0};
    for(unsigned g=0;g<32;++g){
        assert(collection.cpuMapRead(0x8000,m)&&m==g*0x4000u);
        assert(collection.cpuMapRead(0xffff,m)&&m==g*0x4000u+0x3fff);
        assert(collection.ppuMapRead(0x1fff,m)&&m==((g+24u)&31u)*0x2000u+0x1fff);
        assert(collection.mirroringOverride()==mirror[g]);
        assert(!collection.ppuMapWrite(0,m,0xff));
        for(uint16_t a:{uint16_t(0x8000),uint16_t(0x8001),uint16_t(0xffff)})assert(collection.cpuMapWrite(a,m,0xff));
        assert(collection.cpuMapRead(0x8000,m)&&m==g*0x4000u);
        std::vector<uint8_t> s; collection.saveState(s);collection.reset(true);
        const uint8_t*p=s.data();assert(collection.loadState(p,p+s.size())&&p==s.data()+s.size());
        assert(collection.cpuMapRead(0xc000,m)&&m==g*0x4000u);
        collection.reset(false);
    }
    assert(collection.cpuMapRead(0x8000,m)&&m==0);
    collection.reset(false);collection.reset(true);assert(collection.cpuMapRead(0x8000,m)&&m==0);
    assert(standard.cpuMapRead(0xc000,m)&&m==0x4000);standard.reset(false);
    assert(standard.cpuMapRead(0x8000,m)&&m==0x80000);
    assert(standard.cpuMapWrite(0x8000,m,0x23));assert(standard.cpuMapRead(0xc000,m)&&m==0x8c000);
    std::vector<uint8_t> s;standard.saveState(s);const uint8_t*p=s.data();assert(!collection.loadState(p,p+s.size()));
    std::vector<uint8_t> arbitrary(163856);assert(!legacy_gxrom_profiles::usesConflictFree(arbitrary.data(),arbitrary.size()));
    puts("PASS 32 mirrored PRG slots, rotated CHR, CIRAM layout, ROM writes, soft/hard reset, state round trips and generic mapper 233 isolation");
}
