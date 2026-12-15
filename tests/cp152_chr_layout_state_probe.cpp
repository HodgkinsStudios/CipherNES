// Optional original-image test. Run baseline --save first and corrected --check second.
#include "cartridge.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
int main(int argc,char**argv) {
    assert(argc==4);
    Cartridge cart(argv[2]);assert(cart.imageValid());
    std::vector<uint8_t> state;cart.saveState(state);
    if(std::string(argv[1])=="--save") {
        std::ofstream f(argv[3],std::ios::binary);f.write(reinterpret_cast<const char*>(state.data()),state.size());assert(f.good());return 0;
    }
    assert(std::string(argv[1])=="--check");
    const uint8_t* p=state.data();assert(cart.loadState(p,p+state.size(),28)&&p==state.data()+state.size());
    std::ifstream f(argv[3],std::ios::binary);std::vector<uint8_t> old((std::istreambuf_iterator<char>(f)),{});assert(!old.empty());
    p=old.data();assert(!cart.loadState(p,p+old.size(),28));
    // Re-loading the valid normalized state must still work after rejection.
    p=state.data();assert(cart.loadState(p,p+state.size(),28));
}
