// Original-ROM checkpoint compatibility probe. ROMs and states are supplied privately.
#include "ciphernes_core.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
static uint64_t hash(uint64_t h,const void* p,size_t n){auto b=static_cast<const uint8_t*>(p);for(size_t i=0;i<n;++i)h=(h^b[i])*1099511628211ull;return h;}
struct Digest {uint64_t video=14695981039346656037ull,audio=14695981039346656037ull,samples=0;};
static bool frame(CIPHERNES_Handle*h,unsigned i,Digest&d){unsigned b=0;if(i>=301&&i<=305)b=CIPHERNES_BTN_START;if(i>=601&&i<=605)b=CIPHERNES_BTN_A;if(i>=901&&i<=905)b=CIPHERNES_BTN_START;if(i>=1201&&i<=1205)b=CIPHERNES_BTN_A;if(i>=1300&&i<=1450)b=CIPHERNES_BTN_RIGHT;if(i>=1500&&i<=1510)b=CIPHERNES_BTN_A;if(!ciphernes_run_frame_with_input(h,b,0))return false;d.video=hash(d.video,ciphernes_get_framebuffer(h),256*240*4);int16_t audio[4096];int n;while((n=ciphernes_take_audio_samples_i16(h,audio,4096))>0){d.audio=hash(d.audio,audio,n*sizeof(int16_t));d.samples+=n;}return true;}
int main(int argc,char**argv){if(argc!=4)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;std::string mode=argv[2];std::vector<uint8_t>s;Digest startup;
 if(mode=="write"){for(unsigned i=1;i<=1200;++i)if(!frame(h,i,startup))return 4;s.resize(ciphernes_get_state_size(h));if(s.empty()||ciphernes_save_state_transient(h,s.data(),s.size())!=s.size())return 5;std::ofstream f(argv[3],std::ios::binary);f.write(reinterpret_cast<const char*>(s.data()),s.size());if(!f)return 6;}
 else if(mode=="read"){std::ifstream f(argv[3],std::ios::binary);s.assign(std::istreambuf_iterator<char>(f),{});if(s.empty()||!ciphernes_load_state(h,s.data(),s.size()))return 7;}
 else return 8;
 Digest branch;for(unsigned i=1201;i<=1380;++i)if(!frame(h,i,branch))return 9;
 if(!ciphernes_load_state(h,s.data(),s.size()))return 10;
 Digest replay;for(unsigned i=1201;i<=1380;++i)if(!frame(h,i,replay))return 11;
 if(branch.video!=replay.video||branch.audio!=replay.audio||branch.samples!=replay.samples)return 12;
 printf("PASS video=%016llx audio=%016llx samples=%llu replay_frames=180\n",(unsigned long long)branch.video,(unsigned long long)branch.audio,(unsigned long long)branch.samples);ciphernes_destroy(h);return 0;}
