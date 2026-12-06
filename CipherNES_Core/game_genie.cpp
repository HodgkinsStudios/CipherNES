#include "game_genie.h"

#include <algorithm>
#include <cctype>
#include <cstring>

static int gg_char_to_nibble(char c) {
    // NES Game Genie alphabet
    // A P Z L G I T Y E O X U K S V N
    static const char* alpha = "APZLGITYEOXUKSVN";
    c = (char)std::toupper((unsigned char)c);
    const char* p = std::strchr(alpha, c);
    if (!p) return -1;
    return (int)(p - alpha);
}

bool parse_nes_game_genie(const std::string& code_in, GameGeniePatch& out) {
    std::string code;
    code.reserve(code_in.size());
    for (char c : code_in) {
        if (c == '-' || c == ' ') continue;
        code.push_back((char)std::toupper((unsigned char)c));
    }

    if (!(code.size() == 6 || code.size() == 8)) return false;

    int n[8] = {0};
    for (size_t i = 0; i < code.size(); i++) {
        int v = gg_char_to_nibble(code[i]);
        if (v < 0) return false;
        n[i] = v;
    }

    // Address bit scrambling per NES Game Genie spec
    uint16_t addr = 0x8000;
    addr |= (uint16_t)(n[3] & 0x07) << 12;
    addr |= (uint16_t)(n[5] & 0x07) << 8;
    addr |= (uint16_t)(n[4] & 0x08) << 8;
    addr |= (uint16_t)(n[2] & 0x07) << 4;
    addr |= (uint16_t)(n[1] & 0x08) << 4;
    addr |= (uint16_t)(n[4] & 0x07);
    addr |= (uint16_t)(n[3] & 0x08);

    uint8_t value = 0;
    value |= (uint8_t)(n[1] & 0x07) << 4;
    value |= (uint8_t)(n[0] & 0x08) << 4;
    value |= (uint8_t)(n[0] & 0x07);

    bool hasCompare = (code.size() == 8);
    uint8_t compare = 0;

    if (!hasCompare) {
        value |= (uint8_t)(n[5] & 0x08);
    } else {
        // 8-char codes supply a compare byte; the data's bit 3 comes from n[7]
        value |= (uint8_t)(n[7] & 0x08);

        compare |= (uint8_t)(n[7] & 0x07) << 4;
        compare |= (uint8_t)(n[6] & 0x08) << 4;
        compare |= (uint8_t)(n[6] & 0x07);
        compare |= (uint8_t)(n[5] & 0x08);
    }

    out.addr = addr;
    out.value = value;
    out.hasCompare = hasCompare;
    out.compare = compare;
    return true;
}

#include <array>
#include <cstring>
#include <string_view>

namespace {
// SHA-256 (FIPS 180-4), deliberately dependency-free for the standalone core.
std::string sha256(const uint8_t* data, size_t size) {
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

bool validate_game_genie_boot_rom(const uint8_t* image, size_t size) {
    // ROMDUMP identities M0000-000631/632/633. All contain the same
    // mirrored 4 KiB v1.5A firmware. Extra bytes in the two historical
    // oversized images are not mapped. The separate decoder is not firmware.
    const char* expected=nullptr;
    switch(size){
        case 24592: expected="d83046ef64bce4aad9c31fd38e4f7925be7a8f6262f634ed07246822967656d9";break;
        case 286880: expected="807fad62005e8bb10c239943a2c977560aee866d1db80140e762526120c07480";break;
        case 286736: expected="24945f067192e2ee9b532e5d07a31fd75a23c3a5521d9ae594868cf97646930a";break;
        default:return false;
    }
    return image && std::memcmp(image,"NES\x1a",4)==0 && sha256(image,size)==expected;
}
