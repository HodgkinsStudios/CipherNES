#pragma once
#include "image_identity.h"
#include <cstddef>
#include <cstdint>

// Exact original iNES image identities, verified against CP068 intended-profile
// diagnostic results. These select IRQ behavior only, not a physical PCB or
// MMC6 RAM layout. Do not infer revisions from names or unverified game dumps.
namespace legacy_mmc3_irq_profiles {
struct Entry { size_t size; const char* sha256; };
inline constexpr Entry alternate[] = {
    { 16400u, "6b662c2d08ee4094d89b6d1ddde330e47f81929fb642dc217b6e4c33f8926944" }, // 5.MMC3_rev_A.nes (diagnostic 126)
    { 40976u, "e6bdbadf46cc4bf7b26e496ecab44e60a8b1279c1b9cf16df090c9832adf6943" }, // 6-MMC6.nes (diagnostic 133)
    { 40976u, "56698b6918453d161a8d4e51f66e363d6966b054939c8176c53c401a6b55269b" }, // 6-MMC3_alt.nes (diagnostic 139)
};
inline bool usesAlternate(const uint8_t* data, size_t size) {
    // Avoid hashing other sizes; hash the complete stored image once at load.
    for (const auto& e : alternate) {
        if (size != e.size) continue;
        const auto hash = ciphernes_image::sha256(data, size);
        for (const auto& candidate : alternate)
            if (size == candidate.size && hash == candidate.sha256) return true;
        break;
    }
    return false;
}
}
