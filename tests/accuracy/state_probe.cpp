// Public-API save-state replay diagnostic; no production changes.
#include "ciphernes_core.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
int main(int argc,char**argv){
 if(argc!=4)return 2; auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 auto run=[&](int n,int mask){int16_t audio[4096];for(int i=0;i<n;++i){if(!ciphernes_run_frame_with_input(h,mask,0))return false;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}return true;};
 std::string mode=argv[2];std::vector<uint8_t> st;
 if(mode=="read"){std::ifstream f(argv[3],std::ios::binary);st.assign(std::istreambuf_iterator<char>(f),{});if(st.empty()||!ciphernes_load_state(h,st.data(),st.size()))return 4;}
 else {if(!run(300,0))return 5;st.resize(ciphernes_get_state_size(h));auto n=ciphernes_save_state(h,st.data(),st.size());if(!n)return 6;st.resize(n);if(mode=="write"){std::ofstream f(argv[3],std::ios::binary);f.write(reinterpret_cast<const char*>(st.data()),st.size());if(!f)return 7;}}
 if(!run(5,CIPHERNES_BTN_START)||!run(55,0))return 8;
 std::array<uint32_t,256*240> fb{};std::copy_n(ciphernes_get_framebuffer(h),fb.size(),fb.begin());
 if(!ciphernes_load_state(h,st.data(),st.size())||!run(5,CIPHERNES_BTN_START)||!run(55,0)||!std::equal(fb.begin(),fb.end(),ciphernes_get_framebuffer(h)))return 9;
 std::printf("PASS exact post-restore framebuffer, %zu serialized bytes\n",st.size());ciphernes_destroy(h);return 0;
}
