#include "ciphernes_core.cpp"
#include "image_identity.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <set>
#include <vector>
static unsigned input(int f){
 if(f>=30&&f<38)return CIPHERNES_BTN_START;
 if(f>=90&&f<98)return CIPHERNES_BTN_A;
 if(f>=150&&f<158)return CIPHERNES_BTN_START;
 if(f>=210&&f<218)return CIPHERNES_BTN_SELECT;
 if(f>=270&&f<278)return CIPHERNES_BTN_START;
 if(f>=330&&f<338)return CIPHERNES_BTN_A;
 if(f>=390&&f<398)return CIPHERNES_BTN_START;
 if(f>=450){unsigned b=CIPHERNES_BTN_RIGHT;if(f%80<35)b|=CIPHERNES_BTN_A;if(f%110<40)b|=CIPHERNES_BTN_B;return b;}
 return 0;
}
int main(int argc,char**argv) {
 if(argc!=4)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;auto& cpu=h->cpu;auto& bus=h->bus;
 bool vs=ciphernes_set_vs_cabinet_inputs(h,0,0,0);int n=atoi(argv[3]);int16_t audio[4096];uint64_t samples=0,nz=0;
 std::set<uint16_t> pcs;std::printf("frame,framebuffer_sha256,colors,pc,opcode,frame_sampled_pc_count,audio_samples,nonzero_audio_samples,vs\n");
 for(int f=1;f<=n;++f){
  if(vs)ciphernes_set_vs_cabinet_inputs(h,0,((f>=20&&f<=22)||(f>=140&&f<=142)||(f>=260&&f<=262))?1:0,0);
  if(!ciphernes_run_frame_with_input(h,input(f),vs?input(f):0))return 4;pcs.insert(cpu.PC);
  int k;while((k=ciphernes_take_audio_samples_i16(h,audio,4096))>0){samples+=k;for(int j=0;j<k;j++)nz+=audio[j]!=0;}
  if(f==1||f%60==0||f==n){
   auto*fb=ciphernes_get_framebuffer(h);std::set<uint32_t> colors(fb,fb+256*240);std::string hash=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(fb),256*240*4);
   printf("%d,%s,%zu,%04x,%02x,%zu,%llu,%llu,%d\n",f,hash.c_str(),colors.size(),cpu.PC,bus.cpuRead(cpu.PC,true),pcs.size(),(unsigned long long)samples,(unsigned long long)nz,vs);
   if(colors.size()>1){auto name=std::string(argv[2])+"_"+std::to_string(f)+".raw";FILE*out=fopen(name.c_str(),"wb");if(!out)return 5;fwrite(fb,4,256*240,out);fclose(out);}
  }
 }
 ciphernes_destroy(h);return 0;
}
