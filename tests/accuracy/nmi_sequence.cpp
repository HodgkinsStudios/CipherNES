#include "ciphernes_core.cpp"
#include <cstdio>
int main(int argc,char**argv){auto*h=ciphernes_create();if(!ciphernes_load_rom(h,argv[1]))return 1;int16_t audio[4096];for(int n=1;n<=392;n++){if(!ciphernes_run_frame_with_input(h,0,0))return 2;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(n>360){const auto*p=ciphernes_get_framebuffer(h);printf("%d",n);for(int y:{119,121,123}){int x=77;while(x<106&&p[y*256+x]==0xff000000u)x++;printf(" %d",x);}puts("");}}ciphernes_destroy(h);}
