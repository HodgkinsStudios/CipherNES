#pragma once
#include "image_identity.h"
#include <cstddef>
#include <cstdint>

// Verified exact stored image identities. Select only an existing deterministic
// power-on RAM profile; no cartridge bytes, mapper logic or CPU behavior patched.
namespace power_on_ram_profiles {
inline constexpr size_t jetFighterZSize = 40976u;
inline constexpr char jetFighterZSha[] = "f8f4e1a41b6ca092505705f943d651e214043adede4e7ff8ef8b5ec8bad83d0a";
// CP118: exact Terminator 2 bad-dump variant; zero-RAM reproduces passing reference gameplay.
inline constexpr size_t terminator2Size = 262160u;
inline constexpr char terminator2Sha[] = "6899da441571e46ec4320afe98dfdb831051a6792ebeb7ae75fb3c138c91f700";
// CP131: archival YY-SMB2 B1 [a1]; zero-RAM restores interactive World 1-1.
inline constexpr size_t yySmb2Size = 40976u;
inline constexpr char yySmb2Sha[] = "ee86b4a12169661f9163dc1973cc91c857ed036a08a8adf2c3ee7df8a565dc55";
inline bool usesZero(const uint8_t* image, size_t size) {
    if (!image || (size != jetFighterZSize && size != terminator2Size && size != yySmb2Size)) return false;
    const auto identity = ciphernes_image::sha256(image, size);
    return (size == jetFighterZSize && identity == jetFighterZSha) ||
           (size == terminator2Size && identity == terminator2Sha) ||
           (size == yySmb2Size && identity == yySmb2Sha);
}
}
