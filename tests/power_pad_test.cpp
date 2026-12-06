#include "bus.h"
#include "cpu6502.h"
#include <algorithm>
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <vector>

static unsigned serialExpected(unsigned mask,unsigned i) {
    constexpr unsigned d3[]={2,1,5,9,6,10,11,7};
    constexpr unsigned d4[]={4,3,12,8};
    return (i>=8 || (mask&(1u<<(d3[i]-1)))?8:0)|(i>=4 || (mask&(1u<<(d4[i]-1)))?16:0);
}
static void tick(Bus& b) { for(int i=0;i<12;++i)b.clock(); }
int main(){
    unsigned serialCases=0,matrixCases=0;
    for(unsigned mask=0;mask<4096;++mask){
        PowerPad pad;pad.attach(true);pad.pressed=mask;pad.write(true);pad.pressed=0;
        for(unsigned i=0;i<12;++i){assert(pad.read(false)==serialExpected(mask,i));pad.advance();++serialCases;}
        FamilyTrainer trainer;trainer.attach(true);trainer.pressed=mask;
        for(unsigned rows=0;rows<8;++rows){trainer.write(rows);unsigned expected=0x1e;
            for(unsigned n=0;n<12;++n)if((mask&(1u<<n))&&!(rows&(4u>>(n/4))))expected&=~(16u>>(n%4));
            assert(trainer.read()==expected);++matrixCases;
        }
    }
    for(bool pal:{false,true}){
        Bus b;b.setPalTiming(pal);b.reset();b.powerPads[1].attach(true);b.powerPads[1].pressed=0x865;
        b.controller[0]=0x80;b.cpuWrite(0x4016,1);tick(b);
        assert((b.cpuRead(0x4016,true)&31)==1);
        for(int i=0;i<3;++i){assert((b.cpuRead(0x4017)&31)==serialExpected(0x865,0));tick(b);assert(b.powerPads[1].index==0);}
        // Changes while strobe is high are captured on the falling edge.
        b.powerPads[1].pressed=0x913;b.cpuWrite(0x4016,0);tick(b);
        b.powerPads[1].pressed=0;
        for(unsigned i=0;i<12;++i){b.cpuOpenBus=0xa0;assert(b.cpuRead(0x4017,true)==(0xa0|serialExpected(0x913,i)));assert(b.powerPads[1].index==(i<8?i:8));
            assert((b.cpuRead(0x4017)&31)==serialExpected(0x913,i));tick(b);
            if(i==2){std::vector<uint8_t>s;b.saveState(s);const uint8_t* p=s.data();b.powerPads[1].reset();assert(b.loadState(p,s.data()+s.size(),22)&&p==s.data()+s.size());assert(b.powerPads[1].index==3);}
        }
        b.powerPads[1].attach(false);b.powerPads[0].attach(true);b.powerPads[0].pressed=0xaaa;b.familyTrainer.attach(true);b.familyTrainer.pressed=1;
        b.cpuWrite(0x4016,3);b.controller[1]=0x80;assert((b.cpuRead(0x4017,true)&31)==15);assert((b.cpuRead(0x4016,true)&31)==serialExpected(0xaaa,0));
        b.cpuWrite(0x4016,7);assert((b.cpuRead(0x4017,true)&31)==31);
        b.reset();assert(b.powerPads[0].connected&&b.familyTrainer.connected&&b.powerPads[0].pressed==0&&b.familyTrainer.pressed==0);
    }
    // A real 6502 program strobes and polls through normal CPU bus cycles.
    for(bool pal:{false,true}) {
        Bus b;CPU6502 cpu;cpu.connect(&b);b.cpu=&cpu;b.setPalTiming(pal);b.reset();
        const uint8_t program[]={0xa9,1,0x8d,0x16,0x40,0xa9,0,0x8d,0x16,0x40,0xa2,0,
            0xad,0x17,0x40,0x29,0x18,0x9d,0x00,0x02,0xe8,0xe0,10,0xd0,0xf3,0x4c,25,0};
        std::copy(std::begin(program),std::end(program),b.ram.begin());cpu.PC=0;
        b.powerPads[1].attach(true);b.powerPads[1].pressed=0x5a3;
        for(int i=0;i<3000;++i)b.clock();
        for(unsigned i=0;i<10;++i)assert(b.ram[0x200+i]==serialExpected(0x5a3,i));
    }
    auto h=ciphernes_create();assert(h);
    std::vector<uint8_t> rom(16+16384+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=rom[5]=1;
    rom[16]=0x4c;rom[17]=0;rom[18]=0x80;rom[16+0x3ffc]=0;rom[16+0x3ffd]=0x80;
    assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"mat-fixture.nes"));
    assert(!ciphernes_set_power_pad_connected(h,3,1));assert(!ciphernes_set_power_pad_connected(h,0,2));
    assert(ciphernes_set_power_pad_connected(h,1,1));assert(!ciphernes_set_zapper_connected(h,1,1));assert(!ciphernes_set_vaus_connected(h,1,1));assert(!ciphernes_set_power_pad_connected(h,2,1));assert(!ciphernes_set_family_keyboard_connected(h,1));
    assert(!ciphernes_set_power_pad_input(h,1,4096));assert(ciphernes_set_power_pad_input(h,1,0xabc));
    std::vector<uint8_t> state(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,state.data(),state.size())==state.size());
    assert(ciphernes_set_power_pad_connected(h,1,0));assert(ciphernes_set_power_pad_connected(h,2,1));assert(!ciphernes_set_vaus_connected(h,2,1));assert(!ciphernes_set_zapper_connected(h,1,1));
    assert(ciphernes_load_state(h,state.data(),state.size()));assert(ciphernes_get_power_pad_connected(h,1));assert(!ciphernes_get_power_pad_connected(h,2));
    std::vector<uint8_t> restored(state.size());assert(ciphernes_save_state_transient(h,restored.data(),restored.size())==restored.size());assert(restored==state);
    state[4]=20;state.resize(state.size()-16-1);assert(ciphernes_load_state(h,state.data(),state.size()));assert(!ciphernes_get_power_pad_connected(h,1));
    assert(ciphernes_set_family_keyboard_connected(h,1));assert(!ciphernes_set_power_pad_connected(h,2,1));assert(!ciphernes_set_power_pad_connected(h,1,1));ciphernes_destroy(h);
    std::printf("PASS Power Pad %u serial cases, Family Trainer %u matrix cases, NTSC/PAL bus clocks, 6502 polling, peeks, state v20/v22, API and conflict checks\n",serialCases,matrixCases);
}
