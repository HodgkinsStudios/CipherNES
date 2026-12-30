#include "ciphernes_core.cpp"
#include <cassert>
#include <iostream>
using Bytes=std::vector<uint8_t>;
static Bytes image(bool poll=false){
 Bytes v(16+32768+8192,0);v[0]='N';v[1]='E';v[2]='S';v[3]=26;v[4]=2;v[5]=1;
 Bytes c;if(poll)c={0x78,0xd8,0xa9,1,0x8d,0x16,0x40,0xa9,0,0x8d,0x16,0x40};
 if(poll)for(unsigned p=0;p<2;++p)for(unsigned i=0;i<32;++i)c.insert(c.end(),{0xad,uint8_t(0x16+p),0x40,0x29,1,0x85,uint8_t(0x40+p*32+i),0xea,0xea});
 uint16_t end=uint16_t(0x8000+c.size());c.insert(c.end(),{0x4c,uint8_t(end),uint8_t(end>>8)});std::copy(c.begin(),c.end(),v.begin()+16);
 for(int a:{0x7ffa,0x7ffc,0x7ffe}){v[16+a]=0;v[16+a+1]=0x80;}return v;
}
static void ticks(CIPHERNES_Handle*h,int n=12){while(n--)h->bus.clock();}
static void latch(CIPHERNES_Handle*h){h->bus.cpuWrite(0x4016,1);ticks(h);h->bus.cpuWrite(0x4016,0);ticks(h);}
static uint32_t read(CIPHERNES_Handle*h,int p,int n){uint32_t v=0;while(n--){auto x=h->bus.cpuRead(0x4016+p,true)&1;assert((h->bus.cpuRead(0x4016+p,false)&1)==x);v=v<<1|x;ticks(h,96);}return v;}
static Bytes saved(CIPHERNES_Handle*h){Bytes b(ciphernes_get_state_size(h));assert(b.size()>8&&ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;}
int main(){
 auto rom=image();auto*h=ciphernes_create();auto*j=ciphernes_create();
 assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"controller-model.nes"));
 auto old=saved(h);assert(old[4]<=31);
 // Empty connector actively pulled down, not a neutral attached pad.
 assert(ciphernes_set_standard_pad_connected(h,0,0));ciphernes_set_controller(h,0,255);latch(h);
 assert(read(h,0,32)==0);assert(!ciphernes_set_four_score(h,1));
 auto unplugged=saved(h);assert(unplugged[4]==34);assert(!ciphernes_load_state(h,old.data(),old.size()));
 assert(ciphernes_set_standard_pad_connected(h,0,1));assert(ciphernes_set_four_score(h,1));
 assert(!ciphernes_set_zapper_connected(h,0,1));assert(!ciphernes_set_extended_input_device(h,2,CIPHERNES_INPUT_SNES_PAD));assert(!ciphernes_set_family_keyboard_connected(h,1));
 assert(ciphernes_load_rom_image(j,rom.data(),rom.size(),"controller-model.nes"));assert(ciphernes_set_four_score(j,1));
 for(int p=0;p<4;p++)ciphernes_set_controller(h,p,uint8_t(0x81u+p*0x11u));latch(h);
 assert(read(h,0,8)==0x81);auto mid=saved(h);assert(mid[4]==34);assert(ciphernes_load_state(j,mid.data(),mid.size()));
 assert(read(h,0,24)==0xa310ff);assert(read(j,0,24)==0xa310ff);
 assert(read(h,1,32)==0x92b420ff);assert(read(j,1,32)==0x92b420ff);assert(saved(h)==saved(j));
 // A state captured after the GET latch during high strobe must retain both
 // its original packet and the latched flag, even when the host level changed
 // and the destination previously had low strobe.
 ciphernes_set_controller(h,0,0x81);h->bus.cpuWrite(0x4016,1);ticks(h,12);
 assert(h->bus.controllerStrobe&&h->bus.controllerStrobed);
 ciphernes_set_controller(h,0,0x40);ciphernes_set_controller(h,2,0x22);
 auto high=saved(h);assert(!j->bus.controllerStrobed);
 assert(ciphernes_load_state(j,high.data(),high.size())&&j->bus.controllerStrobed);
 ticks(h,24);ticks(j,24);
 h->bus.cpuWrite(0x4016,0);j->bus.cpuWrite(0x4016,0);ticks(h);ticks(j);
 assert(read(h,0,24)==0x81a310&&read(j,0,24)==0x81a310&&saved(h)==saved(j));
 auto bad=mid;bad.back()=0xff;auto before=saved(j);assert(!ciphernes_load_state(j,bad.data(),bad.size()));assert(saved(j)==before);
 assert(ciphernes_set_four_score(h,0));assert(!ciphernes_load_state(h,mid.data(),mid.size()));
 ciphernes_destroy(h);ciphernes_destroy(j);
 // Real 6502 guest independently polls all four physical adapter pads.
 h=ciphernes_create();auto g=image(true);assert(ciphernes_load_rom_image(h,g.data(),g.size(),"generated-four-score.nes"));
 assert(ciphernes_set_four_score(h,1));for(int p=0;p<4;p++)ciphernes_set_controller(h,p,uint8_t(0x81u+p*0x11u));ticks(h,20000);
 for(unsigned p=0;p<2;++p){uint32_t v=0;for(unsigned i=0;i<32;++i)v=v<<1|(h->bus.ram[0x40+p*32+i]&1);assert(v==(p?0x92b420ffu:0x81a310ffu));}
 ciphernes_destroy(h);
 // Explicit motherboard open-bus line masks and Famicom hardwired pad.
 for(int m=0;m<3;++m){
  h=ciphernes_create();assert(ciphernes_set_console_model(h,m));assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"controller-model.nes"));assert(!ciphernes_set_console_model(h,(m+1)%3));
  ticks(h,96); // allow genuine reset sequence to finish before direct bus test
  h->bus.controllerStrobe=true;ciphernes_set_controller(h,0,0x80);ciphernes_set_controller(h,1,0xff);
  for(unsigned x=0;x<256;++x){
   uint8_t p0=uint8_t((x&(m==1?0xe4u:m==2?0xf8u:0xe0u))|1u);
   assert(h->bus.controllerPortValue(0,uint8_t(x))==p0);
   assert(h->bus.controllerPortValue(1,uint8_t(x))==uint8_t((x&0xe0u)|1u));
  }
  if(m==2){
   assert(!ciphernes_set_standard_pad_connected(h,1,0));assert(!ciphernes_set_four_score(h,1));
   assert(ciphernes_set_famicom_microphone(h,1));assert(h->bus.controllerPortValue(0,0)&4);
   latch(h);std::cerr<<"Initial P2 "<<std::hex<<unsigned(h->bus.controllerState[1])<<" host "<<unsigned(h->bus.controller[1])<<" model "<<unsigned(h->bus.controllerHardware.model)<<"\n";auto first=read(h,1,8);std::cerr<<"Initial read "<<first<<"\n";assert(first==0xcf);ciphernes_reset_soft(h);assert(ciphernes_get_console_model(h)==2);ticks(h,96);latch(h);std::cerr<<"Warm P2 "<<unsigned(h->bus.controllerState[1])<<" host "<<unsigned(h->bus.controller[1])<<"\n";auto second=read(h,1,8);std::cerr<<"Warm read "<<second<<"\n";assert(second==0xcf);
   assert(ciphernes_set_famicom_microphone(h,0));assert(!(h->bus.controllerPortValue(0,0)&4));
  }
  ciphernes_destroy(h);
 }
 std::cout<<"Physical NES-001/NES-101/HVC-001 I/O masks, disconnected D0, Four Score real four-pad 6502 packets and tail, microphone/P2 mask, state and conflict guards PASS\n";
}
