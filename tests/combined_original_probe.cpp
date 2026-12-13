#include "vs_dual_machine.h"
#include <cassert>
#include <cstring>
#include <iterator>
#include <cstdio>
static std::vector<uint8_t> read(const char* path){std::ifstream f(path,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
int main(int argc,char** argv){
    assert(argc==3||argc==4);auto a=read(argv[1]),b=read(argv[2]);auto* p=vs_dual_profiles::match(ciphernes_image::sha256(a.data(),a.size()),ciphernes_image::sha256(b.data(),b.size()));assert(p&&a.size()==p->bytes&&b.size()==p->bytes);
    size_t prgStart=p->emptyFirstPrg?8192:0,prgSide=32768-prgStart,chrSide=a.size()-16-32768;
    bool shared=!std::memcmp(a.data()+16+32768,b.data()+16+32768,chrSide);
    std::vector<uint8_t> combined(16,0);std::memcpy(combined.data(),"NES\x1a",4);combined[4]=2*prgSide/16384;combined[5]=(shared?chrSide:chrSide*2)/8192;
    combined[6]=0x38;combined[7]=0x69;combined[10]=5;combined[13]=0x50|p->ppu;
    for(auto* v:{&a,&b})combined.insert(combined.end(),v->begin()+16+prgStart,v->begin()+16+32768);
    combined.insert(combined.end(),a.begin()+16+32768,a.end());if(!shared)combined.insert(combined.end(),b.begin()+16+32768,b.end());
    if(argc==4){std::ofstream f(argv[3],std::ios::binary);f.write(reinterpret_cast<const char*>(combined.data()),combined.size());}
    auto m=VsDualMachine::openVerifiedPair(argv[1],argv[2]);auto n=VsDualMachine::openCombinedImage(combined.data(),combined.size());assert(m&&n);for(unsigned s=0;s<2;++s)assert(m->bus(s).cartridge->vsPpuModel()==(combined[13]&15)&&n->bus(s).cartridge->vsPpuModel()==(combined[13]&15));
    m->setAudioRate(48000);n->setAudioRate(48000);unsigned samples=0,ram=0;int16_t x[4096],y[4096];
    for(unsigned f=1;f<=240;++f){
        for(unsigned s=0;s<2;++s){uint8_t coins=((f>=31&&f<=34)||(f>=61&&f<=64))?1:0;uint8_t port2=((s==0&&f>=91&&f<=95)||(s==1&&f>=131&&f<=135))?0x20:0;uint8_t port1=f>=151&&f<=155?0x80:0;
            for(auto* h:{m.get(),n.get()}){h->setController(s,0,port1);h->setController(s,1,port2);h->setCabinet(s,0,coins,false);}}
        auto dots=m->runFrame();assert(dots&&n->runFrame()==dots);
        for(unsigned s=0;s<2;++s){assert(!std::memcmp(m->framebuffer(s),n->framebuffer(s),256*240*4));int nx=m->takeAudio(s,x,4096),ny=n->takeAudio(s,y,4096);assert(nx==ny&&!std::memcmp(x,y,nx*2));assert(m->cpu(s).PC==n->cpu(s).PC);++samples;}
        assert(m->persistentRam()==n->persistentRam());++ram;
        if(f==180){auto st=n->savePairedState();assert(!m->restorePairedState(st));auto r=n->restorePairedState(st);assert(r);n=std::move(r);}
    }
    assert(!m->watchdogResetCount()&&!n->watchdogResetCount());std::printf("%s PRG=%zu CHR=%zu shared=%u video_audio_pc=%u each ram=%u watchdog=0\n",p->set,prgSide*2,shared?chrSide:chrSide*2,shared,samples,ram);
}
