// Headless startup evidence; a successful run is NOT a visual PASS verdict.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc, char** argv) {
    if (argc < 4) { std::fprintf(stderr,"usage: startup_probe ROM FRAMES OUTPUT_PREFIX [--pal] [--start-pulses] [--zero-ram] [--pattern-ram]\n"); return 2; }
    bool pal=false, pulses=false; int ram=CIPHERNES_RAM_POWER_AUTO;
    for(int a=4;a<argc;++a) { const std::string flag=argv[a]; if(flag=="--pal")pal=true;else if(flag=="--start-pulses")pulses=true;else if(flag=="--zero-ram" && ram==CIPHERNES_RAM_POWER_AUTO)ram=CIPHERNES_RAM_POWER_ZERO;else if(flag=="--pattern-ram" && ram==CIPHERNES_RAM_POWER_AUTO)ram=CIPHERNES_RAM_POWER_FAMICOM_PATTERN;else return 2; }
    const int frames = std::atoi(argv[2]); if (frames <= 0) return 2;
    auto* h = ciphernes_create(); if (!h) return 2;
    if (!ciphernes_set_power_on_ram_profile(h,ram)) { ciphernes_destroy(h); return 2; }
    if (pal && !ciphernes_set_pal_timing(h, 1)) { ciphernes_destroy(h); return 2; }
    if (!ciphernes_load_rom(h,argv[1])) { std::puts("LOAD_FAIL"); ciphernes_destroy(h); return 3; }
    int16_t audio[4096];
    for (int i=1;i<=frames;i++) {
        // Optional documented repeated input, with a capture immediately before
        // each pulse, and every 60 frames to avoid missing short title screens.
        const bool start=(i>=301&&i<=305)||(pulses&&i>180&&i%180>=1&&i%180<=5);
        if (!ciphernes_run_frame_with_input(h,start?CIPHERNES_BTN_START:0,0)) { ciphernes_destroy(h); return 4; }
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
