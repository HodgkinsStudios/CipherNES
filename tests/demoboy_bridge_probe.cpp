// Differential test of a single-step integration ABI. No snapshot is loaded
// or exposed: the upstream diagnostic copy is compared in memory after
// removing only the live ROM pointer from two separately allocated cores.
#include "../vendor/MiloGB/include/milogb.h"
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
extern "C" uint32_t ciphernes_milogb_step_observed(MiloGB*);
extern "C" unsigned ciphernes_milogb_take_vblank(MiloGB*);
using Instance=std::unique_ptr<MiloGB,decltype(&milogb_destroy)>;
int main(int argc,char** argv){
    if(argc<2||ciphernes_milogb_step_observed(nullptr)!=0)return 2;
    for(int r=1;r<argc;++r){
        std::ifstream file(argv[r],std::ios::binary);
        std::vector<uint8_t> rom((std::istreambuf_iterator<char>(file)),{});
        Instance a(milogb_create(),milogb_destroy),b(milogb_create(),milogb_destroy);
        if(!a||!b||rom.empty()||milogb_load_rom(a.get(),rom.data(),rom.size())||
           milogb_load_rom(b.get(),rom.data(),rom.size()))return 3;
        std::vector<uint8_t> x(milogb_get_state_size()),y(x.size());
        std::array<int16_t,2048> pcmA{},pcmB{};unsigned frameEvents=0;
        for(unsigned i=0;i<262144;++i){
            if(i%4096==0){
                auto input=uint8_t((i/4096)&1?0xfe:0xff);
                milogb_set_joypad(a.get(),input);milogb_set_joypad(b.get(),input);
            }
            const auto old=milogb_get_total_cycles(a.get());auto n=milogb_step(a.get());
            const auto now=milogb_get_total_cycles(a.get());
            MiloGBCpuState s{};milogb_get_cpu_state(a.get(),&s);
            const auto ready=ciphernes_milogb_take_vblank(a.get())!=0;
            const auto observed=ciphernes_milogb_step_observed(b.get());
            if(!n||now<=old||now-old>256||!observed||
               (observed&0xffffu)!=now-old||((observed>>16)&255u)!=s.ly||
               bool(observed&0x01000000u)!=ready||
               milogb_get_total_cycles(b.get())!=now)return 4;
            frameEvents+=ready;
            if(i%1024==1023){
                auto na=milogb_get_audio_samples(a.get(),pcmA.data(),pcmA.size());
                auto nb=milogb_get_audio_samples(b.get(),pcmB.data(),pcmB.size());
                if(na!=nb||!std::equal(pcmA.begin(),pcmA.begin()+na,pcmB.begin()))return 5;
                if(milogb_save_state(a.get(),x.data(),x.size())||
                   milogb_save_state(b.get(),y.data(),y.size())||x.size()<0x40)return 6;
                // GB_ROM_PTR in the pinned upstream private layout. Never
                // restore these bytes or use this as a portable state schema.
                std::fill_n(x.begin()+0x38,8,0);std::fill_n(y.begin()+0x38,8,0);
                if(x!=y)return 7;
            }
        }
        std::cout<<"Observed-step ABI: 262144 exact instructions, 256 state/PCM checks, "
                 <<frameEvents<<" VBlank events: "<<argv[r]<<"\n";
    }
}
