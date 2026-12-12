// Integration check: supply the three unmodified diagnostic paths from CP068.
// The temporary copies are local test fixtures and are never packaged.
#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
static void edge(Cartridge& c) {
    for(int i=0;i<10;++i)c.ppuAddressBus(0);
    for(int i=0;i<10;++i)c.ppuAddressBus(0x1000);
}
static void check(Cartridge& c,bool alternate) {
    assert(c.cpuWrite(0xe000,0));assert(c.cpuWrite(0xc000,0));
    assert(c.cpuWrite(0xc001,0));assert(c.cpuWrite(0xe001,0));
    edge(c);assert(c.irqState());
    assert(c.cpuWrite(0xe000,0));assert(c.cpuWrite(0xe001,0));
    edge(c);assert(c.irqState()!=alternate);
}
int main(int argc,char** argv) {
    assert(argc==4);
    auto* h=ciphernes_create();assert(h);
    for(int i=1;i<argc;++i){
        std::ifstream f(argv[i],std::ios::binary);
        std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)),{});
        assert(!b.empty());
        assert(ciphernes_load_rom(h,argv[i]));check(*h->cart,true);
        ciphernes_reset_soft(h);check(*h->cart,true);
        ciphernes_reset_hard(h);check(*h->cart,true);
        assert(ciphernes_set_mmc3_alternate_irq_revision(h,0));check(*h->cart,false);
        {std::ofstream out("renamed.nes",std::ios::binary);out.write((const char*)b.data(),b.size());}
        assert(ciphernes_load_rom(h,"renamed.nes"));check(*h->cart,true);
        assert(ciphernes_load_rom_image(h,b.data(),b.size(),"virtual.nes"));check(*h->cart,true);
        b.back()^=1;assert(ciphernes_load_rom_image(h,b.data(),b.size(),"virtual.nes"));check(*h->cart,false);
        b.back()^=1;b[7]=8;b[8]=0;b[10]=7;
        assert(ciphernes_load_rom_image(h,b.data(),b.size(),"virtual.nes"));check(*h->cart,false);
        b[8]=0x40;assert(ciphernes_load_rom_image(h,b.data(),b.size(),"virtual.nes"));check(*h->cart,true);
        printf("PASS %d: exact file, warm/cold reset, manual override, renamed file, memory load, one-byte mutation, NES2 standard/alternate\n",i);
    }
    ciphernes_destroy(h);std::remove("renamed.nes");
}
