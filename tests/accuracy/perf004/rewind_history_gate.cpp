// Lossless history equivalence and same-process CPU benchmark, using the
// unchanged UI076 implementation as the independently frozen reference.
#include "ciphernes_core.h"
#include "rewind_history.h"
#include "reference_rewind_ui076.h"
#include <array>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <vector>

namespace old = ciphernes_rewind_ui076;
namespace now = ciphernes_rewind;
struct Frame {std::vector<uint8_t> state;std::vector<uint32_t> image;std::vector<int16_t> audio;};
static constexpr size_t pixels=256*240;
static double cpu(){timespec t{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return double(t.tv_sec)+double(t.tv_nsec)*1e-9;}
static std::vector<Frame> capture(const char* path,int region,int extended){
 auto*h=ciphernes_create();
 assert(h&&ciphernes_set_timing_region(h,region)&&ciphernes_load_rom(h,path));
 if(extended)assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD));
 std::vector<Frame> v;std::array<int16_t,4096> a;
 for(unsigned f=0;f<80;++f){
  if(extended)ciphernes_set_extended_pad(h,0,(f%3)?0x100:0x200);
  assert(ciphernes_run_frame_with_input(h,f%2?CIPHERNES_BTN_RIGHT:0,0));
  Frame x;int n;while((n=ciphernes_take_audio_samples_i16(h,a.data(),a.size()))>0)x.audio.insert(x.audio.end(),a.begin(),a.begin()+n);
  x.state.resize(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,x.state.data(),x.state.size())==x.state.size());
  auto*p=ciphernes_get_framebuffer(h);x.image.assign(p,p+pixels);v.push_back(std::move(x));
 }
 ciphernes_destroy(h);return v;
}
static unsigned checks=0;
static void verify(const std::vector<Frame>& f,size_t mb,size_t limit){
 old::History a;now::History b;a.configure(mb,limit);b.configure(mb,limit);
 auto same=[&](){assert(a.size()==b.size()&&a.cursor()==b.cursor()&&a.tasCursor()==b.tasCursor()&&a.canStepBack()==b.canStepBack()&&!std::memcmp(a.image(),b.image(),pixels*4));++checks;};
 auto append=[&](size_t i){assert(a.append(f[i].state,f[i].image.data(),f[i].audio,i)&&b.append(f[i].state,f[i].image.data(),f[i].audio,i));same();};
 auto back=[&](){std::vector<uint8_t>x,y;std::vector<int16_t>u,v;assert(a.stepBack(x,u)&&b.stepBack(y,v)&&x==y&&u==v);auto j=a.tasCursor();assert(x==f[j].state&&!std::memcmp(a.image(),f[j].image.data(),pixels*4));same();};
 for(size_t j=0;j<f.size();++j)append(j);
 for(int i=0;i<6&&a.canStepBack();++i)back();
 a.commit();b.commit();same();
 for(size_t j=0;j<8;++j)append(j);
 while(a.canStepBack())back();
 std::vector<uint8_t>x,y;std::vector<int16_t>u,v;
 assert(!a.stepBack(x,u)&&!b.stepBack(y,v));same();
}
template<class H> std::pair<double,double> measure(const std::vector<Frame>& f,uint64_t& check){
 check=0;double appendCPU=0,backCPU=0;
 for(int i=0;i<14;++i){
    H h;h.configure(64,f.size());double t=cpu();
    for(size_t j=0;j<f.size();++j){auto&v=f[j];assert(h.append(v.state,v.image.data(),v.audio,j));}
    appendCPU+=cpu()-t;check+=h.usedBytes()+h.size()+h.cursor();
    std::vector<uint8_t>s;std::vector<int16_t>a;t=cpu();
    while(h.canStepBack())assert(h.stepBack(s,a));
    backCPU+=cpu()-t;check+=s.size()+a.size()+h.cursor();
 }
 return {appendCPU,backCPU};
}
int main(int argc,char**argv){
 if(argc!=4)return 2;
 const int region=atoi(argv[2]),periph=atoi(argv[3]);auto frames=capture(argv[1],region,periph);
 verify(frames,64,600);verify(frames,64,25);
 // Explicit fixed, single-byte changes, zero-heavy, and branching versions.
 auto mixed=frames;
 for(size_t i=1;i<mixed.size();++i){
  if(i%4==1||i%4==2)mixed[i].image=mixed[i-1].image;
  else if(i%4==3){mixed[i].image=mixed[i-1].image;mixed[i].image[i*739%pixels]^=0x00000100;}
 }
 verify(mixed,64,25);
 // Force changing serialized lengths across the page threshold and sharing
 // boundaries. No actual ROM is edited; these are arbitrary history payloads.
 auto varying=mixed;
 for(size_t i=0;i<varying.size();++i){
   varying[i].state.resize(i%11==0?63000:130000+(i%7)*17,0x71);
   varying[i].state[(i*193)%varying[i].state.size()]^=uint8_t(i);
 }
 verify(varying,64,50);
 auto budget=[](const std::vector<Frame>& entries){
   old::History a;now::History b;a.configure(1,600);b.configure(1,600);
   for(size_t i=0;i<entries.size();++i){
     const auto& e=entries[i];assert(a.append(e.state,e.image.data(),e.audio,i));
     assert(b.append(e.state,e.image.data(),e.audio,i));
     assert(b.usedBytes()<=1024*1024||b.size()==1);++checks;
   }
   printf("STORAGE old_frames=%zu old_bytes=%zu new_frames=%zu new_bytes=%zu\n",a.size(),a.usedBytes(),b.size(),b.usedBytes());
   auto backwards=[&](){
      const auto leaving=b.tasCursor();std::vector<uint8_t>s;std::vector<int16_t>audio;
      assert(b.stepBack(s,audio));const auto entered=b.tasCursor();
      auto expected=entries[leaving].audio;std::reverse(expected.begin(),expected.end());
      const size_t fade=std::min<size_t>(48,expected.size()/2);
      for(size_t i=0;i<fade;++i){expected[i]=int16_t(int(expected[i])*int(i)/int(fade));expected[expected.size()-i-1]=int16_t(int(expected[expected.size()-i-1])*int(i)/int(fade));}
      assert(s==entries[entered].state&&audio==expected&&!memcmp(b.image(),entries[entered].image.data(),pixels*4));++checks;
   };
   for(int i=0;i<3&&b.canStepBack();++i)backwards();
   // A trim while the cursor is rewound must retain that exact displayed state.
   const auto retained=b.tasCursor();b.configure(1,1);assert(b.size()==1&&b.tasCursor()==retained);
   assert(!memcmp(b.image(),entries[retained].image.data(),pixels*4));++checks;
   b.configure(2,10);assert(b.append(entries[0].state,entries[0].image.data(),entries[0].audio,0));
   backwards();assert(b.tasCursor()==retained);
   b.clear();assert(b.size()==0&&b.usedBytes()==0&&!b.canStepBack());
 };
 budget(frames);budget(varying);
 // Test every restored core state through the real state-load API, not only
 // against another history container. The original state and rendered frame
 // are checked separately because the framebuffer is not in the state blob.
 auto*h=ciphernes_create();assert(h&&ciphernes_set_timing_region(h,region)&&ciphernes_load_rom(h,argv[1]));
 if(periph)assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD));
 now::History real;real.configure(64,600);for(size_t j=0;j<frames.size();++j){auto& f=frames[j];assert(real.append(f.state,f.image.data(),f.audio,j));}
 while(real.canStepBack()){
   std::vector<uint8_t>state,resaved;std::vector<int16_t>audio;assert(real.stepBack(state,audio));
   auto j=real.tasCursor();assert(state==frames[j].state&&ciphernes_load_state(h,state.data(),state.size()));
   resaved.resize(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,resaved.data(),resaved.size())==resaved.size());
   assert(resaved==state&&!memcmp(real.image(),frames[j].image.data(),pixels*4));++checks;
 }
 ciphernes_destroy(h);
 printf("HISTORY_PARITY %u append/trim/reverse/branch checks\n",checks);
 for(int i=0;i<5;++i){uint64_t a,b;std::pair<double,double> x,y;
  if(i%2){y=measure<now::History>(frames,b);x=measure<old::History>(frames,a);}
  else{x=measure<old::History>(frames,a);y=measure<now::History>(frames,b);}
  printf("PAIR %d append_old=%.9f append_new=%.9f rewind_old=%.9f rewind_new=%.9f\n",i,x.first,y.first,x.second,y.second);
 }
}
