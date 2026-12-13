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
inline bool usesMapper6(const uint8_t* bytes,std::size_t size) {
    return bytes && size==imageSize && std::equal(originalHeader,originalHeader+16,bytes) &&
           matches(ciphernes_image::sha256(bytes,size));
}
}
