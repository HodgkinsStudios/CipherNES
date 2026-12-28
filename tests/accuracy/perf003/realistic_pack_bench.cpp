#include "ciphernes_core.h"
#include "rewind_history.h"
#include "rewind_old_pack.h"
#include <cassert>
#include <array>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <vector>
static double cpu(){timespec t{};clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return double(t.tv_sec)+double(t.tv_nsec)*1e-9;}
using Samples=std::vector<std::vector<uint8_t>>;
static void run(const char*path,int extended,Samples&states,Samples&delta){
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,path))std::abort();
 if(extended&&!ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD))std::abort();
 std::vector<uint8_t> previous(256*240*4);std::array<int16_t,4096>a;
 for(unsigned f=0;f<45;++f){
  ciphernes_run_frame_with_input(h,f%2?CIPHERNES_BTN_RIGHT:0,0);
  while(ciphernes_take_audio_samples_i16(h,a.data(),a.size())>0){}
  std::vector<uint8_t> state(ciphernes_get_state_size(h));
  if(ciphernes_save_state_transient(h,state.data(),state.size())!=state.size())std::abort();
  states.push_back(std::move(state));
  const auto*p=reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h));
  std::vector<uint8_t>d(previous.size());for(size_t j=0;j<d.size();++j)d[j]=p[j]^previous[j];
  previous.assign(p,p+d.size());delta.push_back(std::move(d));
 }
 ciphernes_destroy(h);
}
template<class F> double measure(const Samples& v,F&& fn,uint64_t&checksum){
 checksum=0;double t=cpu();
 for(int rep=0;rep<70;++rep)for(const auto& x:v){auto p=fn(x.data(),x.size());checksum+=p.size()+p[(rep*17u)%p.size()];}
 return cpu()-t;
}
int main(int n,char**v){
 if(n!=3)return 2;
 Samples neutralState,neutralDelta,scrollState,scrollDelta;run(v[1],1,neutralState,neutralDelta);run(v[2],0,scrollState,scrollDelta);
 std::array<const Samples*,4> groups{&neutralState,&neutralDelta,&scrollState,&scrollDelta};
 for(unsigned g=0;g<groups.size();++g){
  const auto& samples=*groups[g];
  for(auto&x:samples)if(baseline_pack::pack(x.data(),x.size())!=ciphernes_rewind::pack(x.data(),x.size()))return 4;
  for(int i=0;i<7;++i){uint64_t a,b;double x,y;
   if(i%2){y=measure(samples,ciphernes_rewind::pack,b);x=measure(samples,baseline_pack::pack,a);}
   else{x=measure(samples,baseline_pack::pack,a);y=measure(samples,ciphernes_rewind::pack,b);}
   if(a!=b)return 5;printf("%u\t%d\t%.9f\t%.9f\t%llu\n",g,i,x,y,(unsigned long long)a);
  }
 }
}
