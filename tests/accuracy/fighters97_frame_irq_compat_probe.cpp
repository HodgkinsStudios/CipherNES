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
// with one real CPU-bus write before the first tick in the assisted case.
static const Capture expected0[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","38bca8b7e28959fe13ab013d6d3df3ae81cd3e40467b4d15ae5fc157f310ff9f","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096"},
{180,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","077140b8901f2ce7ad9402306c9f3df4e68a4c4983e9c4d13d229859062d03e5","e94eee805b2a36be76d4f956ad3f17201a0ec507c2d5edebd200c56ca1baca5c"},
{300,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","f1a1ef136a173ba445d75be7512ac48c76ad77ea39f07d5b8798f5f8037819dc"},
{420,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","c7a536188bdf3bd6bb6f936199dcbd81dea9e5ff064a91a393ba863a037384fb","9c2288722ff9dc7213cdbf8fe0a4008d0745d95bd3e059b48beaa75483bad7b6"},
{600,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","40e4afe767cfa61a9224ce5245dd0134fc36b3f7ba0d0c789738cd408706b0ac","be6262f40149c2caee92601d240469380b4e4407f85e7b45701b533668b618fa"},
{780,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","ebfc74f8e8cc7cb217bc3bd4bff8dde286d10c7c5aa3beab671923141f34c15b","5495e45585663bf6d7b650df37768b66562fa2aeaa1a9a30e3405a0b33ad469e"},
{900,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","28d28754a5031fdd8edb63b9aa3d9f1f0b7ad3468738e8dc0af168a36d6881e2","b0f6e13c807141073f93e7def9de5cb2bc03a25044c45b29e2e0573c7a9c52b4"},
{1050,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","08e59ca7b4a1e2ae4f9714ae2cf4d2d848af155cd926ff6b668a4cad4071ab0b"},
{1200,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","8641eeba6ef173d740944c2e2880cb8d0bb2fa80962b85f37f8d5798c79ed8a4"},
{1320,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","6f28e0fd948b9e2e16db07357b1bf7938ddf9dd25a7949933ecc49c8e6edc63d"},
{1500,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","da44dcd167c66150965df6901e2912567e5a357a0850f29d03b79bcec1addc72","25f632487d9f2681781fc2b6fd38f90b91ad6f8b1d5865fb96c266590bb3dbc2"},
{1800,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","5613be12a993e22d25f2d819031a6c47c71cb973679eebaffe898f545e9bf176","52cef93beb35f6410bbe5ecf42ede083385cdcdf11701741a65a22feae9422f4"},
{2100,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","33a529f5007758bd28e8a5a4643ec51f5fc8340174eb6f3ad23c0a909cc72d99","163fba6d7e1fe096ab61bda34b2984551c214904578c1ae1184afda4ab7f0d31"},
{2400,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","328e07814cebc1165db22e5782f5c0b483efcadfb511517322c8a57466206615","7adb8ed4e8afc8cb1b04af004b40f3dba551f5208e869f37359b00bffab069fa"},
{3000,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","bc8f8e6e41208f430415440184c4ea4fd74fde1e56332fb848b2e2d01e6cf9ac","d519bb47c18e36a87f30837507af6907eb39fe067a0ed1ff651e5912117a3171"}};
static const Capture expected1[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","38bca8b7e28959fe13ab013d6d3df3ae81cd3e40467b4d15ae5fc157f310ff9f","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096"},
{180,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","077140b8901f2ce7ad9402306c9f3df4e68a4c4983e9c4d13d229859062d03e5","e94eee805b2a36be76d4f956ad3f17201a0ec507c2d5edebd200c56ca1baca5c"},
{300,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","f1a1ef136a173ba445d75be7512ac48c76ad77ea39f07d5b8798f5f8037819dc"},
{420,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","df32381ab2fdc571c76cd988c253637a4f68ab5847cfc8aeb48c3ac49a0fa6ee","9c2288722ff9dc7213cdbf8fe0a4008d0745d95bd3e059b48beaa75483bad7b6"},
{600,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","abda6309e186c2b1874be55177c3129833ff163e36c4eb50e98377fa6880def8","be6262f40149c2caee92601d240469380b4e4407f85e7b45701b533668b618fa"},
{780,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","ebfc74f8e8cc7cb217bc3bd4bff8dde286d10c7c5aa3beab671923141f34c15b","5495e45585663bf6d7b650df37768b66562fa2aeaa1a9a30e3405a0b33ad469e"},
{900,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","28d28754a5031fdd8edb63b9aa3d9f1f0b7ad3468738e8dc0af168a36d6881e2","b0f6e13c807141073f93e7def9de5cb2bc03a25044c45b29e2e0573c7a9c52b4"},
{1050,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","08e59ca7b4a1e2ae4f9714ae2cf4d2d848af155cd926ff6b668a4cad4071ab0b"},
{1200,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","8641eeba6ef173d740944c2e2880cb8d0bb2fa80962b85f37f8d5798c79ed8a4"},
{1320,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","443d1ed9a257a96b941acccb5531a07cfc56ee961b8a6e8ee874c3cc6a91d731","6f28e0fd948b9e2e16db07357b1bf7938ddf9dd25a7949933ecc49c8e6edc63d"},
{1500,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","da44dcd167c66150965df6901e2912567e5a357a0850f29d03b79bcec1addc72","25f632487d9f2681781fc2b6fd38f90b91ad6f8b1d5865fb96c266590bb3dbc2"},
{1800,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","5613be12a993e22d25f2d819031a6c47c71cb973679eebaffe898f545e9bf176","52cef93beb35f6410bbe5ecf42ede083385cdcdf11701741a65a22feae9422f4"},
{2100,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","33a529f5007758bd28e8a5a4643ec51f5fc8340174eb6f3ad23c0a909cc72d99","163fba6d7e1fe096ab61bda34b2984551c214904578c1ae1184afda4ab7f0d31"},
{2400,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","328e07814cebc1165db22e5782f5c0b483efcadfb511517322c8a57466206615","7adb8ed4e8afc8cb1b04af004b40f3dba551f5208e869f37359b00bffab069fa"},
{3000,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","bc8f8e6e41208f430415440184c4ea4fd74fde1e56332fb848b2e2d01e6cf9ac","d519bb47c18e36a87f30837507af6907eb39fe067a0ed1ff651e5912117a3171"}};

static void tick(CIPHERNES_Handle*h,int f,std::vector<int16_t>*pcm=nullptr){
 unsigned b=0;if(f%300>=240&&f%300<244)b=CIPHERNES_BTN_START;if(f%540>=350&&f%540<355)b=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t buf[8192];int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0){if(pcm)pcm->insert(pcm->end(),buf,buf+n);}
}
int main(int ac,char**av){
 assert(ac==5);const int id=std::atoi(av[4]);assert(id==10||id==11);const auto* expected=id==10?expected0:expected1;assert(ciphernes_compatibility_entry_count()==16);auto v=read(av[1]),retail=read(av[2]),n=read(av[3]);assert(v.size()==393232);
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,-1));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"changed-name.nes");assert(!profile(x)&&profile(y)==id&&profile(z)==id);
 std::vector<int16_t> pcm[3];int i=0;V mid;
 for(int f=1;f<=3000;++f){int j=0;for(auto*h:{x,y,z})tick(h,f,&pcm[j++]);if(f==1200)mid=state(y);
  if(f!=expected[i].frame)continue;const auto &p=expected[i++];j=0;for(auto*h:{x,y,z}){assert(framehash(h)==(j?p.onV:p.offV));assert(ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm[j].data()),pcm[j].size()*2)==(j?p.onA:p.offA));++j;}}
 assert(i==16&&state(y)==state(z));const auto sy=state(y),sx=state(x);
 assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx&&!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=1201;f<=3000;++f)tick(y,f);assert(state(y)==sy);
 install(z,retail,"King of Fighters.nes");auto native=state(z);assert(!profile(z)&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==native);
 ciphernes_reset_hard(y);assert(profile(y)==id);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].onV);ciphernes_reset_soft(y);assert(profile(y)==id);assert(scene(y,420).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].offV);
 for(size_t pos:{size_t(8),size_t(96),size_t(32900),size_t(255000)}){V copy=v;copy[pos]^=1;install(z,copy,av[1]);assert(!profile(z));}
 V larger=v;larger.push_back(0);install(z,larger,av[1]);assert(!profile(z));
 auto l=fresh(),r=fresh();auto*u=l.get(),*t=r.get();for(auto*h:{u,t}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"last.nes");tick(h,1);install(h,n,av[1]);assert(!profile(h));}
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(t));auto aa=scene(u,180),bb=scene(t,180);assert(aa.image==bb.image&&aa.pcm==bb.pcm&&state(u)==state(t));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"renamed.again.nes");assert(profile(z)==id);
 puts("PASS: 16 independent video and cumulative sound checks to 3000 frames each in strict file, optional file and anonymous image; retail/hash/length negatives; save-state isolation and replay; hard/soft reset, disable, unload, and unlisted parity.");
}
