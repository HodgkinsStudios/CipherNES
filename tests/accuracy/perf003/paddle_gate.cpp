#include "ciphernes_core.cpp"
#include "image_identity.h"
#include <array>
#include <cstdio>
#include <cstdlib>
int main(int argc,char**argv){
 if(argc!=3)return 2;int mode=atoi(argv[2]);auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 std::array<int16_t,4096>a;
 auto run=[&](int n,int btn=0){for(int i=0;i<n;++i){if(!ciphernes_run_frame_with_input(h,btn,0))std::abort();while(ciphernes_take_audio_samples_i16(h,a.data(),a.size())>0){}}};
 auto report=[&](int pos,int fire){printf("%d\t%d",pos,fire);for(auto i:{0x03,0x13,0x19,0x1c,0x20,0x23,0x200,0x201,0x202,0x203})printf("\t%02x",h->bus.cpuRead(i,true));printf("\t%s\n",ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h)),256*240*4).c_str());};
 if(mode==3){run(90);report(-1,0);if(!ciphernes_set_vaus_connected(h,0,1))return 4;for(int pos:{161,257,385,481})for(int fire:{0,1}){if(!ciphernes_set_vaus_input(h,0,pos,fire))return 5;run(90);report(pos,fire);}}
 else if(mode==0){run(30);report(-1,0);run(3,CIPHERNES_BTN_A);report(-1,1);run(44,CIPHERNES_BTN_RIGHT);report(-1,0);run(70,CIPHERNES_BTN_LEFT);report(-1,0);}
 else{run(30);report(-1,0);if(!ciphernes_set_vaus_connected(h,mode,1))return 6;for(int pos:{257,161,385,161}){if(!ciphernes_set_vaus_input(h,mode,pos,1))return 7;run(4);report(pos,1);ciphernes_set_vaus_input(h,mode,pos,0);run(90);report(pos,0);}}
 ciphernes_destroy(h);
}
