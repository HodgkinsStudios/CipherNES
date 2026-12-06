// Read-only observation of a cartridge's CPU, OAM, audio and completed frames.
// This is a diagnostic harness, not production emulation or an automatic ROM verdict.
#include "ciphernes_core.cpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <set>
int main(int argc,char**argv){
    if(argc!=3)return 2; int frames=std::atoi(argv[2]);if(frames<1||frames>10000)return 2;
    auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
    int16_t audio[4096];uint64_t nonzero=0;std::puts("frame,PC,active_oam,unique_xy,frame_unique_colors,frame_changed_pixels,audio_nonzero");
    std::array<uint32_t,256*240> prior{};
    for(int f=1;f<=frames;++f){
        if(!ciphernes_run_frame_with_input(h,0,0))return 4;
        int n;while((n=ciphernes_take_audio_samples_i16(h,audio,4096))>0)for(int i=0;i<n;++i)nonzero+=audio[i]!=0;
        const auto& oam=h->bus.ppu.oam;unsigned active=0;std::set<unsigned> xy;for(unsigned i=0;i<256;i+=4){if(oam[i]<240){++active;xy.insert(unsigned(oam[i])*256u+oam[i+3]);}}
        const uint32_t* cur=ciphernes_get_framebuffer(h);unsigned changed=0;for(unsigned i=0;i<prior.size();++i){changed+=prior[i]!=cur[i];prior[i]=cur[i];}
        if(f==60||f==120||f==300||f==600||f>=frames-31){std::set<uint32_t> colors(cur,cur+prior.size());std::printf("%d,%04x,%u,%zu,%zu,%u,%llu\n",f,h->cpu.PC,active,xy.size(),colors.size(),changed,(unsigned long long)nonzero);}
    }
    ciphernes_destroy(h);
}
