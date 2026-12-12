// Read-only CPU instruction-boundary observation for exact-image comparisons.
// No ROM edits, no CPU or mapper overrides. A sample at a watched PC is not
// proof of instruction retirement (DMA/interrupts can intervene).
#include "ciphernes_core.cpp"
#include <cstdlib>
#include <iostream>
#include <map>
int main(int argc,char**argv) {
    if(argc<4)return 2;
    char* end=nullptr; unsigned long limit=std::strtoul(argv[2],&end,10);
    if(*end||!limit||limit>6000)return 2;
    struct Visit{unsigned first=0,last=0;uint64_t count=0;};
    std::map<uint16_t,Visit> watches;
    for(int i=3;i<argc;++i){unsigned long a=std::strtoul(argv[i],&end,16);if(*end||a>65535)return 2;watches.emplace(uint16_t(a),Visit{});}
    auto*h=ciphernes_create();if(!h)return 2;
    if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
    auto& bus=h->bus;auto& cpu=h->cpu;auto& ppu=bus.ppu;
    for(unsigned f=1;f<=limit;++f){
        ciphernes_set_controller(h,0,0);ppu.frame_complete=false;
        while(!ppu.frame_complete){
            if(bus.cpuClockDivider==0&&cpu.complete()&&!bus.dmaTransfer){auto it=watches.find(cpu.PC);if(it!=watches.end()){auto& r=it->second;if(!r.count)r.first=f;r.last=f;++r.count;}}
            bus.clock();
        }
        int16_t audio[4096];while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
    }
    std::cout<<"pc,first_frame,last_frame,boundary_samples\n";
    for(auto&[pc,v]:watches)std::cout<<std::hex<<pc<<std::dec<<','<<v.first<<','<<v.last<<','<<v.count<<'\n';
    ciphernes_destroy(h);return 0;
}
