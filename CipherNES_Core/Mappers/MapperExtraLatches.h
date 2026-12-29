#pragma once
#include <array>
#include "Mapper.h"
#include "../state_io.h"

// Three independently specified board configurations. Only explicit loader
// mapper IDs select these; no game or filename heuristics.
class Mapper212 final : public Mapper {
public:
    Mapper212(uint16_t p,uint16_t c,bool partialMenu=false):Mapper(p,c),partialMenu(partialMenu) {reset();}
    // NROM multicart: separate CHR/PRG address wiring and a partial read bus.
    // PCB pinout: https://forums.nesdev.org/viewtopic.php?t=26270
    // Register definitions: https://www.nesdev.org/wiki/INES_Mapper_212
    static bool geometry(uint16_t p,uint16_t c){return (p==4||p==8)&&(c==4||c==8);}
    uint32_t capabilities() const override{return MAPPER_CAP_MIRRORING|MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_CPU_PARTIAL_BUS;}
    void reset() override{latched=0;}
    void reset(bool hard) override{if(hard)reset();}
    uint8_t mirroringOverride()const override{return latched&8u?0u:1u;}
    bool cpuMapRead(uint16_t a,uint32_t&m) override{
        if(a<0x8000)return false;
        const unsigned bank=(latched&0x4000u)?((latched&6u)|((a>>14)&1u)):(latched&7u);
        // A deliberately incomplete menu archive has no other CPU ROM
        // banks to mirror or fill. An undriven CPU read is returned to the bus.
        if(partialMenu&&bank>=prgBanks)return false;
        m=(bank&(prgBanks-1u))*0x4000u+(a&0x3fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t) override{
        if(a<0x8000)return false;
        latched=a&0x400fu;m=0;return true;
    }
    bool cpuPeekDirect(uint16_t a,uint8_t& d)const override{
        if(a<0x6000||a>=0x8000)return false;
        // The selected default DIP position is zero; the unconnected D4-D6
        // inputs retain the CPU bus. D7 follows inverted address bit 4.
        d=(d&0x70u)|((a&16u)?0u:0x80u);return true;
    }
    bool cpuReadDirect(uint16_t a,uint8_t&d)override{return cpuPeekDirect(a,d);}
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;
        const unsigned bank=latched&7u;
        if(partialMenu&&bank>=chrBanks){m=Mapper::CHR_OPEN_BUS;return true;}
        m=(bank&(chrBanks-1u))*0x2000u+a;return true;
    }
    bool ppuMapWrite(uint16_t,uint32_t&,uint8_t)override{return false;}
    void saveState(std::vector<uint8_t>&out)const override{ciphernes_state::write_u16(out,latched);}
    bool loadState(const uint8_t*&in,const uint8_t*end)override{
        uint16_t next;if(!ciphernes_state::read_u16(in,end,next)||(next&~0x400fu))return false;latched=next;return true;
    }
private:const bool partialMenu;uint16_t latched=0;
};

// Mapper 31 cartridge implementation of the NSF-style banking protocol.
// https://www.nesdev.org/wiki/INES_Mapper_031
class Mapper031Board final : public Mapper {
public:
    explicit Mapper031Board(uint16_t p):Mapper(p,0){reset();}
    static bool geometry(uint16_t p){return p>=2&&p<=64&&(p&(p-1u))==0;}
    void reset()override{pages.fill(0);pages[7]=0xff;}
    void reset(bool hard)override{if(hard)reset();}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000)return false;
        m=(pages[(a-0x8000u)>>12]&(prgBanks*4u-1u))*0x1000u+(a&0xfffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{
        if(a<0x5000||a>=0x6000)return false;
        pages[a&7u]=d;m=0;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{if(a>=0x2000)return false;m=a;return true;}
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
    void saveState(std::vector<uint8_t>&out)const override{for(auto b:pages)ciphernes_state::write_u8(out,b);}
    bool loadState(const uint8_t*&in,const uint8_t*end)override{
        std::array<uint8_t,8> v{};for(auto& b:v)if(!ciphernes_state::read_u8(in,end,b))return false;pages=v;return true;
    }
private:std::array<uint8_t,8> pages{};
};
