#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){
 if(argc!=3)return 2; auto*h=ciphernes_create(); if(!ciphernes_load_rom(h,argv[1]))return 3;
 ciphernes_enable_composite_video(h,1); int16_t audio[4096];
 for(int f=1;f<=320;++f){
  if(!ciphernes_run_frame_with_input(h,f>=120&&f<125?16:0,0))return 4;
  while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  if(f==119||f==126||f==150||f==180||f==210||f==240||f==270||f==300||f==301||f==302){
   for(int mode=0;mode<2;++mode){auto* pixels=mode?ciphernes_get_composite_framebuffer(h):ciphernes_get_framebuffer(h);
    auto path=std::string(argv[2])+"/"+std::to_string(f)+(mode?"_composite.raw":"_rgb.raw");FILE* out=fopen(path.c_str(),"wb");if(!out)return 5;fwrite(pixels,4,256*240,out);fclose(out);}
  }
 }
 ciphernes_destroy(h);
}
