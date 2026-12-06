#include "bus.h"
#include "ciphernes_core.h"
#include "../CipherNES_Ubuntu/zapper_viewport.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <fstream>
static void at(Bus& b,int x,int y) {
    unsigned limit=100000;
    while ((b.ppu.currentCycle()!=x+1+PPU2C02::VideoOutputDelay || b.ppu.currentScanline()!=y) && limit--) b.clock();
    assert(limit>0);
}
int main() {
    Bus b; b.reset();
    b.controller[0]=0x80; b.cpuWrite(0x4016,1);
    assert((b.cpuRead(0x4016,true)&0x19)==1);
    b.zappers[1].attach(true); b.zappers[1].input(100,50,true);
    b.cpuOpenBus=0xE0;
    assert(b.cpuRead(0x4017,true)==0xF8);
    assert((b.cpuRead(0x4016,true)&0x19)==1);
    b.ppu.ppuWrite(0x3F00,0x30); // white backdrop, actual PPU beam
    at(b,95,46); assert((b.cpuRead(0x4017,true)&8)==8);
    b.clock(); assert((b.cpuRead(0x4017,true)&8)==8);
    b.clock(); assert((b.cpuRead(0x4017,true)&0x18)==0x10);
    b.zappers[0].attach(true); b.zappers[0].input(210,100,false);
    assert((b.cpuRead(0x4016,true)&0x19)==8);
    at(b,105,54); assert((b.cpuRead(0x4017,true)&8)==0);
    at(b,120,81); assert((b.cpuRead(0x4017,true)&8)==8);
    at(b,211,100); assert((b.cpuRead(0x4016,true)&8)==0);
    b.zappers[0].input(-1,-1,true); assert((b.cpuRead(0x4016,true)&0x19)==0x18);
    b.zappers[1].input(100,50,false); b.ppu.ppuWrite(0x3F00,0x0f);
    at(b,105,55); assert((b.cpuRead(0x4017,true)&0x18)==8);
    b.zappers[1].attach(false); b.cpuWrite(0x4016,1); b.controller[1]=0x80;
    assert((b.cpuRead(0x4017,true)&0x19)==1);
    for(bool stretch:{false,true}) for(int top:{0,38}) {
        auto v=nesViewport(1280,820,top,top?30:0,stretch); int x,y;
        assert(nesAim(v,v.x,v.y,x,y)&&x==0&&y==0);
        assert(nesAim(v,v.x+v.w-1,v.y+v.h-1,x,y)&&x==255&&y==239);
        assert(!nesAim(v,v.x-1,v.y,x,y)&&x==-1&&y==-1);
        assert(!nesAim(v,v.x+v.w,v.y,x,y));
    }
    // Public API and v16/v17/v18 save-state compatibility using synthetic NROM.
    std::vector<uint8_t> rom(16+16384+8192,0); rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;rom[5]=1;
    auto h=ciphernes_create(); assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"ZapperFixture.nes"));
    assert(!ciphernes_set_zapper_connected(h,2,1)); assert(!ciphernes_set_zapper_input(h,0,0,0,1));
    assert(ciphernes_set_zapper_connected(h,0,1)); assert(ciphernes_set_zapper_connected(h,1,1));
    assert(ciphernes_set_zapper_input(h,0,12,34,1)); assert(ciphernes_set_zapper_input(h,1,55,66,0));
    std::vector<uint8_t> state(ciphernes_get_state_size(h)); auto n=ciphernes_save_state_transient(h,state.data(),state.size()); assert(n==state.size());
    assert(ciphernes_set_zapper_connected(h,0,0)); assert(ciphernes_load_state(h,state.data(),n)); assert(ciphernes_set_zapper_input(h,0,0,0,1));
    state.erase(state.begin()+8); state[4]=17; assert(ciphernes_load_state(h,state.data(),n-4-39-16-1)); assert(ciphernes_set_zapper_input(h,0,0,0,1));
    state[4]=16; assert(ciphernes_load_state(h,state.data(),n-40-39-16-1)); assert(!ciphernes_set_zapper_input(h,0,0,0,1)); ciphernes_destroy(h);
    std::puts("PASS Zapper both ports, live PPU beam, light decay, darkness, offscreen, trigger, pad, viewport, API/state v16/v17/v18");
}
