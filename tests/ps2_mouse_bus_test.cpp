#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <vector>
struct HostBus {
 CIPHERNES_Handle*h;bool release=true,dataSelect=false,inv=false;
 HostBus(int kind){h=ciphernes_create();assert(h);std::vector<uint8_t>rom(16+32768+8192);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=2;rom[5]=1;rom[7]=8;rom[15]=kind==14?0x40:kind==15?0x46:0x4d;rom[16]=0x4c;rom[17]=0;rom[18]=0x80;for(int a:{0x7ffa,0x7ffc,0x7ffe}){rom[16+a]=0;rom[17+a]=0x80;}assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"ps2-guest-loop.nes"));assert(ciphernes_default_input_device(h)==rom[15]);assert(ciphernes_set_extended_input_device(h,1,kind));assert(!ciphernes_set_extended_input_device(h,0,kind));inv=kind==15;write();}
 ~HostBus(){ciphernes_destroy(h);}
 void write(){h->bus.cpuWrite(0x4016,uint8_t((release!=inv?1:0)|(dataSelect!=inv?4:0)));}
 void drive(bool b){release=b;write();}
 bool pin(bool data){dataSelect=data;write();return (h->bus.cpuRead(0x4017,true)&1)!=0;}
 bool bit(){return !pin(true);}
 void wait(bool level){unsigned n=0;while(pin(false)!=level){h->bus.clock();assert(++n<1000);}}
 void fall(){assert(pin(false));do{h->bus.clock();}while(pin(false));}
 void send(int b){
  drive(false);fall();wait(true);unsigned bits=0;for(int i=0;i<8;++i){bool x=b&(1<<i);bits+=x;drive(x);fall();wait(true);}drive((bits&1)==0);fall();wait(true);drive(true);fall();wait(true);fall();assert(!bit());wait(true);
 }
 uint8_t byte(){drive(true);fall();assert(!bit());wait(true);uint8_t out=0;for(int i=0;i<8;++i){fall();if(bit())out|=1<<i;wait(true);}fall();wait(true);fall();assert(bit());wait(true);return out;}
 std::vector<uint8_t> snapshot(){std::vector<uint8_t>b(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;}
};
int main(){
 for(int k:{14,15,16}){
  HostBus a(k);a.send(0xff);assert(a.byte()==0xfa&&a.byte()==0xaa&&a.byte()==0);a.send(0xf0);assert(a.byte()==0xfa);assert(ciphernes_add_pointer_motion(a.h,1,-11,5,4));a.send(0xeb);
  auto x=a.snapshot();assert(x[4]==32);HostBus b(k);assert(ciphernes_load_state(b.h,x.data(),x.size()));assert(b.snapshot()==x);
  assert(a.byte()==0xfa&&b.byte()==0xfa);const int hdr=a.byte(),other=b.byte();assert(hdr==other);
  assert(a.byte()==b.byte());assert(a.byte()==b.byte());assert(a.snapshot()==b.snapshot());
 }
 puts("Actual $4016 OUT0/OUT2 and $4017 D0 PS/2 three-wiring API, CPU clock and v32 state parity PASS");
}
