// Read-only original-ROM probe. No proprietary fixtures included.
// argv: ROM, output prefix, digital microphone input enabled (0/1).
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char** argv){
    if(argc!=4)return 2;
    auto*h=ciphernes_create();if(!h)return 2;
    if(!ciphernes_load_rom(h,argv[1])||!ciphernes_has_karaoke_input(h)){ciphernes_destroy(h);return 3;}
    const bool enabled=atoi(argv[3])!=0;
    int16_t samples[4096];
    for(unsigned i=1;i<=600;++i){
        unsigned buttons=0;if(enabled&&i>=181&&i<186)buttons=1;
        if(enabled&&i>=361&&i<366)buttons=2;
        if(!ciphernes_set_karaoke_input(h,buttons,enabled&&i>=480&&(i&1u)))return 4;
        if(!ciphernes_run_frame_with_input(h,0,0))return 4;
        while(ciphernes_take_audio_samples_i16(h,samples,4096)>0){}
        if(i==180||i==240||i==360||i==420||i==600){
            auto path=std::string(argv[2])+"_"+std::to_string(i)+".raw";
            auto*f=std::fopen(path.c_str(),"wb");if(!f)return 5;
            auto n=std::fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int err=std::fclose(f);if(n!=256*240||err)return 5;
        }
    }
    ciphernes_destroy(h);return 0;
}
