// Read-only original NEStress timing probe. Input times vary, ROM and hardware unchanged.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cstdlib>
int main(int argc,char**argv){
 if(argc!=4)return 2;auto*h=ciphernes_create();if(!ciphernes_load_rom(h,argv[1]))return 3;
 auto&b=h->bus;auto&c=h->cpu;auto&p=b.ppu;int a=atoi(argv[2]),d=atoi(argv[3]);bool hit=false,ok=false,fail=false,ovok=false,ovfail=false,setup=false;int hitFrame=-1,hitLine=-1,hitDot=-1;
 for(int f=1;f<=d+20 && !(ovok||ovfail);f++){
  ciphernes_set_controller(h,0,((f>=a&&f<a+5)||(f>=d&&f<d+5))?16:0);p.frame_complete=false;
  while(!p.frame_complete){
   bool prev=(p.cpuRead(2,true)&0x40)!=0;
   if(c.complete()&&b.cpuClockDivider==0){auto pc=c.PC;
    if(pc==0xaaca)printf("wipe_entry F%d fill_A=%02X\n",f,c.A);
    if(pc==0xaaed&&!setup){setup=true;for(unsigned row=0;row<30;row++){uint16_t x=0x2000+row*32+12;printf("row%02u tiles=%02X,%02X\n",row,p.ppuRead(x,true),p.ppuRead(x+1,true));}printf("setup F%d sl%d dot%d status%02X\n",f,p.currentScanline(),p.currentCycle(),p.cpuRead(2,true));}
    if(pc==0xab60)ok=true;if(pc==0xab6b){if(!fail)printf("collision failure F%d sl%d dot%d status%02X last_hit F%d sl%d dot%d\n",f,p.currentScanline(),p.currentCycle(),p.cpuRead(2,true),hitFrame,hitLine,hitDot);fail=true;}
    if(pc==0xabcc)ovok=true;if(pc==0xabd7)ovfail=true;
   }
   b.clock();if(!prev&&(p.cpuRead(2,true)&0x40)){hit=true;hitFrame=f;hitLine=p.currentScanline();hitDot=p.currentCycle();if(setup)printf("hit F%d sl%d dot%d OAM0=%02X,%02X,%02X,%02X nametable_232c=%02X\n",f,hitLine,hitDot,p.oam[0],p.oam[1],p.oam[2],p.oam[3],p.ppuRead(0x232c,true));}
  }int16_t audio[4096];while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
 }
 printf("start=%d next=%d setup=%d hit=%d collision_ok=%d collision_fail=%d overflow_ok=%d overflow_fail=%d\n",a,d,setup,hit,ok,fail,ovok,ovfail);ciphernes_destroy(h);return 0;
}
