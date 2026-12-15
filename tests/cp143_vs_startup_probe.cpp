// Bounded cabinet startup and gameplay observation; original ROM bytes remain untouched.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char** argv){
 if(argc!=3)return 2;
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 if(!ciphernes_set_vs_cabinet_inputs(h,0,0,0)){ciphernes_destroy(h);return 5;}
 int16_t audio[4096];
 for(int f=1;f<=900;++f){
  const int coin=(f>=181&&f<=183)?1:0;
  unsigned pad=(f>=210&&f<=214)?(CIPHERNES_BTN_START|CIPHERNES_BTN_SELECT):0;
  if(f>=390&&f<=850){pad|=CIPHERNES_BTN_RIGHT|CIPHERNES_BTN_B;if(f%80<35)pad|=CIPHERNES_BTN_A;}
  if(!ciphernes_set_vs_cabinet_inputs(h,0,coin,0)||!ciphernes_run_frame_with_input(h,pad,pad))return 4;
  while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  if(f==60||f==180||f==200||f==240||f==360||f==420||f==480||f==600||f==720||f==900){
   const auto path=std::string(argv[2])+"_"+std::to_string(f)+".raw";
   FILE*out=fopen(path.c_str(),"wb");if(!out)return 6;
   const size_t n=fwrite(ciphernes_get_framebuffer(h),4,256*240,out);const int e=fclose(out);if(n!=256*240||e)return 6;
  }
 }
 ciphernes_destroy(h);return 0;
}
