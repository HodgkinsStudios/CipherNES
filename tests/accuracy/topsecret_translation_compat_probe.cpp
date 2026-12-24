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
static const int marks[]={180,300,420,600,780,900,1050,1200};
static const char* expected[2][2][8]={{{"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1"},{"cb683461a3fe47e894f51f043ea7d0c300d1309692a73b417845352110948b55","28ada30c723ffc9d0c36b7574b05b5cd95cbf962980e0cc36c9c0e59764fe0e7","28ada30c723ffc9d0c36b7574b05b5cd95cbf962980e0cc36c9c0e59764fe0e7","05eb5d19bb34a96d8e2a8c3d47351b4631051d26303c8917d30160d197c2cb86","db3cf79cd660722dab243b0da91d17008a981ccac86d86b88e5c3850f1b271ba","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","41674fc26d75c0f88bbc4555495341f21782e7d69cbc158ebe09e0d8cefe5bb3","41674fc26d75c0f88bbc4555495341f21782e7d69cbc158ebe09e0d8cefe5bb3"}},{{"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1"},{"69606ea65c082d3f47d9bfe55677f9a34e55c38ab75af64d5f4bc2d6ed78cc36","16ef0f9e4d629f8ad69a63e550734f91ead351a2314a03df102a475c28d7a1f1","16ef0f9e4d629f8ad69a63e550734f91ead351a2314a03df102a475c28d7a1f1","ca7e2d4230f686a24b45241798d316e74b286b6d668f4814621171edcf4ca383","1f8f873843368efa68746dbdd42112720398a301c543be6836cb2aa2f16c513d","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","41674fc26d75c0f88bbc4555495341f21782e7d69cbc158ebe09e0d8cefe5bb3","41674fc26d75c0f88bbc4555495341f21782e7d69cbc158ebe09e0d8cefe5bb3"}}};

static void tick(CIPHERNES_Handle*h,int f){unsigned b=0;if((f>=850&&f<856)||(f>=980&&f<986))b=CIPHERNES_BTN_START;if(f>1050&&f<1190)b=CIPHERNES_BTN_RIGHT;if(f>=1130&&f<1138)b|=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t a[8192];while(ciphernes_take_audio_samples_i16(h,a,8192)>0){}}
static void run(int i,char**av){
 const int id=i+6;const char* file=av[i+1];auto v=read(file),other=read(av[2-i]),n=read(av[3]);
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();
 assert(ciphernes_compatibility_entry_count()==16&&v.size()==294928);for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,0));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,file)&&ciphernes_load_rom(y,file));install(z,v,"renamed.nes");assert(!profile(x)&&profile(y)==id&&profile(z)==id);
 V mid;int k=0;
 for(int f=1;f<=1200;++f){for(auto*h:{x,y,z})tick(h,f);if(f==650)mid=state(y);if(k<8&&f==marks[k]){auto fx=framehash(x),fy=framehash(y);printf("profile %d f%d strict=%s assisted=%s\n",id,f,fx.c_str(),fy.c_str());fflush(stdout);assert(fx==expected[i][0][k]&&fy==expected[i][1][k]&&fy==framehash(z));++k;}}
 assert(k==8&&state(y)==state(z));auto sx=state(x),sy=state(y);assert(!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=651;f<=1200;++f)tick(y,f);assert(state(y)==sy);
 install(z,other,"same.nes");auto so=state(z);assert(profile(z)==13-id&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==so);
 ciphernes_reset_hard(y);assert(profile(y)==id);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[i][1][0]);ciphernes_reset_soft(y);assert(profile(y)==id);assert(scene(y,180).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[i][0][0]);
 for(size_t ix:{size_t(8),size_t(32786)}){auto m=v;m[ix]^=1;install(z,m,file);assert(!profile(z));}auto extra=v;extra.push_back(0);install(z,extra,file);assert(!profile(z));
 auto aa=fresh(),bb=fresh();auto*u=aa.get(),*ww=bb.get();for(auto*h:{u,ww}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"same.nes");}
 assert(scene(u,180).image==scene(ww,180).image);install(u,n,file);install(ww,n,file);assert(!profile(u)&&!profile(ww)&&ciphernes_set_compatibility_mode(u,0)&&state(u)==state(ww));auto un=scene(u,180),wn=scene(ww,180);assert(un.image==wn.image&&un.pcm==wn.pcm&&state(u)==state(ww));ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"other.nes");assert(profile(z)==id);
 puts("PASS: real file vs anonymous; exact hashes vs mutation/length; eight matched strict/optional snapshots; deterministic route; cross-profile state guards, reset, unload, unlisted state/video/audio parity.");
}
int main(int n,char**av){assert(n==4);run(0,av);run(1,av);}
