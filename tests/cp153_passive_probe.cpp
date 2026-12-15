// Passive startup evidence: no controller input and no verdict automation.
#include "ciphernes_core.h"
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <string>
int main(int argc,char**argv){
 if(argc!=3)return 2;
 auto*h=ciphernes_create();if(!h)return 2;
 if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
 int region=ciphernes_get_timing_region(h);double fps=ciphernes_get_nominal_frame_rate(h);int n=int(std::ceil(30*fps));
 int16_t audio[4096];uint64_t samples=0,nonzero=0;
 for(int i=1;i<=n;++i){if(!ciphernes_run_frame_with_input(h,0,0)){ciphernes_destroy(h);return 4;}int k;while((k=ciphernes_take_audio_samples_i16(h,audio,4096))>0){samples+=k;for(int j=0;j<k;++j)nonzero+=audio[j]!=0;}
 if(i==60||i%120==0||i==n){std::string p=std::string(argv[2])+"_"+std::to_string(i)+".raw";FILE*f=fopen(p.c_str(),"wb");if(!f){ciphernes_destroy(h);return 5;}auto count=fwrite(ciphernes_get_framebuffer(h),4,256*240,f);int rc=fclose(f);if(count!=256*240||rc){ciphernes_destroy(h);return 5;}}}
 printf("%d %.12f %d %llu %llu\n",region,fps,n,(unsigned long long)samples,(unsigned long long)nonzero);ciphernes_destroy(h);return 0;
}
