#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

// Experimental 2C02 composite monitor. Eight half-subcarrier samples per
// pixel, 12 per colour cycle. Separate one-cycle luminance and two-cycle
// chrominance box filters, deliberately retaining composite crosstalk.
// Model reference: https://www.nesdev.org/wiki/NTSC_video
// Not a calibrated TV, RF modulator, or PAL/RGB decoder.
namespace ciphernes_composite {
constexpr int width=256, height=240;
inline double voltage(unsigned code, unsigned phase) {
    static constexpr double low[]{.350,.518,.962,1.550};
    static constexpr double high[]{.746,1.090,1.500,1.962};
    const unsigned hue=code&15, emphasis=(code>>6)&7;
    const unsigned level=hue>=14 ? 1 : (code>>4)&3;
    double v=(hue==0 || (hue<13 && (hue+phase)%12<6)) ? high[level] : low[level];
    if(hue<14 && ((emphasis&1 && (phase+12-0)%12<6) ||
                  (emphasis&2 && (phase+4)%12<6) ||
                  (emphasis&4 && (phase+8)%12<6))) v*=.746;
    return (v-.518)/(1.962-.518);
}
// Packed input: 6 colour bits, 3 emphasis bits, and starting phase 0/4/8.
// previous may point to the exact code array used to populate output.
// The decoder has no cross-line filter state, so exact code identity is
// sufficient to preserve every RGB bit, including carrier phase.
inline void decode(const uint16_t* input, uint32_t* output, const uint16_t* previous=nullptr) {
    struct Tables {
        std::array<std::array<double,24>,512> signal{};
        std::array<double,24> cosine{}, sine{};
        Tables() {
            constexpr double pi=3.14159265358979323846;
            for(unsigned p=0;p<12;++p) {
                // Phase 8 is the negative B-Y burst reference; rotate to the I/Q axes.
                const double a=pi*(double(p)+4.)/6.;
                cosine[p+12]=cosine[p]=2*std::cos(a); sine[p+12]=sine[p]=2*std::sin(a);
                for(unsigned c=0;c<512;++c)signal[c][p+12]=signal[c][p]=voltage(c,p);
            }
        }
    };
    static const Tables lut;
    auto channel=[](double x){return uint32_t(std::clamp(x*255.+.5,0.,255.));};
    // Prefix sums make the filter linear in the number of waveform samples.
    constexpr int pad=12, count=width*8+2*pad;
    std::array<double,count+1> l{},i{},q{};
    for(int y=0;y<height;++y) {
        const auto* row=input+y*width;
        auto* dst=output+y*width;
        if (previous && std::memcmp(row, previous+y*width, width*sizeof(uint16_t))==0)
            continue;
        // The carrier advances by four half-samples per ordinary scanline;
        // rows three apart often have the same phase, even on a static HUD.
        // Compare the complete packed input, never infer equality from phase.
        if (y>=3 && std::memcmp(row, row-3*width, width*sizeof(uint16_t))==0) {
            std::copy_n(dst-3*width, width, dst);
            continue;
        }
        const int start=(row[0]>>9)%12;
        // Duplicate the phase period to eliminate division, modulo and
        // clamping from the sample loop. Preserve sequential prefix sums.
        int k=0;
        auto append=[&](unsigned code, int phase, int samples) {
            const double* wave=lut.signal[code&511].data()+phase;
            const double* cos=lut.cosine.data()+phase;
            const double* sin=lut.sine.data()+phase;
            for(int j=0;j<samples;++j,++k) {
                const double v=wave[j];
                l[k+1]=l[k]+v; i[k+1]=i[k]+v*cos[j]; q[k+1]=q[k]+v*sin[j];
            }
        };
        append(row[0],start,pad);
        int phase=start;
        for(int x=0;x<width;++x) {
            append(row[x],phase,8);
            phase+=8;
            if(phase>=12) phase-=12;
        }
        append(row[width-1],phase,pad);
        for(int x=0;x<width;++x) {
            const int c=pad+x*8+4;
            const double Y=(l[c+6]-l[c-6])/12.;
            const double I=(i[c+12]-i[c-12])/24.;
            const double Q=(q[c+12]-q[c-12])/24.;
            dst[x]=0xff000000u | (channel(Y+.946882*I+.623557*Q)<<16) |
                (channel(Y-.274788*I-.635691*Q)<<8) | channel(Y-1.108545*I+1.709007*Q);
        }
    }
}
}
