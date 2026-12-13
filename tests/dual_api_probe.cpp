#include "ciphernes_core.h"
#include "vs_dual_machine.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <filesystem>
#include <vector>
#include <algorithm>
static std::vector<uint8_t> read(const char* p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static std::vector<uint8_t> snapshot(CIPHERNES_VsDualHandle* h){std::vector<uint8_t> v(ciphernes_vs_dual_state_size(h));assert(!v.empty());assert(ciphernes_vs_dual_save_state(h,v.data(),v.size())==v.size());return v;}
static void inputs(int f,CIPHERNES_VsDualInput (&in)[2]){for(unsigned s=0;s<2;++s){in[s]={};in[s].coin_contacts=((f>=31&&f<=33)||(f>=61&&f<=63))?1:0;in[s].port1=f>=151&&f<=155?0x80:0;in[s].port2=((s==0&&f>=91&&f<=95)||(s==1&&f>=131&&f<=135))?0x20:0;}}
int main(int argc,char**argv){
    assert(argc==3||argc==5);auto va=read(argv[1]),vb=read(argv[2]);assert(!va.empty()&&!vb.empty());
    auto h=std::unique_ptr<CIPHERNES_VsDualHandle,decltype(&ciphernes_vs_dual_destroy)>(ciphernes_vs_dual_create(),ciphernes_vs_dual_destroy);
    auto* p=h.get();assert(p);assert(ciphernes_vs_dual_set_audio_rate(p,48000));
    assert(ciphernes_vs_dual_load_pair_images(p,vb.data(),vb.size(),va.data(),va.size()));
    auto shaA=ciphernes_image::sha256(va.data(),va.size()),shaB=ciphernes_image::sha256(vb.data(),vb.size());
    assert(shaA==ciphernes_vs_dual_get_sha256(p,0)&&shaB==ciphernes_vs_dual_get_sha256(p,1));
    std::fill(va.begin(),va.end(),0);std::fill(vb.begin(),vb.end(),0);
    assert(!ciphernes_vs_dual_state_size(p));
    auto m=VsDualMachine::openVerifiedPair(argv[1],argv[2]);assert(m);m->setAudioRate(48000);
    // A second handle uses file loader, then deletes its private input files.
    auto h2=std::unique_ptr<CIPHERNES_VsDualHandle,decltype(&ciphernes_vs_dual_destroy)>(ciphernes_vs_dual_create(),ciphernes_vs_dual_destroy);auto* q=h2.get();assert(q);
    std::filesystem::copy_file(argv[1],"a.nes",std::filesystem::copy_options::overwrite_existing);std::filesystem::copy_file(argv[2],"b.nes",std::filesystem::copy_options::overwrite_existing);
    assert(ciphernes_vs_dual_set_audio_rate(q,48000));assert(ciphernes_vs_dual_load_pair(q,"b.nes","a.nes"));std::filesystem::remove("a.nes");std::filesystem::remove("b.nes");
    std::vector<int16_t> directPCM[2]; unsigned video=0,audio=0,ram=0, replayVideo=0,replayAudio=0,replayRam=0;int16_t x[4096],y[4096];uint8_t shared[2048],other[2048];
    CIPHERNES_VsDualInput in[2]{};
    auto step=[&](int f){inputs(f,in);for(unsigned s=0;s<2;++s){m->setController(s,0,in[s].port1);m->setController(s,1,in[s].port2);m->setCabinet(s,in[s].dips,in[s].coin_contacts,in[s].service);}
        auto dots=m->runFrame();assert(dots&&ciphernes_vs_dual_run_frame(p,&in[0],&in[1])==dots);
        for(unsigned s=0;s<2;++s){assert(!std::memcmp(ciphernes_vs_dual_framebuffer(p,s),m->framebuffer(s),256*240*4));++video;int nx=ciphernes_vs_dual_take_audio(p,s,x,4096),ny=m->takeAudio(s,y,4096);assert(nx==ny&&!std::memcmp(x,y,nx*2));++audio;directPCM[s].assign(y,y+ny);}
        assert(ciphernes_vs_dual_export_ram(p,shared,sizeof shared)==sizeof shared);assert(!std::memcmp(shared,m->persistentRam().data(),sizeof shared));++ram;
    };
    for(int f=1;f<=120;++f)step(f);
    auto state=snapshot(p);assert(state==m->savePairedState());
    assert(ciphernes_vs_dual_load_state(q,state.data(),state.size()));
    auto before=snapshot(p);auto corrupt=state;corrupt[100]^=1;
    assert(!ciphernes_vs_dual_load_state(p,corrupt.data(),corrupt.size()));assert(!ciphernes_vs_dual_load_state(p,state.data(),state.size()-1));
    assert(!ciphernes_vs_dual_load_pair_images(p,va.data(),va.size(),vb.data(),vb.size()));assert(!ciphernes_vs_dual_load_pair(p,"missing.nes","missing.nes"));
    auto bad=in[1];bad.service=2;assert(!ciphernes_vs_dual_run_frame(p,&in[0],&bad));bad=in[1];bad.coin_contacts=4;assert(!ciphernes_vs_dual_run_frame(p,&in[0],&bad));
    assert(!ciphernes_vs_dual_import_ram(p,shared,2047));assert(!ciphernes_vs_dual_save_state(p,corrupt.data(),state.size()-1));assert(before==snapshot(p));
    if(argc==5){auto cross=std::unique_ptr<CIPHERNES_VsDualHandle,decltype(&ciphernes_vs_dual_destroy)>(ciphernes_vs_dual_create(),ciphernes_vs_dual_destroy);assert(ciphernes_vs_dual_load_pair(cross.get(),argv[3],argv[4]));assert(!ciphernes_vs_dual_load_state(cross.get(),state.data(),state.size()));}
    for(int f=121;f<=180;++f){
        step(f);assert(ciphernes_vs_dual_run_frame(q,&in[0],&in[1]));
        for(unsigned s=0;s<2;++s){assert(!std::memcmp(ciphernes_vs_dual_framebuffer(q,s),m->framebuffer(s),256*240*4));++replayVideo;
            int n=ciphernes_vs_dual_take_audio(q,s,x,4096);assert(n==int(directPCM[s].size())&&!std::memcmp(x,directPCM[s].data(),n*2));++replayAudio;
        }
        assert(ciphernes_vs_dual_export_ram(q,other,sizeof other)==sizeof other);assert(!std::memcmp(other,shared,sizeof shared));++replayRam;
    }
    assert(!ciphernes_vs_dual_watchdog_resets(p)&&!ciphernes_vs_dual_watchdog_resets(q));
    assert(ciphernes_vs_dual_reset(p,0));assert(!ciphernes_vs_dual_state_size(p));
    for(unsigned i=0;i<sizeof shared;++i)shared[i]=uint8_t(i*3);assert(ciphernes_vs_dual_import_ram(p,shared,sizeof shared));assert(ciphernes_vs_dual_export_ram(p,other,sizeof other)==sizeof other&&!std::memcmp(shared,other,sizeof shared));
    ciphernes_vs_dual_unload(p);assert(!ciphernes_vs_dual_is_loaded(p));
    std::printf("direct_video=%u direct_audio=%u direct_ram=%u replay_video=%u replay_audio=%u replay_ram=%u state_bytes=%zu watchdog=0 invalid=PASS\n",video,audio,ram,replayVideo,replayAudio,replayRam,state.size());
}
