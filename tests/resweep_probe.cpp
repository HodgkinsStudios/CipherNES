#include "ciphernes_core.h"
#include <cstdio>
#include <cstdlib>
#include <string>
// Read-only test harness. Profile arguments never edit the ROM or core.
int main(int argc,char**argv){
 if(argc!=7)return 2;int frames=atoi(argv[3]),region=atoi(argv[4]),ram=atoi(argv[5]),irq=atoi(argv[6]);
 auto*h=ciphernes_create();if(!h)return 2;
 if(!ciphernes_set_timing_region(h,region)||!ciphernes_set_power_on_ram_profile(h,ram)){ciphernes_destroy(h);return 2;}
 if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
 if(irq>=0&&!ciphernes_set_mmc3_alternate_irq_revision(h,irq)){ciphernes_destroy(h);return 6;}
 printf("loaded region=%d ram=%d irq=%d\n",ciphernes_get_timing_region(h),ram,irq);
 int16_t audio[4096];for(int i=1;i<=frames;++i){unsigned b=0;if((i>=301&&i<=305)||(i>=901&&i<=905))b=CIPHERNES_BTN_START;if((i>=451&&i<=455)||(i>=601&&i<=605)||(i>=1201&&i<=1205))b=CIPHERNES_BTN_A;if(i>=1300&&i<=1450)b=CIPHERNES_BTN_RIGHT;
 if(!ciphernes_run_frame_with_input(h,b,0)){ciphernes_destroy(h);return 4;}while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
 if(i==60||i==120||i==180||i==300||i==360||i==450||i==600||i==900||i==1200||i==1800||i==frames){auto p=std::string(argv[2])+"_"+std::to_string(i)+".raw";auto*f=fopen(p.c_str(),"wb");if(!f)return 5;auto n=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int e=fclose(f);if(n!=256*240||e)return 5;}}
 ciphernes_destroy(h);return 0;
}
