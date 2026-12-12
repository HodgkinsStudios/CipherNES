// Headless startup evidence; a successful run is NOT a visual PASS verdict.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc, char** argv) {
    if (argc < 4) { std::fprintf(stderr,"usage: startup_probe ROM FRAMES OUTPUT_PREFIX [--pal] [--start-pulses]\n"); return 2; }
    bool pal=false, pulses=false;
    for(int a=4;a<argc;++a) { const std::string flag=argv[a]; if(flag=="--pal")pal=true;else if(flag=="--start-pulses")pulses=true;else return 2; }
    const int frames = std::atoi(argv[2]); if (frames <= 0) return 2;
    auto* h = ciphernes_create(); if (!h) return 2;
    if (pal && !ciphernes_set_pal_timing(h, 1)) { ciphernes_destroy(h); return 2; }
    if (!ciphernes_load_rom(h,argv[1])) { std::puts("LOAD_FAIL"); ciphernes_destroy(h); return 3; }
    int16_t audio[4096];
    for (int i=1;i<=frames;i++) {
        // Optional documented repeated input, with a capture immediately before
        // each pulse, and every 60 frames to avoid missing short title screens.
        const bool start=(i>=1801&&i<=1805)||(i>=2701&&i<=2705);
        const bool a=(i>=1201&&i<=1205)||(i>=2101&&i<=2105)||(i>=3001&&i<=3005);
        const bool b=(i>=1501&&i<=1505)||(i>=2401&&i<=2405)||(i>=3301&&i<=3305);
        if (!ciphernes_run_frame_with_input(h,(start?CIPHERNES_BTN_START:0)|(a?CIPHERNES_BTN_A:0)|(b?CIPHERNES_BTN_B:0),0)) { ciphernes_destroy(h); return 4; }
        while (ciphernes_take_audio_samples_i16(h,audio,4096)>0) {}
        if ((pulses&&i%60==0)||i==60||i==180||i==300||i==360||i==600||i==1200||i==4800||i==5400||i==frames) {
            const auto path=std::string(argv[3])+"_"+std::to_string(i)+".raw";
            auto* f=std::fopen(path.c_str(),"wb"); if(!f){ciphernes_destroy(h);return 5;}
            const auto n=std::fwrite(ciphernes_get_framebuffer(h),4,256*240,f);
            const int closeResult=std::fclose(f);
            if(n!=256*240||closeResult!=0){ciphernes_destroy(h);return 5;}
        }
    }
    ciphernes_destroy(h); std::puts("RAN"); return 0;
}
