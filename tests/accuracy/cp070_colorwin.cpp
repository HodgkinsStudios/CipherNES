// Read-only output-code observations, independent of host RGB palette.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <array>
#include <cstdlib>
int main(int argc,char**argv){if(argc!=2)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;ciphernes_enable_composite_video(h,1);int16_t audio[4096];
 puts("frame,y,dominant_code,count,distinct_codes");
 for(int f=1;f<=120;f++){if(!ciphernes_run_frame_with_input(h,0,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(f!=60&&f!=90&&f!=120)continue;auto&c=h->bus.ppu.getCompositeCodes();for(int y=0;y<240;y++){std::array<int,1024> count{};for(int x=16;x<240;x++)++count[c[y*256+x]&511];int top=0,distinct=0;for(int i=0;i<1024;i++){if(count[i]>count[top])top=i;distinct+=count[i]>0;}printf("%d,%d,%02X,%d,%d\n",f,y,top,count[top],distinct);}}
 ciphernes_destroy(h);}
