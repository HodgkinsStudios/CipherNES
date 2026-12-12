// Independent arithmetic reference for the original MMC1 PRG map.
#include "Mappers/Mapper001.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
static uint32_t expected(unsigned prg,unsigned chr,bool fixed,bool a,bool a12,
                         unsigned control,unsigned c0,unsigned c1,unsigned p,uint16_t addr) {
    if(fixed)return addr&0x7fffu;
    const unsigned outer=(!chr&&prg>16)?(((control&16)&&a12?c1:c0)&16):0;
    const unsigned mode=(control>>2)&3, sel=p&15;
    if(mode<2) return prg<=1 ? addr&0x3fffu : (((outer|(sel&14))/2)%std::max(1u,prg/2))*32768+(addr&0x7fff);
    auto fixedA17=[&](unsigned b){return a&&(p&16)?(b&~8u)|(p&8):b;};
    unsigned b=outer|sel;
    if(mode==2&&addr<0xc000)b=fixedA17(outer);
    if(mode==3&&addr>=0xc000)b=fixedA17(outer|(prg>16?15:prg?prg-1:0));
    return (b%std::max(1u,prg))*16384+(addr&0x3fff);
}
static void serial(Mapper001& m,uint16_t addr,unsigned v){
    uint32_t off;for(unsigned i=0;i<5;++i){m.cpuClockEx(0,0,false,false);m.cpuClockEx(0,0,false,false);assert(m.cpuMapWrite(addr,off,(v>>i)&1));}
}
int main(){
    uint64_t checks=0; uint32_t rng=0x106502u;
    auto next=[&](){rng=rng*1664525u+1013904223u;return rng>>16;};
    for(unsigned prg:{0u,1u,2u,3u,7u,8u,15u,16u,17u,31u,32u,33u,255u})
    for(unsigned chr:{0u,1u,4u}) for(unsigned sub:{0u,3u,5u,7u}){
        Mapper001 m(prg,chr,sub,false,32768,8192);
        auto check=[&](bool exhaustive){
            std::vector<uint8_t> state;m.saveState(state);assert(state.size()==9);
            for(unsigned a12=0;a12<2;++a12){m.ppuAddressBus(a12?0x1000:0);
                unsigned stride=exhaustive?1:257;
                for(unsigned addr=0x8000;addr<=0xffff;addr+=stride){uint32_t off=0;assert(m.cpuMapRead(addr,off));assert(off==expected(prg,chr,sub==5&&prg==2,sub==3,a12,state[2],state[3],state[4],state[5],addr));++checks;}
                for(uint16_t addr:{0xbfff,0xc000,0xffff}){uint32_t off=0;assert(m.cpuMapRead(addr,off));assert(off==expected(prg,chr,sub==5&&prg==2,sub==3,a12,state[2],state[3],state[4],state[5],addr));++checks;}
            }
        };
        check(true);
        for(unsigned n=0;n<64;++n){serial(m,0x8000,next()&31);serial(m,0xa000,next()&31);serial(m,0xc000,next()&31);serial(m,0xe000,next()&31);check(false);
            std::vector<uint8_t> state;m.saveState(state);m.reset();auto p=static_cast<const uint8_t*>(state.data());assert(m.loadState(p,p+state.size()));check(false);
            uint32_t off;assert(m.cpuMapWrite(0x8000,off,0x80));check(false);
            // Truncated loads historically mutate fields read before failure.
            state[2]=next()&31;state[3]=next()&31;state[4]=next()&31;state[5]=next()&31;
            p=state.data();assert(!m.loadState(p,state.data()+2+(n%7)));check(false);
        }
        m.reset();check(false);
    }
    std::printf("PASS MMC1 cached PRG mapping: %llu address checks, resets, serial writes, both A12 levels and state loads\n",static_cast<unsigned long long>(checks));
}
