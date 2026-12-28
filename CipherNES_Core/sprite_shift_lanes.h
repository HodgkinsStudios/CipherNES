#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#if defined(__SSE2__) && (defined(__x86_64__) || defined(_M_X64))
#include <emmintrin.h>
#endif

// Pure byte-lane operations over the PPU's eight existing sprite slots.
// No timing, fetch, selection priority, counter or save-state change.
namespace ciphernes_sprite_lanes {
using Bytes = std::array<uint8_t, 8>;

inline void shiftScalar(Bytes& lo,Bytes& hi,Bytes& xs,Bytes& counting,unsigned n) {
    for(unsigned i=0;i<n;++i) {
        if(counting[i]) {
            if(xs[i]>0) --xs[i];
            if(xs[i]==0) counting[i]=0;
        } else {
            lo[i]<<=1;
            hi[i]<<=1;
        }
    }
}
#if defined(__SSE2__) && (defined(__x86_64__) || defined(_M_X64))
inline __m128i load(const Bytes& a) {
    __m128i result=_mm_setzero_si128();
    std::memcpy(&result,a.data(),8);
    return result;
}
inline void store(Bytes& a,__m128i v) { std::memcpy(a.data(),&v,8); }
#endif
inline void shift(Bytes& lo,Bytes& hi,Bytes& xs,Bytes& counting,unsigned n) {
#if defined(__SSE2__) && (defined(__x86_64__) || defined(_M_X64))
    if(n==8) {
        const auto z=_mm_setzero_si128();
        const auto c=load(counting),x=load(xs),l=load(lo),h=load(hi);
        const auto shiftMask=_mm_cmpeq_epi8(c,z);
        const auto dec=_mm_andnot_si128(shiftMask,_mm_set1_epi8(1));
        const auto nx=_mm_subs_epu8(x,dec);
        const auto nc=_mm_andnot_si128(_mm_cmpeq_epi8(nx,z),c);
        // Packed addition shifts each byte independently, without carry
        // between adjacent sprite slots.
        const auto nl=_mm_or_si128(_mm_andnot_si128(shiftMask,l),_mm_and_si128(shiftMask,_mm_add_epi8(l,l)));
        const auto nh=_mm_or_si128(_mm_andnot_si128(shiftMask,h),_mm_and_si128(shiftMask,_mm_add_epi8(h,h)));
        store(xs,nx);store(counting,nc);store(lo,nl);store(hi,nh);
        return;
    }
#endif
    shiftScalar(lo,hi,xs,counting,n);
}
inline unsigned eligibleScalar(const Bytes& lo,const Bytes& hi,const Bytes& counting,unsigned n) {
    unsigned mask=0;
    for(unsigned i=0;i<n;++i)
        if(!counting[i]&&((lo[i]|hi[i])&0x80u))mask|=1u<<i;
    return mask;
}
inline unsigned eligible(const Bytes& lo,const Bytes& hi,const Bytes& counting,unsigned n) {
#if defined(__SSE2__) && (defined(__x86_64__) || defined(_M_X64))
    if(n>=4) {
        const auto active=_mm_cmpeq_epi8(load(counting),_mm_setzero_si128());
        const auto pattern=_mm_or_si128(load(lo),load(hi));
        return unsigned(_mm_movemask_epi8(_mm_and_si128(active,pattern)))&((1u<<n)-1u);
    }
#endif
    return eligibleScalar(lo,hi,counting,n);
}
}
