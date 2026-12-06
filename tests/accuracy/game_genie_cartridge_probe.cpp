// Optional user-owned commercial cartridge smoke test; no bundled firmware or game.
#include "ciphernes_core.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <vector>
#include <cstdio>
int main(int argc,char**argv){
    if(argc!=3)return 2;
    std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t> gg((std::istreambuf_iterator<char>(f)),{});
    auto* h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[2]));
    assert(ciphernes_begin_game_genie_boot(h,gg.data(),gg.size()));
    int16_t audio[4096];auto run=[&](int n,int key=0){while(n--){assert(ciphernes_run_frame_with_input(h,key,0));while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}};
    run(120);assert(ciphernes_game_genie_boot_stage(h)==1);run(5,CIPHERNES_BTN_START);run(60);assert(ciphernes_game_genie_boot_stage(h)==2&&!ciphernes_game_genie_boot_code_count(h));
    int at=60;for(int frame:{180,300,600,1000,1200}){run(frame-at);at=frame;char name[80];std::snprintf(name,sizeof(name),"post-gg-%d.raw",frame);auto* out=std::fopen(name,"wb");assert(out);assert(std::fwrite(ciphernes_get_framebuffer(h),4,256*240,out)==256*240);assert(!std::fclose(out));}
    ciphernes_destroy(h);std::puts("PASS firmware handoff and 1200 frames; visual milestone requires inspection");
}
