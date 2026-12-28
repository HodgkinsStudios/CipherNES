// Assess only redundant transient-state memcpy; no new state format or output.
#include "ciphernes_core.h"
#include "rewind_state_view.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <ctime>
#include <vector>
static double cpu(){timespec t{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return double(t.tv_sec)+double(t.tv_nsec)*1e-9;}
struct View{const uint8_t*data;size_t size;};
__attribute__((noinline)) static View borrowed(CIPHERNES_Handle*h){
 auto b=ciphernes_rewind_state::borrow(h);return {b.data,b.size};
}
__attribute__((noinline)) static View copied(CIPHERNES_Handle*h,std::vector<uint8_t>&out){
 auto n=ciphernes_save_state_transient(h,out.data(),out.size());return {out.data(),n};
}
static volatile uint64_t sink=0;
static void consume(View v){
 assert(v.data&&v.size);
 // Prevent optimizing away the materialized buffer; both paths have
 // identical observation costs.
 asm volatile("" : : "r"(v.data),"r"(v.size) : "memory");
 sink+=v.data[v.size-1]+v.data[v.size/2]+v.data[0]+v.size;
}
int main(int argc,char**argv){
 if(argc!=3)return 2;
 auto*h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[1]));
 if(atoi(argv[2]))assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD));
 std::array<int16_t,4096>a{};std::vector<uint8_t> out(ciphernes_get_state_size(h)+4096);
 for(int trial=0;trial<7;++trial){
   double x=0,y=0;size_t volume=0;
   for(int f=0;f<50;++f){
     if(atoi(argv[2]))ciphernes_set_extended_pad(h,0,(f%3)?0x100:0x200);
     assert(ciphernes_run_frame_with_input(h,(f&1)?CIPHERNES_BTN_RIGHT:0,0));
     while(ciphernes_take_audio_samples_i16(h,a.data(),a.size())>0){}
     View old=copied(h,out);assert(old.size);View now=borrowed(h);
     assert(old.size==now.size&&!memcmp(old.data,now.data,now.size));volume+=now.size;
     auto oldMeasure=[&](){auto t=cpu();for(int i=0;i<80;++i)consume(copied(h,out));x+=cpu()-t;};
     auto newMeasure=[&](){auto t=cpu();for(int i=0;i<80;++i)consume(borrowed(h));y+=cpu()-t;};
     if((trial+f)&1){newMeasure();oldMeasure();}else{oldMeasure();newMeasure();}
   }
   printf("STATECOPY trial=%d bytes=%zu old_cpu=%.9f borrowed_cpu=%.9f\n",trial,volume,x,y);
 }
 ciphernes_destroy(h);
}
