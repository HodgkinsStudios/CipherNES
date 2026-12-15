#pragma once
#include "Mapper.h"
#include "../state_io.h"
// Nanjing FC-001, mapper 163 submapper 0. Register equations from
// https://www.nesdev.org/wiki/INES_Mapper_163 ; no scanline/title heuristics.
class Mapper163 final : public Mapper {
public:
    explicit Mapper163(uint16_t p): Mapper(p,0) { reset(); }
    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_CPU_PARTIAL_BUS | MAPPER_CAP_PPU_ADDRESS_BUS;
    }
    void reset() override { low=high=feedback=mode=0; chrHalf=0; lastA13=false; }
    bool cpuPeekDirect(uint16_t a,uint8_t& d) const override {
        if((a&0xF300u)!=0x5100u) return false;
        d=uint8_t((d&0xFBu)|((~feedback)&4u));return true;
    }
    bool cpuReadDirect(uint16_t a,uint8_t& d) override { return cpuPeekDirect(a,d); }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x6000u&&a<0x8000u){m=PRG_RAM_FLAG|(a&0x1FFFu);return true;}
        if(a<0x8000u)return false;
        uint8_t bank=uint8_t((low&0x0Fu)|((high&3u)<<4));
        if(!(mode&4u))bank|=3u;
        // 1 MiB PCBs join both high address outputs on the last ROM line.
        if(prgBanks==64u)bank=uint8_t((bank&0x0Fu)|((bank&0x30u)?0x10u:0u));
        const uint16_t count=prgBanks/2u;
        m=uint32_t(bank%count)*0x8000u+(a&0x7FFFu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t d) override {
        if(a>=0x6000u&&a<0x8000u){m=PRG_RAM_FLAG|(a&0x1FFFu);return true;}
        m=0;
        if((a&0xFC00u)!=0x5000u)return false;
        const uint16_t reg=a&0xFF00u;
        if(reg==0x5300u){mode=d;return true;}
        if(mode&1u)d=uint8_t((d&0xFCu)|((d&1u)<<1)|((d&2u)>>1));
        switch(reg){
          case 0x5000u: low=d;break;
          case 0x5100u: if(!(a&1u))feedback=d&5u;else if(feedback&1u)feedback^=4u;break;
          case 0x5200u: high=d;break;
          default:return false;
        }
        return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000u)return false;
        m=(low&0x80u)?uint32_t((a&0x0FFFu)|(uint16_t(chrHalf)<<12)):a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t& m,uint8_t) override { return ppuMapRead(a,m); }
    void ppuAddressBus(uint16_t a) override {
        const bool a13=(a&0x2000u)!=0;
        if(a13&&!lastA13)chrHalf=uint8_t((a>>9)&1u);
        lastA13=a13;
    }
    void saveState(std::vector<uint8_t>& out) const override {
        using namespace ciphernes_state;
        write_u8(out,low);write_u8(out,high);write_u8(out,feedback);write_u8(out,mode);write_u8(out,chrHalf);write_bool(out,lastA13);
    }
    bool loadState(const uint8_t*& p,const uint8_t* end) override {
        using namespace ciphernes_state;
        uint8_t l,h,f,m,c;bool a;
        if(!read_u8(p,end,l)||!read_u8(p,end,h)||!read_u8(p,end,f)||!read_u8(p,end,m)||!read_u8(p,end,c)||!read_bool(p,end,a)||(f&~5u)||c>1u)return false;
        low=l;high=h;feedback=f;mode=m;chrHalf=c;lastA13=a;return true;
    }
private:
    uint8_t low=0,high=0,feedback=0,mode=0,chrHalf=0;bool lastA13=false;
};
