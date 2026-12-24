#include "Mappers/MapperCommonBoards.h"
#include <cassert>
#include <cstdint>
#include <vector>

int main(){
    MapperCommonBoards board(8, 16, 57);
    for (uint16_t cpu : {uint16_t(0x8000),uint16_t(0xa000),uint16_t(0xc000),uint16_t(0xe000),uint16_t(0xfffc),uint16_t(0xfffd)}) {
        uint32_t mapped=0;
        assert(board.cpuMapRead(cpu,mapped) && mapped==(cpu&0x3fffu));
    }
    uint32_t m=0; assert(board.ppuMapRead(0x0100,m) && m==0x0100);
    assert(board.cpuMapWrite(0x8800,m,0x70));
    assert(board.cpuMapRead(0x8000,m) && m==0x8000);
    assert(board.cpuMapRead(0xc000,m) && m==0xc000);
    std::vector<uint8_t> state; board.saveState(state);
    board.reset();
    assert(board.cpuMapRead(0xfffc,m) && m==0x3ffc);
    const auto* input=state.data();
    assert(board.loadState(input,state.data()+state.size()));
    assert(input==state.data()+state.size());
    assert(board.cpuMapRead(0x8000,m) && m==0x8000);
    assert(board.cpuMapRead(0xc000,m) && m==0xc000);
    MapperCommonBoards neighboringBoard(4,4,203);
    assert(neighboringBoard.cpuMapRead(0xfffc,m) && m==0x3ffc);
}
