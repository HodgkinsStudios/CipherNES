#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace ciphernes_image {
// SHA-256 (FIPS 180-4), deliberately dependency-free for the standalone core.
inline std::string sha256(const uint8_t* data, size_t size) {
    constexpr uint32_t k[64]={
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    uint32_t h[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    auto r=[](uint32_t v,unsigned n){return (v>>n)|(v<<(32-n));};
    const size_t blocks=(size+9+63)/64; const uint64_t bits=uint64_t(size)*8;
    for(size_t b=0;b<blocks;++b){
        uint32_t w[64]={};
        for(size_t i=0;i<64;++i){size_t p=b*64+i;uint8_t v=p<size?data[p]:p==size?0x80:0;
            if(p>=blocks*64-8)v=uint8_t(bits>>((blocks*64-1-p)*8));
            w[i/4]|=uint32_t(v)<<(24-8*(i%4));}
        for(unsigned i=16;i<64;++i){uint32_t x=w[i-15],y=w[i-2];w[i]=w[i-16]+(r(x,7)^r(x,18)^(x>>3))+w[i-7]+(r(y,17)^r(y,19)^(y>>10));}
        uint32_t a=h[0],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],j=h[7],bb=h[1];
        for(unsigned i=0;i<64;++i){uint32_t t=j+(r(e,6)^r(e,11)^r(e,25))+((e&f)^(~e&g))+k[i]+w[i];uint32_t u=(r(a,2)^r(a,13)^r(a,22))+((a&bb)^(a&c)^(bb&c));j=g;g=f;f=e;e=d+t;d=c;c=bb;bb=a;a=t+u;}
        const uint32_t v[]={a,bb,c,d,e,f,g,j};for(unsigned i=0;i<8;++i)h[i]+=v[i];
    }
    constexpr char hex[]="0123456789abcdef";std::string result;result.reserve(64);
    for(auto v:h)for(int s=28;s>=0;s-=4)result+=hex[(v>>s)&15];return result;
}
}
