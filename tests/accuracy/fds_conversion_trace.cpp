#include "ciphernes_core.h"
#include "diagnostic_trace.h"
#include <array>
#include <cstdio>
#include <cstring>
#include <cstdlib>
namespace ciphernes_trace {
bool active=true;uint64_t tick=0;unsigned frame=0;int scanline=0,dot=0;
static std::array<unsigned,0x4000> writes{};
static std::array<unsigned,0x100> ioRead{},ioWrite{};
void emit(const char* event,uint64_t a,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t){if(!strcmp(event,"PPU_WRITE")&&a<writes.size())++writes[a];
 if(a>=0x4020 && a<=0x40ff) { if(!strcmp(event,"CPU_READ")) ++ioRead[a-0x4000]; if(!strcmp(event,"CPU_WRITE")) ++ioWrite[a-0x4000]; }
}
void snapshot(const char*,unsigned,const uint8_t*,size_t){}
}
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;int16_t audio[4096];for(int f=1;f<=300;f++){if(!ciphernes_run_frame_with_input(h,0,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}auto*out=fopen(argv[2],"wb");if(!out)return 5;fwrite(ciphernes_get_framebuffer(h),4,256*240,out);fclose(out);for(int base:std::array<int,3>{0,0x2000,0x3f00}){unsigned sum=0,distinct=0;int end=base==0?0x2000:base==0x2000?0x3f00:0x4000;for(int i=base;i<end;i++){sum+=ciphernes_trace::writes[i];distinct+=ciphernes_trace::writes[i]!=0;}printf("%04x writes=%u unique=%u\n",base,sum,distinct);}for(unsigned i=0x20;i<=0xff;++i) if(ciphernes_trace::ioRead[i]||ciphernes_trace::ioWrite[i]) printf("CPU_IO %04x reads=%u writes=%u\n",0x4000+i,ciphernes_trace::ioRead[i],ciphernes_trace::ioWrite[i]);ciphernes_destroy(h);return 0;}
