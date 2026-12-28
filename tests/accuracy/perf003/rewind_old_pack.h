#pragma once
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <vector>
namespace baseline_pack {
inline std::vector<uint8_t> pack(const uint8_t* src, size_t size) {
    std::vector<uint8_t> result;
    // Do not reserve size/2: a mostly-static 240 KiB frame often encodes to
    // a few hundred bytes. The old reserve pinned ~120 KiB *each frame* in
    // unused vector capacity, even after the 10-second frame cap trimmed.
    result.reserve(std::min(size / 16u, size_t(4096)));
    for (size_t i = 0; i < size;) {
        if (src[i] == 0) {
            size_t run = 1;
            const size_t limit = std::min<size_t>(128, size-i);
            // Unaligned-safe word scan, preserving the exact packet format.
            while (limit-run >= sizeof(uint64_t)) {
                uint64_t word;
                std::memcpy(&word, src+i+run, sizeof(word));
                if (word != 0) break;
                run += sizeof(word);
            }
            while (run < limit && src[i + run] == 0) ++run;
            result.push_back(static_cast<uint8_t>(0x80u | (run - 1)));
            i += run;
        } else {
            const size_t start = i++;
            while (i - start < 128 && i < size && src[i] != 0) ++i;
            result.push_back(static_cast<uint8_t>((i - start) - 1));
            result.insert(result.end(), src + start, src + i);
        }
    }
    return result;
}
}
