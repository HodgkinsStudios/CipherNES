#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "../state_io.h"
#include <array>

// 8025-family enhanced MMC3 bus wiring. Registers and board-specific pin
// routing are documented at https://www.nesdev.org/wiki/INES_Mapper_176.
// IRQ counter uses CipherNES's existing MMC3 silicon timing, not a new
// scanline approximation. Existing legacy Super24 multichip mapper stays
// separate because its normalized physical chip layout is different.
class Mapper8025 final : public Mapper {
public:
    Mapper8025(uint16_t p,uint16_t c,uint8_t sub,uint32_t work,uint32_t patternRam)
        :Mapper(p,c),sub(sub),workBytes(work),ramBytes(patternRam),irq(p,c,0,false){reset();}
    static bool geometry(uint16_t p,uint16_t c,uint8_t sub,uint32_t w,uint32_t r){
        auto pow2=[](uint32_t n){return n&&(n&(n-1))==0;};
        return sub<=5&&p>=2&&pow2(p)&&p<=4096&&(!c||pow2(c))&&c<=4096&&
            (w==0||w==8192||(sub==2&&w==32768))&&
            ((!r&&c)||(r>=8192&&r<=262144&&pow2(r)))&&
            (sub==2||sub==3||sub==5||sub==4||p<=128);
    }
    uint32_t capabilities()const override{
        return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;
    }
    void reset()override{
        outer.fill(0);inner={0,2,4,5,6,7,0,1,0xfe,0xff,0xff,0xff};
        select=mirror=ramConfig=bankLatch=msb=0;irq.reset();
    }
    void reset(bool)override{reset();}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000){
            if(!workBytes||!(ramConfig&0x80))return false;
            if(a>=0x6000){m=PRG_RAM_FLAG|((ramBank()*8192u+(a&0x1fff))%workBytes);return true;}
            if(a>=0x5000&&externalRamMode()&&!(ramConfig&0x40)){
                m=PRG_RAM_FLAG|((0x5000u+(a&0xfff))%workBytes);return true;
            }
            return false;
        }
        uint32_t base=prgBase(),slot=(a>>13)&3u,page;
        unsigned mode=extended()?0u:outer[0]&7u;
        if(mode==3||mode==4){uint32_t mask=mode==3?1u:3u;page=(base&~mask)|(slot&mask);}
        else if(mode==5){page=(base&~15u)|((slot&2u?7u:bankLatch&7u)<<1)|(slot&1u);}
        else {
            uint32_t mask=mode==1?31u:mode==2?15u:(sub==1||sub==3||extended()?255u:63u);
            uint32_t bank;
            unsigned pos=slot;
            if((select&0x40)&&!(pos&1u))pos^=2;
            if(pos<2)bank=inner[6+pos];
            else if(extended())bank=inner[6+pos];
            else bank=pos==2?0xfe:0xff;
            page=(base&~mask)|(bank&mask);
        }
        m=((page%(uint32_t(prgBanks)*2u))<<13)|(a&0x1fff);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        m=0;
        if(a>=0x4800&&a<0x5000&&sub==5){msb=d;return true;}
        if(a>=0x5000&&a<0x6000){
            // Board jumper position zero enables register decoding when A4
            // is high. Unselected aliases do not act as write registers.
            if(externalRamMode()&&!(ramConfig&0x40)) {
                if(cpuMapRead(a,m))return true;
                return false;
            }
            if(!(a&0x10))return false;
            unsigned r=a&(sub==3?7u:3u);outer[r]=d;return true;
        }
        if(a>=0x6000&&a<0x8000){
            if(!cpuMapRead(a,m))return false;
            if(!externalRamMode()&&(ramConfig&0x40))m=0;
            return true;
        }
        if(a<0x8000)return false;
        bankLatch=d;
        // Real 8025 decodes A1 as well as A0, so $9FFE/$9FFF do not
        // alias the MMC3 bank register pair.
        if(a&2u)return true;
        switch(a&0xe001u){
        case 0x8000:
            if(sub==2&&d==0x46)d=0x47;else if(sub==2&&d==0x47)d=0x46;
            select=d;break;
        case 0x8001:{unsigned r=select&(extended()?15u:7u);if(r<inner.size())inner[r]=d;break;}
        case 0xa000:mirror=d&3u;break;
        case 0xa001:ramConfig=(sub==2&&(d&0x20))?d:(d&0xc0);break;
        case 0xc000:case 0xc001:case 0xe000:case 0xe001:
            irq.cpuMapWrite(a,m,d);break;
        default:break;
        }
        m=0;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;
        uint32_t base=chrBase(),page,slot=a>>10;
        if(outer[0]&0x40){
            uint32_t mask=(sub==1&&!(outer[0]&0x20))?(outer[0]&0x10?15u:31u):7u;
            uint32_t latch=(mask>7?(bankLatch<<3)&mask:0u);
            page=(base&~mask)|latch|slot;
        }else{
            if(select&0x80)slot^=4;
            unsigned innerPage;
            if(slot<4){
                const unsigned r=slot>>1;
                if(extended())innerPage=inner[(slot&1u)?10+r:r];
                else innerPage=(inner[r]&0xfeu)|(slot&1u);
            }else innerPage=inner[slot-2];
            uint32_t mask=(outer[0]&0x10)?127u:255u;
            page=(base&~mask)|(innerPage&mask);
        }
        const bool writable=ramBytes&&(!chrBanks||
            ((sub==0||sub==1)&&(outer[0]&0x20)&&!(sub==1&&(outer[0]&0x40)))||
            (sub==2&&externalRamMode()&&(ramConfig&4u)&&page<8u));
        if(writable){
            m=((page*1024u)+(a&0x3ffu))%ramBytes;
            if(chrBanks)m|=CHR_RAM_FLAG;
        }else if(chrBanks)m=(page%(uint32_t(chrBanks)*8u))*1024u+(a&0x3ffu);
        else m=CHR_OPEN_BUS;
        return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{
        if(!ppuMapRead(a,m)||m==CHR_OPEN_BUS)return false;
        return !chrBanks||(m&CHR_RAM_FLAG)!=0;
    }
    uint8_t mirroringOverride()const override{
        if(externalRamMode()&&(mirror&2u))return mirror&1u?4u:3u;
        return (mirror&1u)?0u:1u;
    }
    bool irqState()const override{return irq.irqState();}
    void irqClear()override{irq.irqClear();}
    void ppuAddressBus(uint16_t a)override{irq.ppuAddressBus(a);}
    void saveState(std::vector<uint8_t>&o)const override{
        using namespace ciphernes_state;
        write_u32(o,0x35323038u);write_bytes(o,outer.data(),outer.size());write_bytes(o,inner.data(),inner.size());
        write_u8(o,select);write_u8(o,mirror);write_u8(o,ramConfig);write_u8(o,bankLatch);write_u8(o,msb);irq.saveState(o);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        using namespace ciphernes_state;uint32_t tag;std::array<uint8_t,8> o;std::array<uint8_t,12> n;uint8_t s,m,r,b,h;
        if(!read_u32(p,e,tag)||tag!=0x35323038u||!read_bytes(p,e,o.data(),o.size())||!read_bytes(p,e,n.data(),n.size())||
          !read_u8(p,e,s)||!read_u8(p,e,m)||m>3||!read_u8(p,e,r)||!read_u8(p,e,b)||!read_u8(p,e,h)||!irq.loadState(p,e))return false;
        outer=o;inner=n;select=s;mirror=m;ramConfig=r;bankLatch=b;msb=h;return true;
    }
private:
    uint8_t sub;uint32_t workBytes,ramBytes;Mapper004 irq;
    std::array<uint8_t,8> outer{};std::array<uint8_t,12> inner{};
    uint8_t select=0,mirror=0,ramConfig=0,bankLatch=0,msb=0;
    bool extended()const{return (sub==1||sub==2)&&(outer[3]&2u);}
    bool externalRamMode()const{return sub==2&&(ramConfig&0x20u);}
    unsigned ramBank()const{return externalRamMode()?ramConfig&3u:0u;}
    uint32_t prgBase()const{
        uint32_t base=(outer[1]&0x7fu)*2u;
        if(sub==2)base|=uint32_t(outer[0]&8u)<<5|uint32_t(outer[0]&0x80u)<<2|
                            uint32_t(outer[2]&0xc0u)<<4|uint32_t(outer[2]&0x20u)<<7;
        if(sub==3)base|=uint32_t(outer[5]&15u)<<8;
        if(sub==4)base|=uint32_t(outer[2]&0x80u)<<1;
        if(sub==5)base=(base&63u)|uint32_t(msb&63u)<<6;
        return base;
    }
    uint32_t chrBase()const{
        uint32_t base=uint32_t(outer[2])*8u;
        if(sub==3)base|=uint32_t(outer[6]&15u)<<11;
        return base;
    }
};
