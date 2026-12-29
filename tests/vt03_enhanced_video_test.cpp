#include "Mappers/MapperVt02.h"
#include "Vt03Video.h"
#include <cassert>
#include <cstdio>
int main(){
  MapperVt02 m(256,false,0,true);uint32_t p=0;
  assert(m.isVt03()&&m.videoControl()==0);
  m.cpuWriteDirect(0x2016,4);m.cpuWriteDirect(0x2017,6);
  // Standard 1KiB mode same bank and sequential bitplane.
  assert(m.mapVt03Plane(0x23,3,0,0,p)&&p==4u*1024u+2u*16u+3u);
  assert(m.mapVt03Plane(0x2b,4,0,1,p)&&p==4u*1024u+2u*16u+8u+3u);
  // VT03 background EVA (attribute bits and BKPAGE), 32 bytes per tile.
  m.cpuWriteDirect(0x2010,0x96);m.cpuWriteDirect(0x2018,0x08);
  const unsigned bgBank=(4u<<3)|5u; // attr1, BKPAGE1
  for(unsigned plane=0;plane<4;++plane){
    assert(m.mapVt03Plane(0x23,3,1,plane,p)&&p==bgBank*2048u+2u*32u+plane*8u+3u);
    // Sprite EVA disabled by $96: separate conventional bank.
    assert(m.mapVt03Plane(0x23,5,1,plane,p)&&p==4u*2048u+2u*32u+plane*8u+3u);
  }
  m.cpuWriteDirect(0x2011,1);m.cpuWriteDirect(0x4106,0);
  assert(m.mapVt03Plane(0x23,3,1,3,p)&&p==((4u<<3)|1u)*2048u+2u*32u+24u+3u);
  m.cpuWriteDirect(0x4106,1);
  assert(m.mapVt03Plane(0x23,3,1,3,p)&&p==bgBank*2048u+2u*32u+24u+3u);
  m.cpuWriteDirect(0x2018,3);
  assert(m.mapVt03Plane(0x23,0,0,0,p)&&p==((4u<<3)|3u)*2048u+2u*32u+3u);
  m.cpuWriteDirect(0x2010,0x97);assert(m.mapVt03Plane(0x23,3,0,0,p)&&p==Mapper::CHR_OPEN_BUS);
  // Exact independently matched Sports submapper4 native address permutation,
  // conventional MMC3 forwards the canonical decoded registers.
  MapperVt02 sports(256,false,0,true,true);
  sports.cpuWriteDirect(0x2012,6);sports.cpuWriteDirect(0x2013,2);sports.cpuWriteDirect(0x2014,4);
  sports.cpuWriteDirect(0x2015,0);sports.cpuWriteDirect(0x2016,7);sports.cpuWriteDirect(0x2017,5);
  for(unsigned slot=0;slot<8;++slot)assert(sports.ppuMapRead(uint16_t(slot*1024),p)&&p==slot*1024u);
  sports.cpuMapWrite(0x8000,p,2);sports.cpuMapWrite(0x8001,p,13);assert(sports.ppuMapRead(0x1000,p)&&p==13u*1024u);
  // Extra CGRAM cells, mirror only documented $3F10/14/18/1C, pair low/high.
  vt03_video::State s;s.write(0,0x21);s.write(0x10,0x32);assert(s.read(0)==0x32);
  s.write(0x24,5);assert(s.read(4)!=s.read(0x24));
  s.write(0x44,0x1a);s.write(0xc4,0x2f);assert(s.sample(0x44,true)==(0x1000|0x1a|0x2f*64u));
  assert(s.sample(0x44,false)==0x1a);
  assert(vt03_video::select(true,3,15,true)==127);
  assert(vt03_video::select(false,0,4,true)==0x20);
  assert(vt03_video::select(false,0,8,true)==0x40);
  assert(vt03_video::select(false,1,3,true)==0x07);
  assert(vt03_video::select(true,2,9,true)==0x59);
  assert(vt03_video::select(false,3,15,true)==111);
  assert(vt03_video::select(true,3,0,true)==0);
  assert(vt03_video::select(false,3,3,false)==15);
  s.bg2=0xa55au;s.bg3=0x5aa5u;s.next2=0x12;s.next3=0x34;s.spr2[7]=0x80;s.spr3[7]=0x40;s.video[1]=s.sample(0x44,true);
  std::vector<uint8_t> o;s.save(o);vt03_video::State t;const uint8_t *q=o.data();assert(t.load(q,q+o.size())&&q==o.data()+o.size());assert(t.cgram==s.cgram&&t.spr2==s.spr2&&t.spr3==s.spr3&&t.bg2==s.bg2&&t.bg3==s.bg3&&t.video==s.video);
  // Neutral grayscale codes yield equal RGB channels.
  auto gray=vt03_video::color(0x080);assert(((gray>>16)&255u)==((gray>>8)&255u)&&((gray>>8)&255u)==(gray&255u));
  puts("VT03 documented plane stride, background EVA, CPU EVA, CGRAM pair/mirror and serialized extra state; independent approximate color conversion");
}
