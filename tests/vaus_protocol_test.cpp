#include "bus.h"
#include "cpu6502.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <fstream>
static unsigned readWord(Vaus& p) {unsigned v=0;for(unsigned i=0;i<8;i++){v=(v<<1)|!p.serial();p.advance();}return v;}
int main(){
    unsigned cases=0;
    for(bool pal:{false,true}) for(unsigned pos=0;pos<512;pos++){
        Vaus p;p.attach(true);p.position=pos;p.write(true,pal);p.write(false,pal);
        for(unsigned t=0;t<pos*Vaus::period(pal);t++)p.clock(pal);
        assert(!p.busy&&readWord(p)==pos/2);
        assert(p.serial()==!(pos&1));p.advance();assert(p.serial()==!(pos&1));++cases;
    }
    for(bool pal:{false,true}){
        Vaus p;p.attach(true);p.position=300;p.write(true,pal);p.write(false,pal);
        for(unsigned i=0;i<50;i++)p.clock(pal);
        const auto remaining=p.remaining;p.write(true,pal);p.write(false,pal);assert(p.remaining==remaining&&p.counter==0);
        for(unsigned i=0;i<remaining;i++)p.clock(pal);
        assert(readWord(p)==remaining/Vaus::period(pal)/2);
        p.position=200;p.write(true,pal);for(unsigned i=0;i<10;i++)p.clock(pal);p.write(false,pal);
        std::vector<uint8_t> state;p.save(state);const uint8_t* ptr=state.data();Vaus q;assert(q.load(ptr,ptr+state.size(),pal)&&ptr==state.data()+state.size());
        for(unsigned i=0;i<200*Vaus::period(pal);i++){p.clock(pal);q.clock(pal);assert(p.serial()==q.serial());}
        assert(readWord(p)==readWord(q));
        p.write(true,pal);for(unsigned i=0;i<200*Vaus::period(pal)+1;i++)p.clock(pal);assert(p.busy&&p.counter==0);p.write(false,pal);assert(!p.busy&&readWord(p)==0);
    }
    // Bus pin isolation, read-only peeks, ordinary and expansion devices.
    Bus b;b.vaus[0].attach(true);b.vaus[1].attach(true);b.vaus[2].attach(true);
    b.vaus[0].trigger=true;b.vaus[2].trigger=true;
    b.vaus[0].shift=0x80;b.vaus[0].bits=8;b.vaus[1].shift=0;b.vaus[1].bits=8;b.vaus[2].shift=0x80;b.vaus[2].bits=8;
    assert((b.cpuRead(0x4016,true)&0x1f)==0x0a);assert((b.cpuRead(0x4017,true)&0x1f)==0x10);
    assert(b.vaus[0].bits==8&&b.vaus[2].bits==8);
    b.vaus[0].attach(false);b.controllerStrobe=true;b.controller[0]=0x80;
    assert((b.cpuRead(0x4016,true)&0x1f)==3);
    // API input and incompatible expansion devices are explicitly rejected.
    auto h=ciphernes_create();assert(h);assert(ciphernes_set_vaus_connected(h,1,1));assert(!ciphernes_set_zapper_connected(h,1,1));
    assert(ciphernes_set_vaus_input(h,1,511,1));assert(!ciphernes_set_vaus_input(h,1,512,1));assert(!ciphernes_set_vaus_input(h,0,0,0));
    assert(ciphernes_set_vaus_connected(h,2,1));assert(!ciphernes_set_family_keyboard_connected(h,1));
    // Version 20 state restores device wiring and an active conversion. Version
    // 19 has no paddle tail and must remain accepted without phantom devices.
    std::vector<uint8_t> rom(16+16384+8192);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;rom[5]=1;
    rom[16+0x3ffc]=0;rom[16+0x3ffd]=0x80;std::ofstream f("vaus_state.nes",std::ios::binary);f.write((char*)rom.data(),rom.size());f.close();
    assert(ciphernes_load_rom(h,"vaus_state.nes"));
    assert(ciphernes_set_vaus_connected(h,1,1));
    assert(ciphernes_set_vaus_input(h,1,257,1));
    std::vector<uint8_t> apiState(ciphernes_get_state_size(h));
    const auto apiSize=ciphernes_save_state_transient(h,apiState.data(),apiState.size());
    assert(apiSize==apiState.size());
    assert(ciphernes_set_vaus_connected(h,1,0));
    assert(ciphernes_load_state(h,apiState.data(),apiSize));
    assert(ciphernes_set_vaus_input(h,1,385,0));
    apiState[4]=19;
    assert(ciphernes_load_state(h,apiState.data(),apiSize-39-16-1));
    assert(!ciphernes_set_vaus_input(h,1,385,0));
    // Use the Bus serializer for an actual mid-conversion round-trip with CPU.
    Bus sb;CPU6502 cpu;sb.cpu=&cpu;cpu.connect(&sb);sb.vaus[1].attach(true);sb.vaus[1].position=333;sb.cpuWrite(0x4016,1);sb.cpuWrite(0x4016,0);
    for(int i=0;i<250;i++)sb.clock();std::vector<uint8_t> st;sb.saveState(st);const uint8_t* ptr=st.data();assert(sb.loadState(ptr,ptr+st.size(),22)&&ptr==st.data()+st.size());assert(sb.vaus[1].busy&&sb.vaus[1].position==333);
    ptr=st.data();assert(sb.loadState(ptr,ptr+st.size()-39-16-1,19)&&ptr==st.data()+st.size()-39-16-1);assert(!sb.vaus[1].connected);
    ciphernes_destroy(h);std::remove("vaus_state.nes");
    std::printf("PASS Vaus %u region/position cases; conversion timing, busy strobes, held OUT0, Q0, pins, API and v19/v20 states\n",cases);
}
