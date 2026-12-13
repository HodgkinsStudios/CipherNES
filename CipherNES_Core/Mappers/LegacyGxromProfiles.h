#pragma once
#include "image_identity.h"
#include <cstddef>
#include <cstdint>

// CP088: exact legacy image compatibility selection. These two altered
// images require conflict-free writes to reproduce the original title and
// dialogue. This is NOT evidence that retail GNROM lacks bus conflicts.
namespace legacy_gxrom_profiles {
struct Entry { size_t size; const char* sha256; };
inline constexpr Entry conflictFree[] = {
    {163856u, "160ffc1b287b1530849651ca2b8ce5eaef05cc086c9c5314aab5667ab147fd37"},
    {688160u, "f441c4b254a6f9120d31e49a863ce234f15e49fc2537dea8aee33161c7a662ad"},
};
inline bool usesConflictFree(const uint8_t* image, size_t size) {
    if (!image) return false;
    for (const auto& e : conflictFree)
        if (size == e.size) return ciphernes_image::sha256(image, size) == e.sha256;
    return false;
}
}
