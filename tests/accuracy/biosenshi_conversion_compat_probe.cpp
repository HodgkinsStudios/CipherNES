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
static const Capture expected[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","a2e5e51e0e2ec6a86ed4c7f4f7e77b12b02568b19a6d8fc2d6b3e551fe343584"},
{180,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","42eb67b6ce39e6efa295afba0b1093e8aff07babb33d29517c9b76e024d7289d"},
{300,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d303ee7e0fe95fd74a9fa380a4888fb10026d3d9cb52e169fdcc8ba11bdf4d0e"},
{420,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","9c16754f2d680be90804967a319cab28487622dde93fe9bf12b79d07534ccfaf","6be2449a8ba01ac8cc0c6b79334dddf5f5c9355db289034256013b77bb812e8b"},
{600,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","5c2bd5bd73314f38925119b9b1b8e9a300d6650056bd85a9cb0e5e228e344281","a5db76738910d1928509b6ea31f230327f578c0b931b2ed44380414b67267090"},
{780,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","37abe11a56ba4071ea832dd1b755e8e5a538eebad3d3387cd6f88afa613abae7","7b5436e7feb95186da35682d1eabb1e74226d6a862b8447d611e9e23a6b51ea7"},
{900,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","31b5dd79af791302de81ecb4655d1715682e6ddb2f65c8323c9dc1d4a3679035","a836395cb98c46a569a61b1c573e639ac5e15444bbdc5a76e8333111c3bdd555"},
{1050,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","31b5dd79af791302de81ecb4655d1715682e6ddb2f65c8323c9dc1d4a3679035","d214db8bdf475f355d0a1e551a65f0ae8903e5c82fcd53decae69fcd5e6104c0"},
{1200,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","2a4be35407997998ede7540930f743981e4932d5e6c38e5cff27e0bd45421c35","36bbf88167351e8ffa8d11608c9971508d6f5980a5463561d426fb769142986a"},
{1320,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","e37fc24637f203a97fe50d79db6c74a2ce016dc0f6d38d053d74239d795a1a7f","36686810b4a3a5190e2e0c3def78abc62273b14106482cd86fbf9435a9942023"},
{1500,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","6f63141aa4acc7af2d2fb2df82bbd53ff2110e0fa3f9d6bb702ddf8c29460b17","ac25987e8b9d3fd946b4f3a9227587c3c469120867d380deb96321dba956ba72"},
{1800,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","d0e0a6dca8ff69d4af53615ffabc0d891a45dd167bc88089ece7f67d7398a725","6f4c335808a736a7b849afee5f02f70d7dbf8ad4d11846f3f395bc42223a5c67"},
{2100,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","08fcae4a08f4ba2cb1891e18e4f567f1c6eb56227e3751e29789c42d943eaf18","1511906d7df092eefe13a29bd88007357b531a6eab99166597f79a7c8f59b7fd"},
{2400,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","cebae1b6c9118f3f07f44518468e1c2cc7c932fbb599f3ca88cc3b6ebfd88f40","5c05caa434d16716b815667ca694fb06da6c2a164eedce4d3abf0b19bfe68251"},
{3000,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","3dd8ae8e2af14b408c3353fb5b4b8e406cdb33e6e49ede3b211a900bf157e9c1","3213022ca890a4eadce858da099e7cae8de9b4a63baec29528f41ae0b62950a5"}};

static void tick(CIPHERNES_Handle*h,int f,std::vector<int16_t>*pcm=nullptr){
 unsigned b=0;if(f%300>=240&&f%300<244)b=CIPHERNES_BTN_START;if(f%540>=350&&f%540<355)b=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t buf[8192];int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0){if(pcm)pcm->insert(pcm->end(),buf,buf+n);}
}
int main(int ac,char**av){
 assert(ac==4&&ciphernes_compatibility_entry_count()==16);auto v=read(av[1]),retail=read(av[2]),n=read(av[3]);assert(v.size()==262672);
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,-1));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"changed-name.nes");assert(!profile(x)&&profile(y)==8&&profile(z)==8);
 std::vector<int16_t> pcm[3];int i=0;V mid;
 for(int f=1;f<=3000;++f){int j=0;for(auto*h:{x,y,z})tick(h,f,&pcm[j++]);if(f==1200)mid=state(y);
  if(f!=expected[i].frame)continue;const auto &p=expected[i++];j=0;for(auto*h:{x,y,z}){assert(framehash(h)==(j?p.onV:p.offV));assert(ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm[j].data()),pcm[j].size()*2)==(j?p.onA:p.offA));++j;}}
 assert(i==16&&state(y)==state(z));const auto sy=state(y),sx=state(x);
 assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx&&!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=1201;f<=3000;++f)tick(y,f);assert(state(y)==sy);
 install(z,retail,"Bio Senshi Dan.nes");auto native=state(z);assert(!profile(z)&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==native);
 ciphernes_reset_hard(y);assert(profile(y)==8);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].onV);ciphernes_reset_soft(y);assert(profile(y)==8);assert(scene(y,420).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].offV);
 for(size_t pos:{size_t(8),size_t(96),size_t(32900),size_t(255000)}){V copy=v;copy[pos]^=1;install(z,copy,av[1]);assert(!profile(z));}
 V larger=v;larger.push_back(0);install(z,larger,av[1]);assert(!profile(z));
 auto l=fresh(),r=fresh();auto*u=l.get(),*t=r.get();for(auto*h:{u,t}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"last.nes");tick(h,1);install(h,n,av[1]);assert(!profile(h));}
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(t));auto aa=scene(u,180),bb=scene(t,180);assert(aa.image==bb.image&&aa.pcm==bb.pcm&&state(u)==state(t));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"renamed.again.nes");assert(profile(z)==8);
 puts("PASS: 16 independent video and cumulative sound checks to 3000 frames each in strict file, optional file and anonymous image; retail/hash/length negatives; save-state isolation and replay; hard/soft reset, disable, unload, and unlisted parity.");
}
