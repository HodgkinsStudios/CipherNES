#pragma once
#include "Mapper.h"
#include "Mapper004.h"
#include "Mapper8025.h"
#include "../state_io.h"

// HP10xx/HP20xx multicart ASIC, documented at
// https://www.nesdev.org/wiki/NES_2.0_Mapper_260. Uses the existing native
// MMC3 core for standard CPU register, RAM, mirroring and IRQ behavior.
class MapperHP260 final : public Mapper {
public:
    MapperHP260(uint16_t p,uint16_t c,uint32_t ram):Mapper(p,c),core(p,c,ram){reset();}
    static bool geometry(uint16_t p,uint16_t c,uint32_t ram){
      return p>=2&&p<=64&&!(p&(p-1))&&(c==0||(!(c&(c-1))&&c<=128))&&(ram==0||ram==8192);
    }
    uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS|
       MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_CPU_PARTIAL_BUS;}
    void reset()override{mode=prgBase=chrBase=latch=0;core.reset();}
    bool cpuPeekDirect(uint16_t a,uint8_t& d)const override{
        if((a&0xf003u)!=0x5000u)return false;
        d&=0xfcu;return true; // default physical DIP switch setting zero
    }
    bool cpuReadDirect(uint16_t a,uint8_t&d)override{return cpuPeekDirect(a,d);}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000)return core.cpuMapRead(a,m);
        unsigned page,slot=(a>>13)&3u,base=uint32_t(prgBase)*2u;
        unsigned modeId=mode&7u;
        if(modeId<4u){
            uint32_t mapped;if(!core.cpuMapRead(a,mapped))return false;
            unsigned mask=(modeId&2u)?15u:31u;page=(base&~mask)|((mapped>>13)&mask);
        }else {unsigned mask=modeId==4u?1u:3u;page=(base&~mask)|(slot&mask);}
        m=(page&(prgBanks*2u-1u))*8192u+(a&0x1fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        if(a>=0x5000&&a<0x6000){
            if(!(mode&0x80u)){
                switch(a&3u){case 0:mode=d;break;case 1:prgBase=d&0x3fu;break;case 2:chrBase=d&0x7fu;break;default:break;}
            }
            m=0;return true;
        }
        if(a>=0x8000)latch=d&7u;
        return core.cpuMapWrite(a,m,d);
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;
        unsigned page,base=uint32_t(chrBase)*8u,modeId=mode&7u;
        if(modeId<4u){
            uint32_t mapped;if(!core.ppuMapRead(a,mapped))return false;
            unsigned mask=(modeId&1u)?127u:255u;page=(base&~mask)|((mapped>>10)&mask);
        }else{
            unsigned mask=modeId==7u?31u:modeId==6u?15u:7u;
            page=(base&~mask)|((uint32_t(latch&3u)*8u)&mask)|(a>>10);
        }
        m=(page&((chrBanks?chrBanks*8u:8u)-1u))*1024u+(a&0x3ffu);return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return !chrBanks&&ppuMapRead(a,m);}
    uint8_t mirroringOverride()const override{
        return (mode&7u)<4u?core.mirroringOverride():(latch&4u?0u:1u);
    }
    bool irqState()const override{return core.irqState();}
    void irqClear()override{core.irqClear();}
    void ppuAddressBus(uint16_t a)override{core.ppuAddressBus(a);}
    void saveState(std::vector<uint8_t>&out)const override{
        using namespace ciphernes_state;write_u8(out,mode);write_u8(out,prgBase);write_u8(out,chrBase);write_u8(out,latch);core.saveState(out);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        using namespace ciphernes_state;uint8_t m,b,c,l;if(!read_u8(p,e,m)||!read_u8(p,e,b)||b>63||!read_u8(p,e,c)||c>127||!read_u8(p,e,l)||l>7||!core.loadState(p,e))return false;
        mode=m;prgBase=b;chrBase=c;latch=l;return true;
    }
private:
    Mapper004 core;uint8_t mode=0,prgBase=0,chrBase=0,latch=0;
};
