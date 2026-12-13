#pragma once
#include <array>
#include <cstdint>

// MDS motherboard shared-memory/OUT1 wiring. This is not a cartridge
// mapper: the two CPU buses must use the same link instance. Reference:
// https://www.nesdev.org/wiki/Vs._System (registers $4016, $6000-$7FFF).
// Pair construction and coordinated reset are the caller's responsibility.
class VsDualLink {
public:
    enum class Side : uint8_t { Primary=0, Secondary=1 };
    using Ram = std::array<uint8_t,2048>;
    const Ram& persistentRam() const { return sharedRam; }
    void restorePersistentRam(const Ram& ram) { sharedRam=ram; }
    // Measured boards time out after about 1.23–1.33 seconds. Use the
    // midpoint, in NTSC master dots; reset width remains an approximation.
    static constexpr uint32_t watchdogDots = 6872727u;
    void resetLines() { out1High.fill(false); coinOutput.fill(false); watchdogAge=0; }
    void controllerRead(Side side, unsigned port) {
        if(side==Side::Secondary && port==1) watchdogAge=0;
    }
    bool clockWatchdog() { return ++watchdogAge >= watchdogDots; }
    uint32_t watchdogElapsed() const { return watchdogAge; }
    bool coinLine(Side side) const { return coinOutput[index(side)]; }
    void writeCoinLine(Side side, uint8_t data) { coinOutput[index(side)]=(data&1u)!=0; }
    // Motherboard output decode: $4000-$5FFF with A5 high. Observe the
    // output in parallel with mapper decoding, not as a cartridge read.
    static constexpr bool coinAddress(uint16_t addr) { return (addr&0xe020u)==0x4020u; }
    struct State { Ram ram; std::array<bool,2> out1; std::array<bool,2> coin; uint32_t age; };
    State state() const { return {sharedRam,out1High,coinOutput,watchdogAge}; }
    bool restoreState(const State& s) {
        if(s.age>=watchdogDots) return false;
        sharedRam=s.ram;out1High=s.out1;coinOutput=s.coin;watchdogAge=s.age;return true;
    }
    bool ownsRam(Side side) const {
        return side == (out1High[0] ? Side::Primary : Side::Secondary);
    }
    bool irqAsserted(Side side) const { return !out1High[1-index(side)]; }
    void write4016(Side side, uint8_t value) { out1High[index(side)] = (value & 2u)!=0; }
    uint8_t readRam(Side side, uint16_t addr, uint8_t openBus) const {
        return ownsRam(side) ? sharedRam[addr & 0x7ffu] : openBus;
    }
    void writeRam(Side side, uint16_t addr, uint8_t value) {
        if (ownsRam(side)) sharedRam[addr & 0x7ffu]=value;
    }
private:
    static unsigned index(Side side) { return static_cast<unsigned>(side); }
    // Deterministic initial OUT1-low assumption. Actual reset transients
    // are not measured yet. Reset does not erase battery-backed shared RAM.
    std::array<bool,2> out1High{};
    std::array<bool,2> coinOutput{};
    uint32_t watchdogAge=0;
    std::array<uint8_t,2048> sharedRam{};
};
