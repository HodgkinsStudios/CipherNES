#include "ciphernes_core.h"
#include "image_identity.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <chrono>
#include <ctime>
static double cpu() { timespec t{};clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return double(t.tv_sec)+double(t.tv_nsec)*1e-9; }
int main(int argc,char**argv) {
 if(argc!=6)return 2;
 const int frames=atoi(argv[2]),region=atoi(argv[3]),periph=atoi(argv[4]),composite=atoi(argv[5]);
 if(frames<1||frames>20000)return 2;
 auto*h=ciphernes_create();
 if(!h||!ciphernes_set_timing_region(h,region)||!ciphernes_load_rom(h,argv[1]))return 3;
 if(periph && (!ciphernes_set_extended_input_device(h,0,periph) || !ciphernes_set_extended_input_device(h,1,periph)))return 4;
 if(composite)ciphernes_enable_composite_video(h,1);
 std::array<int16_t,4096> audio;std::vector<uint8_t> pcm,pixels;
 pcm.reserve(size_t(frames)*2400); pixels.reserve(size_t((frames+59)/60)*256*240*4);
 std::vector<double> cpuFrames,wallFrames; cpuFrames.reserve(frames); wallFrames.reserve(frames);
 double hostCpu=0,wall=0;unsigned long long samples=0;
 for(int f=1;f<=frames;++f){
  const auto t=cpu();const auto w=std::chrono::steady_clock::now();
  unsigned p=f>=301&&f<=305?CIPHERNES_BTN_START:f>=60&&f<=64?CIPHERNES_BTN_A:(f/90)%2?CIPHERNES_BTN_RIGHT:0;
  if(periph){ciphernes_set_extended_pad(h,0,(f/30)&1?0x100:0);ciphernes_set_extended_pad(h,1,(f/15)&1?0x200:0);}
  if(!ciphernes_run_frame_with_input(h,p,0))return 5;
  if(composite&&!ciphernes_get_composite_framebuffer(h))return 6;
  int n;while((n=ciphernes_take_audio_samples_i16(h,audio.data(),audio.size()))>0){samples+=n;auto*p=reinterpret_cast<const uint8_t*>(audio.data());pcm.insert(pcm.end(),p,p+n*sizeof(int16_t));}
  const double ct=cpu()-t, wt=std::chrono::duration<double>(std::chrono::steady_clock::now()-w).count(); hostCpu+=ct;wall+=wt;cpuFrames.push_back(ct);wallFrames.push_back(wt);
  if(f%60==0||f==frames){auto*frame=composite?ciphernes_get_composite_framebuffer(h):ciphernes_get_framebuffer(h);auto*p=reinterpret_cast<const uint8_t*>(frame);pixels.insert(pixels.end(),p,p+256*240*4);}
 }
 uint32_t z=ciphernes_get_state_size(h);if(!z)return 7;
 std::vector<uint8_t> state(z);if(ciphernes_save_state_transient(h,state.data(),z)!=z)return 8;
 printf("RESULT\t%d\t%d\t%d\t%d\t%llu\t%.9f\t%.9f\t%s\t%s\t%s\n",frames,region,periph,composite,samples,hostCpu,wall,ciphernes_image::sha256(pixels.data(),pixels.size()).c_str(),ciphernes_image::sha256(pcm.data(),pcm.size()).c_str(),ciphernes_image::sha256(state.data(),state.size()).c_str());
 std::sort(cpuFrames.begin(),cpuFrames.end());std::sort(wallFrames.begin(),wallFrames.end());
 const size_t p99=(cpuFrames.size()*99+99)/100-1;
 printf("FRAME_MS\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\n",1000*cpuFrames[cpuFrames.size()/2],1000*cpuFrames[p99],1000*cpuFrames.back(),1000*wallFrames[wallFrames.size()/2],1000*wallFrames[p99],1000*wallFrames.back());
 ciphernes_destroy(h);
}
