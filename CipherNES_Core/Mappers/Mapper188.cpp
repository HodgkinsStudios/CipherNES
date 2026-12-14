#include "Mapper188.h"
#include "../state_io.h"
#include <algorithm>

Mapper188::Mapper188(uint16_t p,uint16_t c):Mapper(p,c){reset();}
void Mapper188::reset(){lowerPrg=0;lowerOpenBus=false;mirrorMode=1;input=0;}

// Only D0-D2 are driven by the microphone assembly. D0/D1 are
// active-low switches; D2 is the digitized microphone signal.
bool Mapper188::cpuPeekDirect(uint16_t a,uint8_t& d) const {
    if(a<0x6000u||a>0x7FFFu)return false;
    d=uint8_t((d&0xF8u)|((input^3u)&7u));
    return true;
}
bool Mapper188::cpuReadDirect(uint16_t a,uint8_t& d){return cpuPeekDirect(a,d);}

bool Mapper188::cpuMapRead(uint16_t a,uint32_t&m){
    if(a<0x8000u)return false;
    const uint32_t count=std::max<uint32_t>(1u,prgBanks);
    if(a<0xC000u){if(lowerOpenBus)return false;m=(uint32_t(lowerPrg)%count)*0x4000u+(a&0x3FFFu);}
    else{const uint32_t internal=count>16u?16u:std::min(8u,count);m=(internal-1u)*0x4000u+(a&0x3FFFu); }
    return true;
}

bool Mapper188::cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d){
    if(a<0x8000u)return false;
    // Known 128 KiB main-only and 256 KiB combined dumps have eight
    // banks per chip. A full-size (512 KiB) board has sixteen per chip.
    const unsigned internal=prgBanks>16u?16u:std::min<unsigned>(8u,prgBanks);
    const unsigned external=prgBanks-internal;
    const unsigned bank=d&15u;
    if(d&0x10u){lowerPrg=uint16_t(bank%std::max(1u,internal));lowerOpenBus=false;}
    else if(external){lowerPrg=uint16_t(internal+bank%external);lowerOpenBus=false;}
    else{lowerOpenBus=true;}
    mirrorMode=(d&0x20u)?0u:1u;
    m=0;return true;
}

bool Mapper188::ppuMapRead(uint16_t a,uint32_t&m){if(a>0x1FFFu)return false;m=a;return true;}
bool Mapper188::ppuMapWrite(uint16_t a,uint32_t&m,uint8_t){if(chrBanks!=0u||a>0x1FFFu)return false;m=uint32_t(a);return true;}
void Mapper188::saveState(std::vector<uint8_t>&o)const{using namespace ciphernes_state;write_u16(o,lowerPrg);write_bool(o,lowerOpenBus);write_u8(o,uint8_t(mirrorMode|(input<<1)));}
bool Mapper188::loadState(const uint8_t*&p,const uint8_t*e){using namespace ciphernes_state;uint16_t bank;bool open;uint8_t packed;
    if(!read_u16(p,e,bank)||!read_bool(p,e,open)||!read_u8(p,e,packed)||packed>15u||bank>=std::max<uint16_t>(1u,prgBanks))return false;
    lowerPrg=bank;lowerOpenBus=open;mirrorMode=packed&1u;input=packed>>1;return true;}
