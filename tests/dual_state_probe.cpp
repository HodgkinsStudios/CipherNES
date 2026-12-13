#include "vs_dual_machine.h"
#include <cstdio>
#include <cstring>
#include <string>
static bool step(VsDualMachine& m,int f){
    for(unsigned s=0;s<2;++s){
        m.setCabinet(s,0,((f>=241&&f<=243)||(f>=271&&f<=273))?1:0,false);
        m.setController(s,0,f>=451&&f<=455?0x80:0);
        m.setController(s,1,((s==0&&f>=301&&f<=305)||(s==1&&f>=401&&f<=405))?0x20:0);
    }
    return m.runFrame()!=0;
}
static void drain(VsDualMachine& m){int16_t a[4096];for(unsigned s=0;s<2;++s)while(m.takeAudio(s,a,4096)>0){}}
int main(int argc,char** argv){
    if(argc!=3)return 2;auto m=VsDualMachine::openVerifiedPair(argv[1],argv[2]);if(!m)return 3;
    for(int f=1;f<=600;++f){if(!step(*m,f))return 4;drain(*m);}
    auto state=m->savePairedState();if(state.empty())return 5;
    auto restore=m->restorePairedState(state);if(!restore)return 6;
    auto corrupt=state;corrupt[100]^=1;if(m->restorePairedState(corrupt)||m->savePairedState()!=state)return 7;
    unsigned video=0,pcs=0,ram=0,audio=0;int16_t a[4096],b[4096];
    for(int f=601;f<=900;++f){if(!step(*m,f)||!step(*restore,f))return 8;
        if(m->persistentRam()==restore->persistentRam())++ram;
        for(unsigned s=0;s<2;++s){
            if(!std::memcmp(m->framebuffer(s),restore->framebuffer(s),256*240*4))++video;
            if(m->cpu(s).PC==restore->cpu(s).PC)++pcs;
            int na=m->takeAudio(s,a,4096),nb=restore->takeAudio(s,b,4096);if(na==nb&&!std::memcmp(a,b,na*sizeof(int16_t)))++audio;
        }
    }
    std::printf("state_bytes=%zu video=%u/600 pc=%u/600 ram=%u/300 audio=%u/600 watchdog=%llu/%llu\n",state.size(),video,pcs,ram,audio,(unsigned long long)m->watchdogResetCount(),(unsigned long long)restore->watchdogResetCount());
    return video==600&&pcs==600&&ram==300&&m->watchdogResetCount()==0&&restore->watchdogResetCount()==0?0:9;
}
