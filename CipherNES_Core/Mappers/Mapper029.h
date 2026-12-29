#pragma once
#include "Mapper.h"
#include "../state_io.h"

// RET-CUFROM revD, Sealie Computing (2008); iNES mapper 29.
// https://www.nesdev.org/wiki/INES_Mapper_029
// Actual board wiring, normal NES play (EXP0 high). External CopyNES
// flash programming mode is separate and not emulated by this mapper.
class Mapper029 final : public Mapper {
public:
    Mapper029() : Mapper(8,0) {}
    static bool geometry(uint16_t prg,uint16_t chr,uint32_t work,uint32_t video) {
        return prg==8 && chr==0 && work==8192 && video==32768;
    }
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING; }
    uint8_t mirroringOverride() const override { return 1; }
    void reset() override { bank=0; }
    void reset(bool hard) override { if(hard) reset(); }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x6000 && a<0x8000) { m=PRG_RAM_FLAG|(a&0x1fffu);return true; }
        if(a<0x8000) return false;
        const unsigned page=a<0xc000?((bank>>2)&7u):7u;
        m=page*0x4000u+(a&0x3fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t d) override {
        if(a>=0x6000 && a<0x8000) { m=PRG_RAM_FLAG|(a&0x1fffu);return true; }
        if(a<0x8000) return false;
        bank=d&0x1fu;m=0;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000)return false;
        m=(bank&3u)*0x2000u+a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t& m,uint8_t) override { return ppuMapRead(a,m); }
    void saveState(std::vector<uint8_t>& o) const override { ciphernes_state::write_u8(o,bank); }
    bool loadState(const uint8_t*& p,const uint8_t* e) override {
        uint8_t b;if(!ciphernes_state::read_u8(p,e,b)||b>0x1f)return false;bank=b;return true;
    }
private:
    uint8_t bank=0;
};
