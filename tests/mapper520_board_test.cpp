#include "../CipherNES_Core/Mappers/Mapper023.h"
#include <cassert>
#include <cstdio>
#include <vector>
static unsigned readBank(Mapper023& m,uint16_t address) {
    uint32_t off=0;assert(m.cpuMapRead(address,off));return off/0x2000;
}
static void wr(Mapper023& m,uint16_t a,uint8_t v) {
    uint32_t off=0;assert(m.cpuMapWrite(a,off,v));
}
int main() {
    Mapper023 m(32,0,520,2,0,true);
    assert(m.saveStateVersion()==3 && (m.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS));
    assert(readBank(m,0x8000)==0&&readBank(m,0xa000)==1&&readBank(m,0xc000)==30&&readBank(m,0xe000)==31);
    // VRC4e address A2/A3 selects nibble and CHR slot. Distinct slot
    // upper-bank bit must follow actual external PPU bus, not CHR0 only.
    wr(m,0xb000,0x0b);wr(m,0xb008,0x06);
    m.ppuAddressBus(0x0000);
    assert(readBank(m,0x8000)==32&&readBank(m,0xe000)==63);
    m.ppuAddressBus(0x0400);
    assert(readBank(m,0x8000)==0&&readBank(m,0xe000)==31);
    m.ppuAddressBus(0x2000);
    assert(readBank(m,0x8000)==32&&readBank(m,0xe000)==63);
    uint32_t mapped=0;
    assert(m.ppuMapRead(0x0400,mapped)&&mapped==6*1024);
    // Read-only debug or mapping query must not alter live PPU pin state.
    assert(readBank(m,0xe000)==63);
    assert(m.ppuMapRead(0x0000,mapped)&&mapped==3*1024);
    assert(m.ppuMapWrite(0x0001,mapped,42)&&mapped==3*1024+1);
    wr(m,0x8000,5);wr(m,0xa000,7);
    assert(readBank(m,0x8000)==37&&readBank(m,0xa000)==39);
    wr(m,0x9008,2);
    assert(readBank(m,0x8000)==62&&readBank(m,0xc000)==37);
    std::vector<uint8_t> state;m.saveState(state);
    Mapper023 n(32,0,520,2,0,true);const uint8_t*p=state.data();
    assert(n.loadState(p,state.data()+state.size())&&p==state.data()+state.size());
    assert(readBank(n,0x8000)==62&&readBank(n,0xc000)==37);
    n.ppuAddressBus(0x0400);assert(readBank(n,0x8000)==30);
    state.back()=8;p=state.data();assert(!n.loadState(p,state.data()+state.size()));
    m.reset();assert(readBank(m,0xe000)==31&&readBank(m,0x8000)==0);
    Mapper023 ordinary(32,0,23,2,0,true);assert(ordinary.saveStateVersion()==2&&!(ordinary.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS));
    wr(ordinary,0xb000,0x0b);ordinary.ppuAddressBus(0x0000);
    assert(readBank(ordinary,0xe000)==63&&readBank(ordinary,0x8000)==0);
    std::puts("PASS VRC4e 520 live PPU CHR pin outer bank, fixed/swapped PRG, banked CHR RAM, state/reset and ordinary VRC isolation");
}
