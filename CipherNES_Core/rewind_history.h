// Created by Jacob Hodgkins
// CipherNES 1.0.0: bounded, reversible per-frame history (frontend utility).
// No third-party dependencies. Stores key state per frame and lossless XOR video deltas.
#ifndef CIPHERNES_REWIND_HISTORY_H
#define CIPHERNES_REWIND_HISTORY_H
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <memory>
#include <vector>

namespace ciphernes_rewind {
// 600 NTSC frame snapshots cover just under 10 seconds of backwards play.
// The independent 64 MiB heap budget also protects systems with large states.
static const size_t kRewindMaxFrames = 600u;
static const size_t kRewindMemoryMiB = 64u;
// A literal / zero-run packet stream. Control byte's high bit distinguishes
// zero-runs from literal runs (length: low seven bits + 1).
// Keep one encoder body for state and video rather than cloning its large
// hot loop into the two callsites. Paired changing-scene tests support this.
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline))
#endif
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
            const size_t start = i;
            const size_t limit = std::min<size_t>(128, size - start);
            size_t run = 1;
            // Skip complete words with no zero byte; a possible zero falls
            // back to the original byte scan. memcpy keeps unaligned reads
            // valid, and the packet limit prevents reading past the input.
            constexpr uint64_t ones = 0x0101010101010101ull;
            constexpr uint64_t high = 0x8080808080808080ull;
            // Short literal groups are common in serialized state, so do
            // not load/check a word before crossing an eight-byte prefix.
            const size_t prefix = std::min(limit, sizeof(uint64_t));
            while (run < prefix && src[start + run] != 0) ++run;
            while (run >= sizeof(uint64_t) && limit - run >= sizeof(uint64_t)) {
                uint64_t word;
                std::memcpy(&word, src + start + run, sizeof(word));
                if ((word - ones) & ~word & high) break;
                run += sizeof(word);
            }
            while (run < limit && src[start + run] != 0) ++run;
            i = start + run;
            result.push_back(static_cast<uint8_t>(run - 1));
            result.insert(result.end(), src + start, src + i);
        }
    }
    return result;
}
inline bool unpackInto(const std::vector<uint8_t>& packed, uint8_t* out, size_t expected) {
    size_t at = 0, offset = 0;
    while (at < packed.size()) {
        const uint8_t cmd = packed[at++];
        const size_t count = (cmd & 127u) + 1u;
        if (count > expected - offset) return false;
        if (cmd & 128u) std::memset(out + offset, 0, count);
        else {
            if (count > packed.size() - at) return false;
            std::memcpy(out + offset, packed.data() + at, count);
            at += count;
        }
        offset += count;
    }
    return offset == expected;
}
inline bool unpack(const std::vector<uint8_t>& packed, std::vector<uint8_t>& out, size_t expected) {
    if (expected > 64u * 1024u * 1024u) return false;
    out.resize(expected);
    return unpackInto(packed, out.data(), expected);
}
// Large cartridge states frequently contain unchanged, already-serialized
// CHR images. Share exact 4 KiB compressed pages between adjacent entries.
// Small states stay on the single original packet stream.
static constexpr size_t stateChunkBytes = 4096u;
static constexpr size_t pagedStateThreshold = 64u * 1024u;
struct StateChunk {
    std::vector<uint8_t> packet;
    size_t allocated() const {
        // Payload capacity plus object and shared ownership bookkeeping.
        return sizeof(StateChunk) + 2 * sizeof(void*) + packet.capacity();
    }
};

struct Entry {
    std::vector<uint8_t> state, videoDiff;
    std::vector<std::shared_ptr<const StateChunk>> statePages;
    std::vector<int16_t> audio;
    size_t uncompressedState = 0;
    uint64_t tasCursor = 0;
    // Count allocated capacity, not just encoded payload; this keeps the
    // memory budget meaningful even when vector growth leaves spare capacity.
    size_t storage() const { return state.capacity() + statePages.capacity()*sizeof(std::shared_ptr<const StateChunk>) + videoDiff.capacity() + audio.capacity() * sizeof(int16_t) + sizeof(Entry); }
};

class History {
    std::deque<Entry> frames_;
    std::vector<uint8_t> pixels_;  // video framebuffer at the selected cursor
    std::vector<uint8_t> deltaScratch_; // avoid reallocating a 240 KiB buffer every frame
    std::vector<uint8_t> lastState_; // only for large paged state comparisons
    bool stateCacheValid_ = false;
    bool decodeState(const Entry& e, std::vector<uint8_t>& out) const {
        if (e.statePages.empty()) return unpack(e.state, out, e.uncompressedState);
        if (e.uncompressedState > 64u*1024u*1024u ||
            e.statePages.size() != (e.uncompressedState+stateChunkBytes-1)/stateChunkBytes) return false;
        out.resize(e.uncompressedState);
        size_t offset=0;
        for (const auto& page : e.statePages) {
            const size_t n=std::min(stateChunkBytes,out.size()-offset);
            if (!page || !unpackInto(page->packet,out.data()+offset,n)) return false;
            offset+=n;
        }
        return offset==out.size();
    }
    void removeStorage(const Entry& e) {
        bytes_-=e.storage();
        for (const auto& page : e.statePages)
            if (page.use_count()==1) bytes_-=page->allocated();
    }
    bool previousImageUnchanged_ = true; // performance hint only; equality is always checked
    size_t cursor_ = 0;
    size_t bytes_ = 0;
    size_t frameBytes_ = 256u * 240u * 4u;
    size_t limitBytes_ = kRewindMemoryMiB * 1024u * 1024u;
    size_t limitFrames_ = kRewindMaxFrames;
public:
    void clear() {
        frames_.clear(); pixels_.clear();
        std::vector<uint8_t>().swap(lastState_);
        stateCacheValid_=false; previousImageUnchanged_=true;
        cursor_ = bytes_ = 0;
    }
    void configure(size_t memoryMegabytes, size_t frames) {
        limitBytes_ = memoryMegabytes * 1024u * 1024u;
        limitFrames_ = frames;
        trim();
    }
    void trim() {
        while (frames_.size() > 1 && (frames_.size() > limitFrames_ || usedBytes() > limitBytes_)) {
            // Do not discard the displayed cursor when a caller shrinks the
            // budget while reviewing history; remove unreachable future
            // entries once the current frame is the oldest retained one.
            if (cursor_ > 0) {
                removeStorage(frames_.front()); frames_.pop_front(); --cursor_;
            } else {
                removeStorage(frames_.back()); frames_.pop_back();
            }
        }
    }
    size_t size() const { return frames_.size(); }
    size_t cursor() const { return cursor_; }
    size_t usedBytes() const { return bytes_ + lastState_.capacity(); }
    bool canStepBack() const { return frames_.size() >= 2 && cursor_ > 0; }
    uint64_t tasCursor() const { return frames_.empty() ? 0 : frames_[cursor_].tasCursor; }
    const uint32_t* image() const { return pixels_.size() == frameBytes_ ? reinterpret_cast<const uint32_t*>(pixels_.data()) : nullptr; }
    void commit() {
        while (frames_.size() > cursor_ + 1) { removeStorage(frames_.back()); frames_.pop_back(); }
    }
    // Pointer/length variant lets the frontend keep the full-sized transient
    // serializer scratch allocation. No 4 KiB shrink/grow/zero-fill each frame.
    bool append(const uint8_t* state, size_t stateSize, const uint32_t* image,
                const std::vector<int16_t>& audio, uint64_t tasCursor) {
        if (!state || !stateSize || !image) return false;
        commit();
        Entry e;
        e.uncompressedState = stateSize;
        if (stateSize >= pagedStateThreshold && stateSize <= 64u*1024u*1024u) {
            const Entry* previous=frames_.empty()?nullptr:&frames_.back();
            const bool previousPaged=previous&&!previous->statePages.empty();
            if (previousPaged && !stateCacheValid_) {
                if (!decodeState(*previous,lastState_)) return false;
                stateCacheValid_=true;
            }
            e.statePages.reserve((stateSize+stateChunkBytes-1)/stateChunkBytes);
            size_t sharedBytes=0;
            for (size_t offset=0;offset<stateSize;offset+=stateChunkBytes) {
                const size_t n=std::min(stateChunkBytes,stateSize-offset);
                const size_t index=offset/stateChunkBytes;
                if (previousPaged && offset<lastState_.size() &&
                    n==std::min(stateChunkBytes,lastState_.size()-offset) &&
                    std::memcmp(state+offset,lastState_.data()+offset,n)==0) {
                    e.statePages.push_back(previous->statePages[index]);
                } else {
                    auto page=std::make_shared<StateChunk>();
                    page->packet=pack(state+offset,n);
                    sharedBytes+=page->allocated();
                    e.statePages.push_back(std::move(page));
                }
            }
            bytes_+=sharedBytes;
            lastState_.assign(state,state+stateSize);stateCacheValid_=true;
        } else {
            e.state=pack(state,stateSize);
            if (lastState_.capacity())std::vector<uint8_t>().swap(lastState_);
            stateCacheValid_=false;
        }
        const uint8_t* now = reinterpret_cast<const uint8_t*>(image);
        // Unchanged frames (menus, fades, stationary screens) have a fully
        // zero video delta. Emit the exact same packet stream and capacity
        // directly; avoid writing and scanning a quarter-megabyte XOR buffer.
        const bool haveImage = pixels_.size() == frameBytes_;
        // If the immediately preceding frame changed, preserve the original
        // single XOR/packet pass; a new static run becomes eligible for the
        // shortcut after that pass. This avoids an extra memory comparison on
        // continually changing scenes and never guesses that pixels match.
        const bool unchanged = haveImage && previousImageUnchanged_ &&
            std::memcmp(now, pixels_.data(), frameBytes_) == 0;
        if (!haveImage || unchanged) {
            e.videoDiff.reserve(std::min(frameBytes_ / 16u, size_t(4096)));
            e.videoDiff.assign(frameBytes_ / 128u, uint8_t(0xff));
            if (const size_t tail = frameBytes_ % 128u)
                e.videoDiff.push_back(static_cast<uint8_t>(0x80u | (tail - 1u)));
        } else {
            deltaScratch_.resize(frameBytes_);
            for (size_t i = 0; i < frameBytes_; ++i) deltaScratch_[i] = now[i] ^ pixels_[i];
            e.videoDiff = pack(deltaScratch_.data(), deltaScratch_.size());
        }
        previousImageUnchanged_ = !haveImage || unchanged ||
            (frameBytes_ % 128u == 0 && e.videoDiff.size() == frameBytes_ / 128u &&
             std::all_of(e.videoDiff.begin(), e.videoDiff.end(), [](uint8_t v){return v == 0xff;}));
        e.audio = audio;
        e.tasCursor = tasCursor;
        bytes_ += e.storage();
        frames_.push_back(std::move(e));
        cursor_ = frames_.size() - 1;
        if (!unchanged) pixels_.assign(now, now + frameBytes_);
        trim();
        return true;
    }
    bool append(const std::vector<uint8_t>& state, const uint32_t* image,
                const std::vector<int16_t>& audio, uint64_t tasCursor) {
        return append(state.data(), state.size(), image, audio, tasCursor);
    }
    bool stepBack(std::vector<uint8_t>& state, std::vector<int16_t>& backwardsAudio) {
        if (!canStepBack()) return false;
        const auto& diff = frames_[cursor_].videoDiff;
        // The private history uses fixed-size complete 128-byte packets for
        // identical images. Confirm the entire stream before skipping decode
        // and XOR; every non-identical or malformed packet follows unpack().
        const bool unchanged = (frameBytes_ % 128u == 0 &&
            diff.size() == frameBytes_ / 128u &&
            std::all_of(diff.begin(), diff.end(), [](uint8_t v) { return v == 0xff; }));
        if (!unchanged && !unpack(diff, deltaScratch_, frameBytes_)) return false;
        const Entry& previous = frames_[cursor_ - 1];
        if (!decodeState(previous, state)) return false;
        // Frame N's audio spans the interval N-1 -> N, hence reverse N when leaving N.
        backwardsAudio.assign(frames_[cursor_].audio.rbegin(), frames_[cursor_].audio.rend());
        // Short endpoint envelope prevents discontinuities at direction changes.
        const size_t fade = std::min<size_t>(48, backwardsAudio.size() / 2);
        for (size_t i = 0; i < fade; ++i) {
            backwardsAudio[i] = static_cast<int16_t>(int(backwardsAudio[i]) * int(i) / int(fade));
            backwardsAudio[backwardsAudio.size() - i - 1] =
                static_cast<int16_t>(int(backwardsAudio[backwardsAudio.size() - i - 1]) * int(i) / int(fade));
        }
        if (!unchanged) for (size_t i = 0; i < frameBytes_; ++i) pixels_[i] ^= deltaScratch_[i];
        --cursor_;
        // Reverse decoding needs no extra full-state copy. If recording
        // resumes from this cursor, rebuild the raw comparison cache once.
        stateCacheValid_=false;
        return true;
    }
};
}
#endif
