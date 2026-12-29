#pragma once
#include "Mapper.h"
#include "../state_io.h"

// Fukutake StudyBox SBX-01, mapper 186.  Firmware, RAM and ROM decoding
// from the independently reverse-engineered device register description:
// https://www.nesdev.org/wiki/Fukutake_StudyBox
// This first mode represents a powered device with no cassette inserted.
// The cassette mechanism's two microcontrollers, actual tape programs and
// audio are separate, unprovided inputs. Never assert a data-ready IRQ,
// invent tape bytes, or report a completed command/lesson with no medium.
class Mapper186 final : public Mapper {
public:
    Mapper186():Mapper(16,0){}
    static bool geometry(uint16_t prg,uint16_t chr,uint32_t ram,uint32_t video){
        return prg==16&&chr==0&&ram==65536u&&video==8192u;
    }
    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_CPU_PARTIAL_BUS|MAPPER_CAP_MIRRORING;
    }
    uint8_t mirroringOverride() const override{return 2u;}
    void reset() override{ramSelect=romSelect=0;ctrl=0;shift=bits=lastCommand=0;commandCount=0;}
    bool cpuPeekDirect(uint16_t a,uint8_t& d) const override{
        switch(a){
            case 0x4200: // No decoded tape byte is present; retain open bus.
                return true;
            case 0x4201: // Defined decoder-disabled/data-region pins.
                d=uint8_t((d&~0xa0u)|((ctrl&1u)?0u:0x80u));return true;
            case 0x4202: // Supply connected, no proven cassette/shift-ready signal.
                d=uint8_t(d&~0x48u);return true;
            default:return false;
        }
    }
    bool cpuReadDirect(uint16_t a,uint8_t& d) override{return cpuPeekDirect(a,d);}
    bool cpuWriteDirect(uint16_t a,uint8_t d) override{
        switch(a){
            case 0x4200:ramSelect=d&0xc3u;return true;
            case 0x4201:romSelect=d&15u;return true;
            case 0x4202:{
                // Record the guest's physically documented input edges; no
                // simulated controller acknowledgement or tape-ready status.
                if(!(d&0x40u)){shift=0;bits=0;}
                else if((ctrl&0x20u)&&!(d&0x20u)){
                    shift=uint8_t((shift<<1)|((d>>7)&1u));
                    if(++bits==8){lastCommand=shift;bits=0;++commandCount;}
                }
                ctrl=d;return true;
            }
            default:return false;
        }
    }
    bool cpuMapRead(uint16_t a,uint32_t& m) override{
        if(a<0x4400u)return false;
        if(a<0x5000u){m=PRG_RAM_FLAG|(a&0xfffu);return true;}
        if(a<0x6000u){m=PRG_RAM_FLAG|((ramSelect&3u)*4096u)|(a&0xfffu);return true;}
        // The 32KiB A chip decodes only the first four 4K banks. The B
        // chip exposes all four 8K pages; keep physical chips disjoint.
        if(a<0x8000u){m=PRG_RAM_FLAG|0x8000u|((ramSelect>>6)*8192u)|(a&0x1fffu);return true;}
        m=(a<0xc000u?uint32_t(romSelect)*16384u:0u)+(a&0x3fffu);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t& m,uint8_t) override{
        return a>=0x4400u && a<0x8000u && cpuMapRead(a,m);
    }
    bool ppuMapRead(uint16_t a,uint32_t&m) override{
        if(a>=0x2000u)return false;m=a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t) override{return ppuMapRead(a,m);}
    std::string debugText() const override{return "StudyBox no cassette; control bytes observed="+std::to_string(commandCount)+" last="+std::to_string(lastCommand);}
    void saveState(std::vector<uint8_t>&o) const override{
        using namespace ciphernes_state;
        for(uint8_t x:{ramSelect,romSelect,ctrl,shift,bits,lastCommand})write_u8(o,x);
        write_u32(o,commandCount);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e) override{
        using namespace ciphernes_state;
        uint8_t ram,rom,c,s,b,last;uint32_t n;
        if(!read_u8(p,e,ram)||!read_u8(p,e,rom)||!read_u8(p,e,c)||!read_u8(p,e,s)||!read_u8(p,e,b)||!read_u8(p,e,last)||!read_u32(p,e,n)||
           (ram&~0xc3u)||rom>15||b>7)return false;
        ramSelect=ram;romSelect=rom;ctrl=c;shift=s;bits=b;lastCommand=last;commandCount=n;return true;
    }
private:
    uint8_t ramSelect=0,romSelect=0,ctrl=0,shift=0,bits=0,lastCommand=0;
    uint32_t commandCount=0;
};
