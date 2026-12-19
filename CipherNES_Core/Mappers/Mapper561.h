#pragma once
#include "Mapper.h"
#include "FfeLatch.h"
#include "FfeFdsByteIrq.h"
#include <array>

// Bung Super Game Doctor 2M/4M. The FFE latch wiring is common in modes
// 0..5; the custom latch modes, 4M/CHR register and timer are Bung's.
// Register documentation: https://www.nesdev.org/wiki/NES_2.0_Mapper_561
class Mapper561 final : public Mapper {
    const uint8_t initialMode;
    const uint8_t physicalPageMask;
    uint8_t mode=0, latch=0, chr=0, mir=0xff;
    std::array<uint8_t,4> page{};
    uint16_t timer=0;
    bool protect=true, four=false, timerOn=false, timerLine=false;
    FfeFdsByteIrq disk;
    uint8_t latchPage(unsigned slot) const {
        if (mode>=6) {
            if (slot>=2) return uint8_t(12+slot);
            const uint8_t lo=uint8_t(latch & 15), hi=uint8_t(latch>>4);
            return slot ? uint8_t(hi | (mode==7?1:0)) : uint8_t(lo & (mode==7?14:15));
        }
        const auto out=ffeLatchBanks(mode,latch);
        return uint8_t((slot<2 ? out.lo : out.hi)*2+(slot&1));
    }
    void updateChr() {
        if (four) chr=latch&3u;
        else if (mode<=5) chr=ffeLatchBanks(mode,latch).chr;
        // Custom modes retain the previous CHR selection.
    }
public:
    Mapper561(uint16_t physical16k,uint8_t bootMode):
        Mapper(physical16k,4),initialMode(bootMode),physicalPageMask(uint8_t(physical16k*2u-1u)) {reset();}
    uint32_t capabilities() const override {return MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ;}
    uint8_t mirroringOverride() const override {return mir;}
    bool usesCpuClock() const override {return true;}
    bool irqState() const override {return timerLine||disk.irq();}
    void cpuClock() override {
        disk.clock();
        // The signed timer is armed in its negative half; stop at zero.
        if(timerOn && (timer&0x8000u) && ++timer==0) timerLine=true;
    }
    void reset() override {
        protect=true;four=timerOn=timerLine=false;disk.reset();
        mode=initialMode;latch=chr=0;mir=0xff;timer=0;
        // Firmware initializes the 4M registers to the top four 8K pages of 2M.
        for(unsigned slot=0;slot<4;slot++)page[slot]=uint8_t(28u+slot);
        updateChr();
    }
    void reset(bool hard) override {if(hard)reset();}
    bool cpuMapRead(uint16_t a,uint32_t& at) override {
        if(a<0x6000u)return false;
        if(a<0x8000u)at=PRG_RAM_FLAG|(a&0x1fffu);
        else {
            const unsigned slot=(a-0x8000u)>>13;
            const uint8_t bank=uint8_t((four?page[slot]:latchPage(slot))&physicalPageMask);
            at=PRG_RAM_FLAG|(0x2000u+uint32_t(bank)*0x2000u+(a&0x1fffu));
        }
        return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& at,uint8_t d) override {
        at=0;
        if(disk.write(a,d))return true;
        // A counter-register write acknowledges the cartridge timer line.
        // A zero low-byte write also clears the signed counter; zero high disables.
        if(a==0x4100) {timer=d?uint16_t((timer&0xff00u)|d):0;timerLine=false;return true;}
        if(a==0x4101) {
            timer=uint16_t((timer&255u)|(uint16_t(d)<<8));timerOn=(d!=0);
            timerLine=false;
            return true;
        }
        if(a>=0x42fcu && a<=0x42ffu) {
            constexpr uint8_t modes[]={3,4,1,0};
            mir=modes[((a&1u)<<1)|((d>>4)&1u)];
            protect=(a&2u)!=0;mode=d>>5;updateChr();return true;
        }
        if(a==0x43feu||a==0x43ffu) {
            four=a==0x43feu;latch=d;chr=d&3u;return true;
        }
        if(a>=0x8000u && protect) {
            latch=d;page[(a-0x8000u)>>13]=d>>2;updateChr();return true;
        }
        return cpuMapRead(a,at);
    }
    bool ppuMapRead(uint16_t a,uint32_t& at) override {
        if(a>=0x2000u)return false;
        at=uint32_t(chr)*0x2000u+a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t& at,uint8_t) override {
        return mode<4u && ppuMapRead(a,at);
    }
    void saveState(std::vector<uint8_t>& o) const override {
        using namespace ciphernes_state;
        write_u8(o,initialMode);write_u8(o,mode);write_u8(o,latch);write_u8(o,chr);write_u8(o,mir);
        for(auto v:page)write_u8(o,v);
        write_u16(o,timer);
        write_u8(o,uint8_t((protect?1:0)|(four?2:0)|(timerOn?4:0)|(timerLine?8:0)));
        disk.save(o);
    }
    bool loadState(const uint8_t*& p,const uint8_t* end) override {
        using namespace ciphernes_state;
        const uint8_t* n=p; auto next=*this; uint8_t initial,flags;
        if(!read_u8(n,end,initial)||initial!=initialMode||!read_u8(n,end,next.mode)||next.mode>7||
           !read_u8(n,end,next.latch)||!read_u8(n,end,next.chr)||next.chr>3||!read_u8(n,end,next.mir)||
           !(next.mir==0xff||next.mir==0||next.mir==1||next.mir==3||next.mir==4))return false;
        for(auto& v:next.page)if(!read_u8(n,end,v)||v>63)return false;
        if(!read_u16(n,end,next.timer)||!read_u8(n,end,flags)||flags>15||((flags&12u)==8u))return false;
        next.protect=flags&1u;next.four=flags&2u;next.timerOn=flags&4u;next.timerLine=flags&8u;
        const uint8_t* ds=n;
        if(!next.disk.load(n,end)||ds[2]>1||ds[3]>1||ds[4]>1||next.disk.phase%4||
           (!next.disk.running && (next.disk.pending||next.disk.phase)))return false;
        // The CHR register can also have been set directly with $43FE/$43FF.
        // Its value need not be derivable from the currently selected mode.
        mode=next.mode;latch=next.latch;chr=next.chr;mir=next.mir;page=next.page;timer=next.timer;
        protect=next.protect;four=next.four;timerOn=next.timerOn;timerLine=next.timerLine;disk=next.disk;p=n;return true;
    }
};
