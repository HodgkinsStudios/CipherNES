// ROM-free fixtures generated at run time; no commercial ROM required.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, uint8_t sub, uint8_t ram, bool nes2=true, bool four=false) {
    std::vector<uint8_t> rom(16+4*16384+4*8192,0);
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=4;rom[5]=4;
    rom[6]=uint8_t(0x41 | (four ? 8 : 0));
    if(nes2){rom[7]=8;rom[8]=uint8_t(sub<<4);rom[10]=ram;}
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
int main(){
    uint8_t d=0;
    fixture("mmc3_empty.nes",0,0); Cartridge z("mmc3_empty.nes");
    assert(z.imageValid()&&z.prgRamMem().empty());assert(!z.cpuRead(0x6000,d)&&!z.cpuWrite(0x7000,0x55));
    assert(z.cpuWrite(0xA001,0x80)&&!z.cpuRead(0x7000,d));
    fixture("mmc3_2k.nes",0,5); Cartridge m("mmc3_2k.nes");
    assert(m.imageValid()&&m.prgRamMem().size()==2048);
    assert(m.cpuWrite(0x6000,0x55)); for(uint16_t a:{0x6000,0x6800,0x7000,0x7800})assert(m.cpuRead(a,d)&&d==0x55);
    assert(m.cpuWrite(0xA001,0xC0)&&m.cpuWrite(0x7000,0xBB)&&m.cpuRead(0x6000,d)&&d==0x55);
    assert(m.cpuWrite(0xA001,0)&&!m.cpuRead(0x6000,d));
    assert(m.cpuWrite(0xA001,0x80)&&m.cpuRead(0x6000,d)&&d==0x55);
    assert(m.cpuWrite(0xA000,1)&&m.mirroring()==Cartridge::Mirror::HORIZONTAL);
    fixture("mmc3_fixed.nes",2,0);Cartridge f("mmc3_fixed.nes");
    assert(f.imageValid()&&f.mirroring()==Cartridge::Mirror::VERTICAL);
    assert(f.cpuWrite(0xA000,1)&&f.mirroring()==Cartridge::Mirror::VERTICAL);
    fixture("mmc3_four.nes",0,0,false,true);Cartridge q("mmc3_four.nes");
    assert(q.imageValid()&&q.prgRamMem().size()==8192&&q.mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    assert(q.cpuWrite(0xA000,1)&&q.mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    fixture("mmc6.nes",1,4);Cartridge h("mmc6.nes");
    assert(h.imageValid()&&h.prgRamMem().size()==1024);
    assert(!h.cpuRead(0x6000,d)&&!h.cpuRead(0x7000,d));
    assert(h.cpuWrite(0xA001,0xF0)&&h.cpuWrite(0x8000,0x20)&&!h.cpuRead(0x7000,d));
    assert(h.cpuWrite(0xA001,0x30)&&h.cpuWrite(0x7001,0xAB));
    for(uint16_t a:{0x7001,0x7401,0x7801,0x7C01})assert(h.cpuRead(a,d)&&d==0xAB);
    assert(h.cpuRead(0x7200,d)&&d==0);assert(h.cpuRead(0x7200,d,true,0xA5)&&d==0);assert(h.cpuWrite(0x7200,0xCD));
    assert(h.cpuWrite(0xA001,0xD0)&&!h.cpuRead(0x6000,d));
    // Lower write-only bit cannot enable writes; upper is readable/writable.
    assert(h.cpuRead(0x7001,d)&&d==0);assert(h.cpuWrite(0x7001,0xEF));
    assert(h.cpuRead(0x7200,d)&&d==0);assert(h.cpuWrite(0x7200,0xCD));
    assert(h.cpuWrite(0xA001,0xF0));assert(h.cpuRead(0x7001,d)&&d==0xAB);
    assert(h.cpuRead(0x7E00,d)&&d==0xCD);
    std::vector<uint8_t> state;h.saveState(state);
    assert(h.cpuWrite(0x8000,0)&&h.cpuWrite(0xA001,0xF0)&&h.cpuWrite(0x8000,0x20)&&!h.cpuRead(0x7000,d));
    const uint8_t* p=state.data();assert(h.loadState(p,p+state.size())&&p==state.data()+state.size());
    assert(h.cpuRead(0x7001,d)&&d==0xAB);assert(h.cpuRead(0x7200,d)&&d==0xCD);
    assert(h.cpuWrite(0xA001,0xA0)&&h.cpuWrite(0x7200,0x11)&&h.cpuRead(0x7200,d)&&d==0xCD);
    // Debugger/inspection reads must report the same electrical result without
    // changing the mapper state, across all protection combinations.
    for(unsigned protect=0;protect<256;protect+=16) {
        assert(h.cpuWrite(0x8000,0x20)&&h.cpuWrite(0xA001,protect));
        for(uint16_t a:{0x6000,0x7001,0x7200,0x7401,0x7e00}) {
            uint8_t live=0xA5,peek=0xA5;
            bool liveDrives=h.cpuRead(a,live,false,0xA5),peekDrives=h.cpuRead(a,peek,true,0xA5);
            assert(liveDrives==peekDrives); if(liveDrives)assert(live==peek);
        }
    }
    // Standard trainer-backed MMC3: preload the executable work RAM on hard
    // reset, retain CPU-written RAM on soft reset, honor protection.
    std::vector<uint8_t> trainer(16+512+4*16384+4*8192,0);
    trainer[0]='N';trainer[1]='E';trainer[2]='S';trainer[3]=26;
    trainer[4]=4;trainer[5]=4;trainer[6]=0x44;
    for(unsigned i=0;i<512;i++)trainer[16+i]=uint8_t(i^0x69);
    {std::ofstream f("mmc3_trainer.nes",std::ios::binary);f.write((const char*)trainer.data(),trainer.size());}
    Cartridge tr("mmc3_trainer.nes");assert(tr.imageValid());tr.resetMapper(true);
    for(unsigned i=0;i<512;i++)assert(tr.cpuRead(uint16_t(0x7000+i),d)&&d==uint8_t(i^0x69));
    assert(tr.cpuWrite(0x7000,0x42));tr.resetMapper(false);assert(tr.cpuRead(0x7000,d)&&d==0x42);
    tr.resetMapper(true);assert(tr.cpuRead(0x7000,d)&&d==0x69);
    assert(tr.cpuWrite(0xa001,0xc0)&&tr.cpuWrite(0x7000,0x42)&&tr.cpuRead(0x7000,d)&&d==0x69);
    assert(tr.cpuWrite(0xa001,0)&&!tr.cpuRead(0x7000,d));
    std::remove("mmc3_trainer.nes");
    puts("PASS MMC3 trainer preload, soft/hard reset, RAM protection and open bus");
    for(auto path:{"mmc3_empty.nes","mmc3_2k.nes","mmc3_fixed.nes","mmc3_four.nes","mmc6.nes"})std::remove(path);
    std::puts("PASS MMC3 explicit absent/mirrored SRAM, enable/protect, fixed/four-screen mirroring; MMC6 1KiB, two half enables, mirroring, zero/open-bus, write protect, state round trip");
}
