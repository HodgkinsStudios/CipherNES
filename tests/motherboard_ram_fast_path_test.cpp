#include "ciphernes_core.cpp"
#include <array>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static std::vector<uint8_t> snapshot(CIPHERNES_Handle*h){
 std::vector<uint8_t>b(ciphernes_get_state_size(h));assert(!b.empty());
 assert(ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;
}
int main(){
 unsigned long long checks=0;
 for(unsigned mapper:{0u,1u,4u,5u,19u}){
   std::vector<uint8_t> r(16+32768+8192);
   r[0]='N';r[1]='E';r[2]='S';r[3]=0x1a;r[4]=2;r[5]=1;r[6]=uint8_t(mapper<<4);r[7]=uint8_t(mapper&0xf0);
   for(unsigned i:{0u,0x4000u,0x6000u}){r[16+i]=0x4c;r[16+i+1]=uint8_t(i);r[16+i+2]=uint8_t(0x80+(i>>8));}
   for(unsigned vec:{0x7ffau,0x7ffcu,0x7ffeu}){r[16+vec]=0;r[16+vec+1]=0xe0;}
   std::string path="ordinary-"+std::to_string(mapper)+".nes";
   {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());}
   auto*a=ciphernes_create();auto*b=ciphernes_create();
   assert(ciphernes_load_rom(a,path.c_str())&&ciphernes_load_rom(b,path.c_str()));
   const bool allowed=(mapper==0||mapper==1||mapper==4);
   assert(a->bus.cartridgeRamReadPassive==allowed&&b->bus.cartridgeRamReadPassive==allowed);
   // Normalize independently loaded handles to exactly the same starting
   // state before changing only the nonserialized dispatch decision.
   auto initial=snapshot(a);
   assert(ciphernes_load_state(b,initial.data(),initial.size()));
   assert(snapshot(a)==snapshot(b));
   b->bus.cartridgeRamReadPassive=false;
   for(unsigned i=0;i<0x2000;++i){
     auto addr=uint16_t(i);auto v=uint8_t(i^0xa7);
     a->bus.cpuWrite(addr,v);b->bus.cpuWrite(addr,v);
     for(bool peek:{true,false}){assert(a->bus.cpuRead(addr,peek)==b->bus.cpuRead(addr,peek));++checks;}
   }
   auto x=snapshot(a),y=snapshot(b);
   if(x!=y){unsigned differences=0;for(size_t i=0;i<std::min(x.size(),y.size());++i)if(x[i]!=y[i]){if(differences<12)printf("different offset %zu\n",i);++differences;}printf("mapper %u differences %u lengths %zu %zu\n",mapper,differences,x.size(),y.size());fflush(stdout);}
   assert(x==y);
   for(unsigned f=0;f<3;++f){assert(ciphernes_run_frame(a)==ciphernes_run_frame(b));assert(snapshot(a)==snapshot(b));++checks;}
   ciphernes_destroy(a);ciphernes_destroy(b);
 }
 printf("PASS %llu ordinary mirrored CPU RAM read/peek/write/frame state comparisons and observer-map negative guards\n",checks);
}
