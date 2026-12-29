#include "Mappers/Mapper004.h"
#include <cassert>
#include <vector>
int main(){
 Mapper004 strict(1,0),legacy(1,0,8192,false,false,8192,false,false,true);
 assert((strict.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS)&&!(strict.capabilities()&MAPPER_CAP_SCANLINE));
 assert((legacy.capabilities()&MAPPER_CAP_SCANLINE)&&!(legacy.capabilities()&MAPPER_CAP_PPU_ADDRESS_BUS));
 uint32_t a=0;auto init=[&](Mapper004& m){assert(m.cpuMapWrite(0xe000,a,1)&&m.cpuMapWrite(0xc000,a,120)&&m.cpuMapWrite(0xc001,a,120)&&m.cpuMapWrite(0xe000,a,1)&&m.cpuMapWrite(0xe001,a,1));};init(strict);init(legacy);
 // The old tutorial keeps PPU pattern addresses low. Strict silicon cannot
 // infer scanline location from this bus, no spurious IRQ on scanline hook.
 for(unsigned n=0;n<119;++n){strict.scanline();legacy.scanline();for(unsigned i=0;i<341;++i)strict.ppuAddressBus(0);assert(!strict.irqState()&&!legacy.irqState());}
 std::vector<uint8_t> state;legacy.saveState(state);legacy.scanline();strict.scanline();assert(legacy.irqState()&&!strict.irqState());assert(legacy.cpuMapWrite(0xe000,a,1)&&!legacy.irqState());
 const uint8_t* p=state.data();assert(legacy.loadState(p,p+state.size()));legacy.scanline();assert(legacy.irqState());
 // Strict real A12 can clock the counter independently; old configured mode
 // never counts A12 even when invoked, and state marker is handled by SDK.
 legacy.reset();init(legacy);for(unsigned n=0;n<130;++n){for(unsigned i=0;i<12;++i){legacy.ppuAddressBus(0);strict.ppuAddressBus(0);}legacy.ppuAddressBus(0x1000);strict.ppuAddressBus(0x1000);}assert(!legacy.irqState()&&strict.irqState());
}
