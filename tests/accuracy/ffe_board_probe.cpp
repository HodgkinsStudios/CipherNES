// Diagnostic-only original-ROM board evidence. Reports register counts, no ROM bytes.
// Build bus.cpp and cartridge.cpp with CIPHERNES_DIAGNOSTIC_TRACE and link
// the other production core objects. Original ROM paths supplied privately.
#include "ciphernes_core.h"
#include "diagnostic_trace.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>
namespace ciphernes_trace {
bool active=true;uint64_t tick=0;unsigned frame=0;int scanline=0,dot=0;
static unsigned chr1kWrites=0,highChrWrites=0,mode1kWrites=0,highChrReads=0,highChrDataWrites=0,ffeWrites=0;
void emit(const char* event,uint64_t a,uint64_t b,uint64_t c,uint64_t,uint64_t,uint64_t){
 if(!std::strcmp(event,"CPU_WRITE")){
  if(a>=0x42fc&&a<=0x451b)++ffeWrites;
  if(a==0x4500&&(b&1))++mode1kWrites;
  if(a>=0x4510&&a<=0x451b){++chr1kWrites;if(b>=32)++highChrWrites;}
 }else if(!std::strcmp(event,"CHR_READ")&&b>=32768)++highChrReads;
 else if(!std::strcmp(event,"CHR_WRITE")&&b>=32768)++highChrDataWrites;
}
void snapshot(const char*,unsigned,const uint8_t*,size_t){}
}
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;unsigned frames=std::atoi(argv[2]);int16_t pcm[4096];for(unsigned f=1;f<=frames;++f){unsigned input=(f%180>=120&&f%180<125)?CIPHERNES_BTN_START:0;if(!ciphernes_run_frame_with_input(h,input,0))return 4;while(ciphernes_take_audio_samples_i16(h,pcm,4096)>0){}}using namespace ciphernes_trace;printf("frames=%u ffeWrites=%u mode1kWrites=%u chr1kWrites=%u highChrWrites=%u highChrReads=%u highChrDataWrites=%u\n",frames,ffeWrites,mode1kWrites,chr1kWrites,highChrWrites,highChrReads,highChrDataWrites);ciphernes_destroy(h);}
