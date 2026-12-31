// Test-only fail-closed guard injection, not a guest hardware accuracy result.
#include "ciphernes_core.cpp"
#include <cassert>
#include <iostream>
int main(){
#ifndef CIPHERNES_LAB_NTSC_CLOCK
    std::cout<<"Measured clock feature not compiled\n";return 0;
#else
    auto*h=ciphernes_create();std::vector<uint8_t> rom(16+16384+8192,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=0x1a;rom[4]=1;rom[5]=1;rom[16]=0x4c;rom[17]=0;rom[18]=0x80;
    for(int i=0;i<3;++i){rom[16+16384-6+i*2]=0;rom[16+16384-5+i*2]=0x80;}
    assert(ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"clock-guard-fixture.nes"));ciphernes_set_audio_enabled(h,0);
    assert(ciphernes_run_frame(h)>0&&!ciphernes_ntsc_clock_fault(h));const auto dot=h->bus.systemClockCounter;const auto pc=h->cpu.PC;
    // Only inject the host scheduler fault flag to exercise failure handling.
    // No CPU/PPU/guest memory result is altered or used as a timing test.
    h->bus.laboratoryClockFault=true;
    assert(ciphernes_ntsc_clock_fault(h)&&!ciphernes_run_frame(h)&&!ciphernes_run_frame_with_input(h,0,0));
    assert(h->bus.systemClockCounter==dot&&h->cpu.PC==pc&&ciphernes_active_ntsc_clock_alignment(h)==1);
    ciphernes_reset_soft(h);ciphernes_reset_hard(h);assert(ciphernes_ntsc_clock_fault(h)&&h->bus.systemClockCounter==dot);
    ciphernes_unload_rom(h);assert(!ciphernes_active_ntsc_clock_alignment(h));
    assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"clock-guard-fixture.nes")&&!ciphernes_ntsc_clock_fault(h)&&ciphernes_run_frame(h)>0);
    ciphernes_destroy(h);std::cout<<"Measured fault guard: no elapsed master dots or PC advancement, no fallback; actual cold reload resumes\n";
#endif
}
