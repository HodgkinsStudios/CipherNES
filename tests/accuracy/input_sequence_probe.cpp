// External-ROM functional probe: inputs only through the public core API.
// Frame snapshots are observations, not automatic hardware PASS verdicts.
#include "ciphernes_core.h"
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
int main(int argc,char** argv) {
    if (argc < 2 || argc > 4) {std::cerr << "usage: input_sequence_probe ROM [pal|dendy|ntsc] [auto|zero|pattern]\n";return 2;}
    auto* h=ciphernes_create(); if(!h)return 2;
    if(argc>=3){std::string region=argv[2]; if(region!="pal" && region!="dendy" && region!="ntsc"){ciphernes_destroy(h);return 2;} ciphernes_set_timing_region(h,region=="dendy"?2:region=="pal"?1:0);}
    if(argc==4){std::string profile=argv[3];if(profile!="auto" && profile!="zero" && profile!="pattern"){ciphernes_destroy(h);return 2;}if(!ciphernes_set_power_on_ram_profile(h,profile=="zero"?CIPHERNES_RAM_POWER_ZERO:profile=="pattern"?CIPHERNES_RAM_POWER_FAMICOM_PATTERN:CIPHERNES_RAM_POWER_AUTO)){ciphernes_destroy(h);return 2;}}
    if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
    uint64_t frame=0;int16_t audio[4096];std::string line;int rc=0;
    while(std::getline(std::cin,line)) {
        std::istringstream s(line);std::string op;s>>op;
        if(op.empty() || op[0]=='#')continue;
        int n=0,p=0,v=0,b=0;
        if(op=="frames") {
            if(!(s>>n>>v>>b)||n<1||n>10000||v<0||v>255||b<0||b>255){rc=2;break;}
            for(int i=0;i<n;++i){if(!ciphernes_run_frame_with_input(h,v,b)){rc=4;break;}while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}++frame;}
        } else if(op=="pad") {
            if(!(s>>p>>v)||v<0||v>4095||!ciphernes_set_power_pad_input(h,p,v)){rc=5;break;}
        } else if(op=="attach_pad") {
            if(!(s>>p)||!ciphernes_set_power_pad_connected(h,p,1)){rc=5;break;}
        } else if(op=="snap") {
            std::string path;if(!(s>>path)){rc=2;break;}
            FILE* f=std::fopen(path.c_str(),"wb");if(!f){rc=6;break;}
            size_t count=std::fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int close=std::fclose(f);
            if(count!=256*240||close){rc=6;break;}
            std::cout<<"frame "<<frame<<" "<<path<<'\n';
        } else {rc=2;break;}
        if(rc)break;
    }
    ciphernes_destroy(h);return rc;
}
