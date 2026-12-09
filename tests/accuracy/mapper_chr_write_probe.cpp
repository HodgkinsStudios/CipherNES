// Diagnostic only: link cartridge.cpp with -DCIPHERNES_DIAGNOSTIC_TRACE.
// Aggregate actual mapper and CHR writes; no input injection or ROM modifications.
#include "ciphernes_core.cpp"
#include <array>
#include <cstdio>
#include <cstring>
#include <set>
namespace ciphernes_trace {
bool active=true; uint64_t tick=0; unsigned frame=0; int scanline=0,dot=0;
static uint8_t select=0;
static std::array<uint64_t,8> registerWrites{},logicalWrites{},physicalWrites{};
static std::array<uint8_t,8> values{};
static std::set<unsigned> banks;
void emit(const char* event,uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t e,uint64_t f) {
    (void)c;(void)d;(void)e;(void)f;
    if(!std::strcmp(event,"MAPPER_WRITE") && a>=0x8000 && a<0xa000){
        if(!(a&1))select=uint8_t(b);
        else {auto r=select&7;registerWrites[r]++;values[r]=uint8_t(b);if(r<6)banks.insert(unsigned(b));}
    } else if(!std::strcmp(event,"CHR_WRITE")) {
        if(a<0x2000)logicalWrites[a>>10]++;
        if(b<0x2000)physicalWrites[b>>10]++;
    }
}
void snapshot(const char*,unsigned,const uint8_t*,size_t){}
void report(unsigned n){
    std::printf("frame=%u select=%02x\n",n,select);
    for(unsigned i=0;i<8;i++)std::printf("bank%u reg_writes=%llu last=%02x logical_chr_writes=%llu physical_chr_writes=%llu\n",i,(unsigned long long)registerWrites[i],values[i],(unsigned long long)logicalWrites[i],(unsigned long long)physicalWrites[i]);
    std::printf("distinct_CHR_reg_values=%zu\n",banks.size());
}
}
int main(int argc,char**argv){if(argc!=4)return 2;auto*h=ciphernes_create();if(!ciphernes_set_timing_region(h,std::atoi(argv[2]))||!ciphernes_load_rom(h,argv[1]))return 3;int limit=std::atoi(argv[3]);if(limit<1||limit>10000)return 2;std::printf("mapper=%u chr_bytes=%zu\n",h->cart->mapperId(),h->cart->chrMem().size());for(int i=1;i<=limit;i++){ciphernes_run_frame(h);if(i==1||i==60||i==120||i==limit)ciphernes_trace::report(i);}ciphernes_destroy(h);}
