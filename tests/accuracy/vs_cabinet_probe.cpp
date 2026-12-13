// Host-side Vs. UniSystem input diagnostic. No ROM manipulation.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){
 if(argc!=5)return 2;
 const int mode=std::atoi(argv[3]);const int frames=std::atoi(argv[4]);
 if(mode<0||mode>2||frames<1||frames>1800)return 2;
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 if(!ciphernes_set_vs_cabinet_inputs(h,0,0,0)){ciphernes_destroy(h);return 5;}
 int16_t audio[4096];
 for(int f=1;f<=frames;f++){
  // 3 NTSC frames (about 50 ms), one physical contact. Service is a
  // distinct longer pulse. Do not assert both coin bits for one coin.
  int coins=mode==1 && ((f>=181&&f<=183)||(f>=361&&f<=363)) ? 1:0;
  int service=mode==2 && ((f>=181&&f<=185)||(f>=361&&f<=365));
  if(!ciphernes_set_vs_cabinet_inputs(h,0,coins,service))return 5;
  uint8_t pad=(f>=210&&f<=214)||(f>=390&&f<=394)?0x30:0;
  if(!ciphernes_run_frame_with_input(h,pad,pad))return 4;
  while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  if(f==60||f==180||f==200||f==240||f==360||f==380||f==420||f==600||f==900||f==frames){
   auto path=std::string(argv[2])+"_"+std::to_string(f)+".raw";
   FILE* out=fopen(path.c_str(),"wb");if(!out)return 6;
   size_t n=fwrite(ciphernes_get_framebuffer(h),4,256*240,out);if(fclose(out)||n!=256*240)return 6;
  }
 }
 ciphernes_set_vs_cabinet_inputs(h,0,0,0);ciphernes_destroy(h);return 0;
}
