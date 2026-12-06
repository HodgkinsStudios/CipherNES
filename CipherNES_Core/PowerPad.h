#pragma once
#include <cstdint>
#include "state_io.h"

// Physical sensor numbering follows side B (1..12). Side A is a host-layout
// mirror only: the electrical protocol and sensor wiring are unchanged.
struct PowerPad {
    bool connected=false;
    uint16_t pressed=0, latched=0;
    uint8_t index=0;
    void reset() { pressed=latched=0; index=0; }
    void attach(bool on) { if (connected!=on) { connected=on; reset(); } }
    void write(bool high) { if(connected && high) {latched=pressed;index=0;} }
    void advance() { if(connected && index<8) ++index; }
    uint8_t read(bool high) const {
        if(!connected) return 0;
        const unsigned i=high?0:index;
        const uint16_t bits=high?pressed:latched;
        constexpr unsigned low[]={2,1,5,9,6,10,11,7};
        constexpr unsigned upper[]={4,3,12,8};
        return uint8_t((i>=8 || (bits&(1u<<(low[i]-1)))?8:0) |
                       (i>=4 || (bits&(1u<<(upper[i]-1)))?16:0));
    }
    void save(std::vector<uint8_t>& out) const {
        using namespace ciphernes_state;
        write_bool(out,connected);write_u16(out,pressed);write_u16(out,latched);write_u8(out,index);
    }
    bool load(const uint8_t*& p,const uint8_t* end) {
        using namespace ciphernes_state;
        return read_bool(p,end,connected)&&read_u16(p,end,pressed)&&read_u16(p,end,latched)&&read_u8(p,end,index)
            &&pressed<=0xfff&&latched<=0xfff&&index<=8;
    }
};

// Family Trainer expansion-port matrix: OUT2..0 inhibit top..bottom rows.
// Active-low columns on $4017 D4..D1. Digital model; no RC settling delay.
struct FamilyTrainer {
    bool connected=false;
    uint16_t pressed=0;
    uint8_t rows=0;
    void reset() {pressed=0;rows=0;}
    void attach(bool on) {if(connected!=on){connected=on;reset();}}
    void write(uint8_t data) {if(connected) rows=data&7;}
    uint8_t read() const {
        if(!connected)return 0;
        unsigned cols=0;
        for(unsigned r=0;r<3;++r) if(!(rows&(4u>>r))) cols|=(pressed>>(r*4))&15;
        uint8_t pins=0;
        for(unsigned c=0;c<4;++c) if(!(cols&(1u<<c))) pins|=uint8_t(16u>>c);
        return pins;
    }
    void save(std::vector<uint8_t>& out) const {using namespace ciphernes_state;write_bool(out,connected);write_u16(out,pressed);write_u8(out,rows);}
    bool load(const uint8_t*& p,const uint8_t* end) {using namespace ciphernes_state;return read_bool(p,end,connected)&&read_u16(p,end,pressed)&&read_u8(p,end,rows)&&pressed<=0xfff&&rows<=7;}
};
