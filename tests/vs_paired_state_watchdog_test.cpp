#define main cp095_fixture_main
#include "vs_dual_machine_test.cpp"
#undef main
#include <cstring>
int main(){
    VsDualLink link;using Side=VsDualLink::Side;
    assert(VsDualLink::coinAddress(0x4020)&&VsDualLink::coinAddress(0x5fff)&&!VsDualLink::coinAddress(0x4017)&&!VsDualLink::coinAddress(0x6000));
    for(unsigned i=0;i<100;++i)assert(!link.clockWatchdog());
    link.controllerRead(Side::Primary,1);link.controllerRead(Side::Secondary,0);assert(link.watchdogElapsed()==100);
    link.controllerRead(Side::Secondary,1);assert(link.watchdogElapsed()==0);
    link.writeCoinLine(Side::Primary,1);assert(link.coinLine(Side::Primary)&&!link.coinLine(Side::Secondary));link.resetLines();assert(!link.coinLine(Side::Primary));
    fixture("primary.nes",false);fixture("secondary.nes",true);
    auto m=VsDualMachine::openLaboratoryPair("primary.nes","secondary.nes");assert(m);
    assert(m->savePairedState().empty());
    for(int i=0;i<4;++i)assert(m->runFrame());
    auto ram=m->persistentRam();ram[2047]=0xc4;m->restorePersistentRam(ram);
    auto state=m->savePairedState();assert(!state.empty());
    auto restored=m->restorePairedState(state);assert(restored);
    assert(restored->persistentRam()==m->persistentRam());
    assert(restored->motherboard().watchdogElapsed()==m->motherboard().watchdogElapsed());
    for(unsigned s=0;s<2;++s)assert(!std::memcmp(m->framebuffer(s),restored->framebuffer(s),256*240*4));
    auto corrupt=state;corrupt[100]^=1;assert(!m->restorePairedState(corrupt));corrupt=state;corrupt.pop_back();assert(!m->restorePairedState(corrupt));
    assert(m->savePairedState()==state);
    auto reversed=VsDualMachine::openLaboratoryPair("secondary.nes","primary.nes");assert(reversed&&!reversed->restorePairedState(state));
    for(int i=0;i<8;++i){assert(m->runFrame()&&restored->runFrame());for(unsigned s=0;s<2;++s){assert(m->cpu(s).PC==restored->cpu(s).PC);assert(m->bus(s).ram==restored->bus(s).ram);assert(!std::memcmp(m->framebuffer(s),restored->framebuffer(s),256*240*4));}}
    // These fixtures never read $4017 on the secondary side. Expect a
    // coordinated reset, preserving battery RAM and aligned PPU phases.
    for(int i=0;i<90&&!m->watchdogResetCount();++i)assert(m->runFrame());
    assert(m->watchdogResetCount()==1&&m->persistentRam()[2047]==0xc4);
    assert(m->bus(0).systemClockCounter==m->bus(1).systemClockCounter);
    std::remove("primary.nes");std::remove("secondary.nes");puts("PASS watchdog decode, timeout and reset, atomic paired state guards and deterministic replay");
}
