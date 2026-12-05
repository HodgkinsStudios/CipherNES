#pragma once
#include <cstdint>
#include "state_io.h"

// Production Taito Vaus: RC monostable, oscillator, counter and 8-bit latch.
// A deterministic, calibrated digital model of the analog conversion; oscillator
// frequency and knob-to-duration relationship are approximated, not circuit solved.
// Host input is the nominal nine-bit counter value before OUT0 reset bias.
struct Vaus {
    bool connected=false, trigger=false, outHigh=false, busy=false;
    uint16_t position=256, counter=0, remaining=0;
    uint8_t phase=0, shift=0, bits=0;
    void reset() { outHigh=busy=false; counter=remaining=0; phase=shift=bits=0; }
    void attach(bool on, bool high=false) {
        if (connected==on) return;
        connected=on; reset(); outHigh=high; trigger=false;
    }
    void latch() { shift=uint8_t(counter>>1); bits=8; busy=false; }
    static unsigned period(bool pal) { return pal?22u:24u; }
    void write(bool high,bool pal) {
        if (!connected) return;
        if (high && !outHigh && !busy) {
            remaining=uint16_t(position*period(pal)); busy=true;
        }
        outHigh=high;
        if (high) {counter=0;phase=0;}
        else if (busy && !remaining) latch();
    }
    void clock(bool pal) {
        if (!connected || !busy) return;
        if (remaining) {
            if (!outHigh && ++phase>=period(pal)) {phase=0;counter=(counter+1)&511u;}
            --remaining;
        }
        if (!remaining && !outHigh) latch();
    }
    bool serial() const { return connected && !(bits ? (shift&0x80u) : (counter&1u)); }
    void advance() { if (connected && bits) {shift<<=1;--bits;} }
    void save(std::vector<uint8_t>& out) const {
        using namespace ciphernes_state;
        write_bool(out,connected);write_bool(out,trigger);write_bool(out,outHigh);write_bool(out,busy);
        write_u16(out,position);write_u16(out,counter);write_u16(out,remaining);
        write_u8(out,phase);write_u8(out,shift);write_u8(out,bits);
    }
    bool load(const uint8_t*& p,const uint8_t* end,bool pal) {
        using namespace ciphernes_state;
        return read_bool(p,end,connected)&&read_bool(p,end,trigger)&&read_bool(p,end,outHigh)&&read_bool(p,end,busy)
            &&read_u16(p,end,position)&&read_u16(p,end,counter)&&read_u16(p,end,remaining)
            &&read_u8(p,end,phase)&&read_u8(p,end,shift)&&read_u8(p,end,bits)
            &&position<=511&&counter<=511&&remaining<=511u*period(pal)&&phase<period(pal)&&bits<=8;
    }
};
