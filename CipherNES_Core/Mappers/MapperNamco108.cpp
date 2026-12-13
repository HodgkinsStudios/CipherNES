#include "MapperNamco108.h"
#include "../state_io.h"
#include <algorithm>
MapperNamco108::MapperNamco108(uint16_t p,uint16_t c,uint16_t m,uint8_t prot):Mapper(p,c),mapperNumber(m),protectionChip(prot){reset();}
void MapperNamco108::reset(){protectionIndex=0;select=0;for(uint8_t&v:reg)v=0;if(mapperNumber==206){reg[1]=2;reg[2]=4;reg[3]=5;reg[4]=6;reg[5]=7;reg[6]=uint8_t(prgBanks*2-4);reg[7]=uint8_t(prgBanks*2-3);}ntRam.fill(0);update();}
void MapperNamco108::update(){uint16_t pc=prgBanks?uint16_t(prgBanks*2):1;prgPage[0]=uint8_t(reg[6]%pc);prgPage[1]=uint8_t(reg[7]%pc);prgPage[2]=uint8_t(pc>1?pc-2:0);prgPage[3]=uint8_t(pc-1);
 uint16_t cc=chrBanks?uint16_t(chrBanks*8):8;
 if(mapperNumber==76){for(int i=0;i<4;i++){uint16_t b=reg[2+i];chrPage[i*2]=uint16_t((b*2)%cc);chrPage[i*2+1]=uint16_t((b*2+1)%cc);}}
 else{uint16_t r0=reg[0]&0xFE,r1=reg[1]&0xFE;uint16_t r[6]={r0,r1,reg[2],reg[3],reg[4],reg[5]};if(mapperNumber==88){r[0]&=0x3F;r[1]&=0x3F;for(int i=2;i<6;i++)r[i]|=0x40;}
 chrPage[0]=r[0]%cc;chrPage[1]=(r[0]+1)%cc;chrPage[2]=r[1]%cc;chrPage[3]=(r[1]+1)%cc;for(int i=0;i<4;i++)chrPage[4+i]=r[2+i]%cc;}}
bool MapperNamco108::cpuMapRead(uint16_t a,uint32_t&m){if(mapperNumber==206 && a>=0x6000 && a<0x8000){m=PRG_RAM_FLAG|(a&0x7ff);return true;}if(a<0x8000)return false;uint8_t s=(a-0x8000)>>13;m=uint32_t(prgPage[s])*0x2000+(a&0x1FFF);return true;}
bool MapperNamco108::cpuMapWrite(uint16_t a,uint32_t&m,uint8_t d){if(mapperNumber==206){if(a>=0x6000&&a<0x8000){m=PRG_RAM_FLAG|(a&0x7ff);return true;}if(a>=0xa000)return false;d&=0x3f;}if(a<0x8000)return false;uint16_t r=a&0x8001;if(r==0x8000)select=d&7;else{reg[select&7]=d;update();}m=0;return true;}
bool MapperNamco108::ppuMapRead(uint16_t a,uint32_t&m){if(a>0x1FFF)return false;uint8_t s=a>>10;m=uint32_t(chrPage[s])*0x400+(a&0x3FF);return true;}bool MapperNamco108::ppuMapWrite(uint16_t a,uint32_t&m,uint8_t){return chrBanks==0&&ppuMapRead(a,m);}
bool MapperNamco108::nametableRead(uint16_t a,uint8_t&d){if(mapperNumber!=95)return false;uint16_t x=(a-0x2000)&0xFFF;uint8_t t=x>>10;uint8_t page=(t<2)?((reg[0]>>5)&1):((reg[1]>>5)&1);d=ntRam[page*0x400+(x&0x3FF)];return true;}
bool MapperNamco108::nametableWrite(uint16_t a,uint8_t d){if(mapperNumber!=95)return false;uint16_t x=(a-0x2000)&0xFFF;uint8_t t=x>>10;uint8_t page=(t<2)?((reg[0]>>5)&1):((reg[1]>>5)&1);ntRam[page*0x400+(x&0x3FF)]=d;return true;}
void MapperNamco108::saveState(std::vector<uint8_t>&o)const{using namespace ciphernes_state;write_u8(o,select);for(uint8_t v:reg)write_u8(o,v);write_bytes(o,ntRam.data(),ntRam.size());if(protectionChip){write_u32(o,protectionChip==126?0x36323156u:(protectionChip==127?0x37323156u:0x56584556u));write_u8(o,protectionIndex);}}
bool MapperNamco108::loadState(const uint8_t*&p,const uint8_t*e){using namespace ciphernes_state;if(!read_u8(p,e,select))return false;for(uint8_t&v:reg)if(!read_u8(p,e,v))return false;if(!read_bytes(p,e,ntRam.data(),ntRam.size()))return false;if(protectionChip){uint32_t tag=0;if(!read_u32(p,e,tag)||tag!=(protectionChip==126?0x36323156u:(protectionChip==127?0x37323156u:0x56584556u))||!read_u8(p,e,protectionIndex)||protectionIndex>(protectionChip==126?32:(protectionChip==127?10:1)))return false;}update();return true;}

// Namco 126: documented 32-byte response stream (Everynes, VS System).
// Unmeasured reads beyond the documented stream are left open bus, not
// fabricated or assumed to repeat. $5E00 restarts the read sequencer.
static constexpr uint8_t response126[]={0xff,0xbf,0xb7,0x97,0x97,0x17,0x57,0x4f,0x6f,0x6b,0xeb,0xa9,0xb1,0x90,0x94,0x14,0x56,0x4e,0x6f,0x6b,0xeb,0xa9,0xb1,0x90,0xd4,0x5c,0x3e,0x26,0x87,0x83,0x13,0x51};
// Physical Namco 127 board tracing establishes CPU A11 is unconnected.
// https://forums.nesdev.org/viewtopic.php?p=179676
// Apply only to the known reset/read register pair, not arbitrary I/O.
static uint16_t protectionAddress(uint8_t chip,uint16_t a) {
    return chip==127 && (a==0x5600 || a==0x5601) ? uint16_t(a|0x0800) : a;
}
bool MapperNamco108::cpuPeekDirect(uint16_t a,uint8_t& d) const {
    a=protectionAddress(protectionChip,a);
    // Super Xevious: published observable two-phase register behavior
    // (Everynes boot checks; MAME vsnes.cpp address/phase model).
    // Not a measured electrical model; no responses outside known addresses.
    if(protectionChip==XeviousProtection) {
        switch(a) {
            case 0x54ff: d=0x05; return true;
            case 0x5678: d=protectionIndex?0x01:0x00; return true;
            case 0x578f: d=protectionIndex?0x89:0xd1; return true;
            case 0x5567: d=protectionIndex?0x37:0x3e; return true;
            default: return false;
        }
    }
    if(!protectionChip || (a!=0x5e00 && a!=0x5e01)) return false;
    if(a==0x5e01) {
        if(protectionChip==126 && protectionIndex<sizeof(response126)) d=response126[protectionIndex];
        // Namco 127: Everynes records the fifth and tenth checked responses.
        // Other bytes are unmeasured: use open bus, never invent a stream.
        if(protectionChip==127) {
            if(protectionIndex==4) d=0xb4;
            else if(protectionIndex==9) d=0x6f;
        }
    }
    return true;
}
bool MapperNamco108::cpuReadDirect(uint16_t a,uint8_t& d) {
    a=protectionAddress(protectionChip,a);
    if(!cpuPeekDirect(a,d)) return false;
    if(protectionChip==XeviousProtection) { if(a==0x54ff) protectionIndex^=1; return true; }
    if(a==0x5e00) protectionIndex=0;
    else if(protectionIndex<(protectionChip==126?sizeof(response126):10u)) ++protectionIndex;
    return true;
}
