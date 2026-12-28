#include "ciphernes_core.h"
#include "image_identity.h"
#include <array>
#include <vector>
#include <cstdio>
#include <cstdlib>
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;std::array<int16_t,4096>a;std::vector<uint8_t>pcm;for(int f=0;f<atoi(argv[2]);++f){if(!ciphernes_run_frame(h))return 4;int n;while((n=ciphernes_take_audio_samples_i16(h,a.data(),a.size()))>0){auto*p=reinterpret_cast<const uint8_t*>(a.data());pcm.insert(pcm.end(),p,p+n*2);}}printf("%zu\t%s\n",pcm.size()/2,ciphernes_image::sha256(pcm.data(),pcm.size()).c_str());ciphernes_destroy(h);}
