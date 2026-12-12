// External original audio-demo functional verification; no runtime modifications.
// LINUS.ASM documents blank video, NMI playback and START advancing song.
#include "ciphernes_core.cpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdint>
int main(int argc,char**argv){
    if(argc!=2)return 2;
    auto*h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[1]));
    int16_t audio[4096]; unsigned frames=0;
    auto peek=[&](uint16_t a){return unsigned(h->bus.cpuRead(a,true));};
    auto run=[&](unsigned n,uint8_t input){
        uint64_t total=0,nonzero=0,changes=0;int lo=32767,hi=-32768,prev=0;
        for(unsigned f=0;f<n;f++){
            assert(ciphernes_run_frame_with_input(h,input,0)); ++frames;
            int got;while((got=ciphernes_take_audio_samples_i16(h,audio,4096))>0){
                for(int i=0;i<got;i++){int s=audio[i];nonzero+=s!=0;changes+=s!=prev;prev=s;lo=std::min(lo,s);hi=std::max(hi,s);}
                total+=got;
            }
        }
        std::printf("frames=%u song=%u enabled=%u samples=%llu nonzero=%llu changes=%llu range=%d:%d\n",frames,peek(0x101),peek(0x100),(unsigned long long)total,(unsigned long long)nonzero,(unsigned long long)changes,lo,hi);
        return nonzero>10000&&changes>100&&lo<0&&hi>0;
    };
    assert(run(300,0)); unsigned initial=peek(0x101);assert(initial==1&&peek(0x100)==1);
    run(2,CIPHERNES_BTN_START);assert(peek(0x101)==initial+1);
    assert(run(300,0)); assert(peek(0x101)==initial+1);
    run(2,CIPHERNES_BTN_START);assert(peek(0x101)==initial+2);
    assert(run(300,0)); assert(peek(0x101)==initial+2);
    ciphernes_destroy(h);std::puts("PASS: original music demo plays audio and advances song on START twice");
}
