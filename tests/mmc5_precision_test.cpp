#include "Mappers/Mapper005.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void w(Mapper005& m,unsigned a,unsigned v){assert(m.cpuWriteDirect(a,v));}
static unsigned r(Mapper005& m,unsigned a){uint8_t d=0;assert(m.cpuReadDirect(a,d));return d;}
static void clocks(Mapper005& m,unsigned n){while(n--)m.cpuClock();}
static unsigned nt(Mapper005& m,unsigned a){uint8_t d=0;assert(m.nametableRead(a,d));return d;}
static unsigned chr(Mapper005& m,unsigned a){uint32_t d=0;assert(m.ppuMapRead(a,d));return d;}
static void f(Mapper005& m,unsigned a,unsigned k,int sl,int dot){m.beforePpuFetch(a,k,sl,dot,0);}
int main(){
 {Mapper005 m(32,128);w(m,0x5015,3);w(m,0x5000,0x1f);w(m,0x5004,0x3f);w(m,0x5003,0x18);w(m,0x5007,0x18);clocks(m,14847);assert(r(m,0x5015)==3);clocks(m,1);assert(r(m,0x5015)==2);clocks(m,7424*4);assert(r(m,0x5015)==2);w(m,0x5015,0);assert(r(m,0x5015)==0);}
 puts("PASS 240 Hz length clock, exact die-derived divider boundary, halt/enable");
 {const unsigned lens[32]={10,254,20,2,40,4,80,6,160,8,60,10,14,12,26,14,12,16,24,18,48,20,96,22,192,24,72,26,0,28,32,30};for(unsigned i=0;i<32;i++){Mapper005 m(32,128);w(m,0x5015,1);w(m,0x5003,i<<3);if(lens[i]){clocks(m,lens[i]*7424-1);assert(r(m,0x5015)==1);clocks(m,1);}assert(r(m,0x5015)==0);}}
 puts("PASS all 32 MMC5 length reload values including $1C zero");
 {Mapper005 m(32,128);w(m,0x5015,1);w(m,0x5000,0x20);w(m,0x5002,0);w(m,0x5003,0);clocks(m,7424);bool heard=false;for(int i=0;i<16;i++){heard|=m.audioSample()<0;m.cpuClock();}assert(heard);clocks(m,7424-16);bool decay=false;for(int i=0;i<16;i++){float v=m.audioSample();if(v<0){assert(v> -0.08f);decay=true;}m.cpuClock();}assert(decay);}
 puts("PASS envelope clocks and periods below eight remain audible");
 {Mapper005 m(32,128);w(m,0x5105,0xaa);for(unsigned mode=0;mode<4;mode++){w(m,0x5104,2);w(m,0x5c03,0x19);w(m,0x5104,mode);assert(m.nametableWrite(0x2c03,0x70+mode));assert(nt(m,0x2003)==(mode<2?0x70+mode:0));w(m,0x5104,2);assert(r(m,0x5c03)==(mode<2?0x70+mode:0x19));}}
 puts("PASS ExRAM PPU nametable writes and aliases in all four modes");
 {Mapper005 m(32,128);w(m,0x5104,2);w(m,0x5c00,0x11);w(m,0x5fc0,0x77);w(m,0x5fe0,0x88);w(m,0x5104,0);m.nametableWrite(0x2000,0x44);m.beforeCpuWrite(0x2001,0x18);w(m,0x5200,0x81);w(m,0x5201,240);f(m,0x2000,1,261,322);assert(nt(m,0x2000)==0x77);w(m,0x5201,248);f(m,0x2000,1,261,322);assert(nt(m,0x2000)==0x88);w(m,0x5104,2);assert(nt(m,0x2000)==0x44);w(m,0x5104,0);f(m,0x2000,1,261,322);w(m,0x5200,0);assert(nt(m,0x2000)==0x44);}
 puts("PASS split initial attribute rows and disable latches");
 {Mapper005 m(32,128);for(unsigned mode=0;mode<4;mode++){w(m,0x5101,mode);w(m,0x5130,3);for(unsigned i=0;i<8;i++)w(m,0x5120+i,8+i);for(unsigned slot=0;slot<8;slot++){unsigned width=8>>mode;unsigned reg=(slot/width)*width+width-1;unsigned bank=((8+reg)*width+(slot%width))|((mode==2?1u:mode==3?3u:0u)*256u*width);assert(chr(m,slot*1024+123)==bank*1024+123);}}}
 puts("PASS CHR set A all four modes and all eight slots");
 {Mapper005 m(32,128);w(m,0x5015,1);w(m,0x5003,0x18);clocks(m,7424+123);std::vector<uint8_t> s;m.saveState(s);Mapper005 n(32,128);const uint8_t*p=s.data();assert(n.loadState(p,s.data()+s.size())&&p==s.data()+s.size());clocks(n,7424-124);assert(r(n,0x5015)==1);clocks(n,1);assert(r(n,0x5015)==0);}
 puts("PASS audio divider save-state phase round trip");
 {Mapper005 m(32,128);m.beforeCpuWrite(0x2000,0x20);m.beforeCpuWrite(0x2001,0x18);for(unsigned mode=0;mode<4;mode++){w(m,0x5101,mode);w(m,0x5130,0);for(unsigned i=0;i<8;i++)w(m,0x5120+i,8+i);for(unsigned i=0;i<4;i++)w(m,0x5128+i,24+i);for(unsigned slot=0;slot<8;slot++){unsigned width=8>>mode;unsigned reg=mode==0?3:((slot%4)/width)*width+width-1;unsigned bank=(24+reg)*width+slot%width;unsigned a=slot*1024+123;f(m,a,3,2,6);assert(chr(m,a)==bank*1024+123);f(m,a,0,2,6);assert(chr(m,a)==bank*1024+123);f(m,a,5,2,262);unsigned areg=(slot/width)*width+width-1;assert(chr(m,a)==((8+areg)*width+slot%width)*1024+123);}}}
 puts("PASS CHR set B modes, 8x16 sprite/background selection and PPUDATA last-set access");
 {Mapper005 m(32,128);w(m,0x5101,3);w(m,0x5130,1);w(m,0x5120,0x20);w(m,0x5130,2);w(m,0x5121,0x21);assert(chr(m,0)==0x120*1024);assert(chr(m,1024)==0x221*1024);}
 puts("PASS $5130 is latched per CHR register write");
 puts("9/9 precision groups passed");
}
