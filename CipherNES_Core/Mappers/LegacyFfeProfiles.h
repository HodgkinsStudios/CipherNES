#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include "../image_identity.h"

// CP108: exact stored images with an erroneous mapper-0 header, complete
// 512-byte trainer and 256 KiB payload. Actual trainer execution writes
// FFE $42FF and reaches recognizable interactive screens on mapper 6.
// This is metadata normalization, not a game-specific hardware behavior.
// No inference from names, trainer opcodes alone, or incomplete payloads.
namespace legacy_ffe_profiles {
inline constexpr uint8_t originalHeader[16]={0x4e,0x45,0x53,0x1a,0x10,0,4,0,0,0,0,0,0,0,0,0};
inline constexpr std::size_t imageSize=16u+512u+256u*1024u;
inline bool matches(std::string_view sha) {
    return sha=="97f18007c6de9878c0a1afd4ef793aeab12eee503a5997574059bf64137c31a6" ||
           sha=="16755f5877f9c47f02febbd1fc7404ffad3e20f96da5bb236325db5c4a54a781";
}
// Additional exact legacy conversions have erased or misleading board metadata.
// Their executable trainers use the Magic Card register aperture, and the
// complete stored payload is intended as the initial PRG DRAM contents,
// including graphics copied into CHR RAM by the original trainer. Keep the
// original trainer and all payload bytes; correct only the iNES metadata.
struct HeaderProfile {
    std::size_t size;
    const char* sha;
    uint8_t original[16];
    uint8_t prg, chr, flags6, flags7, flags8;
};
inline constexpr HeaderProfile additionalProfiles[] = {
    // A Magic Card 2M archive carried a misleading MMC1 header. The stock
    // $7003 entry writes $20 to $42FF; its stage loader selects stored 16 KiB
    // PRG DRAM banks 8/9, then copies their data to the existing CHR RAM.
    {164368u, "55923ca6b8b3a33e159cd8af49e76ea5f190262081a9e8dd7de7a642a6e93bbf",
      {0x4e,0x45,0x53,0x1a,8,4,0x14,0,0,0,0,0,0,0,0,0}, 10,0,0x64u,8,0x10u},
    // Complete 32 KiB PRG and 16 KiB CHR, no separate trainer. The stored
    // reset entry itself selects Magic Card CNROM-128 via $42FE, then
    // selects single-screen banks during play. Do not change the PRG/CHR.
    {49168u, "641979a2dd88295e741da084e56ef140159ca729835fb623328290ecc1e2a321",
      {0x4e,0x45,0x53,0x1a,2,2,0x34,0,0,0,0,0,0,0,0,0}, 2,2,0x60u,0,0}, // M0003-000418
    // Legacy AxROM header on a Magic Card conversion: its $7003 init
    // selects four separate 8 KiB PRG slots and enables $43FE banking.
    {131600u, "69b03c01083c8aa13b605a634bdfa254c3dc518be9f22d1d06280495eb1c118a",
      {0x4e,0x45,0x53,0x1a,8,0,0x75,0,0,0,0,0,0,0,0,0}, 8,0,0x65u,0,0}, // M0007-000123
    {262672u, "c752c6bcac75405a0c40600076f07082e65d40a927d6a19b4c96becc03dc1c15",
      {0x4e,0x45,0x53,0x1a,0x10,0,0,0,0,0,0,0,0,0,0,0}, 16,0,0x64u,0,0}, // M0000-000637
    {131600u, "c6a2f1bbb242eb3ba1e84f7f66baf9bd374de919bcb21091b8253dc9812e0cab",
      {0x4e,0x45,0x53,0x1a,8,0,0x24,0,0,0,0,0,0,0,0,0}, 8,0,0x64u,0,0}, // M0002-000144
    {164368u, "07435474d824019f9aa90a28c8b561316cb6f80d3712b75c2e0eae16deceb1ba",
      {0x4e,0x45,0x53,0x1a,8,4,0x65,0,0,0,0,0,0,0,0,0}, 10,0,0x65u,8,0x10u}, // M0006-000037; 2M DRAM, mode 1
    {262672u, "4f6f9f14536626d1adef22a26503a1b5530604013f77f744e1bc88d3fd4e0964",
      {0x4e,0x45,0x53,0x1a,0x10,0,0x64,0,0,0,0,0,0,0,0,0}, 16,0,0x65u,0,0}, // M0006-000080; vertical power-on wiring
};
inline const HeaderProfile* additionalProfile(const uint8_t* bytes, std::size_t size) {
    if (!bytes) return nullptr;
    for (const auto& e:additionalProfiles)
        if (size==e.size && std::equal(e.original,e.original+16,bytes) &&
            ciphernes_image::sha256(bytes,size)==e.sha) return &e;
    return nullptr;
}
inline bool usesMapper6(const uint8_t* bytes,std::size_t size) {
    if (!bytes) return false;
    if (size==imageSize && std::equal(originalHeader,originalHeader+16,bytes) &&
        matches(ciphernes_image::sha256(bytes,size))) return true;
    return additionalProfile(bytes,size)!=nullptr;
}
inline bool applyHeader(const uint8_t* bytes,std::size_t size,uint8_t* header) {
    if (const auto* e=additionalProfile(bytes,size)) {
        header[4]=e->prg; header[5]=e->chr; header[6]=e->flags6;
        header[7]=e->flags7; header[8]=e->flags8;
        return true;
    }
    if (bytes && size==imageSize && std::equal(originalHeader,originalHeader+16,bytes) &&
        matches(ciphernes_image::sha256(bytes,size))) {
        header[6]=0x64u; return true;
    }
    return false;
}
}
