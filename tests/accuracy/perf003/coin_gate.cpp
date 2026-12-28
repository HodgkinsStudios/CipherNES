#include "ciphernes_core.cpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include "image_identity.h"
int main(int argc,char**argv){
 if(argc!=3)return 2;
 auto*h=ciphernes_create();
 if(!h||!ciphernes_set_compatibility_mode(h,atoi(argv[2]))||!ciphernes_load_rom(h,argv[1]))return 3;
 std::array<int16_t,4096>a{};
 for(int f=1;f<=6000;++f){if(!ciphernes_run_frame_with_input(h,f>=301&&f<=305?CIPHERNES_BTN_START:0,0))return 4;while(ciphernes_take_audio_samples_i16(h,a.data(),a.size())>0){}}
 std::array<uint8_t,2048>ram{};for(unsigned i=0;i<ram.size();++i)ram[i]=h->bus.cpuRead(i,true);
 unsigned total=0,pass=0,skip=0;for(unsigned i=0x403;i<=0x498;++i){if(i==0x418||i==0x421||i==0x464)continue; ++total; if(ram[i]==255)++skip;else if(ram[i]&1)++pass;else printf("FAIL_ADDRESS %04x %02x\n",i,ram[i]);}
 auto*frame=ciphernes_get_framebuffer(h);
 printf("COIN\t%u\t%u\t%u\nRAM\t%s\nRGB\t%s\n",total,pass,skip,ciphernes_image::sha256(ram.data(),ram.size()).c_str(),ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(frame),256*240*4).c_str());
 ciphernes_destroy(h);return total==147&&pass==147&&skip==0?0:5;
}
