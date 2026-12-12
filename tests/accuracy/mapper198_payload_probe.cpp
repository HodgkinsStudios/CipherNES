// Diagnostic-only probe: record first reads and counts of PRG offsets that differ
// between independently supplied mapper 198 images. No ROM modifications.
#include "ciphernes_core.h"
#include "diagnostic_trace.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <array>
#include <fstream>
#include <iostream>
#include <cstdint>
namespace ciphernes_trace {
bool active=true; uint64_t tick=0; unsigned frame=0; int scanline=0,dot=0;
struct Record {unsigned first=0, last=0; uint64_t count=0; unsigned first_addr=0; unsigned value=0;};
static std::map<unsigned,Record> watch;
static std::array<uint64_t,8> chrWrites{};
void emit(const char* event,uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t,uint64_t){
    if(!strcmp(event,"M198_PRG_READ")){
        auto it=watch.find(unsigned(b)); if(it==watch.end())return;
        auto &r=it->second; if(!r.count){r.first=frame;r.first_addr=unsigned(a);r.value=unsigned(c);} r.last=frame;++r.count;
    }else if(!strcmp(event,"CHR_WRITE")&&d==198&&b<8192&&frame>=1201&&frame<=1500){++chrWrites[b/1024];}
}
void snapshot(const char*,unsigned,const uint8_t*,size_t){}
}
int main(int argc,char**argv){
    if(argc!=3){std::cerr<<"usage: mapper198_payload_probe ROM watched_decimal_offsets.txt\n";return 2;}
    std::ifstream f(argv[2]); unsigned offset; while(f>>offset)ciphernes_trace::watch.emplace(offset,ciphernes_trace::Record{});
    if(ciphernes_trace::watch.empty())return 2;
    auto*h=ciphernes_create();if(!h)return 2;
    if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
    int16_t audio[4096];for(unsigned i=1;i<=1500;i++){ciphernes_trace::frame=i; if(!ciphernes_run_frame_with_input(h,i>=1201&&i<=1205?16:0,0)){ciphernes_destroy(h);return 4;}while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}
    std::cout<<"offset,first_frame,last_frame,read_count,first_cpu_address,value\n";
    for(auto &[o,r]:ciphernes_trace::watch)std::cout<<o<<','<<r.first<<','<<r.last<<','<<r.count<<','<<r.first_addr<<','<<r.value<<'\n';
    std::cerr<<"physical CHR writes frames 1201-1500:";for(auto v:ciphernes_trace::chrWrites)std::cerr<<' '<<v;std::cerr<<'\n';ciphernes_destroy(h);return 0;
}
