#pragma once
#include <cstddef>
#include <cstdint>

// Exact legacy iNES stored-image identity; not a runtime game workaround.
// The partially translated 256 KiB MMC1 image has a stray high mapper nibble
// (33 rather than 1), shares the same banking code and 14/16 PRG banks with
// the later partial translation, and reproduces the original title on MMC1.
namespace legacy_mapper_identity {
inline constexpr uint8_t mmc1Header[16]={0x4e,0x45,0x53,0x1a,0x10,0x00,0x11,0x20,0,0,0,0,0,0,0,0};
constexpr bool candidate(const uint8_t* header,size_t size){
    if(size!=262160u)return false;
    for(unsigned i=0;i<16;++i)if(header[i]!=mmc1Header[i])return false;
    return true;
}
constexpr bool mmc1(const uint8_t* header,size_t size,uint32_t payloadCrc,uint32_t imageCrc){
    return candidate(header,size)&&payloadCrc==0x3AAFF278u&&imageCrc==0x74CE0ADAu;
}
}
