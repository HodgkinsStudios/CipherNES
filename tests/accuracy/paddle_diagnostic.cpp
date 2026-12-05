// Diagnostic only: PaddleTest3 frame-poll and serial clock trace. Not a verdict.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cassert>
int main(int argc,char**argv){if(argc!=2)return 2;auto*h=ciphernes_create();assert(ciphernes_load_rom(h,argv[1]));ciphernes_set_vaus_connected(h,0,1);ciphernes_set_vaus_input(h,0,161,1);int16_t a[4096];for(int i=0;i<90;i++){ciphernes_run_frame_with_input(h,0,0);while(ciphernes_take_audio_samples_i16(h,a,4096)>0){}}
 auto& b=h->bus; bool prev=b.lastControllerRead,st=b.controllerStrobe,busy=b.vaus[0].busy;auto start=b.systemClockCounter;for(int i=0;i<178684;i++){b.clock();auto&p=b.vaus[0];if((!prev&&b.lastControllerRead)||st!=b.controllerStrobe||busy!=p.busy)printf("dot=%llu pc=%04X addr=%04X read=%d strobe=%d busy=%d bits=%u raw=%u serial=%u result=%u\n",(unsigned long long)(b.systemClockCounter-start),h->cpu.PC,b.cpuAddressBus,b.lastControllerRead,b.controllerStrobe,p.busy,p.bits,p.counter,p.serial(),b.ram[3]);prev=b.lastControllerRead;st=b.controllerStrobe;busy=p.busy;}ciphernes_destroy(h);}
