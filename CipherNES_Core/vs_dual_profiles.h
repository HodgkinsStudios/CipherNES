#pragma once
#include <string_view>
#include <cstdint>
#include <cstddef>

// Exact stored-image identities. All populated 8 KiB PRG/CHR sockets of
// each pair match the published arcade chip SHA-1 reference. Roles follow
// the 1x (primary) and 6x (secondary) socket groups, not the filename.
// Source: https://github.com/mamedev/mame/blob/master/src/mame/nintendo/vsnes.cpp
// These profiles are used ONLY by the explicit paired loader.
namespace vs_dual_profiles {
struct Pair { const char* set; const char* primary; const char* secondary; uint8_t ppu; std::size_t bytes=49168u; bool emptyFirstPrg=false; };
inline constexpr Pair pairs[] = {
 {"balonfgt", "0974145042174e4bcc4aab67cbbb5c8f95ca6c0008b55f185e498dd9568241b7", "8f79a0d0b3b9ca1837015421a049696bfe3ea156cc861de91066c488cf02f576", 4},
 {"vsbballjb", "b34cfee893d16c1684ccf858786662c9ad415cb55645a802204bc4f5eedc308e", "944a0272a3e6cd0eb471d0f0b077fc9a308be0fccd5673b3c6fbcd49b5a86ddf", 2},
 {"vsbballja", "96e79e759b8a72edf71249dfebe7c998714d3d3c8465f20301e25b7519283b4d", "edfef341c6d4346071ff854c3ba8af90d6bf04eb4a138442006c5290f01ed419", 2},
 {"wrecking", "e96049b3ffda0a3d72006780a7dbf17c416824713be93b45b251972399719099", "30dc9f96de04f314126248a1d6e6c9f87916591c3f3439922040821359078fa7", 3},
 {"vsmahjng", "3d6d571f9997fe75029a5424b6d95222c7de9a6ffb3c77fe33124b28c9ba9f03", "e7da5a83c3cd5b7628e359bbf419ee9cd869e7ba0371af32c2f721d03fd100fb", 0, 40976u, true},
};
inline const Pair* find(std::string_view sha, std::size_t bytes) {
 for (const auto& p:pairs) if (bytes==p.bytes && (sha==p.primary || sha==p.secondary)) return &p;
 return nullptr;
}
inline const Pair* match(std::string_view primary,std::string_view secondary) {
 for (const auto& p:pairs) if (primary==p.primary && secondary==p.secondary) return &p;
 return nullptr;
}
}
