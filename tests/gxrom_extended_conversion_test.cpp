// ROM-free coverage: standard GNROM and partially redirected JF conversion.
#include "Mappers/Mapper066.h"
#include "Mappers/LegacyGxromProfiles.h"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
    Mapper066 retail(8,16), compatible(8,16,false,true);
    uint32_t mapped=0;
    assert(retail.capabilities() & MAPPER_CAP_BUS_CONFLICT);
    assert(!(compatible.capabilities() & MAPPER_CAP_BUS_CONFLICT));
    assert(!retail.cpuMapWrite(0x6000,mapped,0x2e));
    assert(retail.cpuMapWrite(0x8000,mapped,0x2e));
    assert(retail.cpuMapRead(0x8123,mapped) && mapped==0x10123);
    assert(retail.ppuMapRead(0x1234,mapped) && mapped==0x5234);
    assert(!compatible.cpuMapWrite(0x5fff,mapped,0x2e));
    assert(compatible.cpuMapWrite(0x6000,mapped,0x2e));
    assert(compatible.cpuMapRead(0x8123,mapped) && mapped==0x10123);
    assert(compatible.ppuMapRead(0x1234,mapped) && mapped==0x1d234);
    assert(compatible.cpuMapWrite(0x8000,mapped,0x3b));
    assert(compatible.cpuMapRead(0xffff,mapped) && mapped==0x1ffff);
    assert(compatible.ppuMapRead(0x1fff,mapped) && mapped==0x17fff);
    std::vector<uint8_t> state; compatible.saveState(state);
    assert(state.size()==2);
    compatible.reset();
    assert(compatible.cpuMapRead(0x8000,mapped) && mapped==0);
    assert(compatible.ppuMapRead(0,mapped) && mapped==0);
    const uint8_t* p=state.data();
    assert(compatible.loadState(p,p+state.size()));
    assert(compatible.ppuMapRead(0x1fff,mapped) && mapped==0x17fff);
    assert(compatible.cpuMapRead(0xffff,mapped) && mapped==0x1ffff);
    assert(!legacy_gxrom_profiles::usesExtendedChr(nullptr,262160));
    std::vector<uint8_t> unrelated(262160);
    assert(!legacy_gxrom_profiles::usesExtendedChr(unrelated.data(),unrelated.size()));
    std::puts("PASS standard and archival latch ranges, CHR bits, reset, state and exact-profile rejection");
}
