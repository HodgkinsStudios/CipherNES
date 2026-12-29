#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "state_io.h"

// VT03 8-bit video bus, separate opt-in console's extra CGRAM and planes.
// RGB output is an independent approximation of the published 12-bit
// saturation/luminance/hue code, including measured inverted code ranges;
// no fixed emulator palette table or claim of measured voltage parity.
namespace vt03_video {
inline uint8_t paletteAddress(uint8_t a) {
    if ((a&0xf3u)==0x10u) a&=0x0fu;
    return a;
}
inline uint8_t select(bool sprite,uint8_t attr,uint8_t pix,bool extended) {
    if(!pix)return 0;
    if(!extended)return uint8_t((sprite?16u:0u)|((attr&3u)<<2)|(pix&3u));
    // Existing 2-bit palette/attribute wiring stays at bits2-3; extra
    // pattern plane bits select the additional four 32-entry CGRAM blocks.
    // Manufacturer VT03 RevA6 p22, independent MAME ppu2c0x_vt and real
    // guest writes to $3f20/$40/$60 corroborate this electrical ordering.
    return uint8_t((sprite?16u:0u)|((attr&3u)<<2)|(pix&3u)|((pix&12u)<<3));
}
inline uint32_t rgb12(unsigned code) {
    // Mathematical YUV approximation using independently documented
    // NewRisingSun/MAME fitted scale and phase (MAME ppu2c0x_vt.cpp,
    // blob 5fb651ac18db63fe04e5877ff34527c1e860832a). It matches the
    // documented inverted region, not a copied firmware palette table.
    // These values were fitted to EmuVT, not measured on this physical specimen.
    unsigned hue=code&15u, lum=(code>>4)&15u, sat=(code>>8)&15u;
    double phaseBias=-11.0;
    if(lum<(sat+1u)/2u||lum>15u-sat/2u) {
        if(hue!=12u)phaseBias-=5.0;
        sat=16u-sat;lum=(lum+8u)&15u;
        if(hue==0u)hue=13u;else if(hue==13u)hue=0u;
        else if(hue>=1u&&hue<=12u)hue=(hue+5u)%12u+1u;
    }
    double y=(double(lum)-4.0)/9.625;
    const double chroma=double(sat)/18.975;
    const double angle=((double(hue)-2.0)*30.0+phaseBias)*0.0174532925199432958;
    double u=0,v=0;
    if(hue>=1u&&hue<=12u){u=1.05*chroma*std::cos(angle);v=1.05*chroma*std::sin(angle);}
    if(hue==0u)y+=chroma;else if(hue==13u)y-=chroma;else if(hue>=14u)y=0;
    auto byte=[](double x){return uint32_t(std::clamp(x,0.0,1.0)*255.0);};
    return 0xff000000u|(byte(y+1.14*v)<<16)|(byte(y-0.5807*v-0.394*u)<<8)|byte(y+2.029*u);
}
inline uint32_t color(unsigned code) {
    static const auto table=[](){std::array<uint32_t,4096> v{};for(unsigned n=0;n<v.size();++n)v[n]=rgb12(n);return v;}();
    return table[code&4095u];
}
struct State {
    std::array<uint8_t,256> cgram{};
    std::array<uint8_t,8> spr2{},spr3{};
    uint8_t next2=0,next3=0;
    uint16_t bg2=0,bg3=0;
    std::array<uint16_t,3> video{};
    void resetPipeline(){spr2.fill(0);spr3.fill(0);next2=next3=0;bg2=bg3=0;video.fill(0);}
    uint8_t read(uint8_t a)const{return cgram[paletteAddress(a)];}
    void write(uint8_t a,uint8_t v){cgram[paletteAddress(a)]=v&63u;}
    uint16_t sample(uint8_t index,bool enhanced)const{
        if(!enhanced)return read(index);
        return uint16_t(0x1000u|read(index)|(uint16_t(read(index|128u))<<6));
    }
    void save(std::vector<uint8_t>& o)const{using namespace ciphernes_state;write_bytes(o,cgram.data(),cgram.size());write_bytes(o,spr2.data(),spr2.size());write_bytes(o,spr3.data(),spr3.size());write_u8(o,next2);write_u8(o,next3);write_u16(o,bg2);write_u16(o,bg3);for(auto v:video)write_u16(o,v);}
    bool load(const uint8_t*&p,const uint8_t*e){using namespace ciphernes_state;if(!read_bytes(p,e,cgram.data(),cgram.size()))return false;for(auto v:cgram)if(v>63)return false;if(!read_bytes(p,e,spr2.data(),spr2.size())||!read_bytes(p,e,spr3.data(),spr3.size())||!read_u8(p,e,next2)||!read_u8(p,e,next3)||!read_u16(p,e,bg2)||!read_u16(p,e,bg3))return false;for(auto&v:video)if(!read_u16(p,e,v)||v>=8192)return false;return true;}
};
}
