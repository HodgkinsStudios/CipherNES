// Private ROMs and state files are provided externally; output hashes only.
// capture: run 120 frames then save. resume: load that state instead.
// Both modes run 120 more frames and emit exact rolling video/PCM signatures.
#include "ciphernes_core.h"
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
static void mix(uint64_t& h,const void* data,size_t n){auto* p=static_cast<const uint8_t*>(data);for(size_t i=0;i<n;++i){h^=p[i];h*=1099511628211ull;}}
int main(int argc,char**argv){
 if(argc!=4)return 2;const bool capture=std::string(argv[1])=="capture";if(!capture&&std::string(argv[1])!="resume")return 2;
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[2]))return 3;
 int16_t pcm[4096];auto run=[&](int i,uint64_t* video,uint64_t* audio){if(!ciphernes_run_frame_with_input(h,i%120>=1&&i%120<=5?CIPHERNES_BTN_START:0,0))return false;int n;while((n=ciphernes_take_audio_samples_i16(h,pcm,4096))>0){if(audio)mix(*audio,pcm,n*sizeof(int16_t));}if(video)mix(*video,ciphernes_get_framebuffer(h),256*240*4);return true;};
 if(capture){for(int i=1;i<=120;++i)if(!run(i,nullptr,nullptr))return 4;std::vector<uint8_t>s(ciphernes_get_state_size(h));if(!s.size()||ciphernes_save_state_transient(h,s.data(),s.size())!=s.size())return 5;std::ofstream f(argv[3],std::ios::binary);f.write(reinterpret_cast<const char*>(s.data()),s.size());if(!f)return 5;}
 else{std::ifstream f(argv[3],std::ios::binary);std::vector<uint8_t>s((std::istreambuf_iterator<char>(f)),{});if(!ciphernes_load_state(h,s.data(),s.size()))return 6;}
 uint64_t video=14695981039346656037ull,audio=video;for(int i=121;i<=240;++i)if(!run(i,&video,&audio))return 4;
 std::printf("VIDEO %016llx AUDIO %016llx\n",(unsigned long long)video,(unsigned long long)audio);ciphernes_destroy(h);return 0;
}
