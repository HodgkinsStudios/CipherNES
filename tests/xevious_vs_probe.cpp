#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){if(argc!=4)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 const char* id=ciphernes_get_vs_cabinet_sha256(h);printf("cabinet=%s\n",id?id:"none");if(!id)return 4;
 int frames=atoi(argv[3]);int16_t audio[4096];for(int i=1;i<=frames;++i){int coin=(i>=181&&i<=185)||(i>=241&&i<=245)?1:0; unsigned b=(i>=301&&i<=305)||(i>=601&&i<=605)?CIPHERNES_BTN_START:((i>=451&&i<=455)||(i>=901&&i<=905)?CIPHERNES_BTN_A:((i>=361&&i<=365)||(i>=661&&i<=665)?CIPHERNES_BTN_SELECT:0));if(!ciphernes_set_vs_cabinet_inputs(h,0,coin,0)||!ciphernes_run_frame_with_input(h,b,((i>=331&&i<=335)||(i>=631&&i<=635)?CIPHERNES_BTN_START:((i>=451&&i<=455)||(i>=901&&i<=905)?CIPHERNES_BTN_A:((i>=391&&i<=395)||(i>=691&&i<=695)?CIPHERNES_BTN_SELECT:0)))))return 5;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(i==60||i==120||i==180||i==240||i==300||i==360||i==450||i==600||i==900||i==1200||i==frames){auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";auto*f=fopen(p.c_str(),"wb");if(!f)return 6;auto n=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int e=fclose(f);if(n!=256*240||e)return 7;}}
 ciphernes_destroy(h);return 0;}
