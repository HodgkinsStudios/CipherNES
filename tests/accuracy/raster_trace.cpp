// Separate trace build only; no production API, state or performance changes.
#include "ciphernes_core.h"
#include "diagnostic_trace.h"
#include <cstdio>
#include <cstdlib>
#include <cinttypes>
#include <cstring>
#include <limits>
#include <string>
#include <fstream>
#include <vector>
namespace ciphernes_trace {
bool active=false;
uint64_t tick=0;
unsigned frame=0;
int scanline=0,dot=0;
static FILE* output=nullptr;
void emit(const char* event,uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t e,uint64_t f) {
    std::fprintf(output,"%u,%" PRIu64 ",%d,%d,%s,%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 "\n",frame,tick,scanline,dot,event,a,b,c,d,e,f);
}
void snapshot(const char* event,unsigned index,const uint8_t* data,size_t size) {
    uint64_t hash=UINT64_C(14695981039346656037);
    for(size_t i=0;i<size;++i) { hash^=data[i]; hash*=UINT64_C(1099511628211); }
    emit(event,index,size,hash);
}
}
static bool number(const char* s,unsigned& out) {
    char* end=nullptr; if(!s || !*s || *s=='-') return false;
    unsigned long n=std::strtoul(s,&end,10);
    if(*end || n>std::numeric_limits<unsigned>::max()) return false;
    out=static_cast<unsigned>(n); return true;
}
int main(int argc,char**argv) {
    unsigned total=0,first=0,last=0;
    if(argc!=8 || !number(argv[2],total) || !number(argv[3],first) || !number(argv[4],last) || !first || first>last || last>total || total>100000 || last-first>120 || (std::strcmp(argv[7],"ntsc") && std::strcmp(argv[7],"pal"))) {
        std::fprintf(stderr,"usage: raster_trace ROM TOTAL FIRST LAST INPUT.txt OUTPUT.csv ntsc|pal\nInput: lines START_FRAME END_FRAME PORT1_DEC PORT2_DEC (inclusive, non-overlapping); empty file = neutral.\n");return 2;
    }
    struct Input { uint8_t p1=0,p2=0; bool set=false; };
    std::vector<Input> inputs(total+1);
    std::ifstream in(argv[5]); if(!in)return 2;
    unsigned start,end,p1,p2;
    while(in>>start) {
        if(!(in>>end>>p1>>p2) || !start || start>end || end>total || p1>255 || p2>255)return 2;
        for(unsigned i=start;i<=end;++i){if(inputs[i].set)return 2;inputs[i]={uint8_t(p1),uint8_t(p2),true};}
    }
    if(!in.eof())return 2;
    auto*h=ciphernes_create(); if(!h)return 2;
    ciphernes_set_pal_timing(h,std::strcmp(argv[7],"pal")==0);
    if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
    auto*& out=ciphernes_trace::output; out=std::fopen(argv[6],"w"); if(!out){ciphernes_destroy(h);return 2;}
    std::fputs("frame,tick,scanline,dot,event,a,b,c,d,e,f\n",out);
    int16_t audio[4096]; int rc=0;
    for(unsigned i=1;i<=total;++i) {
        ciphernes_trace::frame=i; ciphernes_trace::active=i>=first&&i<=last;
        if(!ciphernes_run_frame_with_input(h,inputs[i].p1,inputs[i].p2)){rc=4;break;}
        while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
        if(ciphernes_trace::active) ciphernes_trace::snapshot("FRAMEBUFFER",0,reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h)),256*240*4);
        if(std::ferror(out)){rc=5;break;}
    }
    ciphernes_trace::active=false; if(std::fclose(out))rc=5;
    ciphernes_destroy(h);return rc;
}
