#include "ciphernes_core.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
using Frame=std::vector<uint32_t>;
static Frame frame(CIPHERNES_Handle* h,int n=180){
 int16_t audio[4096];for(int i=1;i<=n;i++){assert(ciphernes_run_frame_with_input(h,0,0));while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}
 auto*f=ciphernes_get_framebuffer(h);return Frame(f,f+256*240);
}
static std::vector<uint8_t> read(const char*p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static Frame load(const char*p,int profile){auto*h=ciphernes_create();assert(ciphernes_set_power_on_ram_profile(h,profile));assert(ciphernes_load_rom(h,p));auto f=frame(h);ciphernes_destroy(h);return f;}
// The state header has the version, region, legacy turbo flag, toast time,
// and length-prefixed toast text; Bus::saveState begins with 2048 CPU RAM bytes.
// A reset need not clear PPU VRAM, so compare the actual RAM, not fresh-boot pixels.
static void check_ram(CIPHERNES_Handle* h,int profile){
 auto n=ciphernes_get_state_size(h);std::vector<uint8_t> s(n);assert(ciphernes_save_state_transient(h,s.data(),n)==n);assert(n>=22+2048);
 uint32_t len=0;std::memcpy(&len,s.data()+18,4);size_t off=22u+len;assert(off+2048<=s.size());
 for(size_t i=0;i<2048;i++)assert(s[off+i]==(profile==0?0:(((i^(i>>3))&1u)?0xff:0)));
}
int main(int argc,char**argv){assert(argc==4);auto bytes=read(argv[1]);assert(bytes.size()==40976);auto zero=load(argv[1],0),pattern=load(argv[1],1),automatic=load(argv[1],-1);assert(automatic==zero&&pattern!=zero);puts("PASS exact file auto equals forced zero; forced pattern differs");
 assert(load(argv[2],-1)==zero);puts("PASS renamed identical file auto");
 auto*h=ciphernes_create();assert(ciphernes_load_rom_image(h,bytes.data(),bytes.size(),"memory.nes"));check_ram(h,0);assert(frame(h)==zero);ciphernes_reset_hard(h);check_ram(h,0);puts("PASS memory load and hard reset auto");
 assert(ciphernes_set_power_on_ram_profile(h,1));ciphernes_reset_hard(h);check_ram(h,1);assert(ciphernes_set_power_on_ram_profile(h,-1));ciphernes_reset_hard(h);check_ram(h,0);puts("PASS explicit manual override and return to auto");
 assert(ciphernes_load_rom(h,argv[3]));check_ram(h,1);assert(ciphernes_load_rom(h,argv[1]));check_ram(h,0);puts("PASS unrelated image uses default; reloading target restores auto");
 bytes.back()^=1;assert(ciphernes_load_rom_image(h,bytes.data(),bytes.size(),"mutated.nes"));check_ram(h,1);puts("PASS one-byte mutation does not auto select zero");ciphernes_destroy(h);return 0;}
