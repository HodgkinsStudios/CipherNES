#include "ciphernes_core.h"
#include "diagnostic_trace.h"
#include <cstdio>
#include <map>
#include <set>
#include <array>
#include <cstring>
namespace ciphernes_trace {
bool active=true;uint64_t tick=0;unsigned frame=0;int scanline=0,dot=0;
static unsigned reg=0;static std::array<std::set<unsigned>,8> vals;static std::array<unsigned,8> counts{},writes{},mapped{};static std::map<unsigned,unsigned> other;
void emit(const char* event,uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t e,uint64_t f){if(!strcmp(event,"MAPPER_WRITE")&&e==198){if(a>=0x8000&&a<0xa000){if(!(a&1))reg=b&7;else{vals[reg].insert(b);counts[reg]++;}}else if(a>=0xa000)other[a&0xe001]++;}else if(!strcmp(event,"CHR_WRITE")&&d==198){if(a<8192)writes[a>>10]++;if(b<8192)mapped[b>>10]++;}}
void snapshot(const char*,unsigned,const uint8_t*,size_t){}
void report(){printf("frame %u\n",frame);for(unsigned i=0;i<8;i++){printf("reg %u count %u values",i,counts[i]);for(auto v:vals[i])printf(" %02x",v);printf("; logical %u physical %u\n",writes[i],mapped[i]);vals[i].clear();}for(auto [a,n]:other)printf("other %04x %u\n",a,n);counts.fill(0);writes.fill(0);mapped.fill(0);other.clear();}
}
int main(int n,char**v){if(n!=2)return 2;auto*h=ciphernes_create();if(!ciphernes_load_rom(h,v[1]))return 3;int16_t a[4096];for(unsigned i=1;i<=1800;i++){ciphernes_trace::frame=i;int input=i>=1201&&i<=1205?16:i>=1501&&i<=1505?128:0;ciphernes_run_frame_with_input(h,input,0);while(ciphernes_take_audio_samples_i16(h,a,4096)>0){}if(i%300==0)ciphernes_trace::report();}ciphernes_destroy(h);}
