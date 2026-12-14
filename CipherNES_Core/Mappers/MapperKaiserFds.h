#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>

// Disk-to-cartridge conversions with nonstandard PRG windows. Register
// behavior follows NESdev mapper 125, 302, 305 and 306 documentation.
// These boards do not contain the FDS sound generator or a disk drive.
class MapperKaiserFds final : public Mapper {
public:
    MapperKaiserFds(uint16_t prg, uint16_t board) : Mapper(prg,0), board(board) { reset(); }
    static bool supported(uint16_t board) { return board==125 || board==302 || board==305 || board==306; }
    static bool geometry(uint16_t board, unsigned prg16k) {
        // KS7031 uses data-driven 2 KiB banks; mirror physical ROM address lines.
        return board==305 ? (prg16k>=2 && prg16k<=32 && !(prg16k&(prg16k-1))) : prg16k==8;
    }
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING; }
    void reset() override { banks.fill(0); mirror=board==302?0xff:1; }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if (a<0x6000) return false;
        switch(board) {
        case 125:
            if (a>=0xc000 && a<0xe000) { m=PRG_RAM_FLAG | (a&0x1fffu); return true; }
            m=uint32_t(a<0x8000?banks[0]:12+(a-0x8000u)/0x2000u)*0x2000u+(a&0x1fffu); return true;
        case 302:
            if (a<0xa000) m=uint32_t(banks[(a-0x6000u)/0x800u]&63u)*0x800u+(a&0x7ffu);
            else m=0x1a000u+(a-0xa000u);
            return true;
        case 305:
            if (a<0x8000) m=uint32_t(banks[(a-0x6000u)/0x800u]&(unsigned(prgBanks)*8u-1u))*0x800u+(a&0x7ffu);
            else m=(15u-(a-0x8000u)/0x800u)*0x800u+(a&0x7ffu);
            return true;
        case 306:
            m=uint32_t(a<0x8000?banks[0]:12+(a-0x8000u)/0x2000u)*0x2000u+(a&0x1fffu);
            return true;
        }
        return false;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t d) override {
        m=0;
        switch(board) {
        case 125:
            if (a>=0x6000 && a<0x8000) { banks[0]=d&15u; return true; }
            if (a>=0xc000 && a<0xe000) { m=PRG_RAM_FLAG|(a&0x1fffu); return true; }
            return false;
        case 302:
            if (a>=0x8000 && a<0xa000) { mirror=d&1u; return true; }
            if (a>=0xb000 && a<0xf000) {
                // B/C select $8000-$9FFF; D/E select $6000-$7FFF.
                auto& b=banks[(((a>>12)-0xb)*2+((a>>1)&1u)+4u)&7u];
                b=(a&1u)?uint8_t((b&15u)|((d&15u)<<4)):uint8_t((b&0xf0u)|(d&15u));
                return true;
            }
            return false;
        case 305:
            if (a>=0x8000) { banks[(a>>11)&3u]=d; return true; }
            return false;
        case 306:
            if ((a&0xd903u)==0xd903u) {
                unsigned b=(a>>2)&15u;
                if (!(a&0x40u)) b=8u|(b&3u);
                banks[0]=uint8_t(b>=12u?11u:b); return true;
            }
            return false;
        }
        return false;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override { if(a>=0x2000)return false; m=a;return true; }
    bool ppuMapWrite(uint16_t a,uint32_t& m,uint8_t) override { return ppuMapRead(a,m); }
    uint8_t mirroringOverride() const override { return mirror; }
    void saveState(std::vector<uint8_t>& out) const override {
        for(auto b:banks)ciphernes_state::write_u8(out,b);
        ciphernes_state::write_u8(out,mirror);
    }
    bool loadState(const uint8_t*& p,const uint8_t* end) override {
        const uint8_t* q=p; std::array<uint8_t,8> b{}; uint8_t mir;
        for(auto& v:b)if(!ciphernes_state::read_u8(q,end,v))return false;
        if(!ciphernes_state::read_u8(q,end,mir))return false;
        if(board==302 ? (mir!=0xff && mir>1) : mir!=1)return false;
        if((board==125 && b[0]>15)||(board==306 && b[0]>11))return false;
        banks=b;mirror=mir;p=q;return true;
    }
private:
    const uint16_t board;
    std::array<uint8_t,8> banks{};
    uint8_t mirror=0xff;
};
