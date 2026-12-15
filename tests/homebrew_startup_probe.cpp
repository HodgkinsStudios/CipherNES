#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
// Deterministic startup comparison: idle, input, or input with zero RAM.
// No ROM modifications; run from a clean working directory.
int main(int argc,char**argv){
 if(argc!=4)return 2;
 const std::string mode=argv[3];
 if(mode!="idle"&&mode!="input"&&mode!="zero")return 2;
 auto*h=ciphernes_create();if(!h)return 2;
 if(mode=="zero"&&!ciphernes_set_power_on_ram_profile(h,CIPHERNES_RAM_POWER_ZERO)){ciphernes_destroy(h);return 2;}
 if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
 int16_t audio[4096];
 for(int i=1;i<=360;++i){
  unsigned b=0;
  if(mode!="idle"&&i>60){
   if(i<=120)b=CIPHERNES_BTN_RIGHT;
   else if(i<=180)b=CIPHERNES_BTN_DOWN;
   else if(i<=240)b=CIPHERNES_BTN_LEFT;
   else if(i<=300)b=CIPHERNES_BTN_UP;
   else b=CIPHERNES_BTN_A|CIPHERNES_BTN_B;
   if(i==121||i==181)b|=CIPHERNES_BTN_START;
  }
  if(!ciphernes_run_frame_with_input(h,b,0)){ciphernes_destroy(h);return 4;}
  while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  if(i%60==0){const auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";auto*f=fopen(p.c_str(),"wb");if(!f){ciphernes_destroy(h);return 5;}auto n=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int e=fclose(f);if(n!=256*240||e){ciphernes_destroy(h);return 5;}}
 }
 ciphernes_destroy(h);return 0;
}
