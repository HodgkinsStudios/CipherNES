// CP070 reference algorithms retained solely for differential tests.
#include "ntsc_composite.h"
#include "rewind_history.h"
#include "ppu2C02.h"
#include <cassert>
#include <cstdio>
#include <random>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>

// Experimental 2C02 composite monitor. Eight half-subcarrier samples per
// pixel, 12 per colour cycle. Separate one-cycle luminance and two-cycle
// chrominance box filters, deliberately retaining composite crosstalk.
// Model reference: https://www.nesdev.org/wiki/NTSC_video
// Not a calibrated TV, RF modulator, or PAL/RGB decoder.
namespace reference_composite {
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
inline void decode(const uint16_t* input, uint32_t* output) {
    struct Tables {
        std::array<std::array<double,12>,512> signal{};
        std::array<double,12> cosine{}, sine{};
        Tables() {
            constexpr double pi=3.14159265358979323846;
            for(unsigned p=0;p<12;++p) {
                // Phase 8 is the negative B-Y burst reference; rotate to the I/Q axes.
                const double a=pi*(double(p)+4.)/6.;
                cosine[p]=2*std::cos(a); sine[p]=2*std::sin(a);
                for(unsigned c=0;c<512;++c)signal[c][p]=voltage(c,p);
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
        const int start=(row[0]>>9)%12;
        for(int k=0;k<count;++k) {
            const int offset=k-pad;
            const int px=std::clamp(offset/8,0,width-1);
            const int phase=(start+offset+12)%12;
            // Clamp to edge pixels rather than inventing sync/burst samples.
            const double v=lut.signal[row[px]&511][phase];
            l[k+1]=l[k]+v; i[k+1]=i[k]+v*lut.cosine[phase]; q[k+1]=q[k]+v*lut.sine[phase];
        }
        for(int x=0;x<width;++x) {
            const int c=pad+x*8+4;
            const double Y=(l[c+6]-l[c-6])/12.;
            const double I=(i[c+12]-i[c-12])/24.;
            const double Q=(q[c+12]-q[c-12])/24.;
            output[y*width+x]=0xff000000u | (channel(Y+.946882*I+.623557*Q)<<16) |
                (channel(Y-.274788*I-.635691*Q)<<8) | channel(Y-1.108545*I+1.709007*Q);
        }
    }
}
}

namespace reference_rewind {
inline std::vector<uint8_t> pack(const uint8_t* src, size_t size) {
    std::vector<uint8_t> result;
    // Do not reserve size/2: a mostly-static 240 KiB frame often encodes to
    // a few hundred bytes. The old reserve pinned ~120 KiB *each frame* in
    // unused vector capacity, even after the 10-second frame cap trimmed.
    result.reserve(std::min(size / 16u, size_t(4096)));
    for (size_t i = 0; i < size;) {
        if (src[i] == 0) {
            size_t run = 1;
            while (run < 128 && i + run < size && src[i + run] == 0) ++run;
            result.push_back(static_cast<uint8_t>(0x80u | (run - 1)));
            i += run;
        } else {
            const size_t start = i++;
            while (i - start < 128 && i < size && src[i] != 0) ++i;
            result.push_back(static_cast<uint8_t>((i - start) - 1));
            result.insert(result.end(), src + start, src + i);
        }
    }
    return result;
}
}
int main() {
    std::mt19937 rng(0x071);
    std::vector<uint16_t> codes(256*240);
    std::vector<uint32_t> a(codes.size()), b(codes.size());
    for (unsigned trial=0;trial<24;++trial) {
        for(auto& c:codes) c=uint16_t((rng()%512)|((rng()%12)<<9));
        if(trial<12) for(auto& c:codes) c=uint16_t((trial*41)|((trial%12)<<9));
        reference_composite::decode(codes.data(), a.data());
        ciphernes_composite::decode(codes.data(), b.data());
        assert(a==b);
    }
    // Every third scanline uses identical full input codes; adjacent rows
    // differ in carrier phase. Reuse rows within a frame and across frames.
    for (int y=0;y<240;++y)
        for (int x=0;x<256;++x)
            codes[y*256+x]=uint16_t(((x*17+(y%3)*31)%512)|((y%3)*4<<9));
    reference_composite::decode(codes.data(),a.data());
    ciphernes_composite::decode(codes.data(),b.data());
    assert(a==b);
    auto previous=codes;
    // Different code and phase on separate lines, including same-phase
    // subsequent lines that now must no longer copy the changed line.
    codes[4*256+17]^=0x15;
    codes[10*256]^=0x0800;
    reference_composite::decode(codes.data(),a.data());
    ciphernes_composite::decode(codes.data(),b.data(),previous.data());
    assert(a==b);
    previous=codes;
    ciphernes_composite::decode(codes.data(),b.data(),previous.data());
    assert(a==b);
    for (size_t n=0;n<4000;++n) {
        std::vector<uint8_t> input(n%257+1), out;
        for(auto& x:input) x=(rng()%10 < n%11)?0:uint8_t(rng());
        auto pack=ciphernes_rewind::pack(input.data(),input.size());
        assert(pack==reference_rewind::pack(input.data(),input.size()));
        assert(ciphernes_rewind::unpack(pack,out,input.size()) && out==input);
    }
    // Full and partial bus drives: D0-D4 expire at the original boundary,
    // while a later status read refreshes D5-D7. Reads of write-only regs
    // must not refresh any bits. Test exact dot before/at expiry and states.
    PPU2C02 p;p.reset(); constexpr unsigned decay=341u*262u*30u;
    p.cpuWrite(3,0xff);
    for(unsigned j=0;j<decay-1;++j)p.clock();
    assert(p.cpuRead(3)==0xff);
    std::vector<uint8_t> st;p.saveState(st);
    PPU2C02 q;q.reset();const uint8_t* cur=st.data();assert(q.loadState(cur,st.data()+st.size()));
    assert(q.cpuRead(3)==0xff);p.clock();q.clock();assert(p.cpuRead(3)==0&&q.cpuRead(3)==0);
    p.reset();p.cpuWrite(3,0x1f);for(unsigned j=0;j<decay-2;++j)p.clock();
    assert((p.cpuRead(2)&31)==31);p.clock();assert((p.cpuRead(3)&31)==31);p.clock();assert((p.cpuRead(3)&31)==0);
    std::puts("PASS CP070 exact composite pixels, rewind packet identity, open bus expiry and legacy state restore");
}
