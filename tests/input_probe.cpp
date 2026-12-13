#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;int16_t audio[4096];for(int i=1;i<=1800;++i){unsigned b=0;if(i>=301&&i<=305)b=CIPHERNES_BTN_START; if(i>=601&&i<=605)b=CIPHERNES_BTN_A; if(i>=901&&i<=905)b=CIPHERNES_BTN_START; if(i>=1201&&i<=1205)b=CIPHERNES_BTN_A; if(i>=1300&&i<=1450)b=CIPHERNES_BTN_RIGHT;if(i>=1500&&i<=1510)b=CIPHERNES_BTN_A;if(!ciphernes_run_frame_with_input(h,b,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(i%60==0){auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";auto*f=fopen(p.c_str(),"wb");if(!f)return 5;auto n=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int e=fclose(f);if(n!=256*240||e)return 5;}}ciphernes_destroy(h);return 0;}
