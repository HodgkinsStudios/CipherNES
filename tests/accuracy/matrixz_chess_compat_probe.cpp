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
 for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,CIPHERNES_RAM_POWER_ZERO));
 assert(v.size()==40976&&ciphernes_compatibility_entry_count()==16);
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1));
 assert(ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"renamed-untitled.nes");
 assert(!profile(x)&&profile(y)==4&&profile(z)==4);
 const char* expectedOff[4]={"632d5c33cea305fecfcaeab8b82fb2c630e023ec867d15ee4c8dcb805d05f856","8920d3fd89a26b69a477afde158ab39c3b1067b077d36fe4bdded7b2d48e8e7e","befd22b7b6a2382f74ce32ced85b63af83c1ca769efbb99dbbee9d5988eca5b0","e414332087003a38a9491e3e3bb92900377f30fefd88953b5b017374692210da"};
 const char* expectedOn[4]={"ec3731621f3c4e536423b6243fbea3988fe1d3dda1b984fd946d235f523dc7fe","3d03174a2df2e38b26a355ba510ee9f8b5e81195c882e2c5c4807fc92c82f719","2f069754dfc26f0ccfee718ab20bed6e36fef200b85f65f871c4ead4c2dddc64","f63e50b5b425d9dd4bf6edf8c5bd9fb11f849dc289de681b31400e4c91e8106e"};
 V midpoint;int k=0;
 for(int f=1;f<=380;f++){tick(x,f);tick(y,f);tick(z,f);
   if(f==155)midpoint=state(y);
   if(f==180||f==220||f==300||f==380){auto fx=framehash(x),fy=framehash(y);std::printf("%d off=%s on=%s\n",f,fx.c_str(),fy.c_str());std::fflush(stdout);assert(fx==expectedOff[k]&&fy==expectedOn[k]&&framehash(z)==fy);++k;}}
 assert(k==4&&state(z)==state(y));
 auto strict=state(x),yes=state(y);assert(!ciphernes_load_state(x,yes.data(),yes.size())&&state(x)==strict);
 assert(!ciphernes_load_state(y,strict.data(),strict.size())&&state(y)==yes);
 assert(ciphernes_load_state(y,midpoint.data(),midpoint.size()));for(int f=156;f<=380;f++)tick(y,f);
 assert(framehash(y)==expectedOn[3]&&state(y)==yes);
 ciphernes_reset_hard(y);assert(scene(y,180).image==expectedOn[0]);ciphernes_reset_soft(y);assert(profile(y)==4);
 ciphernes_set_compatibility_mode(y,0);assert(!profile(y)&&scene(y,180).image==expectedOff[0]);
 for(size_t i:{size_t(8),size_t(4600)}){auto changed=v;changed[i]^=1;install(z,changed,av[1]);assert(!profile(z));}
 auto extra=v;extra.push_back(0);install(z,extra,av[1]);assert(!profile(z));
 install(y,n,"Matrixz Chess.nes");install(z,n,"Matrixz Chess.nes");assert(!profile(y)&&!profile(z));auto yn=scene(y,180),zn=scene(z,180);
 // The two handles above intentionally ran different programs before removal.
 // AccuracyCoin records the previous console palette as part of its power-on
 // report. Only those recorded bytes may differ after such unequal histories.
 assert(yn.image==zn.image && yn.pcm==zn.pcm);
 auto ys=state(y),zs=state(z);assert(ys.size()==zs.size()&&ys.size()>22+0x360);
 std::vector<size_t>deltas;for(size_t i=0;i<ys.size();++i)if(ys[i]!=zs[i])deltas.push_back(i);
 assert((deltas==std::vector<size_t>{22+0x351,22+0x353,22+0x356,22+0x357}));
 // Now compare unlisted OFF vs ON after exactly matched prior cartridge traffic,
 // including an actually rendered opt-in chessboard (not just an unloaded ROM).
 auto aa=fresh(),bb=fresh();auto*u=aa.get(),*w=bb.get();
 for(auto*h:{u,w}){assert(ciphernes_set_power_on_ram_profile(h,CIPHERNES_RAM_POWER_ZERO)&&ciphernes_set_compatibility_mode(h,1));install(h,v,"renamed.nes");}
 for(int f=1;f<=220;++f){tick(u,f);tick(w,f);}assert(state(u)==state(w)&&framehash(u)==expectedOn[1]);
 install(u,n,"renamed.nes");install(w,n,"renamed.nes");assert(!profile(u)&&!profile(w));
 assert(ciphernes_set_compatibility_mode(u,0));assert(state(u)==state(w));
 auto un=scene(u,180),wn=scene(w,180);assert(un.image==wn.image&&un.pcm==wn.pcm&&state(u)==state(w));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"anything.nes");assert(profile(z)==4&&scene(z,180).image==expectedOn[0]);
 std::puts("PASS: four strict and opt-in original images, named file/renamed memory, input, state replay, replacement, negative hash and reset guards.");
}
