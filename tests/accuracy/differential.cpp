// Emit deterministic comparison bytes only to stdout; hash externally.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
int main(int argc,char**argv){
 if(argc<3)return 2; auto*h=ciphernes_create(); if(!h)return 3;
 if(argc>3 && !ciphernes_set_timing_region(h,atoi(argv[3])))return 7;
 if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 4;}
 ciphernes_enable_composite_video(h,1); int frames=atoi(argv[2]);
 for(int f=1;f<=frames;++f){
   auto ticks=ciphernes_run_frame_with_input(h,(f%60==30)?16:0,0); if(!ticks)return 5;
   fwrite(&ticks,sizeof ticks,1,stdout);
   int16_t audio[4096];int n;while((n=ciphernes_take_audio_samples_i16(h,audio,4096))>0)fwrite(audio,sizeof(int16_t),n,stdout);
   if(f==1||f==frames||f%30==0){
     fwrite(ciphernes_get_framebuffer(h),4,256*240,stdout);
     const auto* composite=ciphernes_get_composite_framebuffer(h);fwrite(composite,4,256*240,stdout);
     // Repeated getter must also be bit-exact with the uncached reference.
     fwrite(ciphernes_get_composite_framebuffer(h),4,256*240,stdout);
     std::vector<uint8_t> st(ciphernes_get_state_size(h));uint32_t sz=0;if(!st.empty()){sz=ciphernes_save_state_transient(h,st.data(),st.size());if(!sz)return 6;}fwrite(&sz,sizeof sz,1,stdout);if(sz)fwrite(st.data(),1,sz,stdout);
   }
 }
 ciphernes_destroy(h);return 0;
}
