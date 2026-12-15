#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
static unsigned input(int i){if((i>=120&&i<=128)||(i>=240&&i<=248)||(i>=360&&i<=368))return CIPHERNES_BTN_START;unsigned v=(i>=720&&i<=728)?CIPHERNES_BTN_START:0;if(i>=400&&i<=1000){v|=CIPHERNES_BTN_RIGHT;if(i%80<30)v|=CIPHERNES_BTN_A;if(i%110<40)v|=CIPHERNES_BTN_B;}return v;}
int main(int argc,char** argv){if(argc!=4&&argc!=5)return 2;auto*h=ciphernes_create();if(argc==5){if(std::string(argv[4])!="--zero-ram"||!ciphernes_set_power_on_ram_profile(h,CIPHERNES_RAM_POWER_ZERO))return 8;}if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}int n=atoi(argv[3]);int16_t audio[4096];for(int i=1;i<=n;++i){if(!ciphernes_run_frame_with_input(h,input(i),0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(i==60||i==119||i==180||i==300||i==420||i==600||i==900||i==n){auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";FILE*f=fopen(p.c_str(),"wb");if(!f)return 5;fwrite(ciphernes_get_framebuffer(h),4,256*240,f);fclose(f);}}ciphernes_destroy(h);return 0;}
