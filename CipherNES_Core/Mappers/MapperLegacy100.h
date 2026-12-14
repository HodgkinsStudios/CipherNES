#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>

// Experimental historical emulator-specific mapper, NOT a physical MMC3.
// Independent windows documented at https://fileformats.org/code/firmware/nes/ines/mappers/
// The precise historical IRQ timing is not yet independently verified.
class MapperLegacy100 final : public Mapper {
public:
    MapperLegacy100(uint16_t p,uint16_t c):Mapper(p,c){reset();}
    uint32_t capabilities() const override { return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_SCANLINE; }
    void reset() override {
        prg={0,1,uint16_t(prgBanks*2-2)};
        for(unsigned i=0;i<8;++i) chr[i]=uint8_t(i);
        select=counter=latch=0; mirror=0xff; enabled=pending=false;
    }
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a<0x6000)return false;
        if(a<0x8000){m=PRG_RAM_FLAG|(a&0x1fff);return true;}
        unsigned slot=(a-0x8000u)/0x2000u;
        m=(slot==3?prgBanks*2u-1:prg[slot]%(prgBanks*2u))*0x2000u+(a&0x1fff);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t d) override {
        if(a<0x6000)return false;
        if(a<0x8000){m=PRG_RAM_FLAG|(a&0x1fff);return true;}
        m=0;
        switch(a&0xe001){
        case 0x8000:select=d;break;
        case 0x8001:
            if(select<=1 || select==0x80 || select==0x81){unsigned i=(select&1u)*2u+((select&0x80)?4u:0u);chr[i]=d&0xfe;chr[i+1]=d|1;}
            else if(select>=2&&select<=5)chr[select+2]=d;
            else if(select>=0x82&&select<=0x85)chr[select-0x82]=d;
            else if(select==6)prg[0]=d;
            else if(select==7||select==0x47)prg[1]=d;
            else if(select==0x46)prg[2]=d;
            break;
        case 0xa000:mirror=d&1;break;
        case 0xc000:counter=d;break;
        case 0xc001:latch=d;break;
        case 0xe000:enabled=pending=false;break;
        case 0xe001:enabled=true;break;
        }
        return true;
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000)return false;m=uint32_t(chr[a>>10]%(chrBanks*8u))*1024u+(a&1023u);return true;
    }
    bool ppuMapWrite(uint16_t,uint32_t&,uint8_t) override {return false;}
    uint8_t mirroringOverride() const override {return mirror;}
    void scanline() override {if(enabled){if(counter==0){pending=true;counter=latch;}else --counter;}}
    bool irqState() const override{return pending;}
    void irqClear() override{pending=false;}
    void saveState(std::vector<uint8_t>& out) const override {
        for(auto b:prg)ciphernes_state::write_u16(out,b);
        for(auto b:chr)ciphernes_state::write_u8(out,b);
        for(uint8_t b:{select,counter,latch,mirror,uint8_t(enabled),uint8_t(pending)})ciphernes_state::write_u8(out,b);
    }
    bool loadState(const uint8_t*& p,const uint8_t* end) override {
        const uint8_t* q=p;auto pp=prg;auto cc=chr;std::array<uint8_t,6> s{};
        for(auto& b:pp)if(!ciphernes_state::read_u16(q,end,b)||b>511)return false;
        for(auto& b:cc)if(!ciphernes_state::read_u8(q,end,b))return false;
        for(auto& b:s)if(!ciphernes_state::read_u8(q,end,b))return false;
        if((s[3]>1&&s[3]!=0xff)||s[4]>1||s[5]>1||(!s[4]&&s[5]))return false;
        prg=pp;chr=cc;select=s[0];counter=s[1];latch=s[2];mirror=s[3];enabled=s[4];pending=s[5];p=q;return true;
    }
private:
    std::array<uint16_t,3> prg{};std::array<uint8_t,8> chr{};
    uint8_t select=0,counter=0,latch=0,mirror=0xff;bool enabled=false,pending=false;
};
