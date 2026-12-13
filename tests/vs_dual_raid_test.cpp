#include "vs_dual_machine.h"
#include "ciphernes_core.h"
#include <cassert>
#include <algorithm>
#include <cstdio>
#include <cstring>

// Independent synthetic program: genuine secondary 6502 executes from the
// lone $E000 socket, handles shared memory and services the watchdog.
static std::vector<uint8_t> image(){
    std::vector<uint8_t> v(16+40960+16384,0xea);std::fill_n(v.begin(),16,0);
    std::memcpy(v.data(),"NES\x1a",4);v[4]=(13<<2)|2;v[5]=2;v[6]=0x38;v[7]=0x69;v[9]=15;v[10]=5;v[13]=0x63;
    const uint8_t main[]={0x78,0xa2,0x40,0xca,0xd0,0xfd,0xa9,0x02,0x8d,0x16,0x40,0xad,0x16,0x40,0x85,0x02,0xad,0x17,0x40,0x85,0x03,0xad,0x01,0x60,0x85,0x04,0x4c,0x0b,0x80};
    const uint8_t sub[]={0x78,0xa9,0x02,0x8d,0x16,0x40,0xa9,0xa5,0x8d,0x01,0x60,0xad,0x17,0x40,0x4c,0x0b,0xe0};
    auto* p=v.data()+16;auto* s=p+32768;std::copy(std::begin(main),std::end(main),p);std::copy(std::begin(sub),std::end(sub),s);
    for(int i=0;i<3;++i){p[32768-6+2*i]=0;p[32768-5+2*i]=0x80;s[8192-6+2*i]=0;s[8192-5+2*i]=0xe0;}
    std::fill_n(s+8192,8192,0x12);std::fill_n(s+16384,8192,0x34);return v;
}
int main(){
    auto v=image();vs_dual_image::Split split;assert(vs_dual_image::split(v.data(),v.size(),split)&&split.raid&&split.absentPrgMask[0]==0&&split.absentPrgMask[1]==7);
    auto m=VsDualMachine::openCombinedImage(v.data(),v.size());assert(m);auto p=m->bus(0).cartridge;auto s=m->bus(1).cartridge;uint8_t d=0;
    for(uint16_t a:{0x8000,0x9fff,0xa000,0xc000,0xdfff})assert(!s->cpuRead(a,d,false,0x72));
    assert(s->cpuRead(0xe000,d)&&d==0x78);assert(s->cpuRead(0xfffd,d)&&d==0xe0);assert(p->cpuRead(0x8000,d)&&d==0x78);
    assert(p->ppuRead(0,d)&&d==0x12);p->cpuWrite(0x4016,4);assert(p->ppuRead(0,d)&&d==0x34);p->cpuWrite(0x4016,0);
    assert(s->chrBanks()==0&&s->ppuRead(0x12ab,d)&&d==0xab&&!s->ppuWrite(0x12ab,0x66));assert(s->ppuRead(0x12ab,d)&&d==0xab);
    assert(p->vsControllerD3High()&&!s->vsControllerD3High());
    for(unsigned i=0;i<80;++i)assert(m->runFrame());assert(!m->watchdogResetCount());
    assert(m->persistentRam()[1]==0xa5&&m->bus(0).ram[4]==0xa5);assert((m->bus(0).ram[2]&8)&&(m->bus(0).ram[3]&8));assert(m->cpu(1).PC>=0xe000);
    auto state=m->savePairedState();auto r=m->restorePairedState(state);assert(r);for(unsigned i=0;i<3;i++){assert(m->runFrame()&&r->runFrame());assert(m->savePairedState()==r->savePairedState());}
    auto bad=v;bad[13]=0x53;assert(!VsDualMachine::openCombinedImage(bad.data(),bad.size()));bad=v;bad[5]=1;assert(!VsDualMachine::openCombinedImage(bad.data(),bad.size()));assert(!VsDualMachine::openCombinedImage(v.data(),v.size()-1));
    std::ofstream f("raid_synthetic.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(v.data()),v.size());f.close();assert(!Cartridge("raid_synthetic.nes").imageValid());
    auto h=ciphernes_vs_dual_create();assert(h&&ciphernes_vs_dual_load_combined(h,"raid_synthetic.nes"));std::remove("raid_synthetic.nes");CIPHERNES_VsDualInput a{},b{};assert(ciphernes_vs_dual_run_frame(h,&a,&b));ciphernes_vs_dual_destroy(h);
    puts("PASS type6 Raid asymmetric PRG, absent CHR, primary D3, actual second CPU, shared RAM, watchdog, state replay, API, negative controls");
}
