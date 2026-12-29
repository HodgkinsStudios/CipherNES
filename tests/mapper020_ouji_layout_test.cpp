// Synthetic low-level disk format test; no authentic ROM, firmware or data.
#include <cassert>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <cstdio>
#define private public
#include "Mappers/Mapper020.h"
#undef private
static uint16_t crc(const uint8_t* p,size_t n){uint16_t c=0;for(size_t k=0;k<n;++k){c^=p[k];for(unsigned i=0;i<8;++i)c=(c&1)?uint16_t((c>>1)^0x8408):uint16_t(c>>1);}return c;}
static std::vector<uint8_t> image(bool hidden,size_t& data,size_t& length){
 std::vector<uint8_t> b(58,0);b[0]=1;std::memcpy(b.data()+1,"*NINTENDO-HVC*",14);std::memcpy(b.data()+16,"OUJI",4);b[56]=2;b[57]=4;
 auto record=[&](const char* name,uint16_t address,uint16_t declared,size_t actual,uint8_t type,unsigned ordinal){
  std::vector<uint8_t> h(17,0);h[0]=3;h[1]=h[2]=uint8_t(ordinal);std::memcpy(h.data()+3,name,8);h[11]=uint8_t(address);h[12]=uint8_t(address>>8);h[13]=uint8_t(declared);h[14]=uint8_t(declared>>8);h[15]=type;h[16]=4;b.insert(b.end(),h.begin(),h.end());
  if(actual>10000)data=b.size();for(size_t n=0;n<actual;++n)b.push_back(uint8_t(1+(n*7u)%255u));
 };
 if(hidden)record("SYNTHVRM",0x2800,224,224,2,0);
 record("SYNTHPRG",0xdc00,1024,1024,0,hidden?1:0);
 record("KYODAKLL",0x2000,1,1,0,2);record("KYODAKLL",0x2000,1,1,0,3);
 length=hidden?0xe000u:0xc000u;record("KYODAKLL",0x2000,1,length,0,4);assert(b.size()<=65500);b.resize(65500,0);return b;
}
static void check(bool hidden){
 size_t offset=0,length=0;auto raw=image(hidden,offset,length);const char* save=hidden?"synthetic-hidden.fds.sav":"synthetic-counted.fds.sav";std::remove(save);
 {Mapper020 d(1,0,raw,save,false);assert(d.diskSideCount()==1&&d.saveStateVersion()==3);assert(d.rebuildImage()==raw);const auto& s=d.diskSides[0];size_t pos=0;bool found=false;
  // Match the entire original data block rather than scanning for single
  // sync bytes which are legal anywhere in the intact payload.
  for(size_t i=1;i+length+2<s.size();++i)if(s[i-1]==0x80&&s[i]==4&&std::equal(raw.begin()+offset,raw.begin()+offset+length,s.begin()+i+1)){pos=i+1;found=true;break;}
  assert(found&&crc(s.data()+pos-2,length+4)==0);assert(s[pos+length+2]==0&&s[pos+length+3]==0);
  // Ordinary physical-byte writes through the internal disk drive buffer.
  const size_t changed=length/2;d.diskPosition=uint32_t(pos+changed);d.writeDiskByte(uint8_t(s[pos+changed]^0x40));raw[offset+changed]^=0x40;
  const uint16_t v=crc(s.data()+pos-2,length+2);d.diskPosition=uint32_t(pos+length);d.writeDiskByte(uint8_t(v));d.diskPosition++;d.writeDiskByte(uint8_t(v>>8));assert(crc(s.data()+pos-2,length+4)==0);assert(d.rebuildImage()==raw);d.flushPersistentData();
  std::vector<uint8_t> state;d.saveState(state);Mapper020 e(1,0,raw,"",false);const uint8_t* p=state.data();assert(e.loadState(p,p+state.size())&&e.rebuildImage()==raw);
  auto old=state;old[0]=2;const uint8_t* prior=old.data();assert(!e.loadState(prior,prior+old.size()));
 }
 {std::ifstream f(save,std::ios::binary);std::vector<uint8_t> re((std::istreambuf_iterator<char>(f)),{});assert(re==raw);Mapper020 d(1,0,re,"",false);assert(d.rebuildImage()==raw);}
 std::remove(save);
 // Unknown disk ID or truncated shape cannot activate the extended parser.
 auto unrelated=raw;unrelated[16]='X';Mapper020 d(1,0,unrelated,"",false);assert(d.diskSideCount()==1&&d.saveStateVersion()==2);
}
int main(){check(false);check(true);std::puts("PASS counted/hidden original long physical block boundaries, exact CRC, untouched metadata, data write/sidecar round-trip and save-state recovery");}
