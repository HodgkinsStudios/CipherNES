#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
static unsigned input(int f) {
 if(f>=100 && f<108)return CIPHERNES_BTN_START;
 if(f>=180 && f<188)return CIPHERNES_BTN_A;
 if(f>=250 && f<258)return CIPHERNES_BTN_START;
 if(f>=340 && f<348)return CIPHERNES_BTN_A;
 if(f>=420 && f<428)return CIPHERNES_BTN_START;
 if(f>=550 && f<558)return CIPHERNES_BTN_SELECT;
 if(f>=620 && f<628)return CIPHERNES_BTN_START;
 if(f>=750 && f<758)return CIPHERNES_BTN_A;
 if(f>=900 && f<=1800) {unsigned b=CIPHERNES_BTN_RIGHT;if(f%80<35)b|=CIPHERNES_BTN_A;if(f%110<40)b|=CIPHERNES_BTN_B;return b;}
 return 0;
}
int main(int argc,char**argv) {
 if(argc!=4)return 2;auto*h=ciphernes_create();if(!ciphernes_load_rom(h,argv[1]))return 3;
 bool vs=ciphernes_set_vs_cabinet_inputs(h,0,0,0);
 int n=atoi(argv[3]);int16_t audio[4096];uint64_t samples=0,nz=0;
 for(int f=1;f<=n;++f) {
  if(vs) ciphernes_set_vs_cabinet_inputs(h,0,((f>=90&&f<=92)||(f>=240&&f<=242)||(f>=610&&f<=612))?1:0,0);
  if(!ciphernes_run_frame_with_input(h,input(f),vs?input(f):0))return 4;
  int k;while((k=ciphernes_take_audio_samples_i16(h,audio,4096))>0){samples+=k;for(int j=0;j<k;j++)nz+=audio[j]!=0;}
  if(f==60||f==99||f==150||f==225||f==300||f==450||f==600||f==780||f==900||f==1200||f==1500||f==n) {
   auto name=std::string(argv[2])+"_"+std::to_string(f)+".raw";FILE*file=fopen(name.c_str(),"wb");if(!file)return 5;fwrite(ciphernes_get_framebuffer(h),4,256*240,file);fclose(file);
  }
 }
 std::printf("VS %d frames %d samples %llu nonzero %llu\n",vs,n,(unsigned long long)samples,(unsigned long long)nz);ciphernes_destroy(h);
}
