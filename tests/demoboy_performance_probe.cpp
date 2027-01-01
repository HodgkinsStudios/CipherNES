// Reproducible, unpaced paired-machine measurement. Use only locally supplied
// verified firmware and cartridge images. No ROM or framebuffer is written.
// Run the same inputs against both source revisions, alternate process order.
#include "../CipherNES_Core/demoboy_session.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
using namespace ciphernes_demoboy;
static std::vector<uint8_t> read(const char* path){
    std::ifstream f(path,std::ios::binary);return {(std::istreambuf_iterator<char>(f)),{}};
}
static uint64_t digest(const void* p,size_t n){
    auto b=static_cast<const uint8_t*>(p);uint64_t h=14695981039346656037ull;
    while(n--){h^=*b++;h*=1099511628211ull;}return h;
}
static double cpu(){timespec t{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return double(t.tv_sec)+t.tv_nsec*1e-9;}
static double wall(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
int main(int argc,char** argv){
    if(argc!=4&&argc!=5){std::cerr<<"usage: demoboy_performance_probe firmware.nes cartridge.gb frames [trace.txt]\n";return 2;}
    Firmware firmware;if(!firmware.load(read(argv[1])))return 3;
    KioskSession k(firmware,read(argv[2]));if(!k.valid())return 4;
    const int count=std::clamp(std::atoi(argv[3]),60,3600),warm=60;
    std::ofstream trace;if(argc==5){trace.open(argv[4]);if(!trace)return 2;}
    std::array<int16_t,4096> pcm{};std::vector<double> cs,ws;
    double c0=0,w0=0;uint64_t cycles=0,gbFrames=0,pcmCount=0;
    for(int i=0;i<warm+count;++i){
        if(i==warm){c0=cpu();w0=wall();cycles=k.gbCycles();gbFrames=k.gbFrames();}
        k.input((i/37)%2?0xfe:0xff);
        const double c=cpu(),w=wall();
        if(!k.runFrame())return 5;
        const int n=k.takeAudio(pcm.data(),pcm.size());
        const double dtc=cpu()-c,dtw=wall()-w;
        if(i<warm)continue;
        cs.push_back(dtc*1000);ws.push_back(dtw*1000);pcmCount+=n;
        if(trace.is_open()){const auto& frame=k.framebuffer();
            trace<<i<<" "<<k.tvFrames()<<" "<<k.gbFrames()<<" "<<k.tvDots()<<" "<<k.gbCycles()<<" "
                 <<k.pc()<<" "<<k.activeBank()<<" "<<k.held()<<" "<<std::hex
                 <<digest(frame.data(),frame.size()*sizeof(frame[0]))<<" "
                 <<digest(k.gbShades(),23040)<<" "<<digest(pcm.data(),n*2)<<std::dec<<" "<<n<<"\n";
        }
    }
    const double ct=cpu()-c0,wt=wall()-w0;
    std::sort(cs.begin(),cs.end());std::sort(ws.begin(),ws.end());const auto p99=(cs.size()*99+99)/100-1;
    std::cout<<firmware.stableId<<" frames="<<count<<" cpu_fps="<<count/ct<<" wall_fps="<<count/wt
             <<" cpu_median_ms="<<cs[cs.size()/2]<<" cpu_p99_ms="<<cs[p99]
             <<" wall_median_ms="<<ws[ws.size()/2]<<" wall_p99_ms="<<ws[p99]
             <<" GB_vblanks="<<k.gbFrames()-gbFrames<<" GB_cycles="<<k.gbCycles()-cycles
             <<" PCM_samples="<<pcmCount<<"\n";
    if(trace.is_open()&&!trace.good())return 6;
}
