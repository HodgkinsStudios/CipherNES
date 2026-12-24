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

int main(int ac,char**av){
 assert(ac==4);auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();V sv[2];
 for(int i=0;i<2;++i){
  int id=2+i,frames=i?53:51;V bytes=read(av[1+i]);
  assert(bytes.size()==1081360 && ciphernes_set_compatibility_mode(x,0)&&ciphernes_set_compatibility_mode(y,1));
  assert(ciphernes_load_rom(x,av[1+i]));install(y,bytes,"arbitrary-filename.nes");
  assert(!profile(x)&&profile(y)==id);char raw[40];std::snprintf(raw,sizeof(raw),"phase%d.private",i+1);
  auto strict=scene(x,frames),yes=scene(y,frames,raw);assert(strict.image!=yes.image);
  auto sx=state(x);sv[i]=state(y);assert(!ciphernes_load_state(x,sv[i].data(),sv[i].size())&&state(x)==sx);
  assert(!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sv[i]);assert(ciphernes_load_state(y,sv[i].data(),sv[i].size()));
  ciphernes_reset_hard(y);assert(scene(y,frames).image==yes.image);ciphernes_reset_soft(y);assert(profile(y)==id);
  ciphernes_set_compatibility_mode(y,0);assert(!profile(y)&&scene(y,frames).image==strict.image);
  ciphernes_set_compatibility_mode(x,1);assert(profile(x)==id&&scene(x,frames).image==yes.image);
  ciphernes_set_compatibility_mode(z,1);for(unsigned at:{8u,1700u}){V wrong=bytes;wrong[at]^=1;install(z,wrong,av[i+1]);assert(!profile(z));}
  V extra=bytes;extra.push_back(0);install(z,extra,av[i+1]);assert(!profile(z));
  std::printf("phase %d strict %s opt-in %s\n",i+1,strict.image.c_str(),yes.image.c_str());
 }
 assert(!ciphernes_load_state(x,sv[0].data(),sv[0].size()));
 V other=read(av[3]);assert(!other.empty());install(x,other,"B00daw.nes");ciphernes_set_compatibility_mode(y,0);install(y,other,"B00daw.nes");
 assert(!profile(x)&&!profile(y));auto ra=scene(x,180),rb=scene(y,180);
 assert(ra.image==rb.image&&ra.pcm==rb.pcm&&state(x)==state(y));auto unchanged=state(x);
 ciphernes_set_compatibility_mode(x,0);assert(state(x)==unchanged);ciphernes_set_compatibility_mode(x,1);assert(state(x)==unchanged);
 std::puts("PASS: both original profiles, positive/negative identity, state isolation, normal MMC5 parity and reset/reload guards.");
}