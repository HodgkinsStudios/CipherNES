#include "ciphernes_core.cpp"
#include "image_identity.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
using Bytes=std::vector<uint8_t>;
static int mapped(CIPHERNES_Handle*h){assert(h && h->cart);return h->cart->mapperId();}
static std::string picture(CIPHERNES_Handle*h){return ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h)),256u*240u*4u);}
int main(int argc,char**argv){
 if(argc!=2)return 2;std::ifstream in(argv[1],std::ios::binary);Bytes raw((std::istreambuf_iterator<char>(in)),{});
 assert(raw.size()==655376u && ciphernes_image::sha256(raw.data(),raw.size())=="fcfbc8a00ef66d4021dbbbfa5d096cb0bd8e7181ec08c50f62daf51fcde928c0");
 auto*h=ciphernes_create();assert(h&&!ciphernes_get_compatibility_mode(h));assert(ciphernes_load_rom(h,argv[1])&&mapped(h)==23);
 auto load=[&](const Bytes&x,int m){assert(ciphernes_load_rom_image(h,x.data(),x.size(),"same-name.nes"));assert(mapped(h)==m&&!ciphernes_active_compatibility_profile(h));};
 load(raw,23);ciphernes_reset_hard(h);assert(mapped(h)==23);
 for(int i=0;i<100;i++)assert(ciphernes_run_frame_with_input(h,0,0));
 uint32_t n=ciphernes_get_state_size(h);assert(n>0);Bytes st(n);assert(ciphernes_save_state(h,st.data(),n)==n);
 auto run=[&]{for(int i=0;i<220;++i)assert(ciphernes_run_frame_with_input(h,i>150?CIPHERNES_BTN_RIGHT:0,0));return picture(h);};
 auto expected=run();assert(ciphernes_load_state(h,st.data(),n));assert(run()==expected);
 Bytes body=raw;body[121665]^=1;load(body,166); Bytes ext=raw;ext.push_back(0);load(ext,166);
 Bytes explicit166=raw;explicit166[7]|=8;explicit166[8]=0;load(explicit166,166);
 Bytes other=raw;other[6]^=1;load(other,166);ciphernes_reset_hard(h);assert(mapped(h)==166);
 Bytes canonical=raw;canonical[6]=0x70;canonical[7]=0x10;load(canonical,23);
 assert(ciphernes_set_compatibility_mode(h,1));load(body,166);load(raw,23);assert(ciphernes_set_compatibility_mode(h,0));load(body,166);load(raw,23);
 assert(ciphernes_image::sha256(raw.data(),raw.size())=="fcfbc8a00ef66d4021dbbbfa5d096cb0bd8e7181ec08c50f62daf51fcde928c0");ciphernes_destroy(h);
 std::puts("PASS file/memory identity, genuine 23 control, reset, save replay, opt-in independence, one-byte/header/appended data/NES2 negatives and reload isolation");}
