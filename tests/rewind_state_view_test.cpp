#include "ciphernes_core.h"
#include "rewind_state_view.h"
#include "rewind_history.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <vector>

// Original synthetic cartridge. No external game image required.
static std::vector<uint8_t> fixture(){
    std::vector<uint8_t> r(16+16384+8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=r[5]=1;
    const uint8_t program[]={0x78,0xd8,0xe8,0x4c,0x02,0x80};
    std::copy(std::begin(program),std::end(program),r.begin()+16);
    for(int i=0;i<3;++i){r[16+16378+i*2]=0;r[16+16379+i*2]=0x80;}
    return r;
}
int main(){
    using ciphernes_rewind_state::borrow;
    auto*h=ciphernes_create();assert(h&&!borrow(nullptr)&&!borrow(h));
    const auto rom=fixture();assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"rewind-state-view-synthetic.nes"));
    ciphernes_rewind::History history;
    std::array<int16_t,4096> samples{};
    std::vector<int16_t> audio;
    std::vector<std::vector<uint8_t>> expected;
    for(int lane=0;lane<2;++lane){
        history.clear();expected.clear();
        assert(ciphernes_set_extended_input_device(h,0,lane?CIPHERNES_INPUT_SNES_PAD:CIPHERNES_INPUT_NONE));
        for(int i=0;i<40;++i){
            if(lane)ciphernes_set_extended_pad(h,0,(i%2)?0x100:0);
            assert(ciphernes_run_frame_with_input(h,i%2?CIPHERNES_BTN_RIGHT:0,0));
            audio.clear();int n;while((n=ciphernes_take_audio_samples_i16(h,samples.data(),samples.size()))>0)audio.insert(audio.end(),samples.begin(),samples.begin()+n);
            // Public owned copy first, then internal synchronous view. Never
            // dereference the view after a second handle call.
            std::vector<uint8_t> owned(ciphernes_get_state_size(h));
            assert(ciphernes_save_state_transient(h,owned.data(),owned.size())==owned.size());
            const auto* image=ciphernes_get_framebuffer(h);const auto view=borrow(h);
            assert(view&&view.size==owned.size()&&!std::memcmp(view.data,owned.data(),view.size));
            assert(history.append(view.data,view.size,image,audio,i));expected.push_back(owned);
        }
        while(history.canStepBack()){
            std::vector<uint8_t> state;std::vector<int16_t> pcm;
            assert(history.stepBack(state,pcm));assert(state==expected[history.tasCursor()]);
            assert(ciphernes_load_state(h,state.data(),state.size()));
            const auto view=borrow(h);assert(view&&view.size==state.size()&&!memcmp(view.data,state.data(),view.size));
        }
        ciphernes_reset_soft(h);assert(borrow(h));
    }
    ciphernes_unload_rom(h);assert(!borrow(h));ciphernes_destroy(h);
    std::puts("PASS transient borrowed state exact public bytes, v32, reverse state ownership, reset and unload");
}
