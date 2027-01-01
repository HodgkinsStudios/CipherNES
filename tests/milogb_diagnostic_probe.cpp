#include "../vendor/MiloGB/include/milogb.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <memory>
int main(int argc,char** argv){
 bool ok=true;
 for(int i=1;i<argc;++i){
  std::ifstream in(argv[i],std::ios::binary);std::vector<uint8_t> rom((std::istreambuf_iterator<char>(in)),{});
  std::unique_ptr<MiloGB,decltype(&milogb_destroy)> gb(milogb_create(),milogb_destroy);
  if(!gb||rom.empty()||milogb_load_rom(gb.get(),rom.data(),rom.size()))return 2;
  MiloGBCpuState r{};bool pass=false;
  int16_t pcm[2048];
  for(unsigned frame=0;frame<600;++frame){milogb_run_frame(gb.get());milogb_get_audio_samples(gb.get(),pcm,2048);milogb_get_cpu_state(gb.get(),&r);
   if(r.b==3&&r.c==5&&r.d==8&&r.e==13&&r.h==21&&r.l==34){pass=true;break;}
   if(r.b==0x42&&r.c==0x42&&r.d==0x42&&r.e==0x42&&r.h==0x42&&r.l==0x42)break;
  }
  ok&=pass;std::cout<<(pass?"PASS ":"FAIL ")<<argv[i]<<" regs="<<int(r.b)<<","<<int(r.c)<<","<<int(r.d)<<","<<int(r.e)<<","<<int(r.h)<<","<<int(r.l)<<" clocks="<<r.total_cycles<<"\n";
 }
 return ok?0:1;
}
