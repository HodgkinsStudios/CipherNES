#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){if(argc!=4)return 2;int frames=atoi(argv[3]);auto*h=ciphernes_create();if(!h)return 2;if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}int16_t audio[4096];for(int i=1;i<=frames;++i){unsigned b=0;if((i>=120&&i<=128)||(i>=240&&i<=248)||(i>=360&&i<=368)||(i>=720&&i<=728))b=CIPHERNES_BTN_START;if(i>=400&&i<=1000){b|=CIPHERNES_BTN_RIGHT;if(i%80<30)b|=CIPHERNES_BTN_A;if(i%110<40)b|=CIPHERNES_BTN_B;}if(!ciphernes_run_frame_with_input(h,b,0)){ciphernes_destroy(h);return 4;}while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){} if(i==60||i==119||i==180||i==300||i==420||i==600||i==900||i==frames){auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";auto*f=fopen(p.c_str(),"wb");if(!f)return 5;auto n=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int e=fclose(f);if(n!=256*240||e)return 5;}}ciphernes_destroy(h);return 0;}
