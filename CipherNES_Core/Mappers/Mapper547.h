#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>

// Konami Q-Ta / VRC5 (NES 2.0 547).  This physically installed adapter owns
// QTRAM, register/IRQ logic, a Kanji mask-ROM and separate RAM populations.
// Technical source: https://www.nesdev.org/wiki/NES_2.0_Mapper_547
// Address-line wiring: https://www.nesdev.org/wiki/VRC5_pinout
// Known original images use 128 KiB packed 1-bpp Kanji ROM.  The undocumented
// optional sprite-Kanji selection and electrical reset transients are not
// modeled; ordinary sprite/CPU pattern accesses use CHR-RAM.
class Mapper547 final : public Mapper {
public:
    Mapper547() : Mapper(40,16) {}
    static bool geometry(uint16_t prg,uint16_t chr,uint32_t ram,uint32_t vram) {
        return prg==40 && chr==16 && ram==16384 && vram==8192;
    }
    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_PPU_DIRECT |
            MAPPER_CAP_NAMETABLE | MAPPER_CAP_PPU_FETCH_HOOKS |
            MAPPER_CAP_IRQ | MAPPER_CAP_MIRRORING;
    }
    void reset() override {
        regs.fill(0);irqCounter=0;pending=false;bgBank=0;fetchKind=0;
    }
    void reset(bool hard) override {
        reset();
        if(hard) qtram.fill(0);
    }
    uint8_t mirroringOverride() const override { return regs[10]&2u ? 0u:1u; }
    bool usesCpuClock() const override { return true; }
    void cpuClock() override {
        if(regs[9]&2u) {
            if(irqCounter==0xffffu){pending=true;irqCounter=latch();}
            else ++irqCounter;
        }
    }
    bool irqState() const override { return pending; }
    bool cpuReadDirect(uint16_t addr,uint8_t& d) override { return cpuPeekDirect(addr,d); }
    bool cpuPeekDirect(uint16_t addr,uint8_t& d) const override {
        if((addr&0xff00u)==0xdc00u || (addr&0xff00u)==0xdd00u) {
            const uint16_t g=translatedTile();
            d=(addr&0x0100u)?uint8_t((g>>8)|0x40u|((regs[11]&4u)?0x80u:0u)):uint8_t(g);
            return true;
        }
        return false;
    }
    bool cpuWriteDirect(uint16_t a,uint8_t d) override {
        if(a<0xd000u || a>=0xde00u)return false;
        unsigned r=(a>>8)&15u;
        if(r==8){pending=false;regs[9]=uint8_t((regs[9]&1u)*3u);}
        else if(r==9){regs[9]=d&3u;pending=false;if(d&2u)irqCounter=latch();}
        else regs[r]=d;
        return true;
    }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a<0x6000u)return false;
        if(a<0x8000u){unsigned reg=regs[(a>>12)&1u];m=PRG_RAM_FLAG|((reg&8u)?0x2000u:0u)|((reg&1u)*0x1000u)|(a&0xfffu);return true;}
        unsigned page=79u;
        if(a<0xe000u){const unsigned r=regs[2u+((a-0x8000u)>>13)];page=(r&0x40u)?16u+(r&63u):(r&15u);}
        m=page*0x2000u+(a&0x1fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t) override {
        // Register writes are consumed by the direct decoder. Other PRG ROM
        // writes do not alter storage. External and internal WRAM are distinct.
        return a>=0x6000u && a<0x8000u && cpuMapRead(a,m);
    }
    bool nametableWrite(uint16_t a,uint8_t d) override {
        if(a<0x2000u||a>=0x3f00u||!(regs[10]&1u))return false;
        qtram[ntIndex(a)]=d;return true;
    }
    void beforePpuFetch(uint16_t a,uint8_t kind,int16_t,int16_t,uint64_t) override {
        fetchKind=kind;
        if(kind==1 && a>=0x2000 && a<0x3f00)bgBank=qtram[ntIndex(a)];
    }
    void afterPpuFetch(uint16_t,uint8_t,int16_t,int16_t,uint64_t,uint8_t) override {
        fetchKind=0;
    }
    bool ppuReadDirect(uint16_t a,uint8_t& d) override {
        if(a>=0x2000u || !bgPattern() || !(bgBank&0x40u) || !(a&8u))return false;
        // The high bitplane is driven by VRC5, not stored in the mask ROM.
        d=(bgBank&0x80u)?0xffu:0u;return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000u)return false;
        if(bgPattern()) {
            if(bgBank&0x40u) {
                // Packed 1-bpp ROM: two byte lanes per 16x16 glyph row.
                const uint32_t v=(uint32_t(bgBank&63u)<<12)|(a&0xfffu);
                m=((v&7u)<<1)|((v&0x10u)>>4)|((v&0x3ffe0u)>>1);
                return true;
            }
            m=CHR_RAM_FLAG|((bgBank&1u)*0x1000u)|(a&0xfffu);
            return true;
        }
        m=ramPattern(a);return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t& m,uint8_t) override {
        if(a>=0x2000u)return false;
        m=ramPattern(a);return true;
    }
    void saveState(std::vector<uint8_t>& o) const override {
        using namespace ciphernes_state;
        write_bytes(o,regs.data(),regs.size());write_bytes(o,qtram.data(),qtram.size());
        write_u16(o,irqCounter);write_u8(o,pending?1u:0u);write_u8(o,bgBank);write_u8(o,fetchKind);
    }
    bool loadState(const uint8_t*& p,const uint8_t* e) override {
        using namespace ciphernes_state;
        decltype(regs) r;decltype(qtram) q;uint16_t c;uint8_t pendingBit,b,k;
        if(!read_bytes(p,e,r.data(),r.size())||!read_bytes(p,e,q.data(),q.size())||
           !read_u16(p,e,c)||!read_u8(p,e,pendingBit)||!read_u8(p,e,b)||!read_u8(p,e,k)||
           pendingBit>1||k>6||r[9]>3)return false;
        regs=r;qtram=q;irqCounter=c;pending=pendingBit!=0;bgBank=b;fetchKind=k;return true;
    }
private:
    std::array<uint8_t,16> regs{};
    std::array<uint8_t,2048> qtram{};
    uint16_t irqCounter=0;
    bool pending=false;
    uint8_t bgBank=0,fetchKind=0;
    uint16_t latch() const { return uint16_t(regs[6]|(uint16_t(regs[7])<<8)); }
    bool bgPattern() const {return fetchKind==3u||fetchKind==4u;}
    unsigned ntIndex(uint16_t a) const {
        const unsigned page=(a>>10)&3u;
        return ((regs[10]&2u)?page>>1:page&1u)*1024u+(a&0x3ffu);
    }
    uint32_t ramPattern(uint16_t a) const {
        return CHR_RAM_FLAG|((a>=0x1000u?1u:regs[5]&1u)*0x1000u)|(a&0xfffu);
    }
    uint16_t translatedTile() const {
        // Repository maintainers' mapper talk records that the published
        // page table indexes from JIS row/column $20 (not $21).
        // Codes outside the documented character domain are deterministic
        // aliases, not a claim about otherwise unmeasured invalid inputs.
        const unsigned row=(unsigned(regs[13]&127u)+96u)%96u;
        const unsigned col=(unsigned(regs[12]&127u)+96u)%96u;
        const unsigned rr=(row+64u)%96u,cc=(col+64u)%96u;
        const unsigned code=(cc&31u)+(rr&15u)*32u+(cc>>5)*512u+(rr>>4)*1536u;
        static constexpr uint8_t pages[36]={
            0,0,2,2,1,1,4,5,6,7,8,9,10,11,12,13,14,15,
            0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,13,13
        };
        return uint16_t((((unsigned(pages[code>>8])<<8)|(code&255u))*4u)|(regs[11]&3u));
    }
};
