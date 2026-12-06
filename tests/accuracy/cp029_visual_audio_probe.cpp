// Functional checks against external original test ROMs. Not a production API.
#include "ciphernes_core.cpp"
#include <array>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <set>
#include <cassert>
int main(int argc,char**argv){
 if(argc!=3)return 2;auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 auto&b=h->bus;auto&c=h->cpu;int16_t samples[4096];uint64_t nonzero=0;
 auto drain=[&](){int n;while((n=ciphernes_take_audio_samples_i16(h,samples,4096))>0)for(int j=0;j<n;j++)nonzero+=samples[j]!=0;};
 if(!strcmp(argv[2],"firefly")){
  for(int i=0;i<90;i++){assert(ciphernes_run_frame(h));drain();}
  unsigned delta=0,wing=0,interior=0,bright=0,tracked=0;auto prev=b.ppu.oam;double worstX=0,worstY=0;double minDx[2]={999,999},maxDx[2]={-999,-999};unsigned countMode[2]={};unsigned p1=0,p2=0;
  for(int i=0;i<512;i++){
   assert(ciphernes_run_frame_with_input(h,i==256?CIPHERNES_BTN_START:0,0));drain();auto&o=b.ppu.oam;delta+=o[3]==uint8_t(prev[3]+1);wing+=o[1]!=prev[1];prev=o;
   if(o[3]<70||o[3]>180)continue;interior++;const auto*p=ciphernes_get_framebuffer(h);unsigned n1=0,n2=0;double x=0,y=0;
   // The two brighter brick colors in the digital output of this exact demo.
   for(int row=0;row<240;row++)for(int col=0;col<256;col++){auto v=p[row*256+col];if(v==0xff2d1200u)n1++;if(v==0xff3c1800u){n2++;x+=col;y+=row;}}
   p1+=n1;p2+=n2;if(n1>100&&n2>100)bright++;if(n2){unsigned mode=i<256?0:1;double signedDx=x/n2-(o[3]+8);minDx[mode]=std::min(minDx[mode],signedDx);maxDx[mode]=std::max(maxDx[mode],signedDx);countMode[mode]++;double dx=std::abs(signedDx),dy=std::abs(y/n2-(o[0]+12));worstX=std::max(worstX,dx);worstY=std::max(worstY,dy);tracked+=dx<=12&&dy<=12;}
  }printf("x increments=%u/512 wing changes=%u/512 interior=%u two brightness levels=%u tracked=%u max center errors=%.2f,%.2f brightness pixels=%u,%u\n",delta,wing,interior,bright,tracked,worstX,worstY,p1,p2);
  printf("mode 0 dx %.2f..%.2f count %u; mode 1 dx %.2f..%.2f count %u\n",minDx[0],maxDx[0],countMode[0],minDx[1],maxDx[1],countMode[1]);
  // Source toggles the raster delay by seven CPU cycles with Start (~21 dots).
  // Each mode tracks the moving sprite; the intentional timing shift is not a failure.
  assert(delta==512&&wing==512&&interior==222&&bright==interior&&tracked==countMode[0]);
  assert(countMode[0]==111&&countMode[1]==111&&minDx[0]>=-8&&maxDx[0]<=2&&minDx[1]>=14&&maxDx[1]<=25&&worstY<=8);
  assert(std::abs((minDx[1]+maxDx[1]-minDx[0]-maxDx[0])/2-21)<=4);
 }else if(!strcmp(argv[2],"pcm")){
  unsigned frames=0,writes=0,reads=0,visible=0,changed=0,framesWithPcm=0;uint64_t count=0;std::array<bool,128> values{};std::array<uint32_t,256*240> last{};
  while(frames<360){bool cpuTick=b.cpuClockDivider==0;uint16_t addr=0;bool wr=false;bool valid=cpuTick&&c.upcomingBusAccess(addr,wr)&&!b.dmaTransfer&&!b.dmcDmaTransfer;
   b.clock();if(valid&&wr&&addr==0x4011&&b.cpuAddressBus==addr){writes++;values[b.cpuOpenBus&127]=true;count++;}if(valid&&!wr&&addr==0x4016&&b.cpuAddressBus==addr)reads++;
   if(b.ppu.frame_complete&&b.ppu.currentCycle()==0&&b.ppu.currentScanline()==0){frames++;drain();auto*p=ciphernes_get_framebuffer(h);if(frames>60){visible+=std::set<uint32_t>(p,p+last.size()).size()>1;changed+=!std::equal(last.begin(),last.end(),p);framesWithPcm+=count>100;}std::copy_n(p,last.size(),last.begin());count=0;}
  }unsigned levels=std::count(values.begin(),values.end(),true);printf("frames=%u direct DAC writes=%u distinct levels=%u controller reads=%u visible=%u/300 changing=%u/300 PCM active=%u/300 nonzero samples=%llu\n",frames,writes,levels,reads,visible,changed,framesWithPcm,(unsigned long long)nonzero);assert(writes>10000&&levels>32&&reads>100&&visible==300&&changed>100&&framesWithPcm==300&&nonzero>100000);
 }else return 2;ciphernes_destroy(h);
}
