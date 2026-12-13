// Malformed cartridge states must leave every FFE register and RAM byte unchanged.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
static void makeRom(unsigned mapper,unsigned sub) {
    std::vector<uint8_t> r(16+8*16384+4*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=8;r[5]=4;r[6]=(mapper<<4)|1;r[7]=(mapper&0xf0)|8;r[8]=sub<<4;
    std::ofstream f("state.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());
}
static std::vector<uint8_t> save(Cartridge&c){std::vector<uint8_t>s;c.saveState(s);return s;}
static uint32_t u32(const std::vector<uint8_t>&v,size_t off){uint32_t n;std::memcpy(&n,v.data()+off,4);return n;}
static void set32(std::vector<uint8_t>&v,size_t off,uint32_t n){std::memcpy(v.data()+off,&n,4);}
int main(){
    for(unsigned mapper:{6u,8u,12u,17u}){
        makeRom(mapper,mapper==12?1:0);Cartridge c("state.nes");assert(c.imageValid());c.resetMapper(true);
        assert(c.cpuWrite(0x6000,0x15));assert(c.cpuWrite(0x42FC,0x20));assert(c.cpuWrite(0x8000,0x88));assert(c.ppuWrite(0x1F00,0x44));
        assert(c.cpuWrite(0x4502,0xff)&&c.cpuWrite(0x4503,0xff));c.cpuClock();assert(c.irqState());
        const auto live=save(c);c.resetMapper(true);const auto incoming=save(c);
        const auto* p=live.data();assert(c.loadState(p,p+live.size())&&p==live.data()+live.size());assert(save(c)==live);
        const size_t base=mapper==12?12:8, prg=base+4, chrlen=prg+u32(incoming,base), chr=chrlen+4, extlen=chr+u32(incoming,chrlen), flags=extlen+4+u32(incoming,extlen);
        auto reject=[&](const std::vector<uint8_t>&bad,size_t n){const uint8_t* pos=bad.data();assert(!c.loadState(pos,pos+n));assert(pos==bad.data()&&save(c)==live&&c.imageValid()&&c.irqState());};
        for(size_t cut:{size_t(0),size_t(1),base,prg,chrlen,chr,extlen,flags,flags+1,flags+2,flags+3,incoming.size()-1})reject(incoming,cut);
        for(size_t off:{size_t(0),base-5,base-3,base-1,flags+2}){auto bad=incoming;bad[off]=off==0||off==flags+2?0:0xff;reject(bad,bad.size());}
        for(size_t off:{base,chrlen,extlen}){auto bad=incoming;set32(bad,off,1);reject(bad,bad.size());}
        // All state data parsed successfully: only now may it replace the live state.
        p=incoming.data();assert(c.loadState(p,p+incoming.size())&&p==incoming.data()+incoming.size());assert(save(c)==incoming&&!c.irqState());
        c.resetMapper(true);assert(save(c)==incoming);
    }
    std::remove("state.nes");puts("PASS FFE all four boards: malformed header, memory lengths, truncated register state, missing mapper, atomic rejection and valid restore");
}
