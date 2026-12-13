// Region gating and music-disk observations; raw frames are private scratch.
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdint>
int main(int argc,char**argv){
 if(argc!=3&&argc!=4)return 2;
 bool pal=std::strcmp(argv[2],"pal")==0;
 if(!pal&&std::strcmp(argv[2],"ntsc")!=0)return 2;
 bool start=argc==3||std::strcmp(argv[3],"neutral")!=0;
 auto*h=ciphernes_create();assert(h);ciphernes_set_timing_region(h,pal?1:0);assert(ciphernes_load_rom(h,argv[1]));
 uint64_t samples=0,nonzero=0;int16_t audio[4096];
 puts("frame,samples,nonzero");
 for(int f=1;f<=3000;++f){uint8_t buttons=start&&f>=2401&&f<=2405?CIPHERNES_BTN_START:0;assert(ciphernes_run_frame_with_input(h,buttons,0));int n;while((n=ciphernes_take_audio_samples_i16(h,audio,4096))>0){samples+=n;for(int i=0;i<n;++i)nonzero+=audio[i]!=0;}
 if(f==60||f==300||f==900||f==1200||f==1800||f==2400||f==2700||f==3000){printf("%d,%llu,%llu\n",f,(unsigned long long)samples,(unsigned long long)nonzero);char name[32];snprintf(name,sizeof(name),"%d.raw",f);FILE* fp=fopen(name,"wb");assert(fp);assert(fwrite(ciphernes_get_framebuffer(h),4,256*240,fp)==256*240);assert(fclose(fp)==0);samples=nonzero=0;}}
 ciphernes_destroy(h);
}
