#define main legacy_fixture_main
#include "vs_dual_machine_test.cpp"
#undef main
#include "ciphernes_core.h"
#include <cstring>
#include <iterator>

static std::vector<uint8_t> read(const char* path){std::ifstream f(path,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static std::vector<uint8_t> combined(size_t prg,size_t chr){
    // Synthetic two-CPU exchange fixture, independent of game hashes.
    // For sparse sockets, relocate code and vectors to $A000/$A100.
    fixture("p.nes",false);fixture("s.nes",true);auto a=read("p.nes"),b=read("s.nes");
    if(prg==49152)for(auto* v:{&a,&b}){
        auto* data=v->data()+16;for(unsigned i=0;i<0x200;i++)if(data[i]==0x80||data[i]==0x81) data[i]+=0x20;
        data[0x7ffd]=0xa0;data[0x7fff]=0xa1;
        std::memmove(data+0x2000,data,0x200);std::fill_n(data,0x2000,0);
    }
    std::vector<uint8_t> out(16,0);std::memcpy(out.data(),"NES\x1a",4);out[4]=prg/16384;out[5]=chr/8192;
    out[6]=0x38;out[7]=0x69;out[10]=5;out[13]=0x50;
    for(auto* v:{&a,&b})out.insert(out.end(),v->begin()+16+(32768-prg/2),v->begin()+16+32768);
    for(size_t i=0;i<chr;i++)out.push_back(uint8_t(i/8192+0x20));
    return out;
}
int main(){
    for(auto prg:{49152u,65536u})for(auto chr:{8192u,16384u,32768u}){
        if(prg==65536&&chr==8192)continue;
        auto v=combined(prg,chr);vs_dual_image::Split split;assert(vs_dual_image::split(v.data(),v.size(),split));
        auto m=VsDualMachine::openCombinedImage(v.data(),v.size());assert(m&&m->isCombined());
        for(unsigned side=0;side<2;side++){
            auto c=m->bus(side).cartridge;uint8_t d=0;
            if(prg==49152)assert(!c->cpuRead(0x8000,d,false,0x88));else assert(c->cpuRead(0x8000,d));
            assert(c->ppuRead(0x0000,d)&&d==(chr==32768&&side?0x22:0x20));
            assert(c->cpuWrite(0x4016,4));assert(c->ppuRead(0,d));
            if(chr>8192)assert(d==(chr==32768&&side?0x23:0x21));
            c->cpuWrite(0x4016,0);
        }
        for(unsigned i=0;i<4;i++)assert(m->runFrame());
        assert(m->bus(0).ram[2]==0x99&&m->bus(1).ram[1]==0x42);
        auto st=m->savePairedState();assert(!st.empty());auto restored=m->restorePairedState(st);assert(restored);
        for(unsigned i=0;i<3;i++){assert(m->runFrame()&&restored->runFrame());assert(m->savePairedState()==restored->savePairedState());}
        auto bad=v;bad[16]^=1;auto different=VsDualMachine::openCombinedImage(bad.data(),bad.size());assert(different&&!different->restorePairedState(st));
        auto exp=v;exp[4]=uint8_t(prg==49152?(14<<2)|1:16<<2);exp[9]=0xf;assert(vs_dual_image::split(exp.data(),exp.size(),split));
        for(unsigned byte:{3u,7u,8u,11u,12u,13u,14u}){bad=v;bad[byte]^=0x80;assert(!VsDualMachine::openCombinedImage(bad.data(),bad.size()));}
        assert(!VsDualMachine::openCombinedImage(v.data(),v.size()-1));v.push_back(0);assert(!VsDualMachine::openCombinedImage(v.data(),v.size()));
    }
    auto v=combined(65536,32768);std::ofstream f("combined.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(v.data()),v.size());f.close();
    assert(!Cartridge("combined.nes").imageValid());
    auto* h=ciphernes_vs_dual_create();assert(h&&ciphernes_vs_dual_load_combined(h,"combined.nes"));std::remove("combined.nes");
    CIPHERNES_VsDualInput p{},s{};assert(ciphernes_vs_dual_run_frame(h,&p,&s));std::vector<uint8_t> st(ciphernes_vs_dual_state_size(h));assert(ciphernes_vs_dual_save_state(h,st.data(),st.size())==st.size());
    assert(!ciphernes_vs_dual_load_combined_image(h,v.data(),v.size()-1));assert(ciphernes_vs_dual_load_state(h,st.data(),st.size()));
    assert(ciphernes_vs_dual_load_combined_image(h,v.data(),v.size()));v.assign(v.size(),0);assert(ciphernes_vs_dual_run_frame(h,&p,&s));assert(ciphernes_vs_dual_load_state(h,st.data(),st.size()));
    ciphernes_vs_dual_destroy(h);std::remove("p.nes");std::remove("s.nes");
    puts("PASS combined NES2 type-5 geometry, sparse sockets, CHR banks, two CPU exchange, exact restore, immutable source, API guards and single-console rejection");
}
