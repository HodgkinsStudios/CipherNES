// External ROM diagnostics; read-only inspection, no production behavior changes.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <array>
#include <cassert>
int main(int argc,char**argv){
 if(argc!=3)return 2;std::string mode=argv[2];auto*h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[1]));
 auto& b=h->bus;int16_t a[4096];int64_t nonzero=0;int lo=32767,hi=-32768;unsigned frame=0;
 auto run=[&](int count,int mask=0){nonzero=0;lo=32767;hi=-32768;for(int i=0;i<count;i++){assert(ciphernes_run_frame_with_input(h,mask,0));++frame;int n;while((n=ciphernes_take_audio_samples_i16(h,a,4096))>0)for(int j=0;j<n;j++){nonzero+=a[j]!=0;lo=std::min(lo,int(a[j]));hi=std::max(hi,int(a[j]));}}};
 auto snap=[&](const std::string& name){FILE*f=fopen((name+".raw").c_str(),"wb");assert(f);assert(fwrite(ciphernes_get_framebuffer(h),4,256*240,f)==256*240);assert(!fclose(f));};
 auto peek=[&](unsigned addr){return unsigned(b.cpuRead(addr,true));};
 if(mode=="paddle"){
  run(90);printf("disconnected frame=%u value=%u OAM=%u,%u,%u\n",frame,peek(0x0003),b.ppu.oam[0],b.ppu.oam[1],b.ppu.oam[3]);snap("disconnected");
  assert(ciphernes_set_vaus_connected(h,0,1));
  for(int v:{129,161,257,385,129})for(int fire:{0,1}){assert(ciphernes_set_vaus_input(h,0,v,fire));run(90);printf("frame=%u pos=%d fire=%d value=%u OAM=%u,%u,%u\n",frame,v,fire,peek(0x0003),b.ppu.oam[0],b.ppu.oam[1],b.ppu.oam[3]);snap(std::to_string(frame));}
  assert(ciphernes_set_vaus_connected(h,0,0));run(90);printf("disconnected frame=%u value=%u OAM=%u,%u,%u\n",frame,peek(0x0003),b.ppu.oam[0],b.ppu.oam[1],b.ppu.oam[3]);snap("disconnect2");
 } else if(mode=="sound"){
  auto press=[&](int mask){run(1,mask);run(4);};
  run(90);printf("initial: channel=%u reg=%u bit=%u r0=%u\n",peek(0x10),peek(0x11),peek(0x12),peek(0));snap("initial");
  for(int bit=0;bit<8;bit++){if(0xbf&(1<<bit))press(CIPHERNES_BTN_A);press(CIPHERNES_BTN_LEFT);}
  printf("r0=%u bit=%u\n",peek(0),peek(0x12));assert(peek(0)==0xbf&&peek(0x12)==0);
  press(CIPHERNES_BTN_DOWN);press(CIPHERNES_BTN_DOWN);
  for(int bit=0;bit<8;bit++){if(0xfd&(1<<bit))press(CIPHERNES_BTN_A);press(CIPHERNES_BTN_LEFT);}
  printf("r2=%u reg=%u bit=%u\n",peek(2),peek(0x11),peek(0x12));assert(peek(2)==0xfd&&peek(0x11)==2&&peek(0x12)==0);snap("configured");
  run(2,CIPHERNES_BTN_START);run(60);printf("audio nonzero=%lld range=%d..%d\n",(long long)nonzero,lo,hi);assert(nonzero>0&&lo<0&&hi>0);snap("playing");
  for(int i=0;i<4;i++){press(CIPHERNES_BTN_SELECT);printf("select channel=%u\n",peek(0x10));assert(peek(0x10)==unsigned((i+1)%4));}snap("wrapped");
 }else if(mode=="stars"){
  run(120); unsigned x=peek(2),y=peek(3),dx=peek(12),dy=peek(13); std::printf("initial scroll=%u,%u speed=%u,%u\n",x,y,dx,dy);
  auto prior=b.ppu.oam; unsigned moved=0,change=0;for(int i=0;i<240;i++){run(1);unsigned nx=peek(2),ny=peek(3);if(nx==((x+dx)&255)&&ny==((y+dy)&255))change++;for(int j=0;j<256;j+=4)if(prior[j]!=b.ppu.oam[j]||prior[j+3]!=b.ppu.oam[j+3]){moved++;break;}prior=b.ppu.oam;x=nx;y=ny;}printf("scroll increments=%u/240 OAM movement frames=%u/240 audio last=%lld PC=%04X\n",change,moved,(long long)nonzero,h->cpu.PC);snap("stars");
 }else if(mode=="apocalypse"){
  run(120);unsigned prior=peek(9),correct=0,nonempty=0,tiles=0;std::array<uint32_t,256*240> prev{}; std::copy_n(ciphernes_get_framebuffer(h),prev.size(),prev.begin());
  for(int i=0;i<240;i++){run(1);unsigned f=peek(9);if(f==((prior+1)&255))correct++;prior=f;const auto* fb=ciphernes_get_framebuffer(h);unsigned dif=0;for(size_t j=0;j<prev.size();j++){dif+=prev[j]!=fb[j];prev[j]=fb[j];}nonempty+=dif>0;
   unsigned wait=0;while((h->cpu.PC!=0xc0bc||!h->cpu.complete())&&wait<90000){b.clock();++wait;}assert(wait<90000);unsigned matches=0;for(int j=0;j<47;j++){unsigned x=peek(0x200+(f&1)*47+j),y=peek(0x200+(2+(f&1))*47+j);unsigned addr=0x2000+(y/8)*32+x/8;unsigned observed=(peek(0x400+2*47+j)<<8)|peek(0x400+3*47+j);if(observed==addr)matches++;}tiles+=matches;
  }printf("frame increment=%u/240 changed frames=%u/240 calculated addresses=%u/11280 PC=%04X\n",correct,nonempty,tiles,h->cpu.PC);assert(correct==240&&nonempty==240&&tiles==11280);snap("apocalypse");
 }else if(mode=="stomp"){
  unsigned changes=0, priorMode=255;bool seen[7]{};int64_t totalAudio=0;for(int i=0;i<900;i++){run(1);totalAudio+=nonzero;unsigned m=peek(9);if(m!=priorMode){printf("frame=%u mode=%u timer=%u y=%u shake=%u\n",frame,m,peek(10),peek(7),peek(3));priorMode=m;if(m<7)seen[m]=true;changes++;}if(frame%100==0)snap(std::to_string(frame));}printf("mode changes=%u all=%d audio=%lld\n",changes,std::all_of(seen,seen+7,[](bool x){return x;}),(long long)totalAudio);assert(changes>=14&&std::all_of(seen,seen+7,[](bool x){return x;})&&totalAudio>0);
 }else return 2;
 ciphernes_destroy(h);
}
