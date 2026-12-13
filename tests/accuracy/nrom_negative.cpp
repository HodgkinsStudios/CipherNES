// Exact 32 KiB NROM negative control: independently verify CPU aperture against
// NES 2.0 metadata and source image, then inspect the ROM-authored page markers.
#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
int main(int argc,char**argv){
 if(argc!=2)return 2;
 std::ifstream in(argv[1],std::ios::binary);std::vector<uint8_t> b((std::istreambuf_iterator<char>(in)),{});
 if(b.size()!=40976||b[4]!=2||b[5]!=1||b[6]!=1||b[7]!=8||b[8]!=0||b[9]!=0||b[10]!=0)return 3;
 auto*h=ciphernes_create();assert(h&&ciphernes_load_rom(h,argv[1]));auto c=h->bus.cartridge;assert(c->mapperId()==0&&c->prgBanks()==2);
 unsigned lower=0,upper=0;for(unsigned a=0x4800;a<0x10000;++a){uint8_t d=0;bool mapped=c->cpuRead(a,d,true,0xA5);if(a<0x8000){assert(!mapped);++lower;}else{assert(mapped&&d==b[16+a-0x8000]);++upper;}}
 printf("unmapped_lower=%u exact_upper=%u\n",lower,upper);
 int16_t audio[4096];for(int f=1;f<=300;++f){assert(ciphernes_run_frame_with_input(h,0,0));while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}if(f==60||f==300){printf("frame=%d\n",f);for(unsigned y=12;y<18;++y){for(unsigned x=0;x<32;++x){unsigned page=0x40+(y-12)*32+x;auto tile=h->bus.ppu.ppuRead(0x2000+y*32+x,true);auto expected=page<0x48?0x3F:page<0x80?0x3D:page<0xFF?0x3C:0;assert(tile==expected);printf("%02X ",tile);}puts("");}}}
 ciphernes_destroy(h);
}
