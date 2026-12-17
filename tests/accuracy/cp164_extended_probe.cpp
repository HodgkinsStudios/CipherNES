#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
static unsigned input(int f) {
 if (f<1200) return 0;
 unsigned ph=f%900;
 if(ph>=100&&ph<108)return CIPHERNES_BTN_START;
 if(ph>=250&&ph<258)return CIPHERNES_BTN_A;
 if(ph>=390&&ph<410)return CIPHERNES_BTN_RIGHT;
 if(ph>=450&&ph<458)return CIPHERNES_BTN_A;
 if(ph>=550&&ph<558)return CIPHERNES_BTN_START;
 if(ph>=640&&ph<660)return CIPHERNES_BTN_DOWN;
 if(ph>=720&&ph<728)return CIPHERNES_BTN_A;
 if(ph>=800&&ph<808)return CIPHERNES_BTN_B;
 return 0;
}
int main(int argc,char**argv) {
 if(argc!=4)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 int n=atoi(argv[3]);int16_t audio[4096];uint64_t total=0,nz=0;
 for(int f=1;f<=n;++f){if(!ciphernes_run_frame_with_input(h,input(f),0))return 4;int k;while((k=ciphernes_take_audio_samples_i16(h,audio,4096))>0){total+=k;for(int j=0;j<k;++j)nz+=audio[j]!=0;}
 if(f==60||f%300==0||f==n){auto name=std::string(argv[2])+"_"+std::to_string(f)+".raw";auto*fp=fopen(name.c_str(),"wb");if(!fp)return 5;fwrite(ciphernes_get_framebuffer(h),4,256*240,fp);fclose(fp);}}
 printf("frames %d samples %llu nonzero %llu\n",n,(unsigned long long)total,(unsigned long long)nz);ciphernes_destroy(h);return 0;
}
