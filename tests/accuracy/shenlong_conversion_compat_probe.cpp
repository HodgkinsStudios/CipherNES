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
// Independent audiovisual references were measured from the unmodified emulator,
// with independently selected work RAM and graphics write-gate wiring.
static const Capture expected0[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","4e422bf89ced15874274b092e216a0d5754085d52981ca824c51967a04c84078","d75c3a8649cb3bea28204f74ddef2afbdbd0fb2282b0e36a6f7edf3ad91e507f"},
{180,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","4e422bf89ced15874274b092e216a0d5754085d52981ca824c51967a04c84078","56e1889665e645164d87798999a058fd08f16f9b0bf76e4e230480aeb8dbec7b"},
{300,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","54656417063e684b7beb5ed909ac7cb9eac2eac4ff0ddf46bc4a1bd8d8a76d09","ade90fa1f1746e1a228b238bb00bd858e87085c9fa5afc56900e3a636cb4b030"},
{420,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","54656417063e684b7beb5ed909ac7cb9eac2eac4ff0ddf46bc4a1bd8d8a76d09","501db513a5602172e74eb5516b69c890e80c0fce9652d19a658d406a6124d0d6"},
{600,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","32207c1951eff7b5fb440303528a360d3c7f53a1371ce5e3b0b18bc33b05541a","5f98119cda5f6d5e46c91d8dcaf4f6169e59861e28f6e6e2fa493007550c11d9"},
{780,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","e78bd6cab5ac1ba6004564bd1df1ce0e88b5dcf5c4d40b1c6c1208fdd0ae0c4b","1c62f5ed955e78033dadfabf7ee13975c94ad5f3bc1f9cf37345d8c39f3e512d"},
{900,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","09ccb4c276662d798d8f0d084ea604411dfd868721d52aed6222d9d3a8d09b89","da0bc4b94e9ac26cf6ae6fe5f826155a8a8ba9a8945ab2ef8efb10a0cf33b47d"},
{1050,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","c4f1345334bfd872a95a816336669c0f49f258f251682d6de795a783161b6034","66808603085774119d31eeb1e513a91e2bd302301fd9eeb94703d39ef3fc9470"},
{1200,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","cf2d73b0fcba05154a0450be301b2745c7372f95fba488abe7fd8143b7d87c53","134c99a6018a7698c84953de5ef5091e3846dadc6d0cb6ee7cf09c2e9ca3b960"},
{1320,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","400f440dc5a3de0ad6baef4b334581076fa3155b0dcf15ef4db685dc6c751410","81feb6cc6f3611933001b1afd0858c96df41d0129110456ce67bb0c2c80a4bb9"},
{1500,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","41af3719eb67c65322e1269f460234ae642ea6ecc9b6485ddb022ef6eb5cfb03"},
{1800,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","76efa7b7b8c9e834475becd8f288af5f0aff3893a8681e96075056b529e1ba8a","346d80d37478592b733960c48bf9b6a729c216f30e516af5ebf8a89fc930b78d"},
{2100,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","9999d850e56755d017049adf7f5af9c0bbae57cdc2fd0f95ce17ae8f100d1db3","b457e1a4513810a07acea70ec521c1149082f07197477bb37cf971e9aafa4a0a"},
{2400,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","82bee83dfa080347cabc4b4552317bf5d2d41777427f98e79cb5c197ca9a4ca4","76ea12bd8373e65c1ea38e8ff8e427419f0436d399b2e54622ecda9deb7f7485"},
{3000,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","025c4ef9690c7914dd3849e97545accb08419d633506ecab54691548d731f355","01633a5307aa4adc6aae600259f202a52a68556b065cabfcbd909b289215985e"}};
static const Capture expected1[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","4e422bf89ced15874274b092e216a0d5754085d52981ca824c51967a04c84078","d75c3a8649cb3bea28204f74ddef2afbdbd0fb2282b0e36a6f7edf3ad91e507f"},
{180,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","4e422bf89ced15874274b092e216a0d5754085d52981ca824c51967a04c84078","56e1889665e645164d87798999a058fd08f16f9b0bf76e4e230480aeb8dbec7b"},
{300,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","54656417063e684b7beb5ed909ac7cb9eac2eac4ff0ddf46bc4a1bd8d8a76d09","ade90fa1f1746e1a228b238bb00bd858e87085c9fa5afc56900e3a636cb4b030"},
{420,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","54656417063e684b7beb5ed909ac7cb9eac2eac4ff0ddf46bc4a1bd8d8a76d09","501db513a5602172e74eb5516b69c890e80c0fce9652d19a658d406a6124d0d6"},
{600,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","32207c1951eff7b5fb440303528a360d3c7f53a1371ce5e3b0b18bc33b05541a","5f98119cda5f6d5e46c91d8dcaf4f6169e59861e28f6e6e2fa493007550c11d9"},
{780,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","e78bd6cab5ac1ba6004564bd1df1ce0e88b5dcf5c4d40b1c6c1208fdd0ae0c4b","1c62f5ed955e78033dadfabf7ee13975c94ad5f3bc1f9cf37345d8c39f3e512d"},
{900,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","09ccb4c276662d798d8f0d084ea604411dfd868721d52aed6222d9d3a8d09b89","da0bc4b94e9ac26cf6ae6fe5f826155a8a8ba9a8945ab2ef8efb10a0cf33b47d"},
{1050,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","c4f1345334bfd872a95a816336669c0f49f258f251682d6de795a783161b6034","66808603085774119d31eeb1e513a91e2bd302301fd9eeb94703d39ef3fc9470"},
{1200,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","cf2d73b0fcba05154a0450be301b2745c7372f95fba488abe7fd8143b7d87c53","134c99a6018a7698c84953de5ef5091e3846dadc6d0cb6ee7cf09c2e9ca3b960"},
{1320,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","400f440dc5a3de0ad6baef4b334581076fa3155b0dcf15ef4db685dc6c751410","81feb6cc6f3611933001b1afd0858c96df41d0129110456ce67bb0c2c80a4bb9"},
{1500,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","41af3719eb67c65322e1269f460234ae642ea6ecc9b6485ddb022ef6eb5cfb03"},
{1800,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","76efa7b7b8c9e834475becd8f288af5f0aff3893a8681e96075056b529e1ba8a","346d80d37478592b733960c48bf9b6a729c216f30e516af5ebf8a89fc930b78d"},
{2100,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","9999d850e56755d017049adf7f5af9c0bbae57cdc2fd0f95ce17ae8f100d1db3","b457e1a4513810a07acea70ec521c1149082f07197477bb37cf971e9aafa4a0a"},
{2400,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","82bee83dfa080347cabc4b4552317bf5d2d41777427f98e79cb5c197ca9a4ca4","76ea12bd8373e65c1ea38e8ff8e427419f0436d399b2e54622ecda9deb7f7485"},
{3000,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","025c4ef9690c7914dd3849e97545accb08419d633506ecab54691548d731f355","01633a5307aa4adc6aae600259f202a52a68556b065cabfcbd909b289215985e"}};
static void tick(CIPHERNES_Handle*h,int f,std::vector<int16_t>*pcm=nullptr){
 unsigned b=0;if(f%300>=240&&f%300<244)b=CIPHERNES_BTN_START;if(f%540>=350&&f%540<355)b=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t buf[8192];int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0){if(pcm)pcm->insert(pcm->end(),buf,buf+n);}
}
int main(int ac,char**av){
 assert(ac==6);const int id=std::atoi(av[4]);assert(id==15||id==16);const auto* expected=id==15?expected0:expected1;assert(ciphernes_compatibility_entry_count()==16);auto v=read(av[1]),retail=read(av[2]),n=read(av[3]);assert(v.size()==(id==15?164368u:268216u));
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,-1));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"changed-name.nes");assert(!profile(x)&&profile(y)==id&&profile(z)==id);
 std::vector<int16_t> pcm[3];int i=0;V mid;
 for(int f=1;f<=3000;++f){int j=0;for(auto*h:{x,y,z})tick(h,f,&pcm[j++]);if(f==1200)mid=state(y);
  if(f!=expected[i].frame)continue;const auto &p=expected[i++];j=0;for(auto*h:{x,y,z}){assert(framehash(h)==(j?p.onV:p.offV));assert(ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm[j].data()),pcm[j].size()*2)==(j?p.onA:p.offA));++j;}}
 assert(i==16&&state(y)==state(z));const auto sy=state(y),sx=state(x);
 assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx&&!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=1201;f<=3000;++f)tick(y,f);assert(state(y)==sy);
 install(z,retail,"Dragon Ball - Shen Long no Nazo.nes");auto native=state(z);assert(!profile(z)&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==native);
 ciphernes_reset_hard(y);assert(profile(y)==id);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].onV);ciphernes_reset_soft(y);assert(profile(y)==id);assert(scene(y,420).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].offV);
 for(size_t pos:{size_t(8),size_t(96),size_t(32900),size_t(164300)}){V copy=v;copy[pos]^=1;install(z,copy,av[1]);assert(!profile(z));}
 if(id==16){V tail=v;tail.back()^=1;install(z,tail,av[1]);assert(!profile(z));V smaller(v.begin(),v.begin()+164368);install(z,smaller,av[1]);assert(!profile(z));}
 V larger=v;larger.push_back(0);install(z,larger,av[1]);assert(!profile(z));
 auto l=fresh(),r=fresh();auto*u=l.get(),*t=r.get();for(auto*h:{u,t}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"last.nes");tick(h,1);install(h,n,av[1]);assert(!profile(h));}
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(t));auto aa=scene(u,180),bb=scene(t,180);assert(aa.image==bb.image&&aa.pcm==bb.pcm&&state(u)==state(t));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"renamed.again.nes");assert(profile(z)==id);
 auto neg0=fresh(),neg1=fresh();assert(ciphernes_set_compatibility_mode(neg1.get(),1));int negStrict=ciphernes_load_rom(neg0.get(),av[5]),negEnabled=ciphernes_load_rom(neg1.get(),av[5]);assert(negStrict==negEnabled&&!profile(neg0.get())&&!profile(neg1.get()));
 puts("PASS: 16 independent video and cumulative sound checks to 3000 frames each in strict file, optional file and anonymous image; retail/hash/length negatives; save-state isolation and replay; hard/soft reset, disable, unload, and unlisted parity.");
}
