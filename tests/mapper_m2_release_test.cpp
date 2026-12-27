#include "ciphernes_core.cpp"
#include <array>
#include <fstream>
#include <cstdio>
#include <cstdlib>
// Load an original 6502 mini-program, not an injected register script.
static int fails=0,writes=0,restores=0,cut=0,quiescent=0;
static void chk(bool a,int line){if(!a){if(fails<14)std::fprintf(stderr,"failed line %d\n",line);fails++;}}
#define VERIFY(x) chk(bool(x),__LINE__)
static std::vector<uint8_t> guest(int id){
 std::vector<uint8_t> b(16+65536+32768,0xff),p;std::fill_n(b.begin(),16,0);
 b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=4;b[5]=4;b[6]=uint8_t(id*16);
 auto st=[&](uint16_t a,uint8_t d){p.insert(p.end(),{0xa9,d,0x8d,uint8_t(a),uint8_t(a>>8)});};
 if(id==11){for(int v:{0x10,0x21,0x32,0x00})st(0xa055,v);}
 else {
  auto five=[&](unsigned n){for(int j=0;j<5;j++)st(0xa055,(n>>j)&1);};
  five(2);p.insert(p.end(),{0xee,0x57,0xa0}); // INC $A057 reads $FF; first write resets, next consecutive write ignored.
  five(4);five(6);five(0);
 }
 st(0x0002,0x55);unsigned j=0xe000u+p.size();p.insert(p.end(),{0x4c,uint8_t(j),uint8_t(j>>8)});
 for(int bank=0;bank<2;bank++){
  auto head=b.begin()+16+bank*32768;b[16+bank*32768+0x123]=0x11+bank;
  std::copy(p.begin(),p.end(),head+0x6000);
  for(int at:{0x7ffa,0x7ffc,0x7ffe}){head[at]=0;head[at+1]=0xe0;}
 }
 for(unsigned n=0;n<32768;n++)b[16+65536+n]=0x30+(n>>13);
 return b;
}
static int pixel(CIPHERNES_Handle*h){return h->bus.ppu.ppuRead(0,true);}
static std::vector<uint8_t> sav(CIPHERNES_Handle*h){std::vector<uint8_t>b(ciphernes_get_state_size(h));if(ciphernes_save_state_transient(h,b.data(),b.size())!=b.size())std::abort();return b;}
int main(){for(int id:{1,11}){auto r=guest(id);const std::string path="m2_release_synthetic_"+std::to_string(id)+".nes";
 {std::ofstream f(path,std::ios::binary);f.write((char*)r.data(),r.size());}
 for(int region:{0,1,2}){
  auto a=ciphernes_create(),b=ciphernes_create();ciphernes_set_timing_region(a,region);ciphernes_set_timing_region(b,region);VERIFY(ciphernes_load_rom(a,path.c_str())&&ciphernes_load_rom(b,path.c_str()));VERIFY(a->bus.cartridge->mapperId()==id);
  ciphernes_set_audio_enabled(a,0);ciphernes_set_audio_enabled(b,0); // preserve the explicit v28/v29 digital-format test lane
  std::vector<int> seen;int cycles=0;
  while(a->bus.ram[2]!=0x55&&cycles++<1400){
   a->bus.clock();if(!a->bus.pendingBoardWrite)continue;
   if(region){VERIFY(false);break;}
   writes++;int old=pixel(a);auto q=sav(a);VERIFY(q.size()>4&&q[4]==29&&q[q.size()-4]==0xb2);VERIFY(ciphernes_load_state(b,q.data(),q.size())==1);restores++;
   VERIFY(b->bus.pendingBoardWrite&&pixel(b)==old);
   // Persisted stages are per-machine: advancing a cannot update b's bank.
   a->bus.clock();VERIFY(!a->bus.pendingBoardWrite&&b->bus.pendingBoardWrite&&pixel(b)==old);cut++;
   b->bus.clock();VERIFY(!b->bus.pendingBoardWrite&&pixel(a)==pixel(b));
   seen.push_back(pixel(a)-0x30);
   auto done=sav(a);VERIFY(done.size()+4==q.size()&&done[4]==28);auto legacy=done;legacy[4]=28;legacy[5]=0;legacy[6]=0;legacy[7]=0;VERIFY(ciphernes_load_state(b,legacy.data(),legacy.size())==1&&!b->bus.pendingBoardWrite);quiescent++;
   // Truncation/unrecognized trailer/invalid board address must not be accepted.
   if(seen.size()==1){auto bad=q;bad[bad.size()-4]^=0x80;VERIFY(!ciphernes_load_state(b,bad.data(),bad.size()));bad=q;bad[bad.size()-2]=0x50;VERIFY(!ciphernes_load_state(b,bad.data(),bad.size()));VERIFY(!ciphernes_load_state(b,q.data(),q.size()-1));VERIFY(!ciphernes_load_state(b,q.data(),q.size()-4));}
  }
  VERIFY(a->bus.ram[2]==0x55&&pixel(a)==0x30);
  if(region==0){
    std::vector<int> expected=(id==11)?std::vector<int>{1,2,3,0}:std::vector<int>{0,0,0,0,1,1,1,1,1,1,1,2,2,2,2,2,3,3,3,3,3,0};VERIFY(seen==expected);
    if(seen!=expected){fprintf(stderr,"mapper%d observed",id);for(int x:seen)fprintf(stderr," %d",x);fprintf(stderr,"\n");}
  }else VERIFY(seen.empty());
  ciphernes_destroy(a);ciphernes_destroy(b);
 }std::remove(path.c_str());}
 std::printf("two independently clocked machines; %d measured mapper release writes, %d saved in-flight + %d per-instance cutpoints, %d v28 quiescent migrations, NTSC/PAL/Dendy plus MMC1 consecutive RMW, failures=%d\n",writes,restores,cut,quiescent,fails);return fails!=0;}
