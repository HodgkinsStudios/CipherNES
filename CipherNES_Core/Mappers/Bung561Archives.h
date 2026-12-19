#pragma once
#include "../image_identity.h"
#include "LegacyDiskCatalog.h"
#include <cstring>
#include <vector>
namespace bung561_archives {
// Exact old wrappers contain a runnable RAM trainer in front of PRG, with
// no trainer offset or board in their header. Each cataloged release retains
// every trainer and program byte. No guessed recognition by name/code.
inline bool normalize(const uint8_t* bytes,size_t size,std::vector<uint8_t>& out) {
    if(legacy_catalog_disks::normalize(bytes,size,out))return true;
    if(size!=197392u && size!=262928u && size!=262672u && size!=262416u)return false;
    const size_t prefix=size%16384u;
    const uint8_t banks=uint8_t(size/16384u);
    const uint8_t old[16]={'N','E','S',0x1a,banks};
    if(std::memcmp(bytes,old,16)!=0)return false;
    const auto id=ciphernes_image::sha256(bytes,size);
    const bool standard=(size==262672u && id=="9ec40fa26a78f80537bb1932a81fd033072b5504ab7d5f7f64b71ddebf41a09d");
    const bool turbodisk=(size==262416u && id=="47ebf9eac09541b328725e2c8951fd9540ded439a72eeea7960870866ced036c");
    if(!standard && !turbodisk &&
       id!="fa2c6233d18493764bb644aa2b602e605aa0be357992ca2e98e589cbe38d0336" &&
       id!="934a4467b718bfd652c249ea110c921b25303bcfed284192514a3b0876137440" &&
       id!="55cf2c57a06caf731bc1f2bef9409ea0cdb38c2e03e35121ada9984402f1b3df")return false;
    uint8_t h[16]={'N','E','S',0x1a,banks,0,0x11,0x38,0x12,0,7,9,0,0,1,0};
    // The published L012 layout uses the ordinary 512-byte trainer flag.
    // L065 declares the optional ASCII Turbo File; standard pads still work.
    if(standard){h[6]|=4;h[14]=0;h[15]=1;}
    if(turbodisk)h[15]=0x21;
    out.assign(h,h+16);out.reserve(size+(standard?0u:4u));
    if(standard){out.insert(out.end(),bytes+16,bytes+size);return true;}
    out.insert(out.end(),bytes+prefix,bytes+size);
    out.insert(out.end(),{0x00,0x70,0x03,0x70});
    out.insert(out.end(),bytes+16,bytes+prefix);return true;
}
}
