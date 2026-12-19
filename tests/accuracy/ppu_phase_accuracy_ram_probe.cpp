#include "ciphernes_core.cpp"
#include <cstdio>
// Dump only the generated test result RAM to a private verifier. No ROM bytes.
int main(int argc,char**argv){if(argc!=3)return 2;auto*h=ciphernes_create();if(!ciphernes_load_rom(h,argv[1]))return 3;int16_t audio[4096];for(int f=1;f<=6000;++f){if(!ciphernes_run_frame_with_input(h,f>=301&&f<=305?16:0,0))return 4;while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}FILE*out=fopen(argv[2],"wb");if(!out)return 5;for(unsigned i=0;i<2048;++i)std::fputc(h->bus.cpuRead(i,true),out);std::fclose(out);ciphernes_destroy(h);}
