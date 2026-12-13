#pragma once
#include <array>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <utility>
#include "vs_ppu.h"

// NES 2.0 combined Vs. DualSystem format. The mapper-99 slices are internal
// representations; the source bytes are never changed. Sparse PRG socket
// metadata is retained separately so padding does not become readable ROM.
// https://www.nesdev.org/wiki/NES_2.0 (PRG/CHR areas, Vs. System type)
namespace vs_dual_image {
constexpr size_t maxBytes=16u+65536u+32768u;
struct Split {
    std::array<std::vector<uint8_t>,2> sides;
    std::array<uint8_t,2> absentPrgMask{};
    bool raid=false;
};
inline bool split(const uint8_t* bytes,size_t n,Split& out) {
    if(!bytes||n<16u||n>maxBytes||std::memcmp(bytes,"NES\x1a",4))return false;
    // Type 5, mapper 99.0, NTSC, no trainer/misc ROM/CHR RAM. Shared
    // motherboard RAM is fixed at 2 KiB; accept unspecified or 2 KiB metadata.
    // Type 6 is the documented asymmetric Raid layout: 32+8 KiB PRG,
    // primary 16 KiB CHR only. Secondary PRG maps to $E000-$FFFF.
    if((bytes[6]&0xf4u)!=0x30u||bytes[7]!=0x69u||bytes[8]!=0||
       bytes[11]!=0||bytes[12]!=0||((bytes[13]>>4)!=5u&&(bytes[13]>>4)!=6u)||!vs_ppu::valid(bytes[13]&15u)||
       bytes[14]!=0||(bytes[15]&0xc0u)!=0)return false;
    if(bytes[10]!=0&&bytes[10]!=5&&bytes[10]!=0x50)return false;
    if((bytes[10]==0x50)!=bool(bytes[6]&2u))return false;
    auto decode=[](uint8_t lo,unsigned hi,size_t unit)->size_t {
        if(hi!=15u)return (size_t(hi)*256u+lo)*unit;
        unsigned exp=lo>>2;if(exp>17)return 0;
        return (size_t(1)<<exp)*((lo&3u)*2u+1u);
    };
    const size_t prg=decode(bytes[4],bytes[9]&15u,16384u),chr=decode(bytes[5],bytes[9]>>4,8192u);
    const bool raid=(bytes[13]>>4)==6u;
    if(raid ? (prg!=40960u||chr!=16384u||n!=16u+prg+chr) : ((prg!=49152u&&prg!=65536u)||(chr!=16384u&&chr!=32768u&&!(prg==49152u&&chr==8192u))||n!=16u+prg+chr))return false;
    Split next;next.raid=raid;
    if(raid)next.absentPrgMask={0,7};else if(prg==49152u)next.absentPrgMask={1,1};
    for(unsigned s=0;s<2;++s) {
        const size_t prgSide=raid?(s?8192u:32768u):prg/2u;
        const size_t chrSide=raid?(s?0u:16384u):(chr==32768u?16384u:chr);
        const size_t prgOffset=raid?(s?32768u:0u):s*prgSide;
        auto& v=next.sides[s];v.assign(16u+32768u+chrSide,0);
        v[0]='N';v[1]='E';v[2]='S';v[3]=0x1a;v[4]=2;v[5]=uint8_t(chrSide/8192u);
        v[6]=0x38;v[7]=0x69;v[10]=5;v[13]=bytes[13]&15u;
        std::copy_n(bytes+16u+prgOffset,prgSide,v.data()+16u+(32768u-prgSide));
        std::copy_n(bytes+16u+prg+(chr==32768u?s*chrSide:0u),chrSide,v.data()+16u+32768u);
    }
    out=std::move(next);return true;
}
}
