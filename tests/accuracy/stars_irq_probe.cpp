// Diagnostic-only comparison. Never alter the ROM or production reset state.
#include "ciphernes_core.cpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <set>
int main(int argc,char**argv){
 if(argc!=3 || (strcmp(argv[2],"normal")&&strcmp(argv[2],"inhibit")))return 2;
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 auto&b=h->bus;auto&c=h->cpu;bool inhibit=!strcmp(argv[2],"inhibit");
 if(inhibit)b.cpuWrite(0x4017,0x40); // diagnostic intervention only
 unsigned irqEntries=0,cli=0,irqFlagSamples=0,maskWrites=0;uint16_t oldpc=0xffff;bool boundary=false;
 for(unsigned i=0;i<1000000;i++){
  bool complete=c.complete();if(complete&&(!boundary||c.PC!=oldpc)){if(c.PC==0xd7b6)irqEntries++;if(c.PC==0x8007)cli++;if(c.PC==0xc2dc)maskWrites++;oldpc=c.PC;}
  boundary=complete;irqFlagSamples+=(b.cpuRead(0x4015,true)&0x40)!=0;b.clock();
 }
 printf("mode=%s IRQ handler entries=%u music CLI=%u initial music call=%u frame IRQ flag samples=%u PC=%04X\n",argv[2],irqEntries,cli,maskWrites,irqFlagSamples,c.PC);
 unsigned scroll=0,oam=0,changed=0,maxColors=0;uint64_t nonzero=0;int16_t audio[4096];std::array<uint32_t,256*240> previous{};auto prior=b.ppu.oam;auto x=b.cpuRead(2,true),y=b.cpuRead(3,true);
 for(int n=0;n<240;n++){
  if(!ciphernes_run_frame(h))return 4;int count;while((count=ciphernes_take_audio_samples_i16(h,audio,4096))>0)for(int j=0;j<count;j++)nonzero+=audio[j]!=0;
  auto nx=b.cpuRead(2,true),ny=b.cpuRead(3,true);scroll+=nx==uint8_t(x+b.cpuRead(12,true))&&ny==uint8_t(y+b.cpuRead(13,true));x=nx;y=ny;
  oam+=prior!=b.ppu.oam;prior=b.ppu.oam;auto*p=ciphernes_get_framebuffer(h);changed+=!std::equal(previous.begin(),previous.end(),p);std::copy_n(p,previous.size(),previous.begin());if(n%30==29)maxColors=std::max(maxColors,unsigned(std::set<uint32_t>(p,p+previous.size()).size()));
 }
 printf("scroll=%u/240 OAM changed=%u/240 changed frames=%u/240 max colors=%u audio nonzero=%llu PC=%04X\n",scroll,oam,changed,maxColors,(unsigned long long)nonzero,c.PC);
 ciphernes_destroy(h);
 return 0;
}
