#pragma once
#include <array>
#include <cstdint>
#include "state_io.h"

// Home-console controller-port electrical configuration. The legacy default
// preserves all previously supported virtual accessories. Explicit models
// describe their controller connector wiring, not unmeasured analog circuits.
namespace ciphernes_controller {
enum Model : uint8_t { Nes001=0, Nes101=1, Hvc001=2 };
struct Hardware {
    Model model=Nes001;
    uint8_t connected=3; // two standard pads, independent of accessory drivers
    bool fourScore=false, microphone=false;
    std::array<uint8_t,2> extra{};
    std::array<uint32_t,2> packet{};
    bool active() const {return model!=Nes001 || connected!=3 || fourScore;}
    bool padConnected(unsigned p) const {return (connected&(1u<<p))!=0;}
    bool sameConfiguration(const Hardware& x) const {
        return model==x.model && connected==x.connected && fourScore==x.fourScore;
    }
    bool valid() const {
        return model<=Hvc001 && connected<=3 &&
            (model!=Hvc001 || (connected==3&&!fourScore)) &&
            (model==Hvc001 || !microphone) &&
            (!fourScore || connected==3) &&
            packet[0]<=0xffffffu && packet[1]<=0xffffffu;
    }
    void resetSerial(){packet={};}
    void latch(unsigned p,uint8_t buttons){
        packet[p]=(uint32_t(buttons)<<16)|(uint32_t(extra[p])<<8)|(p?0x20u:0x10u);
    }
    uint8_t serial(unsigned p,bool strobe,uint8_t buttons) const {
        return strobe?uint8_t(buttons>>7):uint8_t(packet[p]>>23);
    }
    void advance(unsigned p){packet[p]=((packet[p]<<1)|1u)&0xffffffu;}
    void save(std::vector<uint8_t>&o) const {
        using namespace ciphernes_state;
        write_u8(o,uint8_t(model));write_u8(o,connected);
        write_bool(o,fourScore);write_bool(o,microphone);
        for(auto v:extra)write_u8(o,v);
        for(auto v:packet)write_u32(o,v);
    }
    bool load(const uint8_t*&p,const uint8_t*end){
        using namespace ciphernes_state;
        uint8_t m=0,f=0,mic=0;
        if(!read_u8(p,end,m)||m>Hvc001||!read_u8(p,end,connected)||
            !read_u8(p,end,f)||f>1||!read_u8(p,end,mic)||mic>1)return false;
        model=Model(m);fourScore=f!=0;microphone=mic!=0;
        for(auto&v:extra)if(!read_u8(p,end,v))return false;
        for(auto&v:packet)if(!read_u32(p,end,v))return false;
        return valid();
    }
};
}
