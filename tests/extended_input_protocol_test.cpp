#include "ExtendedInput.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <cstring>
using namespace ciphernes_peripheral;
static uint32_t bits(Serial& d,unsigned n,uint64_t& c){uint32_t v=0;while(n--){v=(v<<1)|d.read();c+=32;d.advance(c);}return v;}
static void latch(Serial&d){d.write(true);d.write(false);}
static void tick(Miracle&m,unsigned n){while(n--)m.tick();}
static uint8_t receive(Miracle&m){m.write(true);tick(m,12);m.write(false);assert(m.read()==1);m.advance();uint8_t v=0;for(int i=0;i<8;++i){tick(m,16);v=uint8_t((v<<1)|(!m.read()));m.advance();}return v;}
static void transmit(Miracle&m,uint8_t b){m.write(true);tick(m,79);for(int i=7;i>=0;--i){m.write((b>>i)&1);m.advance();tick(m,17);}m.write(false);}
int main(){
 unsigned checks=0;uint64_t c=0;Serial d;
 d.attach(SnesPad,false);d.pad=0xa5d0;latch(d);assert(bits(d,16,c)==0xa5d0);assert(bits(d,8,c)==0xff);d.write(true);d.pad=0;assert(d.read()==0);checks+=3;
 d.attach(SnesMouse,false);d.motion(-5,3,3);latch(d);assert(bits(d,32,c)==0x00c10385);latch(d);assert(bits(d,32,c)==0x00c10080);d.write(true);d.advance(c+=32);d.write(false);d.motion(5,-4,0);latch(d);assert(bits(d,32,c)==0x0011880a);checks+=3;
 d.attach(HyperClick,false);d.motion(-1,1,1);latch(d);assert(bits(d,32,c)==0x00410181);assert(bits(d,2,c)==2);checks+=2;
 d.attach(SuborMouse,false);d.motion(-18,21,3);latch(d);assert(bits(d,24,c)==0xe61215);++checks;
 d.motion(1,0,1);latch(d);assert(bits(d,24,c)==0x810100);d.trackLow=true;d.motion(1,0,1);latch(d);assert(bits(d,24,c)==0xa10100);checks+=2;
 d.attach(Yuxing,false);d.motion(-1,2,3);d.write(true);
 // Independent wire order: start, data bits low-to-high, stop, inverted.
 assert(bits(d,27,c)==0x7137d02);++checks;
 d.attach(HoriTrack,false);d.pad=0xa500;d.motion(3,-2,0);latch(d);assert(bits(d,24,c)==0xa51c90);++checks;
 d.attach(MacroWinners,false);d.motion(-18,21,3);latch(d);assert(bits(d,8,c)==0xf5);latch(d);assert(bits(d,8,c)==0x0a);latch(d);assert(bits(d,8,c)==0x17);checks+=3;
 d.attach(MegaBook,false);d.motion(-18,21,3);latch(d);assert(bits(d,8,c)==0xdd);latch(d);assert(bits(d,8,c)==0x22);latch(d);assert(bits(d,8,c)==0x35);checks+=3;
 Party p;for(int n=0;n<64;++n){p.buttons=n;p.write(true);p.write(false);assert(p.read()==(n&7)*4);p.advance();assert(p.read()==(n>>3)*4);p.advance();assert(p.read()==0x14);p.advance();assert(p.read()==0x14);checks+=4;}
 Miracle m;assert(m.pushNote(60,91));assert(receive(m)==0x90);assert(receive(m)==60);assert(receive(m)==91);checks+=4;
 m.write(true);tick(m,12);m.write(false);assert(!m.read());m.advance();++checks;
 for(uint8_t b:{0xf0,0,0,0x42,1,4,0xf7})transmit(m,b);
 assert(m.outgoing.size()==7);for(uint8_t b:{0xf0,0,0,0x42,1,5,2,3,0xf7}){assert(receive(m)==b);++checks;}
 for(uint8_t b:{0xf0,0,0,0x42,1,4})transmit(m,b);
 assert(m.incoming.size()==9);for(uint8_t b:{0xf0,0,0,0x42,1,5,2,3,0xf7}){assert(receive(m)==b);++checks;}
 for(uint8_t b:{0xf0,0,0,0x42,1,0x0b})transmit(m,b);
 for(uint8_t b:{0xf0,0,0,0x42,1,0x0b,1,0xf7}){assert(receive(m)==b);++checks;}
 assert(m.panel(3,true));for(uint8_t b:{0xf0,0,0,0x42,1,1,0x0b,0xf7}){assert(receive(m)==b);++checks;}
 Group g;g.attach(0,SnesPad,false);g.device[0].pad=0x8010;g.write(true,false);g.write(false,false);g.advance(0);g.tick(false);
 std::vector<uint8_t> state;g.save(state);Group g2;const uint8_t*q=state.data();assert(g2.load(q,q+state.size(),false));assert(g.front(0)==g2.front(0));for(int n=0;n<18;++n){assert(g.front(0)==g2.front(0));g.advance(0);g2.advance(0);++checks;}
 for(size_t n=0;n<state.size();++n){Group invalid;const uint8_t*q=state.data();assert(!invalid.load(q,q+n,false));++checks;}
 auto*h=ciphernes_create();assert(h);assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD));assert(!ciphernes_set_vaus_connected(h,0,1));assert(!ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_PARTY_TAP));assert(ciphernes_set_extended_input_device(h,3,CIPHERNES_INPUT_PARTY_TAP));assert(!ciphernes_set_vaus_chain_mode(h,1));ciphernes_destroy(h);checks+=5;
 printf("Extended serial protocol checks: %u PASS\n",checks);
}
