#pragma once
#include "Mapper.h"
#include "MapperDxROM.h"
#include "../state_io.h"

// Hardware address/data-latch boards. Board routing facts are independently
// documented in NESdev specifications and the pinned FCEUmm board sources
// (sachen.c, 213.c, addrlatch.c and n625092.c); no reference code is linked.
class MapperNewDiscrete final : public Mapper {
public:
    MapperNewDiscrete(uint16_t p,uint16_t c,uint16_t id,uint8_t sub):Mapper(p,c),kind(id),sub(sub){}
    static bool geometry(uint16_t p,uint16_t c,uint16_t id,uint8_t sub){
        switch(id){
        case 63:return sub<=1&&!c&&p>=2&&p<=(sub==1?128u:256u);
        case 143:return sub==0&&p==2&&c==1;
        case 148:return sub==0&&(p==2||p==4)&&(c==1||c==2||c==4||c==8);
        case 213:return sub==0&&(p==2||p==4||p==8||p==16||p==32)&&(c==2||c==4||c==8||c==16||c==32);
        case 214:return sub==0&&(p==1||p==2||p==4)&&(c==1||c==2||c==4);
        case 217:return sub==0&&((p==8&&(c==8||c==16))||(p==4&&c==4)); // documented address-latch PCB; 64 KiB PRG/32 KiB CHR mirror unused high address pins
        case 221:return sub<=1&&(p==16||p==32||p==64||p==128)&&!c;
        default:return false;
        }
    }
    uint32_t capabilities()const override{
        return (kind==148?MAPPER_CAP_BUS_CONFLICT:0u)|
            (kind==143||kind==221?MAPPER_CAP_CPU_DIRECT:0u)|
            (kind==143?MAPPER_CAP_CPU_PARTIAL_BUS:0u)|
            (kind==63||kind==213||kind==221?MAPPER_CAP_MIRRORING:0u);
    }
    void reset()override{low=high=0;}
    void reset(bool hard)override{if(hard||kind==221)reset();}
    bool cpuPeekDirect(uint16_t a,uint8_t& d)const override{
        if(kind==143&&a>=0x4100&&a<0x6000&&(a&0x4100)==0x4100){
            d=uint8_t((d&0xc0u)|(~a&0x3fu));return true;
        }
        if(kind==221&&a>=0x6000&&a<0x8000){d=0;return true;} // fixed default pad, not synthetic reset cycling
        return false;
    }
    bool cpuReadDirect(uint16_t a,uint8_t& d)override{return cpuPeekDirect(a,d);}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000)return false;
        unsigned cpuPage=(a>>14)&1u,bank=cpuPage;
        switch(kind){
        case 63:{
            unsigned sel=(low>>2)&(sub==1?127u:255u);
            bank=(low&2u)?(sel&~1u)|cpuPage:sel;
            if(bank>=prgBanks)return false;
            m=bank*16384u+(a&0x3fffu);return true;
        }
        case 148:bank=(2u*((low>>3)&1u))|cpuPage;break;
        case 213:{
            unsigned inner=((low>>1)&~1u)|(low&1u);
            bank=(low&8u)?inner:((low>>1)&~1u)|cpuPage;break;
        }
        case 214:bank=(low>>2)&3u;break;
        case 217:bank=2u*((low>>2)&3u)|cpuPage;break;
        case 221:{
            const unsigned outer=((low>>2)&0x38u)|((low>>(sub==1?2:3))&0x40u);
            unsigned selected=outer|(high&7u);
            if((sub==1&&(low&0x200))||(!sub&&(low&0x102)==0x102)){
                bank=cpuPage?selected|7u:selected;
            }else if(low&2u)bank=(selected&~1u)|cpuPage;
            else bank=selected;
            // The unpopulated socket does not drive the CPU bus.
            if(bank>=prgBanks)return false;
            break;
        }
        default:break;
        }
        m=(bank&(prgBanks-1u))*16384u+(a&0x3fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        if(a<0x8000||kind==143)return false;m=0;
        if(kind==148)low=d;
        else if(kind==221){if(a&0x4000)high=a;else low=a;}
        else low=a;
        return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;
        unsigned bank=0;
        switch(kind){
        case 148:bank=low&7u;break;
        case 213:bank=((low>>1)&~1u)|(low&1u);break;
        case 214:bank=low&3u;break;
        case 217:bank=low&15u;break;
        default:break;
        }
        m=chrBanks?(bank&(chrBanks-1u))*8192u+a:a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{
        const bool writable=(kind==63 && !(low&(sub==1?0x200u:0x400u)))||
            (kind==221&&!(sub==1?low&0x400u:high&8u));
        return writable&&ppuMapRead(a,m);
    }
    uint8_t mirroringOverride()const override{
        if(kind==63||kind==221)return low&1u?0u:1u;
        if(kind==213)return low&2u?0u:1u;
        return 0xffu;
    }
    void saveState(std::vector<uint8_t>&o)const override{
        ciphernes_state::write_u16(o,low);ciphernes_state::write_u16(o,high);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        uint16_t l,h;if(!ciphernes_state::read_u16(p,e,l)||!ciphernes_state::read_u16(p,e,h))return false;
        low=l;high=h;return true;
    }
private:uint16_t kind,low=0,high=0;uint8_t sub;
};

// Mapper 218: the console's actual 2 KiB CIRAM is shared by pattern and
// nametable addresses, with no CHR chip on the cartridge.
// https://www.nesdev.org/wiki/INES_Mapper_218
class MapperCiram218 final : public Mapper {
public:
    MapperCiram218(uint16_t p,bool bit0,bool bit3):Mapper(p,0),line(bit3?(bit0?13u:12u):(bit0?10u:11u)){}
    uint32_t capabilities()const override{return MAPPER_CAP_NAMETABLE;}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000)return false;m=a&(prgBanks==1?0x3fffu:0x7fffu);return true;
    }
    bool cpuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;m=ciramAddress(a);return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
    bool nametableMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x2000||a>=0x3f00)return false;m=ciramAddress(a);return true;
    }
    bool nametableMapWrite(uint16_t a,uint32_t&m)override{return nametableMapRead(a,m);}
    // The 2 KiB backing is owned by the cartridge memory array, saved once.
    void saveState(std::vector<uint8_t>&)const override{}
    bool loadState(const uint8_t*&,const uint8_t*)override{return true;}
private:
    unsigned line;
    uint32_t ciramAddress(uint16_t a)const{return (a&0x3ffu)|(((a>>line)&1u)<<10);}
};

// Namcot 3453 differs from the base DxROM only in CHR A16 routing and
// one-screen nametable latch on D6 of every high CPU write.
// https://www.nesdev.org/wiki/INES_Mapper_154
class MapperNamcot3453 final : public Mapper {
public:
    MapperNamcot3453(uint16_t p,uint16_t c):Mapper(p,c),base(p,8,false){}
    uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
    void reset()override{base.reset();screen=0;}
    void reset(bool hard)override{if(hard)reset();}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{return base.cpuMapRead(a,m);}
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        if(a<0x8000)return false;
        screen=(d>>6)&1u;m=0;
        if(a<0xa000)base.cpuMapWrite(a,m,d);
        return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(!base.ppuMapRead(a,m))return false;
        if(chrBanks>=16)m|=uint32_t(a&0x1000u)<<4;return true;
    }
    bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
    uint8_t mirroringOverride()const override{return screen?4u:3u;}
    void saveState(std::vector<uint8_t>&o)const override{ciphernes_state::write_u8(o,screen);base.saveState(o);}
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        uint8_t s;if(!ciphernes_state::read_u8(p,e,s)||s>1||!base.loadState(p,e))return false;screen=s;return true;
    }
private: MapperDxROM base;uint8_t screen=0;
};


// Daou DIS23C01 ASIC: independent 1 KiB CHR selectors and a fixed last
// PRG window. https://www.nesdev.org/wiki/INES_Mapper_156
class MapperDaou156 final : public Mapper {
public:
    MapperDaou156(uint16_t p,uint16_t c,uint32_t ram):Mapper(p,c),ramBytes(ram){reset();}
    uint32_t capabilities()const override{return MAPPER_CAP_MIRRORING;}
    void reset()override{pages.fill(0);prg=0;mirror=2;}
    uint8_t mirroringOverride()const override{return mirror&2u?3u:(mirror&1u?0u:1u);}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x6000&&a<0x8000&&ramBytes){m=PRG_RAM_FLAG|(a&0x1fffu);return true;}
        if(a<0x8000)return false;
        m=(a>=0xc000?prgBanks-1u:prg&(prgBanks-1u))*16384u+(a&0x3fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        if(a>=0x6000&&a<0x8000&&ramBytes){m=PRG_RAM_FLAG|(a&0x1fffu);return true;}
        if(a>=0xc000&&a<=0xc00f){
            unsigned slot=(a&3u)|((a&8u)?4u:0u);
            pages[slot]=(a&4u)?uint16_t((pages[slot]&0xffu)|((d&1u)<<8)):uint16_t((pages[slot]&0x100u)|d);
        }else if(a==0xc010)prg=d&15u;
        else if(a==0xc014)mirror=d&3u;
        else return false;
        m=0;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;m=(pages[a>>10]&(chrBanks*8u-1u))*1024u+(a&0x3ffu);return true;
    }
    bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
    void saveState(std::vector<uint8_t>&o)const override{
        ciphernes_state::write_u8(o,prg);ciphernes_state::write_u8(o,mirror);
        for(auto v:pages)ciphernes_state::write_u16(o,v);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        using namespace ciphernes_state;uint8_t b,m;std::array<uint16_t,8> n{};
        if(!read_u8(p,e,b)||b>15||!read_u8(p,e,m)||m>3)return false;
        for(auto&v:n)if(!read_u16(p,e,v)||v>511)return false;
        prg=b;mirror=m;pages=n;return true;
    }
private:const uint32_t ramBytes;uint8_t prg=0,mirror=2;std::array<uint16_t,8> pages{};
};
