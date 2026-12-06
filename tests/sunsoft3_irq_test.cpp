// Sunsoft-3: /IRQ acknowledge decodes A15=1 and A11=0, independently
// of the eight mirrored bank/control registers. NESdev mapper 67, rev23676;
// https://forums.nesdev.org/viewtopic.php?p=247143 (hardware testing).
#include "Mappers/Mapper067.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void wr(Mapper067& m, uint16_t addr, uint8_t data=0) {
    uint32_t mapped=0; assert(m.cpuMapWrite(addr,mapped,data));
}
static void load(Mapper067& m, uint16_t count){
    wr(m,0xd800,0); wr(m,0xc800,uint8_t(count>>8)); wr(m,0xc800,uint8_t(count));
}
static void fire(Mapper067& m){
    m.reset(); load(m,0); wr(m,0xd800,0x10); assert(!m.irqState());
    m.cpuClock(); assert(m.irqState());
}
int main(){
    Mapper067 m(16,16); uint32_t offset=0; unsigned checks=0;
    // Exhaust all CPU addresses, including non-ROM space. A11 high is
    // the actual control-register space and must not acknowledge.
    for(unsigned a=0;a<65536;++a){
        fire(m); bool claimed=m.cpuMapWrite(uint16_t(a),offset,0);
        assert(claimed==(a>=0x8000));
        assert(m.irqState()==((a&0x8800)!=0x8000));
        ++checks;
    }
    m.reset(); load(m,2); wr(m,0xd800,0x10);
    m.cpuClock();assert(!m.irqState());wr(m,0xd800,0);
    for(unsigned i=0;i<20;++i)m.cpuClock();assert(!m.irqState());
    wr(m,0xd800,0x10);m.cpuClock();assert(!m.irqState());m.cpuClock();assert(m.irqState());
    wr(m,0x9000);assert(!m.irqState());
    // Counter paused automatically on underflow, even after acknowledgement.
    for(unsigned i=0;i<65536;++i)m.cpuClock();assert(!m.irqState());
    // Save/restore both the partial-write latch and pending IRQ.
    fire(m);wr(m,0xc800,0x12);std::vector<uint8_t> state;m.saveState(state);
    m.reset();const uint8_t* p=state.data();assert(m.loadState(p,state.data()+state.size())&&p==state.data()+state.size());
    assert(m.irqState());wr(m,0xc800,0x34);wr(m,0xa123);assert(!m.irqState());
    wr(m,0xd800,0x10);for(unsigned i=0;i<0x1234;++i){m.cpuClock();assert(!m.irqState());}m.cpuClock();assert(m.irqState());
    // Verify all four CHR slots, bank widths, and PRG mapping are untouched.
    for(unsigned i=0;i<4;++i){wr(m,uint16_t(0x8800+i*0x1000),uint8_t(0xc0+15+i));assert(m.ppuMapRead(uint16_t(i*0x800+0x7ff),offset)&&offset==(15+i)*0x800+0x7ff);}
    wr(m,0xf800,0xf5);assert(m.cpuMapRead(0x8000,offset)&&offset==5*0x4000);assert(m.cpuMapRead(0xffff,offset)&&offset==16*0x4000-1);
    for(unsigned i=0;i<4;++i){wr(m,0xe800,uint8_t(i));const uint8_t expected[]={1,0,3,4};assert(m.mirroringOverride()==expected[i]);}
    std::printf("PASS %u Sunsoft-3 IRQ address-decode cases, pause/underflow/latch, state and banks\n",checks);
}
