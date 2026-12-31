#pragma once
#include <cstdint>

namespace ciphernes_clock {
// NTSC physical timing coordinates in half-master clocks (one CPU cycle
// 24, PPU dot 8). Independent 2A03G/2C02G timing notes: NESdev PPU frame
// timing, PPU glitches and the pinned switch-level reference documentation.
// The PPU-side propagation is the reference's aggregate fitted model, not a
// claimed independent nanosecond measurement on every board.
struct CrystalMoment {
    static constexpr int CpuTicks = 24;
    static constexpr int DotTicks = 8;
    static constexpr int M2Select = 6;
    static constexpr int DataSettled = 9;
    static constexpr int PpuReadLatch = 10; // documented early read access point, before CPU's later sample
    static constexpr int CpuSample = 15;
    static constexpr int M2Release = 21;
    static constexpr int InterruptObserve = 22;
    uint8_t alignment = 0; // quarter-dot crystal divider relation, 0..3

    constexpr int boundary() const { return alignment ? int(alignment)*2 : DotTicks; }
    static constexpr int floorDivision(int a,int b) { return a>=0?a/b:-((-a+b-1)/b); }
    constexpr int dotStartContaining(int t) const { return boundary()+DotTicks*floorDivision(t-boundary(),DotTicks); }
    constexpr int fraction(int t) const { return t-dotStartContaining(t); }
    constexpr int nextDotStart(int t) const { return dotStartContaining(t)+DotTicks; }
    constexpr int firstDotMiddleAfter(int t) const {
        const int d=dotStartContaining(t);
        return t<d+DotTicks/2?d+DotTicks/2:d+DotTicks+DotTicks/2;
    }
    constexpr int dotEdgesThrough(int t) const { return t<boundary()?0:(t-boundary())/DotTicks+1; }
    // The current C++ PPU clock processes a dot at its beginning; schedule
    // the CPU sample after the most recent such dot event. Later per-register paths also
    // consume exact select/data/release and half-dot events, not just this index.
    constexpr uint8_t cpuSampleDotIndex() const { return uint8_t(dotEdgesThrough(CpuSample)-1); }
    constexpr uint8_t ppuReadLatchDotIndex() const { return uint8_t(dotEdgesThrough(PpuReadLatch)-1); }
    // At an exactly coincident evaluator edge, the read latch closes before
    // processing the new dot's OAM output. Otherwise it samples the completed
    // dot at the latest boundary strictly before the latch edge.
    constexpr bool oamReadLatchBeforeDot() const {return fraction(PpuReadLatch)==0;}
    constexpr bool earlyRelease() const { return fraction(M2Release)<DotTicks/2; }
    // CPU samples the last physically completed dot. If another boundary
    // occurs before the delayed PPU-side release, only the PPU latch follows.
    constexpr bool oamLatchFollowsExtraDot() const { return dotEdgesThrough(M2Release)>dotEdgesThrough(CpuSample); }
    constexpr bool selectBeforeFirstDot() const { return M2Select<=boundary(); }
    constexpr bool adjacentAccessLost() const { return alignment==1; } // measured overlapping select/release position
    constexpr int maskEffectDot() const { return nextDotStart(M2Release); }
    // The C++ PPU's monolithic call processes the dot at its beginning;
    // immediately after CPU sample its most recently processed dot began here.
    constexpr int sampleProcessedDotStart() const { return dotStartContaining(CpuSample); }
    constexpr uint8_t maskWaitCalls() const { return uint8_t((maskEffectDot()-sampleProcessedDotStart())/DotTicks); }
    constexpr int addressCopyDot() const {
        const int d=nextDotStart(M2Release);
        // Hardware-backed $2006 narrow final-release setup window (one
        // half-master tick is too short); $2001 still reaches that dot.
        return d-M2Release<2?d+DotTicks:d;
    }
    constexpr uint8_t addressCopyWaitCalls() const {
        return uint8_t((addressCopyDot()-sampleProcessedDotStart())/DotTicks);
    }
    constexpr int dataAccessDot() const { return firstDotMiddleAfter(M2Release)-DotTicks/2+3*DotTicks; }
    constexpr int dataAleDot() const { return dataAccessDot()-2*DotTicks; }
    constexpr uint8_t dataWaitCalls() const { return uint8_t((dataAccessDot()-sampleProcessedDotStart())/DotTicks); }
    // The existing five-latch read circuit asserts ALE one dot after its
    // shift-register trigger and /RD three dots after the trigger. Schedule
    // that trigger at the first dot whose middle is after M2 release.
    constexpr uint8_t readShiftWaitCalls() const { return uint8_t(dataWaitCalls()-3u); }
};
struct ColdPhase {
    bool enabled = false;
    uint8_t alignment = 0;
    uint8_t dotOffset = 0;
    bool getFirst = true;
    bool oamRowCopies = false; // physical chip-dependent row-copy trait, independent of phase
    constexpr bool valid() const { return alignment<4&&dotOffset<3; }
    constexpr unsigned releaseLeadDots() const { return 6u+dotOffset; }
    constexpr CrystalMoment moment() const { return {alignment}; }
};
}
