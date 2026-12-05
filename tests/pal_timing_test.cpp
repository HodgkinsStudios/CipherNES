#include "ciphernes_core.h"
#include "bus.h"
#include "cpu6502.h"
#include "state_io.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
int main(){
  Bus b; CPU6502 c; c.connect(&b); b.cpu=&c; b.setPalTiming(true); b.reset();
  unsigned ticks=0;
  for (unsigned i=0;i<16*100;++i)b.clock();
  std::vector<uint8_t> apuState; b.apu.saveState(apuState); const uint8_t* cursor=apuState.data()+2+4*sizeof(double); uint64_t cpu=0; assert(ciphernes_state::read_u64(cursor,apuState.data()+apuState.size(),cpu)); assert(cpu==500);
  PPU2C02 p; p.setPalTiming(true); p.reset(); p.cpuWrite(1,0x18);
  for(int f=0;f<3;++f){ticks=0;p.frame_complete=false;while(!p.frame_complete){p.clock();++ticks;assert(ticks<=106392);}assert(ticks==106392);}
  // Headerless synthetic NROM: JMP $8000 and all three vectors to $8000.
  std::vector<uint8_t> rom(16+16384,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=0x1a;rom[4]=1;rom[16]=0x4c;rom[17]=0;rom[18]=0x80;for(unsigned i=0x3ffa;i<0x4000;i+=2){rom[16+i]=0;rom[17+i]=0x80;}
  auto*h=ciphernes_create();assert(!ciphernes_get_pal_timing(h));assert(ciphernes_set_pal_timing(h,1));assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"pal-timing.nes"));assert(!ciphernes_set_pal_timing(h,0));assert(std::abs(ciphernes_get_nominal_frame_rate(h)-50.00698)<0.01);
  unsigned samples=0;int16_t buf[4096];for(int f=0;f<5;++f){assert(ciphernes_run_frame(h)==106392);int n;while((n=ciphernes_take_audio_samples_i16(h,buf,4096))>0)samples+=n;}assert(samples>=4408&&samples<=4412);
  std::vector<uint8_t> state(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,state.data(),state.size())==state.size());assert(ciphernes_run_frame(h)==106392);std::vector<uint8_t> next(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,next.data(),next.size())==next.size());assert(ciphernes_load_state(h,state.data(),state.size()));assert(ciphernes_run_frame(h)==106392);std::vector<uint8_t> replay(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,replay.data(),replay.size())==replay.size());assert(next==replay);
  auto*n=ciphernes_create();assert(ciphernes_load_rom_image(n,rom.data(),rom.size(),"ntsc-timing.nes"));assert(!ciphernes_load_state(n,state.data(),state.size()));assert(ciphernes_run_frame(n)==89342);ciphernes_destroy(n);ciphernes_destroy(h);
  std::printf("PASS PAL 5:16 divider, 312 lines, no odd skip, audio %u samples/5 frames, save-state deterministic replay and region isolation\n",samples);
}
