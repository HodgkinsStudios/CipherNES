#pragma once
#include <array>
#include "Mapper.h"
#include "../state_io.h"

// Home-console DxROM / Namcot 118. Its registers are not the Vs. motherboard
// RAM/protection interface and do not implement MMC3 IRQ or mirroring control.
// https://www.nesdev.org/wiki/DxROM
// https://www.nesdev.org/wiki/Namcot_108_family_pinout
// https://www.nesdev.org/wiki/Submapper#206:_Namco_118_PCB_variants
class MapperDxROM final : public Mapper {
public:
    MapperDxROM(uint16_t p, uint16_t c, bool fixed)
        : Mapper(p,c), fixedPrg(fixed) { reset(); }

    static bool geometry(uint16_t p,uint16_t c,uint8_t sub) {
        return sub<=1 && (p==2||p==4||p==8) && (c==2||c==4||c==8) &&
               (sub!=1 || p==2);
    }
    // Deterministic emulator cold initialization. The mapper has no CPU RESET
    // pin; a console soft reset leaves the external register latch unchanged.
    void reset() override { selected=0; banks={0,2,4,5,6,7,0,1}; }
    void reset(bool hard) override { if(hard) reset(); }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a<0x8000) return false;
        const unsigned page=(a-0x8000)>>13, count=prgBanks*2u;
        const unsigned bank=fixedPrg?page:page<2?banks[6+page]&(count-1u):count-4u+page;
        m=bank*0x2000u+(a&0x1fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t data) override {
        if(a<0x8000||a>=0xa000) return false;
        if(a&1u) banks[selected]=data&(selected>=6?0x0fu:0x3fu);
        else selected=data&7u;
        m=0;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000) return false;
        const unsigned page=a>>10;
        const unsigned bank=page<4?((banks[page>>1]&0x3eu)|(page&1u)):banks[page-2];
        m=(bank&(chrBanks*8u-1u))*0x400u+(a&0x3ffu);return true;
    }
    bool ppuMapWrite(uint16_t,uint32_t&,uint8_t) override { return false; }
    void saveState(std::vector<uint8_t>& out) const override {
        using namespace ciphernes_state;
        write_u32(out,0x30525844u);write_u8(out,selected);
        for(auto v:banks)write_u8(out,v);
    }
    bool loadState(const uint8_t*& in,const uint8_t* end) override {
        using namespace ciphernes_state;
        uint32_t tag;uint8_t sel;std::array<uint8_t,8> next{};
        if(!read_u32(in,end,tag)||tag!=0x30525844u||!read_u8(in,end,sel)||sel>7) return false;
        for(unsigned i=0;i<8;++i)
            if(!read_u8(in,end,next[i])||next[i]>(i>=6?15u:63u))return false;
        selected=sel;banks=next;return true;
    }
private:
    bool fixedPrg;
    uint8_t selected=0;
    std::array<uint8_t,8> banks{};
};
