#include "Ps2Mouse.h"
#include <cassert>
#include <cstdio>
#include <vector>
using ciphernes_peripheral::Ps2Mouse;
struct Host {
    Ps2Mouse m;
    bool released=true,dataMode=false;
    explicit Host(Ps2Mouse::Wiring w){m.reset(w);drive(true);}
    void select(bool data){dataMode=data;write();}
    void drive(bool x){released=x;write();}
    void write(){bool inv=m.wiring==Ps2Mouse::Right90;m.writePort(uint8_t((released!=inv?1:0)|(dataMode!=inv?4:0)));}
    bool clock(){select(false);return m.readPin()!=0;}
    bool data(){select(true);return m.readPin()==0;}
    void wait(bool high){unsigned n=0;while(clock()!=high){m.tick(false);assert(++n<10000);}}
    void fall(){assert(m.clockHigh);do{m.tick(false);}while(clock());}
    void send(uint8_t b,bool valid=true){
        unsigned ones=0;drive(false);fall();wait(true);
        for(unsigned i=0;i<8;++i){bool bit=(b>>i)&1;ones+=bit;drive(bit);fall();wait(true);}
        drive(((ones&1)==0)==valid);fall();wait(true);
        drive(true);fall();wait(true);
        fall();assert(data()==!valid);wait(true);drive(true);
    }
    uint8_t receive(){
        drive(true);unsigned result=0,ones=0;
        fall();assert(!data());wait(true);
        for(unsigned i=0;i<8;++i){fall();if(data()){result|=1u<<i;++ones;}wait(true);}
        fall();bool parity=data();assert((ones+parity)&1);wait(true);
        fall();assert(data());wait(true);return uint8_t(result);
    }
};
int main(){
 unsigned count=0;
 for(auto w:{Ps2Mouse::Left90,Ps2Mouse::Right90,Ps2Mouse::InvertX}){
  Host h(w);h.send(0xff);assert(h.receive()==0xfa);assert(h.receive()==0xaa);assert(h.receive()==0);count+=3;
  h.send(0xf0);assert(h.receive()==0xfa);++count;
  h.m.motion(-5,3,7);h.send(0xeb);assert(h.receive()==0xfa);uint8_t header=h.receive(),x=h.receive(),y=h.receive();
  const int ex=w==Ps2Mouse::Left90?-3:w==Ps2Mouse::Right90?3:5;
  const int ey=w==Ps2Mouse::Left90?-5:w==Ps2Mouse::Right90?5:3;
  assert(header==(15|(ex<0?16:0)|(ey<0?32:0)));assert(x==uint8_t(ex));assert(y==uint8_t(ey));count+=4;
  h.m.motion(0,0,1);h.send(0xeb);assert(h.receive()==0xfa);assert(h.receive()==(w==Ps2Mouse::Right90?12:10));assert(h.receive()==0);assert(h.receive()==0);count+=4;
  h.send(0xf2);assert(h.receive()==0xfa);assert(h.receive()==0);count+=2;
  h.send(0xe8);assert(h.receive()==0xfa);h.send(3);assert(h.receive()==0xfa);h.send(0xe7);assert(h.receive()==0xfa);count+=3;
  h.m.motion(1,0,0);h.send(0xeb);assert(h.receive()==0xfa);header=h.receive();x=h.receive();y=h.receive();assert(header&8);assert((w==Ps2Mouse::InvertX?x:y)==(w==Ps2Mouse::Left90?1:uint8_t(-1)));count+=2;
  h.send(0xf2,false);assert(h.receive()==0xfe);++count;
  // Deterministic in-flight wire state: start a multi-byte reply, stop partway
  // through the first frame, save, then compare every clock/data bit and queue.
  h.send(0xff);for(int i=0;i<441;++i)h.m.tick(false);std::vector<uint8_t>state;h.m.save(state);Ps2Mouse copy;const uint8_t*p=state.data();assert(copy.load(p,p+state.size(),w)&&p==state.data()+state.size());
  for(int i=0;i<5000;++i){h.m.tick(false);copy.tick(false);assert(h.m.readPin()==copy.readPin()&&h.m.clockHigh==copy.clockHigh&&h.m.dataLine()==copy.dataLine());++count;}
  for(size_t n=0;n<state.size();++n){Ps2Mouse bad;const uint8_t*p=state.data();assert(!bad.load(p,p+n,w));++count;}
 }
 printf("PS/2 direct-adapter three wiring modes, command frames, parity, clocks, queue, state: %u PASS\n",count);
}
