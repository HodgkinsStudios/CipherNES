#include "ciphernes_core.h"
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
int main(int argc,char**argv){auto*h=ciphernes_create();if(argc<3||!h||!ciphernes_load_rom(h,argv[1]))return 2;auto* out=std::fopen(argv[2],"wb");if(!out)return 4;int16_t a[4096];unsigned long long total=0,nonzero=0;int lo=32767,hi=-32768;for(int f=0;f<1800;f++){if(!ciphernes_run_frame_with_input(h,0,0))return 3;int n;while((n=ciphernes_take_audio_samples_i16(h,a,4096))>0){if(std::fwrite(a,sizeof(int16_t),n,out)!=(size_t)n)return 5;for(int i=0;i<n;++i){lo=std::min(lo,(int)a[i]);hi=std::max(hi,(int)a[i]);nonzero+=a[i]!=0;}total+=n;}if((f+1)%300==0){printf("frames=%d total=%llu nonzero=%llu min=%d max=%d\n",f+1,total,nonzero,lo,hi);fflush(stdout);}}std::fclose(out);ciphernes_destroy(h);return 0;}
