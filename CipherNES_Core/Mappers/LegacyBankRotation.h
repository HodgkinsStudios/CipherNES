#pragma once
#include "../image_identity.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <vector>

namespace legacy_bank_rotation {
// A historical mapper-189 file stores independently rotated bank reads. The
// reconstruction is lossless: only rotate its own bytes and verify the entire
// resulting file against an independently catalogued, working archival image.
inline bool normalize(const uint8_t* bytes, size_t size, std::vector<uint8_t>& result) {
    constexpr size_t prg=128u*1024u, chr=128u*1024u;
    constexpr uint8_t header[16]={'N','E','S',0x1a,8,16,0xd0,0xb0};
    if (size!=16u+prg+chr || std::memcmp(bytes,header,16)!=0 ||
        ciphernes_image::sha256(bytes,size)!="8e37ddeb9385e106a7e7dce3f70bdb4a35404043616c29e78b0bca845cad3b0a")
        return false;
    std::vector<uint8_t> view(bytes,bytes+size);
    constexpr std::array<unsigned,4> leads={0,2,8,4};
    for(size_t i=0;i<leads.size();++i) {
        auto first=view.begin()+16+i*32768u; auto last=first+32768u;
        std::rotate(first,last-leads[i],last);
    }
    for(size_t i=16+prg;i<size;i+=8192u) {
        auto first=view.begin()+i;auto last=first+8192u;
        std::rotate(first,last-20,last);
    }
    if(ciphernes_image::sha256(view.data(),view.size())!="4a9c80ad1502cd2ca35899e534c4b6e34fc29f64bee86b4a663b0122bca0758f") return false;
    result.swap(view);return true;
}
}
