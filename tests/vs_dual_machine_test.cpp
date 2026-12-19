#include "vs_dual_machine.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <algorithm>

static void fixture(const char* name,bool secondary,bool vs=true){
    std::vector<uint8_t> b(16+32768+16384,0xea);
    std::fill_n(b.begin(),16,0);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=2;b[6]=0x30;b[7]=vs?0x61:0x60;
    // Exchange two known messages using the real 6502 IRQ handlers.
    const std::vector<uint8_t> main={0x78,0xa9,0x40,0x8d,0x17,0x40,0xa9,2,0x8d,0x16,0x40,0xa9,0x42,0x8d,0x00,0x60,0xa9,0,0x8d,0x16,0x40,0x58,0x4c,0x16,0x80};
    const std::vector<uint8_t> sub={0x78,0xa9,0x40,0x8d,0x17,0x40,0xa9,2,0x8d,0x16,0x40,0x58,0x4c,0x0c,0x80};
    const std::vector<uint8_t> mainIrq={0xa9,2,0x8d,0x16,0x40,0xad,1,0x60,0x85,2,0x40};
    const std::vector<uint8_t> subIrq={0xad,0,0x60,0x85,1,0xa9,0x99,0x8d,1,0x60,0xa9,0,0x8d,0x16,0x40,0x4c,0x0f,0x81};
    auto& code=secondary?sub:main;auto& irq=secondary?subIrq:mainIrq;
    std::copy(code.begin(),code.end(),b.begin()+16);std::copy(irq.begin(),irq.end(),b.begin()+16+0x100);
    b[16+0x7ffc]=0;b[16+0x7ffd]=0x80;b[16+0x7ffe]=0;b[16+0x7fff]=0x81;
    std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
    fixture("primary.nes",false);fixture("secondary.nes",true);fixture("home.nes",false,false);
    assert(!VsDualMachine::openVerifiedPair("primary.nes","secondary.nes"));
    assert(!VsDualMachine::openLaboratoryPair("primary.nes","home.nes"));
    assert(!vs_dual_profiles::find(vs_dual_profiles::pairs[0].primary,49167));
    for (auto& p:vs_dual_profiles::pairs) {
        assert(vs_dual_profiles::find(p.primary,p.sideBytes(true))==&p);
        // A physically identical companion can belong to a compact archive
        // or an alternate layout of the same other side. Its electrical
        // metadata must agree regardless of which profile is returned first.
        auto* companion=vs_dual_profiles::find(p.secondary,p.sideBytes(false));
        assert(companion && std::string_view(companion->set)==p.set &&
               std::string_view(companion->secondary)==p.secondary &&
               companion->ppu==p.ppu && companion->emptyFirstPrg==p.emptyFirstPrg);
        assert(!vs_dual_profiles::find(p.primary,p.sideBytes(true)-1));
        assert(!vs_dual_profiles::find(p.secondary,p.sideBytes(false)-1));
        assert(vs_dual_profiles::match(p.primary,p.secondary)==&p);
        assert(!vs_dual_profiles::match(p.secondary,p.primary));
        assert(!vs_dual_profiles::match(p.primary,p.primary));
    }
    assert(!vs_dual_profiles::match(vs_dual_profiles::pairs[0].primary,vs_dual_profiles::pairs[1].secondary));
    auto m=VsDualMachine::openLaboratoryPair("primary.nes","secondary.nes");assert(m);
    assert(m->setController(0,0,0x80)&&m->setController(1,1,0x40));
    assert(m->setCabinet(0,0xa5,1,true)&&m->setCabinet(1,0x5a,2,false));
    assert(!m->setController(2,0,0)&&!m->setController(0,2,0)&&!m->setCabinet(1,0,4,false));
    assert(m->bus(0).controller[0]==0x80&&m->bus(1).controller[1]==0x40);
    assert(m->bus(0).vsDipSwitches==0xa5&&m->bus(1).vsDipSwitches==0x5a);
    assert(m->framebuffer(0)&&m->framebuffer(1)&&m->framebuffer(0)!=m->framebuffer(1)&&!m->framebuffer(2));
    for(unsigned i=0;i<3;++i){auto t=m->runFrame();assert(t>0&&t<=89342);if(i) assert(t==89342);}
    assert(m->bus(0).ram[2]==0x99&&m->bus(1).ram[1]==0x42);
    assert(m->bus(0).systemClockCounter==m->bus(1).systemClockCounter);
    int16_t a[4096],b[4096];int na=m->takeAudio(0,a,4096),nb=m->takeAudio(1,b,4096);
    assert(na>0&&na==nb&&m->takeAudio(2,a,4096)==0);
    auto saved=m->persistentRam();assert(saved[0]==0x42&&saved[1]==0x99);
    auto changed=saved;changed[2047]=0x5a;m->restorePersistentRam(changed);assert(m->persistentRam()[2047]==0x5a);
    m->reset(false);assert(m->persistentRam()[2047]==0x5a);assert(m->bus(0).systemClockCounter==0&&m->bus(1).systemClockCounter==0);
    assert(m->bus(0).ram[2]==0x99&&m->bus(1).ram[1]==0x42);
    assert(m->bus(0).vsDipSwitches==0xa5&&m->bus(1).vsDipSwitches==0x5a);
    assert(m->runFrame()>0);m->reset(true);assert(m->persistentRam()[2047]==0x5a);assert(m->runFrame()>0);
    assert(m->bus(0).ram[2]==0x99&&m->bus(1).ram[1]==0x42);
    for(auto f:{"primary.nes","secondary.nes","home.nes"})std::remove(f);
    puts("PASS paired machine: exact identity guards, independent inputs/video/audio, synchronized frames, shared IRQ exchange and coordinated resets");
    return 0;
}
