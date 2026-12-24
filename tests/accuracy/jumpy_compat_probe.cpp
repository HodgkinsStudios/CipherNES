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


static std::string framehash(CIPHERNES_Handle*h){
 const auto*p=ciphernes_get_framebuffer(h);return ciphernes_image::sha256((const uint8_t*)p,256*240*4);
}
static void tick(CIPHERNES_Handle*h,int f){
 unsigned a=0;if(f>=190&&f<194)a=CIPHERNES_BTN_START;if(f>=270&&f<274)a=CIPHERNES_BTN_A;if(f>=300&&f<303)a=CIPHERNES_BTN_DOWN;
 assert(ciphernes_run_frame_with_input(h,a,0));int16_t audio[8192];while(ciphernes_take_audio_samples_i16(h,audio,8192)>0){}
}
int main(int ac,char**av){
 assert(ac==3);auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();auto v=read(av[1]),n=read(av[2]);
 assert(v.size()==24592 && ciphernes_compatibility_entry_count()==16 && std::string(ciphernes_compatibility_entry_title(4))=="Jumpy Demo");
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1));
 assert(ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"untitled.nes");
 assert(!profile(x)&&profile(y)==5&&profile(z)==5);
 const int frames[]={30,105,180,290,385,455,580};
 const char* off[]={"67e01e8b40b55dbca8a755a142006fee8f57bf8997fa216e4bb33c56de2740c1","a4c809636e93f0465f76c2504068ed9df772c3ebcc7893d7e1c0fdfa57f39ec8","0b715ca9bf67eca0a2b46b16378355dc5772914d6b386348c53bfdcc6eef35f8","86f132b2431b8438b15863998ab36e75e45269ab9fb7e50037afd0ff83d69737","a92a2a0507a054e41f9fd7f3547b46b9eb134f163bed10655a4c7fa298c81b1a","93ea58644253c4922a6791582206a3127a7ec569195fd320246a514744d8bb7f","86d0fea90a5da8e7fb295a7189f75efe81f5f1e87020322a4ca20e0205c02101"}; const char* on[]={"89b278d47c896b2b698f6ecdd14013efcf207a4a68b146a243660d03bf7cde35","60bb39a99c27c73377501942eca2a7894e5157a20370c32c615f1f4d554361cc","b7e5e112625f3504ba351af686bc60287dd292c1c11d944c5c3bb8378c5bae7c","be0339c2dbbfe415ab851dc30035aea1bbe275ed7e8fa092a3ec4141480341c9","2ec521b13a4f85e85ffaee6e47e505e7031d52a395e126470e4d70a36011bedf","a64ec2914f604dfc18047baad23fdfa12808e7649f5ef9038bebba0c45b861a0","079f463a30dfdb3873541cc6b67550310524277c1b18bf0968998c0aa541cae7"};
 V midpoint;int k=0;
 for(int f=1;f<=580;++f){for(auto*h:{x,y,z})tick(h,0);if(f==155)midpoint=state(y);
 if(f==frames[k]){auto fx=framehash(x),fy=framehash(y);printf("%d off=%s on=%s\n",f,fx.c_str(),fy.c_str());fflush(stdout);assert(fx==off[k]&&fy==on[k]&&framehash(z)==fy);++k;}}
 assert(k==7&&state(y)==state(z));
 auto strict=state(x),yes=state(y);assert(!ciphernes_load_state(x,yes.data(),yes.size())&&state(x)==strict);
 assert(!ciphernes_load_state(y,strict.data(),strict.size())&&state(y)==yes);
 assert(ciphernes_load_state(y,midpoint.data(),midpoint.size()));for(int f=156;f<=580;f++)tick(y,0);assert(state(y)==yes);
 ciphernes_reset_hard(y);assert(profile(y)==5&&scene(y,180).image==on[2]);
 ciphernes_reset_soft(y);assert(profile(y)==5);auto soft=scene(y,180);assert(soft.colors.size()>2);
 ciphernes_set_compatibility_mode(y,0);assert(!profile(y)&&scene(y,180).image==off[2]);
 for(size_t i:{size_t(8),size_t(3800)}){auto changed=v;changed[i]^=1;install(z,changed,av[1]);assert(!profile(z));}auto extra=v;extra.push_back(0);install(z,extra,av[1]);assert(!profile(z));
 auto aa=fresh(),bb=fresh();auto*u=aa.get(),*ww=bb.get();
 for(auto*h:{u,ww}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"same.nes");}assert(scene(u,180).image==on[2]&&scene(ww,180).image==on[2]);
 install(u,n,"Jumpy Demo.nes");install(ww,n,"Jumpy Demo.nes");assert(!profile(u)&&!profile(ww));
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(ww));auto un=scene(u,180),wn=scene(ww,180);assert(un.image==wn.image&&un.pcm==wn.pcm&&state(u)==state(ww));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"anything.nes");assert(profile(z)==5&&scene(z,180).image==on[2]);
 puts("PASS: seven exact strict/optional framebuffer captures, normal file/anonymous memory, deterministic animated character, replay states and strict isolation, reset/reload, negative hashes and unlisted state/video/audio parity.");
}