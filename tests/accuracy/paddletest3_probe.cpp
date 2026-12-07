// Scoped PaddleTest3 diagnostic: observe exact image, do not infer a verdict from a single RAM sample.
// $0003 is the assembled binary's PaddleButtons location (verified from ROL and STA opcodes).
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cassert>
#include <string>
int main(int argc,char**argv){assert(argc==3);auto*h=ciphernes_create();assert(ciphernes_load_rom(h,argv[1]));int16_t a[4096]; auto run=[&](){for(int i=0;i<90;++i){assert(ciphernes_run_frame_with_input(h,0,0));while(ciphernes_take_audio_samples_i16(h,a,4096)>0){}}}; auto report=[&](int pos,int fire){printf("pos=%d trigger=%d value=%02X sprite_tile=%02X sprite_x=%02X\n",pos,fire,h->bus.cpuRead(0x0003,true),h->bus.cpuRead(0x201,true),h->bus.cpuRead(0x203,true)); std::string name=std::string(argv[2])+"_"+std::to_string(pos)+"_"+std::to_string(fire)+".raw";FILE*f=fopen(name.c_str(),"wb");assert(f);assert(fwrite(ciphernes_get_framebuffer(h),4,256*240,f)==256*240);fclose(f);};run();report(-1,0);assert(ciphernes_set_vaus_connected(h,0,1));for(int pos:{161,257,385,481})for(int fire:{0,1}){assert(ciphernes_set_vaus_input(h,0,pos,fire));run();report(pos,fire);}ciphernes_destroy(h);}
