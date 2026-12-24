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

struct Capture {int frame; const char *offV,*offA,*onV,*onA;};
// Generated from the unchanged reference core: supplied strict cartridge and
// independently declared legacy RAM wiring, using the identical program bytes.
static const Capture expected[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","4e52e75827899b29fc531ddfab279e4aff5a313644ce6654137c19225d4b6651"},
{180,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d1a0fedee93bfc10b10c66642aa59734f3c12e0885868ac43b42ae7ecb5873b8","ecb829bfcdce6c24f632b65314898fff4d09fc4b9cf5a264f8e861dcc3c3f298","fc8fea69ebd532dba0f19d4b45ee82fb94c77a9884da89ddec67ec9184f73926"},
{300,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","55b2723d15006eb5019ee1168006d4fe89a81ac001f52d3bd481480230f5a507","2522e758e2eae1a43356e56631eedba2517970cebc0f60a4ebc4ea7ef53ce9f4","27b06ec3b4967366df8d0b4f7a87719b790940c46e5056ccd8889a36a31ba2d9"},
{420,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","9a6ee6971f52c14ac9952af54d23b92dd43d212d65a21bce56c349fcaac028cd","e5e5a138f7b2dcb37da91a446d16da27ae8963c3a080329e40e44862d391a1d7","62d6fa570dfadd0db7dea43a2d3eeae416cf078cea659593448c3eadd44376c7"},
{600,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","c1e75f193124f9476ab0ad67475fb1cd9f7b526c33fe9360b21867da4abbaff1","b231f89165bfa181dee5d3874dff6b443bb36c802fce2854beb85d8a3759699e","b94f876624a831a14737790678051cbddacbd4a2f5dad3604a70fa7c43159d35"},
{780,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","813f649189dd3461fd925534ed336eb120a8dfde15830dd255adf39891eedf27","696c7f03639471f5dd0c99bb7c2ccb8ebac34ca3629e73de1cb582d73522fc8d","8eac33f52dde5e2668999b34c74ee641a38b9b9b9b793a735fa5916d1ea19ea5"},
{900,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","cdf807e44f316d8846db7f92b9d46c2e5b38251320975b7478dce2ab7df1043d","5c5cba61383a044c0219787e95f94abd6cf3c084f78f7ef47d9f3a75d65dd819","1b9ef469bfe505dba58385e5444309ad4c4414d9d2ac70f4158b2e65ac437b44"},
{1050,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","7963098409cacf5576a489bda7774a556678904a8c6de03c354eb6156bfd5cb2","5c5cba61383a044c0219787e95f94abd6cf3c084f78f7ef47d9f3a75d65dd819","41d0087bd909a362f458f03ed96a44f60d6c5b79cf8b8a29101e72293f924ce2"},
{1200,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","1b120e4300fc586b4f04b099a80172352f0166562df68a1f81de207fd01ffed7","5c5cba61383a044c0219787e95f94abd6cf3c084f78f7ef47d9f3a75d65dd819","c48899b3faa90143525c16c38dd5ddabee81c7f7ff5f9877546319f3f87637f9"},
{1320,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","eb51d8527d860a3a1e81dcd54c7834914d07b6de7cc7d18c599638ad98ca0ed0","5c5cba61383a044c0219787e95f94abd6cf3c084f78f7ef47d9f3a75d65dd819","452a8bd954d1c060277fad2a896b0d745d609459b628f75298472ec19b65a84d"},
{1500,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","fbcc18871d7aef332b30fbf768dfebb2cff64a4a2297aaf60e8ffaec160dc9fb","e5ed602a5aad6b7eba51ff6a4c73e39c27dac688b62a32efa99e830dcb2a3976","598269a6349b122896e4580c553bd5febf8ddd38db2178d24b7d1a6aef46f5c8"},
{1800,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","914708b506115ce795f937e684bc7152fa32c630685f5178bd0dbcd1bf839264","ed0c70a7d46a90b872349cb807d38c5d2dea720fdadb91282f9196e0971827cb","6106e6ec8607dd07093253cd27542f37c829b14d30c6cb25a38adba5091726b6"},
{2100,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","4994522aced24900875277c6c1b9942fff9d7ce8dd2edd265a072b166ac347b7","6b439b8e4b923d9c9f89eefab5dfe472582ca0c1d0c4e5a54921f8d804bc6e79","8a4dad548ef19cd92370340699a2a01725048dffd52abc04e10605d963b6125f"},
{2400,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","0ea7d1b8eb9bba855f1550219f35b0af20ae7ea432ec14daab097c83e374549c","b6ba027b4589e812545bdc7870e628e836fa9b1bc06d750c2671a6c7d9bcc8b7","d37e3f4b3c6eb0ed96d9779792092c95300eca58f981cd0316f0f6d01dba4197"},
{3000,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","2934252b1db5ce393bf0f390dde4416f4e703e5f0a2ce4fedf1d02fe3bcbe28c","7b7ff2d49f54c09d2b8f29dddf646ae63de4f70f2fd4658fa2fb6594b4f16123","3e0ad098de840162a77878cf13cbd3f19b03f9fe48722803b3d7e3b390fd6b11"}};

static void tick(CIPHERNES_Handle*h,int f,std::vector<int16_t>*pcm=nullptr){
 unsigned b=0;if(f%300>=240&&f%300<244)b=CIPHERNES_BTN_START;if(f%540>=350&&f%540<355)b=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t buf[8192];int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0){if(pcm)pcm->insert(pcm->end(),buf,buf+n);}
}
int main(int ac,char**av){
 assert(ac==4&&ciphernes_compatibility_entry_count()==16);auto v=read(av[1]),retail=read(av[2]),n=read(av[3]);assert(v.size()==524304);
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,-1));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"changed-name.nes");assert(!profile(x)&&profile(y)==9&&profile(z)==9);
 std::vector<int16_t> pcm[3];int i=0;V mid;
 for(int f=1;f<=3000;++f){int j=0;for(auto*h:{x,y,z})tick(h,f,&pcm[j++]);if(f==1200)mid=state(y);
  if(f!=expected[i].frame)continue;const auto &p=expected[i++];j=0;for(auto*h:{x,y,z}){assert(framehash(h)==(j?p.onV:p.offV));assert(ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm[j].data()),pcm[j].size()*2)==(j?p.onA:p.offA));++j;}}
 assert(i==16&&state(y)==state(z));const auto sy=state(y),sx=state(x);
 assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx&&!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=1201;f<=3000;++f)tick(y,f);assert(state(y)==sy);
 install(z,retail,"Subor education.nes");auto native=state(z);assert(!profile(z)&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==native);
 ciphernes_reset_hard(y);assert(profile(y)==9);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].onV);ciphernes_reset_soft(y);assert(profile(y)==9);assert(scene(y,420).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].offV);
 for(size_t pos:{size_t(8),size_t(96),size_t(32900),size_t(255000)}){V copy=v;copy[pos]^=1;install(z,copy,av[1]);assert(!profile(z));}
 V larger=v;larger.push_back(0);install(z,larger,av[1]);assert(!profile(z));
 auto l=fresh(),r=fresh();auto*u=l.get(),*t=r.get();for(auto*h:{u,t}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"last.nes");tick(h,1);install(h,n,av[1]);assert(!profile(h));}
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(t));auto aa=scene(u,180),bb=scene(t,180);assert(aa.image==bb.image&&aa.pcm==bb.pcm&&state(u)==state(t));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"renamed.again.nes");assert(profile(z)==9);
 puts("PASS: 16 independent video and cumulative sound checks to 3000 frames each in strict file, optional file and anonymous image; retail/hash/length negatives; save-state isolation and replay; hard/soft reset, disable, unload, and unlisted parity.");
}
