// Diagnostic only: sweep possible initial PAL divider residues in the test
// harness, never force phase from a cartridge hash. No save states are made
// because the production divider is derived from systemClockCounter.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cstdlib>
int main(int argc,char** argv){
    if(argc!=3)return 2;
    const int phase=std::atoi(argv[2]); if(phase<0||phase>15)return 2;
    auto*h=ciphernes_create();ciphernes_set_pal_timing(h,1);
    if(!ciphernes_load_rom(h,argv[1]))return 3;
    h->bus.cpuClockDivider=uint8_t(phase);
    int16_t audio[4096];
    for(int n=1;n<=96;++n){
        if(!ciphernes_run_frame(h))return 4;
        while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
        if(n<65)continue;
        const auto*p=ciphernes_get_framebuffer(h);int left[3];int i=0;
        for(int y:{119,121,123}){int x=77;while(x<106&&p[y*256+x]==0xff000000u)++x;left[i++]=x;}
        std::printf("%d\t%d\t%d\t%d\t%d\t%d\n",phase,n,left[0],left[1],left[2],left[0]<106&&left[2]<106&&left[1]>=left[0]&&left[1]<=left[2]);
    }
    ciphernes_destroy(h);
}
