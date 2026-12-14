#include "ciphernes_core.h"
#include <cstdio>
#include <string>
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;int16_t audio[4096];for(int g=0;g<32;g++){if(g)ciphernes_reset_soft(h);for(int i=1;i<=180;i++){if(!ciphernes_run_frame_with_input(h,0,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(i==120||i==180){std::string p=std::string(argv[2])+"_"+std::to_string(g)+"_"+std::to_string(i)+".raw";FILE*f=fopen(p.c_str(),"wb");if(!f)return 5;fwrite(ciphernes_get_framebuffer(h),4,256*240,f);fclose(f);}}printf("%d OK\n",g);fflush(stdout);}ciphernes_destroy(h);}
