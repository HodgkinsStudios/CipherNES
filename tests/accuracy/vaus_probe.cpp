// Targeted functional tests for the exact external Vaus Test ROM.
// No ROM bytes bundled. Verify hashes from TEST_ROM_RESULTS.csv before use.
#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){
    if(argc!=4)return 2;
    const int port=atoi(argv[2]);if(port!=1&&port!=2)return 2;auto*h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[1]));
    assert(ciphernes_set_vaus_connected(h,port,1));
    int16_t audio[4096];
    auto run=[&](int pos,bool fire,int frames){assert(ciphernes_set_vaus_input(h,port,pos,fire));for(int i=0;i<frames;i++){assert(ciphernes_run_frame_with_input(h,0,0));while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}};
    auto peek=[&](uint16_t a){return h->bus.cpuRead(a,true);};
    unsigned prior=0;unsigned count=0;
    for(int v:{161,257,385,129}){
        for(int fire:{1,0}){
            run(v,fire!=0,90);
            unsigned position=peek(0x1c);
            unsigned expected=(v-1)/2;
            std::printf("port=%d nominal=%d fire=%d reported=%u expected=%u type=%u button=%u player=%u\n",port,v,fire,position,expected,peek(0x19),peek(port==1?0x23:0x20),peek(0x13));
            assert(position==expected);
            assert(peek(0x19)==(port==1?3:2));assert(peek(port==1?0x23:0x20)==(fire?255:0));
            if(fire){if(count)assert(position!=prior);prior=position;++count;}
            auto name=std::string(argv[3])+"-"+std::to_string(v)+"-"+std::to_string(fire)+".raw";FILE*f=fopen(name.c_str(),"wb");assert(f);fwrite(ciphernes_get_framebuffer(h),4,256*240,f);fclose(f);
        }
    }
    ciphernes_destroy(h);std::printf("PASS scoped Vaus input: 4 knob positions, 8 button checks\n");
}
