#include "vs_dual_machine.h"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc,char**argv){
 if(argc!=5&&argc!=6)return 2; auto m=VsDualMachine::openVerifiedPair(argv[1],argv[2]);if(!m)return 3;
 const int frames=std::atoi(argv[4]);if(frames<=0||frames>3600)return 2;
 printf("primary=%s secondary=%s ppu=%u/%u\n",m->bus(0).cartridge->vsImageSha256().c_str(),m->bus(1).cartridge->vsImageSha256().c_str(),m->bus(0).cartridge->vsPpuModel(),m->bus(1).cartridge->vsPpuModel());
 const bool versus=argc==6&&(std::string(argv[5])=="versus"||std::string(argv[5])=="confirmed");
 const bool confirmed=argc==6&&std::string(argv[5])=="confirmed";
 int16_t audio[4096];uint64_t ticks=0;for(int f=1;f<=frames;++f){
   for(unsigned s=0;s<2;++s){m->setCabinet(s,0,((f>=241&&f<=243)||(versus&&f>=271&&f<=273))?1:0,false);
       m->setController(s,0,versus?(f>=451&&f<=455?0x80:0):((f>=301&&f<=305)?0x10:((f>=451&&f<=455)?0x80:0)));
       m->setController(s,1,versus&&((s==0&&f>=301&&f<=305)||(confirmed&&s==1&&f>=401&&f<=405))?0x20:0);}
   auto t=m->runFrame();if(!t)return 4;ticks+=t;
   for(unsigned s=0;s<2;++s)while(m->takeAudio(s,audio,4096)>0){}
   if(f==60||f==120||f==180||f==240||f==300||f==360||f==450||f==600||f==900||f==1200||f==frames){
     printf("frame=%d ticks=%llu pc=%04x/%04x\n",f,(unsigned long long)ticks,m->cpu(0).PC,m->cpu(1).PC);
     for(unsigned s=0;s<2;++s){std::string p=std::string(argv[3])+"_"+std::to_string(f)+"_"+std::to_string(s)+".raw";auto*o=fopen(p.c_str(),"wb");if(!o)return 5;auto n=fwrite(m->framebuffer(s),4,256*240,o);auto e=fclose(o);if(n!=256*240||e)return 5;}
   }
 }
 return 0;
}
