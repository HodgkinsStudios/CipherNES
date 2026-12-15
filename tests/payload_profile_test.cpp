#include "Mappers/LegacyPayloadProfiles.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
#include <iostream>
// No proprietary bytes are bundled. Pass directory with <sha>.nes originals.
int main(int argc,char** argv) {
    using namespace legacy_payload_profiles;
    unsigned char dst[16]{};
    assert(!apply(nullptr,0,dst));
    assert(!apply(dst,16,dst));
    assert(!apply(dst,15,dst));
    for (const auto& e: entries) {
        std::vector<uint8_t> fake(e.size,0);
        std::copy(e.original,e.original+16,fake.begin());
        std::fill(dst,dst+16,0xA5);
        assert(!apply(fake.data(),fake.size(),dst));
        assert(std::all_of(dst,dst+16,[](uint8_t c){return c==0xA5;}));
        if (argc==2) {
            std::ifstream in(std::string(argv[1])+"/"+e.sha+".nes",std::ios::binary);
            std::vector<uint8_t> real((std::istreambuf_iterator<char>(in)),{});
            assert(real.size()==e.size);
            assert(apply(real.data(),real.size(),dst));
            assert(std::equal(dst,dst+16,e.canonical));
            real.back()^=1;
            assert(!apply(real.data(),real.size(),dst));
            real.back()^=1;
            real[6]^=1;
            assert(!apply(real.data(),real.size(),dst));
        }
    }
    // A single local original can verify a profile without retrieving the
    // entire private archive set. Test full identity and near-match rejection.
    if (argc==3 && std::string(argv[1])=="--image") {
        std::ifstream in(argv[2],std::ios::binary);
        std::vector<uint8_t> real((std::istreambuf_iterator<char>(in)),{});
        assert(real.size()>=16);
        const auto sha=ciphernes_image::sha256(real.data(),real.size());
        const auto* e=std::find_if(std::begin(entries),std::end(entries),[&](const Entry& x){return x.sha==sha;});
        assert(e!=std::end(entries));
        assert(apply(real.data(),real.size(),dst));
        assert(std::equal(dst,dst+16,e->canonical));
        auto rejects=[&](){std::fill(dst,dst+16,0xA5);assert(!apply(real.data(),real.size(),dst));assert(std::all_of(dst,dst+16,[](uint8_t c){return c==0xA5;}));};
        real.back()^=1; rejects(); real.back()^=1;
        real[6]^=1; rejects(); real[6]^=1;
        real.pop_back(); rejects();
        std::cout<<"Single original profile and near-match rejection PASS\n";
    }
    std::cout<<sizeof(entries)/sizeof(entries[0])<<" exact profiles; negatives PASS; original checks "<<(argc==2?"PASS":"not requested")<<'\n';
}
