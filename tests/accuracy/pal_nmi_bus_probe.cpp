// Read-only trace of the PAL NMI demo's interrupt and grayscale write timing.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
int main(int argc,char**argv){if(argc!=3)return 2;int phase=atoi(argv[2]);if(phase<0||phase>15)return 2;auto*h=ciphernes_create();ciphernes_set_pal_timing(h,1);if(!ciphernes_load_rom(h,argv[1]))return 3;auto&b=h->bus;auto&c=h->cpu;b.cpuClockDivider=phase;unsigned frames=0;uint64_t vb=0;unsigned dmaTicks=0;auto nmiVector=uint16_t(b.cpuRead(0xfffa,true)|(b.cpuRead(0xfffb,true)<<8));bool oldEntry=false,oldMono=false;printf("phase=%d nmi=%04X\n",phase,nmiVector);
 while(frames<80){bool entry=c.complete()&&c.PC==nmiVector;bool mono=b.ppu.cpuRead(1,true)&1;auto tick=b.systemClockCounter;auto sl=b.ppu.currentScanline(), dot=b.ppu.currentCycle();if(sl==241&&dot==0){vb=tick;dmaTicks=0;}
 if(frames>=64){if(entry&&!oldEntry)printf("frame=%u NMI entry sl=%d dot=%d offset=%lld phase=%u\n",frames,sl,dot,(long long)(tick-vb),b.cpuClockDivider);if(mono&&!oldMono)printf("frame=%u mono sl=%d dot=%d offset=%lld dmaCpu=%u phase=%u\n",frames,sl,dot,(long long)(tick-vb),dmaTicks,b.cpuClockDivider);}
 if(b.dmaTransfer&&b.cpuClockDivider<5)dmaTicks++;oldEntry=entry;oldMono=mono;b.clock();if(b.ppu.frame_complete&&b.ppu.currentCycle()==0&&b.ppu.currentScanline()==0)frames++;
 }ciphernes_destroy(h);}
