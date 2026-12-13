// Compare against the CP070 core with identical ROM bytes and flags.
#include "ciphernes_core.h"
#include <chrono>
#include <cstdio>
#include <cstdint>
int main(int argc,char**argv){
 if(argc!=2)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 ciphernes_enable_composite_video(h,1);for(int f=0;f<60;++f)if(!ciphernes_run_frame(h))return 4;
 if(ciphernes_get_composite_framebuffer(h)==ciphernes_get_framebuffer(h))return 5;
 uint64_t checksum=0;auto t=std::chrono::steady_clock::now();for(int k=0;k<600;++k){const auto* p=ciphernes_get_composite_framebuffer(h);checksum+=p[(k*101)%61440];}
 printf("Repeated same-frame getter: %.6f ms/request, checksum %llu\n",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/600,(unsigned long long)checksum);ciphernes_destroy(h);
}
