// The exact optional boot operation cannot suppress a later guest-configured
// interrupt or affect an unlisted image. No external ROM is needed.
#include "compatibility_profiles.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
static void clocks(Bus& b,int n) { for(int i=0;i<n;++i){b.apu.clockFrameIrqPulse();b.apu.clock();} }
int main(){
 using namespace ciphernes_compat;
 unsigned profiles=0;
 for(const auto& e:entries)if(usesLegacyInitialFrameIrqInhibit(e.id)){++profiles;assert(e.id==KzScreenSaverFrameIrq||e.id==KzSierpinskiFrameIrq||e.id==GoldmomoTest1FrameIrq||e.id==HBlankDiagnosticFrameIrq);}
 assert(profiles==4&&!usesLegacyInitialFrameIrqInhibit(None)&&!usesLegacyInitialFrameIrqInhibit(KnibbsColourBarsMonochrome));
 Bus b;b.reset(true);clocks(b,70000);assert(b.apu.irq&&(b.apu.cpuRead(0x4015,true)&0x40));
 b.reset(true);b.cpuWrite(0x4017,0x40);clocks(b,70000);assert(!b.apu.irq&&!(b.apu.cpuRead(0x4015,true)&0x40));
 b.cpuWrite(0x4017,0);clocks(b,70000);assert(b.apu.irq&&(b.apu.cpuRead(0x4015,true)&0x40));
 b.reset(true);clocks(b,70000);assert(b.apu.irq);
 std::puts("PASS exact four-profile selector; strict IRQ, initial inhibit, guest re-enable, power reset");
}
