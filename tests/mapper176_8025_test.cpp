#include "Mappers/Mapper8025.h"
#include "cartridge.h"
#include <array>
#include <cassert>
#include <fstream>
#include <vector>

static void wr(Mapper8025& m,uint16_t a,uint8_t d){uint32_t o=~0u;assert(m.cpuMapWrite(a,o,d));}
static uint32_t prg(Mapper8025& m,uint16_t a){uint32_t o=~0u;assert(m.cpuMapRead(a,o));return o>>13;}
static uint32_t chr(Mapper8025& m,uint16_t a){uint32_t o=~0u;assert(m.ppuMapRead(a,o));return o>>10;}
int main(){
    Mapper8025 board(128,256,1,8192,0);
    assert(prg(board,0x8000)==0&&prg(board,0xa000)==1&&prg(board,0xc000)==254&&prg(board,0xe000)==255);
    wr(board,0x8000,6);wr(board,0x8001,0xab);assert(prg(board,0x8000)==0xab);
    wr(board,0x9fff,3);assert(prg(board,0x8000)==0xab);
    wr(board,0x8000,0x46);assert(prg(board,0x8000)==254&&prg(board,0xc000)==0xab);
    uint32_t map;assert(!board.cpuMapWrite(0x5000,map,2));
    wr(board,0x5011,0x60);wr(board,0x5010,1);assert(prg(board,0xc000)==0xcb&&prg(board,0x8000)==0xde);
    wr(board,0x5010,3);assert(prg(board,0x8000)==0xc0&&prg(board,0xa000)==0xc1&&prg(board,0xc000)==0xc0);
    wr(board,0x5011,0x61);wr(board,0x5010,4);assert(prg(board,0x8000)==0xc0&&prg(board,0xe000)==0xc3);
    wr(board,0x5010,5);wr(board,0x8002,4);assert(prg(board,0x8000)==0xc8&&prg(board,0xe000)==0xcf);
    wr(board,0x5010,0);wr(board,0x5013,2);wr(board,0x8000,8);wr(board,0x8001,55);assert(prg(board,0xc000)==55);
    wr(board,0x8000,0x48);assert(prg(board,0x8000)==55);wr(board,0x8000,0);wr(board,0x8001,0x65);
    wr(board,0x8000,10);wr(board,0x8001,0x23);assert(chr(board,0)==0x65&&chr(board,0x400)==0x23);
    wr(board,0x8000,0x8a);assert(chr(board,0x1000)==0x65&&chr(board,0x1400)==0x23);
    wr(board,0x5013,0);wr(board,0x5012,0x80);wr(board,0x5010,0x40);wr(board,0x8002,3);
    assert(chr(board,0)==0x418&&chr(board,0x1c00)==0x41f);
    wr(board,0x5010,0x50);assert(chr(board,0)==0x408);
    wr(board,0x5010,0x60);assert(chr(board,0)==0x400);
    // RAM gating + protection.
    assert(!board.cpuMapRead(0x6000,map));wr(board,0xa001,0x80);
    assert(board.cpuMapRead(0x7000,map)&&map==(Mapper::PRG_RAM_FLAG|0x1000));
    wr(board,0xa001,0xc0);assert(board.cpuMapWrite(0x7000,map,1)&&map==0);
    wr(board,0xa000,1);assert(board.mirroringOverride()==0);
    Mapper8025 fs(1024,64,2,32768,8192);
    wr(fs,0xa001,0xa1);assert(fs.cpuMapWrite(0x5010,map,5)&&map==(Mapper::PRG_RAM_FLAG|0x5010));
    wr(fs,0xa001,0xe2);assert(fs.cpuMapRead(0x7010,map)&&map==(Mapper::PRG_RAM_FLAG|0x5010));
    wr(fs,0xa000,3);assert(fs.mirroringOverride()==4);
    wr(fs,0xa001,0xe6);assert(fs.ppuMapWrite(0,map,0x61)&&(map&Mapper::CHR_RAM_FLAG));
    wr(fs,0x5010,0x8b); // PRG A22/A21 on the enhanced board
    wr(fs,0x5011,0);assert(prg(fs,0x8000)==0x300);
    // Verify IRQ on ordinary physical pattern-table A12 timing through the
    // existing MMC3 core, not scanline software counters.
    wr(board,0xc000,1);wr(board,0xc001,0);wr(board,0xe001,0);
    for(int i=0;i<16;++i)board.ppuAddressBus(0);
    board.ppuAddressBus(0x1000);
    for(int i=0;i<16;++i)board.ppuAddressBus(0);
    for(int i=0;i<8;++i)board.ppuAddressBus(0x1000);
    assert(board.irqState());wr(board,0xe000,0);assert(!board.irqState());
    std::vector<uint8_t> state;board.saveState(state);board.reset();
    const uint8_t* p=state.data();assert(board.loadState(p,p+state.size())&&p==state.data()+state.size());
    assert(chr(board,0)==0x400);
    // Cartridge header hands explicit subtype and geometry to board.
    assert(Mapper8025::geometry(128,256,1,8192,0));
    assert(!Mapper8025::geometry(128,256,7,8192,0));
    assert(!Mapper8025::geometry(3,256,1,8192,0));
    assert(Mapper8025::geometry(1024,0,2,32768,262144));
}
