#include "../CipherNES_Core/archive_chip_layout.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main() {
    using ciphernes_archive::ChipPermutation;
    std::vector<uint8_t> source(8u*64u);
    for (unsigned i=0;i<source.size();++i) source[i]=uint8_t((i/64u)*17u+i%64u);
    const auto original=source;
    ChipPermutation p{64,8,{0,2,3,1,4,5,6,7}};
    std::vector<uint8_t> target{44};
    assert(ciphernes_archive::copyChipOrder(source.data(),source.size(),p,target));
    assert(target.size()==source.size() && source==original);
    for (unsigned i=0;i<8;++i) for(unsigned j=0;j<64;++j)
        assert(target[i*64+j]==source[p.sourceIndex[i]*64+j]);
    auto reordered=target;
    ChipPermutation reverse{64,8,{0,3,1,2,4,5,6,7}};
    assert(ciphernes_archive::copyChipOrder(target.data(),target.size(),reverse,target)&&target==source);
    for (auto invalid : {ChipPermutation{0,8,{0,2,3,1,4,5,6,7}},
                         ChipPermutation{64,0,{}},
                         ChipPermutation{64,17,{}},
                         ChipPermutation{64,8,{0,2,3,1,4,5,6,6}},
                         ChipPermutation{64,8,{0,2,3,1,4,5,6,8}},
                         ChipPermutation{64,7,{0,2,3,1,4,5,6}}}) {
        assert(!ciphernes_archive::copyChipOrder(source.data(),source.size(),invalid,target));
        assert(target==source);
    }
    assert(!ciphernes_archive::copyChipOrder(source.data(),source.size()-1,p,target)&&target==source);
    assert(!ciphernes_archive::copyChipOrder(nullptr,source.size(),p,target)&&target==source);
    std::puts("PASS complete chip bijection, inverse, same-buffer input, bounds, duplicate, out-of-range and geometry rejection");
}
