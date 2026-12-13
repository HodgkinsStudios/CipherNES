#include "Mappers/LegacyFfeProfiles.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
int main(){
    using namespace legacy_ffe_profiles;
    assert(matches("97f18007c6de9878c0a1afd4ef793aeab12eee503a5997574059bf64137c31a6"));
    assert(matches("16755f5877f9c47f02febbd1fc7404ffad3e20f96da5bb236325db5c4a54a781"));
    assert(!matches("16755f5877f9c47f02febbd1fc7404ffad3e20f96da5bb236325db5c4a54a780"));
    assert(!matches("89b94749dfd9d3102699b4b77244fc32a35cedeada8aaff7c9625fcd72ad339b"));
    std::vector<uint8_t> v(imageSize); std::copy(originalHeader,originalHeader+16,v.begin());
    v[19]=0x4c;v[20]=0x12;v[21]=0x70;v[32]=0x8d;v[33]=0xff;v[34]=0x42;
    assert(!usesMapper6(v.data(),v.size()));assert(!usesMapper6(v.data(),v.size()-1));assert(!usesMapper6(nullptr,0));
    {std::ofstream f("profile.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(v.data()),v.size());}
    Cartridge c("profile.nes");assert(c.mapperId()!=6);std::remove("profile.nes");
    puts("PASS exact FFE profile hashes and same-geometry/trainer-signature negative control");
}
