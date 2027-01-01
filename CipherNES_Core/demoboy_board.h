#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>

// Isolated kiosk-local primitives. No ordinary NES bus or mapper is changed.
// Exact capture addressing and IRQ phase need hardware qualification.
namespace ciphernes_demoboy {
enum class BootMode { StandardNES, GameGenie, DemoBoyII };
class BootSelection {
    BootMode mode_=BootMode::StandardNES;
public:
    BootMode mode() const { return mode_; }
    bool selected(BootMode m) const { return mode_==m; }
    bool select(BootMode m,bool available) {
        if (m==BootMode::StandardNES) { mode_=m; return true; }
        if (!available) return false;
        mode_=mode_==m?BootMode::StandardNES:m;
        return true;
    }
    void clear(BootMode m) { if (mode_==m) mode_=BootMode::StandardNES; }
    bool allowsNes() const { return mode_!=BootMode::DemoBoyII; }
    bool allowsGb(bool available) const { return mode_==BootMode::DemoBoyII&&available; }
};
struct FirmwareIdentity { const char* stableId; const char* sha256; };
inline constexpr FirmwareIdentity candidates[]={
    {"M0000-000377","f8f74803bd714a39f87713d47a0524a34469f42fb5b506211dc1f6d392ba5b0e"},
    {"M0000-002130","ec282d2b34b84e000f7ec6753a5e39e58b00a4b5d876816d9d43f9e9e424ce13"}
};
class CaptureBoard {
public:
    static constexpr size_t CpuRamSize=8192,CaptureSize=16384,BorderSize=8192;
    using Capture=std::array<uint8_t,CaptureSize>;
    using Border=std::array<uint8_t,BorderSize>;
private:
    std::array<uint8_t,CpuRamSize> ram_{};
    std::array<Capture,2> capture_{};
    Border border_;
    uint8_t dip_=0x06,active_=0;
    bool resetHeld_=true;
    uint32_t irqClocks_=0;
public:
    explicit CaptureBoard(const Border& border):border_(border){}
    uint8_t cpuRamRead(uint16_t a) const { return ram_[a&0x1fff]; }
    void cpuRamWrite(uint16_t a,uint8_t d) { ram_[a&0x1fff]=d; }
    void setDip(uint8_t d) { dip_=d&0x3f; }
    uint8_t read4016(uint8_t openBus) const { return (openBus&0xc0)|dip_; }
    bool write4016(uint8_t data) {
        active_=(data>>1)&1;const bool held=(data&1)==0;
        const bool edge=held!=resetHeld_;resetHeld_=held;return edge;
    }
    bool resetHeld() const { return resetHeld_; }
    unsigned activeBank() const { return active_; }
    void clearMemory(){ram_={};capture_={};irqClocks_=0;active_=0;resetHeld_=true;}
    // Input is the board-derived destination, not an RGB screen.
    bool captureWrite(size_t a,uint8_t d) {
        if(a>=CaptureSize)return false;
        capture_[active_^1][a]=d;return true;
    }
    bool chrRead(size_t a,uint8_t& v) const {
        if(a<CaptureSize)v=capture_[active_][a];
        else if(a<CaptureSize+BorderSize)v=border_[a-CaptureSize];
        else return false;
        return true;
    }
    void beginIrq(uint32_t clocks) { irqClocks_=clocks; }
    void clockIrq(uint32_t clocks=1) { irqClocks_=clocks>=irqClocks_?0:irqClocks_-clocks; }
    bool irq() const { return irqClocks_!=0; }
};
// Ratio is supplied by a qualified profile; carry fractional time across slices.
class ClockRatio {
    uint64_t remainder_=0;
public:
    uint64_t remainder() const { return remainder_; }
    // Kiosk one-dot NTSC handoff. Numerator < denominator, so each dot
    // contributes exactly zero or one GB T cycle. The generic ratio remains
    // available for arbitrary bounded sources and validation.
    unsigned advanceNtscGbDot() {
        constexpr uint32_t numerator=184549376,denominator=236250000;
        remainder_+=numerator;
        if(remainder_<denominator)return 0;
        remainder_-=denominator;return 1;
    }
    bool advance(uint32_t source,uint32_t numerator,uint32_t denominator,uint64_t& target) {
        if(!denominator||remainder_>=denominator||
           uint64_t(source)>(std::numeric_limits<uint64_t>::max()-remainder_)/(numerator?numerator:1))return false;
        uint64_t total=remainder_+uint64_t(source)*numerator;
        target=total/denominator;remainder_=total%denominator;return true;
    }
};
}
