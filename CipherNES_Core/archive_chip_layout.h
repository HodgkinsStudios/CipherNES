#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace ciphernes_archive {
struct ChipPermutation {
    uint32_t blockBytes=0;
    uint8_t count=0;
    uint8_t sourceIndex[16]{};
};
// A verified archival view only. Require a one-to-one order covering the
// complete supplied source; no new bytes, omitted blocks or duplicated blocks.
// Leave the destination unchanged on invalid geometry or order.
inline bool copyChipOrder(const uint8_t* source, size_t bytes,
                          const ChipPermutation& order,
                          std::vector<uint8_t>& destination) {
    if (!source || !order.blockBytes || !order.count || order.count>16u) return false;
    if (bytes%order.blockBytes || bytes/order.blockBytes != order.count) return false;
    std::array<bool,16> seen{};
    for (unsigned slot=0;slot<order.count;++slot) {
        const auto index=order.sourceIndex[slot];
        if (index>=order.count || seen[index]) return false;
        seen[index]=true;
    }
    std::vector<uint8_t> view;
    view.reserve(bytes);
    for (unsigned slot=0;slot<order.count;++slot) {
        const auto at=size_t(order.sourceIndex[slot])*order.blockBytes;
        view.insert(view.end(),source+at,source+at+order.blockBytes);
    }
    destination.swap(view);
    return true;
}
}
