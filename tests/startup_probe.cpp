// Headless startup evidence; a successful run is NOT a visual PASS verdict.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc, char** argv) {
    if (argc != 4) { std::fprintf(stderr,"usage: startup_probe ROM FRAMES OUTPUT_PREFIX\n"); return 2; }
    const int frames = std::atoi(argv[2]); if (frames <= 0) return 2;
    auto* h = ciphernes_create(); if (!h) return 2;
    if (!ciphernes_load_rom(h,argv[1])) { std::puts("LOAD_FAIL"); ciphernes_destroy(h); return 3; }
    int16_t audio[4096];
    for (int i=1;i<=frames;i++) {
        if (!ciphernes_run_frame_with_input(h,i>=301&&i<=305?CIPHERNES_BTN_START:0,0)) { ciphernes_destroy(h); return 4; }
        while (ciphernes_take_audio_samples_i16(h,audio,4096)>0) {}
        if (i==60||i==180||i==300||i==360||i==600||i==1200||i==4800||i==5400||i==frames) {
            const auto path=std::string(argv[3])+"_"+std::to_string(i)+".raw";
            auto* f=std::fopen(path.c_str(),"wb"); if(!f){ciphernes_destroy(h);return 5;}
            const auto n=std::fwrite(ciphernes_get_framebuffer(h),4,256*240,f);
            const int closeResult=std::fclose(f);
            if(n!=256*240||closeResult!=0){ciphernes_destroy(h);return 5;}
        }
    }
    ciphernes_destroy(h); std::puts("RAN"); return 0;
}
