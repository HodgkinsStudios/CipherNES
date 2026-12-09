#pragma once
#include "FamilyBasicTape.h"
#include <cstring>
// Uncompressed PCM 8/16-bit mono/stereo; simple zero-crossing slicer.
namespace family_wav {
using Tape=FamilyBasicTape;
inline uint16_t u16(const uint8_t* p){return uint16_t(p[0])|(uint16_t(p[1])<<8);}
inline void put16(std::vector<uint8_t>& v,uint16_t n){v.push_back(uint8_t(n));v.push_back(uint8_t(n>>8));}
inline bool import(const std::vector<uint8_t>& v,uint8_t region,Tape& result){
 if(v.size()<12||std::memcmp(v.data(),"RIFF",4)||std::memcmp(v.data()+8,"WAVE",4)||uint64_t(Tape::get(v.data()+4))+8!=v.size())return false;
 const uint8_t *fmt=nullptr,*data=nullptr;uint32_t fn=0,dn=0;
 for(size_t i=12;i+8<=v.size();){uint32_t n=Tape::get(v.data()+i+4);if(uint64_t(i)+8+n+(n&1)>v.size())return false;
 if(!std::memcmp(v.data()+i,"fmt ",4)){fmt=v.data()+i+8;fn=n;}if(!std::memcmp(v.data()+i,"data",4)){data=v.data()+i+8;dn=n;}i+=8ull+n+(n&1);}
 if(!fmt||fn<16||!data||u16(fmt)!=1)return false;uint32_t sr=Tape::get(fmt+4);unsigned ch=u16(fmt+2),bits=u16(fmt+14),align=u16(fmt+12);
 if(sr<8000||sr>192000||(ch!=1&&ch!=2)||(bits!=8&&bits!=16)||align!=ch*(bits/8)||dn%align||!dn)return false;
 Tape t;t.create(region);uint32_t phase=0;for(uint32_t i=0;i<dn;i+=align){int sample=0;for(unsigned c=0;c<ch;++c){auto p=data+i+c*(bits/8);sample+=bits==8?(int(*p)-128)*256:int(int16_t(u16(p)));}phase+=t.rate;uint32_t ticks=phase/sr;phase%=sr;if(!t.append(sample>0,ticks))return false;}
 result=std::move(t);return true;
}
inline bool exportPcm(const Tape& t,std::vector<uint8_t>& v){constexpr uint32_t sr=96000;uint64_t samples=t.length()*sr/t.rate;if(samples>32000000||!samples)return false;v={'R','I','F','F'};Tape::put(v,uint32_t(36+samples*2));v.insert(v.end(),{'W','A','V','E','f','m','t',' '});Tape::put(v,16);put16(v,1);put16(v,1);Tape::put(v,sr);Tape::put(v,sr*2);put16(v,2);put16(v,16);v.insert(v.end(),{'d','a','t','a'});Tape::put(v,uint32_t(samples*2));uint64_t elapsed=0,emitted=0;for(auto run:t.runs){elapsed+=run&Tape::MaxRun;uint64_t until=elapsed*sr/t.rate;while(emitted<until){put16(v,uint16_t(run>>31?20000:-20000));++emitted;}}return true;}
}
