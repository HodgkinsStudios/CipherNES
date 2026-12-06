#pragma once
#include <cstddef>
#include <cstdint>

// Exact legacy iNES stored-image metadata profiles. Each has a horizontal
// header but a vertical-wired counterpart and a demonstrated CIRAM alias
// failure. This does not change NROM/CNROM address decode or ROM bytes.
namespace legacy_fixed_mirroring {
struct Profile {
    uint8_t prg, chr, flags6, flags7;
    size_t size;
    uint32_t payloadCrc, imageCrc;
};
inline constexpr Profile profiles[] = {
    {2,1,0x00,0x00,40976,0x04A6B46Du,0xFA7B91F1u},
    {2,1,0x00,0x00,41103,0x68C1DC36u,0x5DB178EBu},
    {2,1,0x00,0x00,40976,0x0F263E59u,0xF1FB1BC5u},
    {2,1,0x00,0x00,40976,0xC96CAF4Du,0x37B18AD1u},
    {2,1,0x00,0x00,40976,0x090568DFu,0xF7D84D43u},
    {2,4,0x30,0x00,65552,0x45A9C9A7u,0x9CB6BCF6u},
};
constexpr bool shape(const Profile& p, unsigned prg, unsigned chr, uint8_t f6, uint8_t f7, size_t size) {
    return p.prg==prg && p.chr==chr && p.flags6==f6 && p.flags7==f7 && p.size==size;
}
constexpr bool candidate(unsigned prg,unsigned chr,uint8_t f6,uint8_t f7,size_t size) {
    for (const auto& p:profiles) if(shape(p,prg,chr,f6,f7,size)) return true;
    return false;
}
constexpr bool vertical(unsigned prg,unsigned chr,uint8_t f6,uint8_t f7,size_t size,uint32_t payload,uint32_t image) {
    for (const auto& p:profiles)
        if(shape(p,prg,chr,f6,f7,size) && p.payloadCrc==payload && p.imageCrc==image) return true;
    return false;
}
}
