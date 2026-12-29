#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <algorithm>
#include <vector>

// The UNROM-512 board, not an exact-game fallback.
// https://www.nesdev.org/wiki/UNROM_512
// SST39SF040 family datasheet DS20005022C, typical byte/sector/chip timings.
class MapperUnrom512 final : public Mapper {
public:
    MapperUnrom512(uint16_t p,uint32_t ram,uint8_t sub,bool battery,bool vertical,bool alt,const std::vector<uint8_t>& rom)
       : Mapper(p,0),ramBytes(ram),submapper(sub),flashable(battery),
         conflicts(sub==2||(sub==0&&!battery)),oneScreen(alt&&!vertical&&sub!=3),fourScreen(alt&&vertical&&sub!=3),
         flash(battery?rom:std::vector<uint8_t>{}){reset();}
    static bool geometry(uint16_t p,uint32_t ram,uint8_t sub,bool battery,bool four){
        return (p==8||p==16||p==32)&&(ram==8192||ram==16384||ram==32768)&&sub<=4&&
               !(sub==2&&battery)&&!(sub==3&&battery)&&(!four||ram==32768);
    }
    uint32_t capabilities()const override{
        return (conflicts?MAPPER_CAP_BUS_CONFLICT:0u)|(oneScreen||submapper==3?MAPPER_CAP_MIRRORING:0u)|
               (fourScreen?MAPPER_CAP_NAMETABLE:0u)|(flashable||submapper==4?MAPPER_CAP_CPU_DIRECT:0u);
    }
    void reset()override{latch=0;phase=0;identify=false;leds=0xff;if(!remaining)toggle=false;}
    void reset(bool hard)override{
        // No reset input to the bank latch. A busy flash operation completes
        // on the emulated clocks unless its power is removed.
        if(hard){remaining=0;pending=0;reset();}
    }
    bool cpuMapRead(uint16_t addr,uint32_t&m)override{
        if(addr<0x8000)return false;m=physical(addr);return true;
    }
    bool cpuMapWrite(uint16_t addr,uint32_t&m,uint8_t d)override{
        const bool split=flashable||submapper==1||submapper==3||submapper==4;
        if(addr<(split?0xc000u:0x8000u))return false;
        latch=d;m=0;return true;
    }
    bool cpuPeekDirect(uint16_t a,uint8_t& d)const override{
        if(!flashable||a<0x8000)return false;const auto p=physical(a);
        if(remaining)d=(flash[p]&0x3fu)|(toggle?0x40u:0u)|((~pollData)&0x80u);
        else if(identify){
            if((p&0x7fffu)==0)d=0xbf;
            else if((p&0x7fffu)==1)d=prgBanks==8?0xb5:prgBanks==16?0xb6:0xb7;
            else d=0xff;
        } else d=flash[p];return true;
    }
    bool cpuReadDirect(uint16_t a,uint8_t&d)override{
        if(!cpuPeekDirect(a,d))return false;if(remaining)toggle=!toggle;return true;
    }
    bool cpuWriteDirect(uint16_t a,uint8_t d)override{
        if(a<0x8000||a>=0xc000)return false;
        if(submapper==4)leds=d;
        if(!flashable)return submapper==4;
        if(remaining)return true;
        const uint32_t p=physical(a),key=p&0x7fffu;
        // Program data $F0 is still data; only idle/ID mode decodes reset.
        if(d==0xf0u&&phase!=3){identify=false;phase=0;return true;}
        switch(phase){
        case 0:phase=key==0x5555u&&d==0xaa?1:0;break;
        case 1:phase=key==0x2aaau&&d==0x55?2:0;break;
        case 2:
            if(key!=0x5555u){phase=0;break;}
            if(d==0xa0u)phase=3;
            else if(d==0x80u)phase=4;
            else if(d==0x90u){identify=true;phase=0;}
            else phase=0;break;
        case 3:start(1,p,d,25u);break;
        case 4:phase=key==0x5555u&&d==0xaa?5:0;break;
        case 5:phase=key==0x2aaau&&d==0x55?6:0;break;
        case 6:
            if(d==0x30u)start(2,p,0xff,32216u);
            else if(key==0x5555u&&d==0x10u)start(3,p,0xff,125284u);
            else phase=0;break;
        default:phase=0;
        }
        return true;
    }
    bool usesCpuClock()const override{return flashable;}
    void cpuClock()override{
        if(!remaining||--remaining)return;
        if(pending==1)flash[pendingAddr]&=pollData;
        else if(pending==2){const uint32_t base=pendingAddr&~0xfffu;std::fill_n(flash.begin()+base,4096,0xff);}
        else if(pending==3)std::fill(flash.begin(),flash.end(),0xff);
        dirty=true;pending=0;toggle=false;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000)return false;m=(((latch>>5)&3u)&(ramBytes/8192u-1u))*8192u+a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{return ppuMapRead(a,m);}
    bool nametableMapRead(uint16_t a,uint32_t&m)override{
        if(!fourScreen||a<0x2000u||a>=0x3f00u)return false;m=ramBytes-8192u+(a-0x2000u);return true;
    }
    bool nametableMapWrite(uint16_t a,uint32_t&m)override{return nametableMapRead(a,m);}
    uint8_t mirroringOverride()const override{
        if(submapper==3)return latch&0x80u?1u:0u;
        return oneScreen?(latch&0x80u?4u:3u):0xffu;
    }
    size_t persistentRamSize()const override{return flash.size();}
    void copyPersistentRam(uint8_t*dst,size_t n)const override{if(n==flash.size())std::copy(flash.begin(),flash.end(),dst);}
    void restorePersistentRam(const uint8_t*src,size_t n)override{if(n==flash.size())std::copy(src,src+n,flash.begin());}
    bool persistentRamDirty()const override{return dirty;}
    void clearPersistentRamDirty()override{dirty=false;}
    void saveState(std::vector<uint8_t>&o)const override{
        using namespace ciphernes_state;
        write_u32(o,0x30335255u);write_u8(o,latch);write_u8(o,phase);write_u8(o,leds);
        write_u8(o,pending);write_u8(o,pollData);write_u32(o,pendingAddr);write_u32(o,remaining);
        write_bool(o,identify);write_bool(o,toggle);write_bool(o,dirty);
        if(!flash.empty())write_bytes(o,flash.data(),flash.size());
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        using namespace ciphernes_state;
        uint32_t tag,addr,time;uint8_t l,s,led,kind,d;bool id,t,wasDirty;
        if(!read_u32(p,e,tag)||tag!=0x30335255u||!read_u8(p,e,l)||!read_u8(p,e,s)||s>6||
           !read_u8(p,e,led)||!read_u8(p,e,kind)||kind>3||!read_u8(p,e,d)||!read_u32(p,e,addr)||
           !read_u32(p,e,time)||time>125284u||!read_bool(p,e,id)||!read_bool(p,e,t)||
           !read_bool(p,e,wasDirty)||(kind==0)!=(time==0)||((time||id)&&!flashable)||
           (time&&addr>=flash.size()))return false;
        auto old=flash;auto v=flash;
        if(v.size()&&!read_bytes(p,e,v.data(),v.size()))return false;
        flash.swap(v);dirty=dirty||wasDirty||old!=flash;latch=l;phase=s;leds=led;pending=kind;pollData=d;
        pendingAddr=addr;remaining=time;identify=id;toggle=t;return true;
    }
private:
    uint32_t physical(uint16_t a)const{
        const auto bank=a>=0xc000u?prgBanks-1u:(latch&31u)&(prgBanks-1u);
        return bank*16384u+(a&0x3fffu);
    }
    void start(uint8_t op,uint32_t p,uint8_t d,uint32_t clocks){
        phase=0;identify=false;pending=op;pendingAddr=p;pollData=d;remaining=clocks;toggle=false;
    }
    uint32_t ramBytes;uint8_t submapper;bool flashable,conflicts,oneScreen,fourScreen;
    std::vector<uint8_t> flash;uint8_t latch=0,phase=0,leds=0xff,pending=0,pollData=0xff;
    uint32_t pendingAddr=0,remaining=0;bool identify=false,toggle=false,dirty=false;
};
