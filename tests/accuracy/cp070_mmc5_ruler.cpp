// Diagnostic-only, author-described MMC5 trick-tile ruler shift.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>
int main(int argc,char**argv){
 if(argc!=3&&argc!=4)return 2;int n=atoi(argv[2]);auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;int16_t audio[4096];
 puts("frame,ruler_top,top_attr_pixels,left_arrow_pixels,right_arrow_pixels");
 for(int f=1;f<=n;f++){
  unsigned btn=argc==4 && f>=atoi(argv[3]) && f<atoi(argv[3])+256 ? CIPHERNES_BTN_RIGHT : 0; if(!ciphernes_run_frame_with_input(h,btn,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  auto*p=ciphernes_get_framebuffer(h);int ruler=-1,top=0,left=0,right=0;
  for(int y=0;y<240;y++){int count=0;for(int x=16;x<240;x++)count+=p[y*256+x]==0xffccdca0u; if(y<16)top+=count;if(y>80&&ruler<0&&count>180)ruler=y;}
  for(int y=16;y<100;y++)for(int x=0;x<16;x++){left+=p[y*256+x]==0xffccdca0u;right+=p[y*256+255-x]==0xffccdca0u;}
  printf("%d,%d,%d,%d,%d\n",f,ruler,top,left,right);
 }
 ciphernes_destroy(h);
}
