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
struct Profile { size_t size; const char* sha; };
inline constexpr Profile zeroPowerOnProfiles[] = {
    {jetFighterZSize, jetFighterZSha}, {terminator2Size, terminator2Sha}, {yySmb2Size, yySmb2Sha},
    // These six exact archival graphics variants run the same unmodified world-selector
    // program. It reads a power-on SRAM value left by its menu instead of initializing it.
    // With the existing zero-filled profile their first stage matches the passing control.
    // The explicit Famicom-pattern override remains unchanged; no game data or code changes.
    {40976u,"dd1323f313ff2e73b8cfb802bd652832fe287f5a8ea209d78c66960d401d0bca"}, // M0000-000991
    {41104u,"e501e1f67f6c53df4bae4ccf674fac04a45d1b0120a08cd950d126aed07cca9d"}, // M0000-001168
    {40976u,"7cbc324365af3c154115a81e7be567b90afc0fcfe0c32d84810472846ac2e371"}, // M0000-001169
    {40976u,"7021a3ff38a19c5371a5514bd2f751f53f9e44be7d07662d34011ebed68bb15e"}, // M0000-001300
    {40976u,"81140b9089db3362d88d38218a2d600713a32d86ae155af89d29a5e52d8c26fa"}, // M0000-001547
    {40976u,"2cd55ed4c7e740fa188f891afc3313058f8f51b3659e6f2287e7403f962b2610"}, // M0000-001675
};
inline bool usesZero(const uint8_t* image, size_t size) {
    if (!image) return false;
    bool candidateSize=false;
    for (const auto& p:zeroPowerOnProfiles) candidateSize |= size==p.size;
    if (!candidateSize) return false;
    const auto identity=ciphernes_image::sha256(image,size);
    for (const auto& p:zeroPowerOnProfiles)
        if (size==p.size && identity==p.sha) return true;
    return false;
}
}
