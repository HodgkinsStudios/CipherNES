// Independently tabulated play-mode register behavior from NESdev Super Magic Card.
// No external ROMs; page markers let each bus mapping be verified through Cartridge.
#include "cartridge.h"
#include "Mappers/Mapper006.h"
#include "Mappers/Mapper017.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

static void fixture(unsigned m) {
    const unsigned p=m==17?32:16,c=m==17?32:4;
    std::vector<uint8_t> b(16+p*16384+c*8192);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=p;b[5]=c;b[6]=uint8_t(m<<4);b[7]=uint8_t((m&0xf0)|8);b[8]=m==6?16:0;
    for(unsigned page=0;page<p*2;++page)std::fill_n(b.begin()+16+page*8192,8192,uint8_t(page));
    for(unsigned page=0;page<c*8;++page)std::fill_n(b.begin()+16+p*16384+page*1024,1024,uint8_t(page));
    std::ofstream f("matrix.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
struct Expected { unsigned lo,hi,chr; };
static Expected expected(unsigned m,unsigned d) {
    const unsigned low[]={d%8,(d/4)%16,d%16,15,2*((d/16)%4),6,6,6};
    const unsigned high[]={7,7,15,d%16,2*((d/16)%4)+1,7,7,7};
    const unsigned chr[]={0,d%4,0,(d/16)%4,d%4,d%4,d%2,0};
    return {low[m],high[m],chr[m]};
}
static uint8_t cpu(Cartridge& c,uint16_t a){uint8_t v=0;assert(c.cpuRead(a,v));return v;}
static uint8_t ppu(Cartridge& c,uint16_t a){uint8_t v=0;assert(c.ppuRead(a,v));return v;}
static std::vector<uint8_t> save(Cartridge& c){std::vector<uint8_t>s;c.saveState(s);return s;}
int main(){
    for(unsigned mapper:{6u,8u,17u}){
        fixture(mapper);Cartridge c("matrix.nes");assert(c.imageValid());c.resetMapper(true);
        if(mapper==17){assert(c.cpuWrite(0x4500,0x46));assert(c.cpuWrite(0x43ff,0));}
        for(unsigned mode=0;mode<8;++mode){
            for(unsigned d=0;d<256;++d){
                assert(c.cpuWrite(0x42fe,uint8_t(mode<<5)));assert(c.cpuWrite(0x8000,uint8_t(d)));
                auto e=expected(mode,d);
                assert(cpu(c,0x8000)==2*e.lo&&cpu(c,0xa000)==2*e.lo+1);
                assert(cpu(c,0xc000)==2*e.hi&&cpu(c,0xe000)==2*e.hi+1);
                assert(ppu(c,0)==8*e.chr&&ppu(c,0x1fff)==8*e.chr+7);
                assert(c.ppuWrite(0,uint8_t(8*e.chr))==(mode<4));
            }
        }
        for(unsigned m=0;m<4;++m){
            assert(c.cpuWrite(uint16_t(0x42fe + (m/2)),uint8_t((m%2)*16)));
            const Cartridge::Mirror expected[]={Cartridge::Mirror::ONE_SCREEN_LO,Cartridge::Mirror::ONE_SCREEN_HI,Cartridge::Mirror::VERTICAL,Cartridge::Mirror::HORIZONTAL};
            assert(c.mirroring()==expected[m]);
        }
        // 2M slots: each independent selector, with a single shared CHR selector.
        assert(c.cpuWrite(0x42fe,0x20)&&c.cpuWrite(0x43fe,0));
        unsigned count=mapper==17?64:32;
        for(unsigned page=0;page<64;++page){
            for(unsigned slot=0;slot<4;++slot){
                unsigned d=((page+slot)%64)*4+slot;
                assert(c.cpuWrite(uint16_t(0x8000+slot*8192),uint8_t(d)));
                assert(cpu(c,uint16_t(0x8000+slot*8192))==(page+slot)%count);
                assert(ppu(c,0)==slot*8);
            }
            for(unsigned slot=0;slot<4;++slot)assert(cpu(c,uint16_t(0x8000+slot*8192))==(page+slot)%count);
        }
        if(mapper==17){
            assert(c.cpuWrite(0x43fc,0));
            for(unsigned page=0;page<64;++page)for(unsigned slot=0;slot<4;++slot){
                assert(c.cpuWrite(uint16_t(0x4504+slot),uint8_t(page|0xc0)));
                assert(cpu(c,uint16_t(0x8000+slot*8192))==page);
            }
            assert(c.cpuWrite(0x4500,0x45)); // 1K CHR, external nametables, MMC4 disabled
            for(unsigned page=0;page<256;++page){
                for(unsigned slot=0;slot<8;++slot){assert(c.cpuWrite(uint16_t(0x4510+slot),uint8_t(page)));assert(ppu(c,uint16_t(slot*1024))==page);}
                for(unsigned slot=0;slot<4;++slot){assert(c.cpuWrite(uint16_t(0x4518+slot),uint8_t(page)));assert(ppu(c,uint16_t(0x2000+slot*1024))==page);}
            }
            for(unsigned bank=0;bank<4;++bank){assert(c.cpuWrite(0x4500,uint8_t(0x47|bank*16)));assert(c.cpuWrite(0x6000,uint8_t(0xa0+bank)));}
            for(unsigned bank=0;bank<4;++bank){assert(c.cpuWrite(0x4500,uint8_t(0x47|bank*16)));assert(cpu(c,0x6000)==0xa0+bank);}
        }
        // Save at the end of the sweep; reset, then restore every byte.
        auto s=save(c);c.resetMapper(true);auto p=s.data();const uint8_t* q=p;assert(c.loadState(q,p+s.size())&&q==p+s.size()&&save(c)==s);
    }
    // Modern mapper records reject out-of-range electrical fields. Cartridge
    // staging in CP108 guarantees these failures cannot mutate live state.
    Mapper006 m6(16,4);std::vector<uint8_t>s6;m6.saveState(s6);
    for(unsigned off:{0u,2u,4u,8u}){auto bad=s6;bad[off]=0xfe;const uint8_t*p=bad.data();Mapper006 dest(16,4);assert(!dest.loadState(p,p+bad.size()));}
    Mapper017 m17(32,32);m17.reset();std::vector<uint8_t>s17;m17.saveState(s17);
    for(unsigned off:{0u,1u,5u,11u}){auto bad=s17;bad[off]=0xfe;const uint8_t*p=bad.data();Mapper017 dest(32,32);assert(!dest.loadState(p,p+bad.size()));}
    std::remove("matrix.nes");std::puts("PASS 6144 latch values, 768 2M slot writes, 256 4M slot writes, 3072 CHR/nametable page selections, WRAM, mirroring, state roundtrip and range rejection");
}
