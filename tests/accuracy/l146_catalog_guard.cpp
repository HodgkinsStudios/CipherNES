// Supply the privately held, original L146 cartridge wrapper. No fixture is stored here.
#include "Mappers/LegacyDiskCatalog.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <fstream>
#include <iterator>
#include <cstdio>
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    std::ifstream f(argv[1],std::ios::binary);
    using Bytes=std::vector<uint8_t>;
    const Bytes original(std::istreambuf_iterator<char>(f),{}); Bytes view;
    if(original.size()!=262672 || ciphernes_image::sha256(original.data(),original.size())!="4cc82f7741a7badb8af541a3dad436de066a3cec6aeb46388c94db8ec0e51d5e")return 3;
    assert(legacy_catalog_disks::normalize(original.data(),original.size(),view));
    const std::array<uint8_t,16> board{{0x4e,0x45,0x53,0x1a,0x10,0,0x15,0x38,0x12,0,7,9,0,0,0,1}};
    assert(view.size()==original.size() && std::equal(board.begin(),board.end(),view.begin()) && std::equal(original.begin()+16,original.end(),view.begin()+16));
    Bytes ignored{0x5a}; const auto denied=[&](const Bytes& b){assert(!legacy_catalog_disks::normalize(b.data(),b.size(),ignored));assert(ignored==Bytes{0x5a});};denied(view);
    for(size_t offset:{size_t(6),size_t(16),size_t(527),size_t(528),original.size()-1}){auto bad=original;bad[offset]^=1;denied(bad);}
    auto shorter=original;shorter.pop_back();denied(shorter);auto longer=original;longer.push_back(0);denied(longer);
    puts("PASS: archival board view changes the header only; canonical, header, 2 startup-data, 2 PRG, short and long nonmatches untouched.");
}
