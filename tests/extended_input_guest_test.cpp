#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <vector>
#include <array>
// Original tiny NROM assembly emitter: guest instruction execution itself
// polls real CPU MMIO, stores observed pin values and stops at a loop.
struct Guest {
    std::vector<uint8_t> code;
    int index=0;
    void emit(std::initializer_list<uint8_t>b){code.insert(code.end(),b.begin(),b.end());}
    void out(int bit,unsigned nops=0){emit({0xa9,uint8_t(bit)});while(nops--)emit({0xea});emit({0x8d,0x16,0x40});}
    void normal(){out(1);out(0);}
    void raw(int port,int count,int mask=1,int pause=12){for(int i=0;i<count;++i){emit({0xad,uint8_t(0x16+port),0x40,0x29,uint8_t(mask),0x85,uint8_t(0x40+index++)});for(int n=0;n<pause;++n)emit({0xea});}}
    std::vector<uint8_t> image(){
        const auto end=uint16_t(0x8000+code.size());emit({0x4c,uint8_t(end),uint8_t(end>>8)});
        std::vector<uint8_t> rom(16+32768+8192);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;
        std::copy(code.begin(),code.end(),rom.begin()+16);for(int x:{0x7ffa,0x7ffc,0x7ffe}){rom[16+x]=0;rom[17+x]=0x80;}return rom;
    }
};
static uint32_t bits(CIPHERNES_Handle*h,int offset,int count){uint32_t v=0;while(count--){v=v<<1|(h->bus.ram[0x40+offset++]!=0);}return v;}
static CIPHERNES_Handle* setup(Guest&g,int slot,int kind){
 auto h=ciphernes_create();assert(h);auto r=g.image();assert(ciphernes_load_rom_image(h,r.data(),r.size(),"generated-controller-probe.nes"));assert(ciphernes_set_extended_input_device(h,slot,kind));return h;
}
static void run(CIPHERNES_Handle*h){for(int n=0;n<15000;++n)h->bus.clock();}
int main(){unsigned count=0;
 for(int kind:{CIPHERNES_INPUT_SNES_PAD,CIPHERNES_INPUT_SNES_MOUSE,CIPHERNES_INPUT_HYPERCLICK,CIPHERNES_INPUT_SUBOR_MOUSE,CIPHERNES_INPUT_HORI_TRACK,CIPHERNES_INPUT_YUXING_MOUSE}){
  Guest g;int len=kind==CIPHERNES_INPUT_SNES_PAD?16:kind==CIPHERNES_INPUT_SUBOR_MOUSE||kind==CIPHERNES_INPUT_HORI_TRACK?24:kind==CIPHERNES_INPUT_YUXING_MOUSE?27:32;
  if(kind==CIPHERNES_INPUT_YUXING_MOUSE){g.out(0);g.out(1);}else g.normal();int slot=kind==CIPHERNES_INPUT_HORI_TRACK?3:1;g.raw(1,len,slot==3?2:1);
  auto*h=setup(g,slot,kind);uint32_t expected=0;
  switch(kind){
   case CIPHERNES_INPUT_SNES_PAD:assert(ciphernes_set_extended_pad(h,slot,0xa5d0));expected=0xa5d0;break;
   case CIPHERNES_INPUT_SNES_MOUSE:case CIPHERNES_INPUT_HYPERCLICK:assert(ciphernes_add_pointer_motion(h,slot,-5,3,3));expected=0x00c10385;break;
   case CIPHERNES_INPUT_SUBOR_MOUSE:assert(ciphernes_add_pointer_motion(h,slot,-18,21,3));expected=0xe61215;break;
   case CIPHERNES_INPUT_HORI_TRACK:assert(ciphernes_set_extended_pad(h,slot,0xa500));assert(ciphernes_add_pointer_motion(h,slot,3,-2,0));expected=0xa51c90;break;
   case CIPHERNES_INPUT_YUXING_MOUSE:{assert(ciphernes_add_pointer_motion(h,slot,-1,2,3));auto wire=[](uint8_t x){uint32_t r=1;for(int i=0;i<7;++i)r=(r<<1)|(!(x&(1u<<i)));return r<<1;};expected=(wire(0x5c)<<18)|(wire(2)<<9)|wire(63);break;}
  }
  run(h);assert(bits(h,0,len)==expected);ciphernes_destroy(h);++count;
 }
 for(int kind:{CIPHERNES_INPUT_MACRO_WINNERS,CIPHERNES_INPUT_MEGA_BOOK}){Guest g;for(int i=0;i<3;++i){g.normal();g.raw(1,8);}auto*h=setup(g,1,kind);assert(ciphernes_add_pointer_motion(h,1,-18,21,3));run(h);assert(bits(h,0,24)==(kind==CIPHERNES_INPUT_MACRO_WINNERS?0xf50a17:0xdd2235));ciphernes_destroy(h);++count;}
 for(int p:{0,1,42,63}){Guest g;g.normal();g.raw(1,3,28);auto*h=setup(g,3,CIPHERNES_INPUT_PARTY_TAP);assert(ciphernes_set_party_tap(h,p));run(h);assert(h->bus.ram[0x40]==(p&7)*4&&h->bus.ram[0x41]==(p>>3)*4&&h->bus.ram[0x42]==0x14);ciphernes_destroy(h);++count;}
 {Guest g;g.out(1);g.out(0,3);g.raw(0,9);auto*h=setup(g,0,CIPHERNES_INPUT_MIRACLE_PIANO);assert(ciphernes_piano_note(h,60,90));run(h);assert(h->bus.ram[0x40]==1&&bits(h,1,8)==uint8_t(~0x90));ciphernes_destroy(h);++count;}
 printf("Actual original synthetic 6502 cartridge polling %u/%u device reports PASS\n",count,count);
}
