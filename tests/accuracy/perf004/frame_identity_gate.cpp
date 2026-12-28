// Per-frame exact identity, not sampled-frame CRC. No output audio or ROMs.
#include "ciphernes_core.h"
#include "image_identity.h"
#include <array>
#include <vector>
#include <cstdio>
#include <cstdlib>
int main(int argc,char**argv){
 if(argc!=6)return 2;
 const int frames=atoi(argv[2]),region=atoi(argv[3]),periph=atoi(argv[4]),composite=atoi(argv[5]);
 auto*h=ciphernes_create();
 if(!h||!ciphernes_set_timing_region(h,region)||!ciphernes_load_rom(h,argv[1]))return 3;
 if(periph&&(!ciphernes_set_extended_input_device(h,0,periph)||!ciphernes_set_extended_input_device(h,1,periph)))return 4;
 if(composite)ciphernes_enable_composite_video(h,1);
 std::array<int16_t,4096>a{};std::vector<int16_t> pcm;std::vector<uint8_t> state;
 for(int i=1;i<=frames;++i){
   const unsigned input=i>=301&&i<=305?CIPHERNES_BTN_START:i>=60&&i<=64?CIPHERNES_BTN_A:(i/90)%2?CIPHERNES_BTN_RIGHT:0;
   if(periph){ciphernes_set_extended_pad(h,0,(i/30)&1?0x100:0);ciphernes_set_extended_pad(h,1,(i/15)&1?0x200:0);}
   const auto clocks=ciphernes_run_frame_with_input(h,input,0);if(!clocks)return 5;
   pcm.clear();int n;while((n=ciphernes_take_audio_samples_i16(h,a.data(),a.size()))>0)pcm.insert(pcm.end(),a.begin(),a.begin()+n);
   auto*f=composite?ciphernes_get_composite_framebuffer(h):ciphernes_get_framebuffer(h);if(!f)return 6;
   state.resize(ciphernes_get_state_size(h));if(!state.size()||ciphernes_save_state_transient(h,state.data(),state.size())!=state.size())return 7;
   printf("%d\t%llu\t%zu\t%s\t%s\t%s\n",i,(unsigned long long)clocks,pcm.size(),
    ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(f),256*240*4).c_str(),
    ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm.data()),pcm.size()*2).c_str(),
    ciphernes_image::sha256(state.data(),state.size()).c_str());
 }
 ciphernes_destroy(h);
}
