#pragma once
#include "image_identity.h"
#include <cstddef>
#include <cstdint>

// CP088: exact legacy image compatibility selection. These altered
// images require conflict-free writes to reproduce the original title and
// dialogue. This is NOT evidence that retail GNROM lacks bus conflicts.
namespace legacy_gxrom_profiles {
struct Entry { size_t size; const char* sha256; };
inline constexpr Entry conflictFree[] = {
    {163856u, "160ffc1b287b1530849651ca2b8ce5eaef05cc086c9c5314aab5667ab147fd37"},
    {65552u, "5d051b6c131d3d61a7d27fc00092748a66991b6279f80c9472b6938f2db72174"},
    {163856u, "10936fcb4600e7f06afd8c0cc46513ad87d2b0ce25ea75b761fa97825fda434e"},
    {688160u, "f441c4b254a6f9120d31e49a863ce234f15e49fc2537dea8aee33161c7a662ad"},
};
// CP129: archival JF-11/JF-14 conversions retain the 4-bit CHR latch
// while partially redirecting $6000 writes to $8000. Both addresses
// must reach the latch. Do not extend physical GNROM.
inline constexpr Entry extendedChr[] = {
    {262160u, "92ccf4f89668283a38136c7c4f6b45c502d2357ebfe122963cebbf41414aa6cb"}, // M0066-000004
    {262160u, "5ba984b26dd3f0e024b3cd0ce5aa853e438ee87894d98634bebf0dc073f381d0"}, // M0066-000005
    {262160u, "2f0411efc62bd834af75d356264f09f551dd5a5aff5ab6a64125dc98150dde74"}, // M0066-000006
    {786464u, "8ff148065ee03df06102df62f703588dc384c76fcd3d5348be42c4fcc7aa85ad"}, // M0066-000007
    {262161u, "7a4a477333f814221d3ca4ed90a130284e261e753cd81886023bf824427a3d2e"}, // M0066-000008
 };
inline bool usesExtendedChr(const uint8_t* image, size_t size) {
    if (!image) return false;
    for (const auto& e : extendedChr)
        if (size == e.size && ciphernes_image::sha256(image, size) == e.sha256) return true;
    return false;
}
inline bool usesConflictFree(const uint8_t* image, size_t size) {
    if (!image) return false;
    for (const auto& e : conflictFree)
        if (size == e.size && ciphernes_image::sha256(image, size) == e.sha256) return true;
    return false;
}
}
