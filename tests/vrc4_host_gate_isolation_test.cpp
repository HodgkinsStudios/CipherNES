#include "Mappers/Mapper023.h"
#include <cassert>
#include <cstdio>
int main(){
 uint32_t a=0;Mapper023 board(16,16,23,2,8192,true);
 assert(!board.cpuMapRead(0x6000,a));board.cpuMapWrite(0x9008,a,1);assert(board.cpuMapRead(0x6123,a)&&a==(Mapper::PRG_RAM_FLAG|0x123u));
 board.cpuMapWrite(0x9008,a,0);assert(!board.cpuMapRead(0x6000,a));
 board.selectLegacyHostGate(true);assert(board.cpuMapRead(0x6123,a)&&a==(Mapper::PRG_RAM_FLAG|0x123u));
 board.cpuMapWrite(0x9008,a,0);assert(board.cpuMapWrite(0x6123,a,0x5a)&&a==(Mapper::PRG_RAM_FLAG|0x123u));
 std::vector<uint8_t> state;board.saveState(state);board.selectLegacyHostGate(false);const uint8_t*p=state.data();assert(board.loadState(p,p+state.size())&&!board.cpuMapRead(0x6000,a));
 board.selectLegacyHostGate(true);board.reset();assert(board.cpuMapRead(0x6000,a));board.selectLegacyHostGate(false);assert(!board.cpuMapRead(0x6000,a));
 for(unsigned m:{21u,25u,520u}){Mapper023 x(16,16,m,2,8192,true);x.selectLegacyHostGate(true);assert(!x.cpuMapRead(0x6000,a));}
 Mapper023 other(16,16,23,1,8192,true);other.selectLegacyHostGate(true);assert(!other.cpuMapRead(0x6000,a));
 Mapper023 otherRam(16,16,23,2,2048,true);otherRam.selectLegacyHostGate(true);assert(!otherRam.cpuMapRead(0x6000,a));
 std::puts("VRC4 strict register gate and isolated exact launcher board option preserve mapper state and unrelated variants");
}
