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
 if(argc!=3)return 2;auto read=[](const char*name){std::ifstream f(name,std::ios::binary);return Bytes(std::istreambuf_iterator<char>(f),{});};Bytes raw=read(argv[1]),reference=read(argv[2]);
 assert(ciphernes_image::sha256(raw.data(),raw.size())=="8e37ddeb9385e106a7e7dce3f70bdb4a35404043616c29e78b0bca845cad3b0a" && ciphernes_image::sha256(reference.data(),reference.size())=="4a9c80ad1502cd2ca35899e534c4b6e34fc29f64bee86b4a663b0122bca0758f");
 auto*h=ciphernes_create();assert(h && !ciphernes_get_compatibility_mode(h));auto run=[&](int n){for(int i=0;i<n;i++)assert(ciphernes_run_frame_with_input(h,i>70?CIPHERNES_BTN_RIGHT:0,0));return picture(h);};auto cold=[&](const Bytes& v){assert(ciphernes_load_rom_image(h,v.data(),v.size(),"game.nes") && mapped(h)==189 && !ciphernes_active_compatibility_profile(h));return run(200);};
 assert(ciphernes_load_rom(h,argv[1]) && mapped(h)==189);auto a=run(200);assert(cold(reference)==a);assert(cold(raw)==a);
 uint32_t n=ciphernes_get_state_size(h);Bytes st(n);assert(n>0 && ciphernes_save_state(h,st.data(),n)==n);auto b=run(210);assert(ciphernes_load_state(h,st.data(),n) && run(210)==b);
 ciphernes_reset_hard(h);auto resetA=run(200);cold(reference);ciphernes_reset_hard(h);assert(run(200)==resetA);
 assert(ciphernes_set_compatibility_mode(h,1));assert(cold(raw)==a && cold(reference)==a);assert(ciphernes_set_compatibility_mode(h,0));assert(cold(raw)==a);ciphernes_destroy(h);
 std::puts("PASS file/memory, reference equivalence, hard reset, state replay and no optional profile.");}
