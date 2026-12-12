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
// Complete 32 KiB PRG + 8 KiB CHR payload matches an independently
// stored NROM sibling, excluding only the sibling's 128-byte overdump tail.
inline constexpr uint8_t nromFromRamboHeader[16]={0x4e,0x45,0x53,0x1a,2,1,1,0x40,0,0,0,0,0,0,0,0};
constexpr bool nromFromRamboCandidate(const uint8_t* header,size_t size){
    if(size!=40976u)return false;
    for(unsigned i=0;i<16;++i)if(header[i]!=nromFromRamboHeader[i])return false;
    return true;
}
constexpr bool nromFromRambo(const uint8_t* header,size_t size,uint32_t payloadCrc,uint32_t imageCrc){
    return nromFromRamboCandidate(header,size)&&payloadCrc==0x51EF1F93u&&imageCrc==0xC12E0922u;
}
// A9711 (mapper 121) legacy image mislabeled MMC1. Board documentation
// identifies Sonic 3D Blast 6 as mapper 121; full payload is retained.
// Do not infer the board from size, name, or a partially matching sibling.
inline constexpr uint8_t a9711FromMmc1Header[16]={0x4e,0x45,0x53,0x1a,0x10,0x20,0x10,0,0,0,0,0,0,0,0,0};
constexpr bool a9711FromMmc1Candidate(const uint8_t* header,size_t size){
    if(size!=524304u)return false;
    for(unsigned i=0;i<16;++i)if(header[i]!=a9711FromMmc1Header[i])return false;
    return true;
}
constexpr bool a9711FromMmc1(const uint8_t* header,size_t size,uint32_t payloadCrc,uint32_t imageCrc){
    return a9711FromMmc1Candidate(header,size)&&payloadCrc==0x318E5502u&&imageCrc==0xB76FBEC1u;
}
}
