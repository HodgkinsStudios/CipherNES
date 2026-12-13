// Read-only probe for exact original early Litewall binaries, no core changes.
#include "ciphernes_core.cpp"
#include <cstdio>
#include <cstdlib>
#include <array>
int main(int argc,char**argv){
 if(argc!=5)return 2;
 auto*h=ciphernes_create();if(!h||!ciphernes_load_rom(h,argv[1]))return 3;
 ciphernes_set_timing_region(h,0);ciphernes_enable_composite_video(h,std::atoi(argv[4])!=0);
 unsigned input=std::strtoul(argv[2],nullptr,0);int stride=std::atoi(argv[3]);int16_t audio[4096];
 puts("frame,counter,index,lo,hi,palette_ram,center_codes,distinct_codes,rgb_fnv64");
 for(int f=1;f<=650;++f){
  if(!ciphernes_run_frame_with_input(h,f>=100&&f<110?input:0,0))return 4;
  while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
  auto read=[&](int addr){return h->bus.cpuRead(addr,true);};
  printf("%d,%u,%u,%u,%u,",f,read(0),read(1),read(4),read(5));
  for(int i=0;i<64;++i)printf("%02x",read(0x500+i));
  auto&codes=h->bus.ppu.getCompositeCodes();std::array<bool,512> seen{};
  printf(",");for(int y=12;y<240&&y<12+8*stride;y+=stride)for(int x=16;x<256;x+=32)printf("%03x",codes[y*256+x]&511);
  for(auto c:codes)seen[c&511]=true;unsigned n=0;for(auto b:seen)n+=b;uint64_t hash=14695981039346656037ULL;auto*rgb=reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h));for(unsigned i=0;i<256*240*4;++i){hash^=rgb[i];hash*=1099511628211ULL;}printf(",%u,%016llx\n",n,(unsigned long long)hash);
 }
 ciphernes_destroy(h);return 0;
}
