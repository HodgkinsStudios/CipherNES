// External fixture test. Input files are supplied by the caller, never distributed.
#include "ciphernes_core.h"
#include "image_identity.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <vector>
using V=std::vector<uint8_t>; using H=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>;
static H fresh(){H h(ciphernes_create(),ciphernes_destroy);assert(!ciphernes_get_compatibility_mode(h.get()));ciphernes_set_audio_enabled(h.get(),1);return h;}
static V state(CIPHERNES_Handle* h){V a(ciphernes_get_state_size(h));assert(!a.empty()&&ciphernes_save_state_transient(h,a.data(),a.size())==a.size());return a;}
static V read(const char* p){std::ifstream f(p,std::ios::binary);return V(std::istreambuf_iterator<char>(f),{});}
struct Scene{std::set<uint32_t> colors;std::set<int16_t> tones;std::string image;std::string pcm;};
static Scene scene(CIPHERNES_Handle*h,int frames,const char* optionalRaw=nullptr){
 Scene s;std::vector<int16_t> audio;int16_t buf[8192];
 for(int i=0;i<frames;++i){assert(ciphernes_run_frame(h));int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0)audio.insert(audio.end(),buf,buf+n);}
 const auto* p=ciphernes_get_framebuffer(h);s.colors.insert(p,p+256*240);s.tones.insert(audio.begin(),audio.end());s.image=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(p),256*240*4);s.pcm=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(audio.data()),audio.size()*2);
 if(optionalRaw)std::ofstream(optionalRaw,std::ios::binary).write(reinterpret_cast<const char*>(p),256*240*4);
 return s;
}
static void install(CIPHERNES_Handle*h,V const&v,const char* name){assert(ciphernes_load_rom_image(h,v.data(),v.size(),name));}
static int profile(CIPHERNES_Handle*h){return ciphernes_active_compatibility_profile(h);}
int main(int argc,char**argv){
 if(argc!=4)return 2;
 auto stars=read(argv[1]),other=read(argv[2]),zero=read(argv[3]);assert(stars.size()==40976&&!other.empty()&&!zero.empty());
 assert(ciphernes_image::sha256(stars.data(),stars.size())=="8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0");
 assert(ciphernes_compatibility_entry_count()==16&&std::string(ciphernes_compatibility_entry_title(0))=="Stars SE"&&ciphernes_compatibility_entry_description(0)&&!ciphernes_compatibility_entry_title(-1)&&!ciphernes_compatibility_entry_title(16));
 auto a=fresh(),b=fresh();auto*x=a.get();auto*y=b.get();
 assert(ciphernes_load_rom(x,argv[1]));install(y,stars,"unrelated-name.nes");assert(!profile(x)&&!profile(y));
 assert(ciphernes_set_compatibility_mode(y,1)&&profile(y)==1);
 auto off=scene(x,200),on=scene(y,200,"stars-f200.private-rgb");std::printf("strict colors=%zu tones=%zu pixels=%s PCM=%s; assisted colors=%zu tones=%zu pixels=%s PCM=%s\n",off.colors.size(),off.tones.size(),off.image.c_str(),off.pcm.c_str(),on.colors.size(),on.tones.size(),on.image.c_str(),on.pcm.c_str());assert(off.colors.size()==1&&on.colors.size()>4&&on.tones.size()>100);
 V so=state(x),sa=state(y);assert(so!=sa);assert(!ciphernes_load_state(x,sa.data(),sa.size())&&state(x)==so);assert(!ciphernes_load_state(y,so.data(),so.size())&&state(y)==sa);
 assert(ciphernes_load_state(y,sa.data(),sa.size()));assert(ciphernes_load_state(x,so.data(),so.size()));
 auto c=fresh();auto*z=c.get();ciphernes_set_compatibility_mode(z,1);assert(ciphernes_load_rom(z,argv[1])&&profile(z)==1);auto filed=scene(z,200);assert(filed.image==on.image&&filed.pcm==on.pcm);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));auto strictAgain=scene(y,200);assert(strictAgain.image==off.image);
 ciphernes_set_compatibility_mode(y,1);auto assistedAgain=scene(y,200);assert(assistedAgain.image==on.image);ciphernes_reset_hard(y);assert(scene(y,200).image==on.image);ciphernes_reset_soft(y);auto soft=scene(y,200);assert(soft.colors.size()>4&&soft.tones.size()>100);
 ciphernes_unload_rom(y);assert(!profile(y)&&ciphernes_get_compatibility_mode(y));auto d=fresh();auto*q=d.get();install(y,other,"Stars SE.nes");install(q,other,"Stars SE.nes");assert(!profile(y));auto u=scene(y,120),v=scene(q,120);assert(u.image==v.image&&u.pcm==v.pcm);
 auto before=state(y);ciphernes_set_compatibility_mode(y,0);assert(state(y)==before);ciphernes_set_compatibility_mode(y,1);assert(state(y)==before);assert(!ciphernes_load_state(y,sa.data(),sa.size())&&state(y)==before);
 // Independent handles from identical cold boot must serialize byte-for-byte.
 auto e=fresh(),f=fresh();ciphernes_set_compatibility_mode(f.get(),1);install(e.get(),other,"ordinary.nes");install(f.get(),other,"ordinary.nes");scene(e.get(),40);scene(f.get(),40);assert(state(e.get())==state(f.get()));
 for(unsigned at:{15u,3500u}){auto mut=stars;mut[at]^=1;install(y,mut,"Stars SE.nes");assert(!profile(y));}
 auto extra=stars;extra.push_back(0);install(y,extra,"Stars SE.nes");assert(!profile(y));
 install(y,zero,"Stars SE.nes");assert(!profile(y));ciphernes_unload_rom(y);assert(!profile(y));
 assert(!ciphernes_set_compatibility_mode(y,-1)&&ciphernes_get_compatibility_mode(y));std::puts("PASS positive/negative originals, file and memory, filename independence, two byte mutants, length, load/reset/save states, unlisted ON/OFF equality and no leakage");
}
