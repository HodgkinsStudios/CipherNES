// Synthetic NES 2.0 cartridges exercise the physical CHR memory decoder.
#include "cartridge.h"
#include "Mappers/Mapper004.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
#include <cstdint>

static void image(const char* path, bool nes2, unsigned shift, bool rom=false) {
    std::vector<uint8_t> bytes(16+32768+(rom?8192:0),0);
    bytes[0]='N';bytes[1]='E';bytes[2]='S';bytes[3]=26;
    bytes[4]=2;bytes[5]=rom?1:0;bytes[6]=0x40;
    if(nes2){bytes[7]=8;bytes[11]=uint8_t(shift);}
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());
}
static void reg(Cartridge& c, unsigned r, unsigned value, bool inv=false){
    assert(c.cpuWrite(0x8000,uint8_t(r|(inv?0x80:0))));
    assert(c.cpuWrite(0x8001,uint8_t(value)));
}
static uint8_t rd(Cartridge& c,uint16_t a){uint8_t d=0;assert(c.ppuRead(a,d));return d;}
int main(){
    unsigned checked=0;
    for(unsigned shift:{4u,7u,9u,12u}){
        image("ram.nes",true,shift);Cartridge c("ram.nes");
        const size_t bytes=64u<<shift;const unsigned banks=unsigned(bytes/1024);
        assert(c.imageValid()&&c.chrMem().size()==bytes);
        // Seed every unique physical bank through register 2.
        for(unsigned b=0;b<banks;b++){
            reg(c,2,b);assert(c.ppuWrite(0x1000,uint8_t(b)));assert(c.ppuWrite(0x13ff,uint8_t(b^0xff)));
        }
        for(unsigned inv=0;inv<2;inv++)for(unsigned r=0;r<6;r++)for(unsigned v=0;v<256;v++){
            reg(c,r,v,inv!=0);
            unsigned slot=r<2?r*2:r+2;
            if(inv)slot=(slot+4)%8;
            unsigned bank=(r<2?v&~1u:v)%banks;
            assert(rd(c,uint16_t(slot*1024))==uint8_t(bank));
            assert(rd(c,uint16_t(slot*1024+1023))==uint8_t(bank^0xff));
            if(r<2){unsigned next=(bank+1)%banks;assert(rd(c,uint16_t((slot+1)*1024))==uint8_t(next));}
            ++checked;
        }
        // Verify save-state restores the mapping and the largest addressable bank.
        reg(c,2,banks-1);std::vector<uint8_t> state;c.saveState(state);
        reg(c,2,0);c.ppuWrite(0x1000,0x5a);
        auto p=state.data();const uint8_t* cursor=p;assert(c.loadState(cursor,p+state.size(),19)&&cursor==p+state.size());
        assert(rd(c,0x1000)==uint8_t(banks-1));assert(c.chrMem().size()==bytes);
    }
    // Legacy iNES defaults to 8 KiB, explicit no-memory drives open bus,
    // and CHR ROM remains read-only regardless of the RAM register value.
    image("legacy.nes",false,0);Cartridge l("legacy.nes");assert(l.imageValid()&&l.chrMem().size()==8192);
    // An ordinary 8 KiB CHR-RAM board starts with distinct logical windows.
    // This is deterministic initialization, not a permanent CHR bypass.
    for(unsigned bank=0;bank<8;bank++)assert(l.ppuWrite(uint16_t(bank*1024),uint8_t(0x20+bank)));
    for(unsigned bank=0;bank<8;bank++)assert(rd(l,uint16_t(bank*1024))==uint8_t(0x20+bank));
    reg(l,2,0);assert(rd(l,0x1000)==0x20);reg(l,2,4);assert(rd(l,0x1000)==0x24);
    reg(l,2,0);assert(l.ppuWrite(0x1000,0x55));assert(rd(l,0)==0x55);
    l.resetMapper(true);assert(rd(l,0x1000)==0x24); // distinct bank restored; data retained
        reg(l,2,8);assert(l.ppuWrite(0x1000,0x43));reg(l,2,0);assert(rd(l,0x1000)==0x43);
    // Older state had an 8 KiB allocation even with this larger NES2 header.
    image("migrate.nes",true,9);Cartridge migrated("migrate.nes");assert(migrated.imageValid());
    reg(l,2,31);std::vector<uint8_t> old;l.saveState(old);const uint8_t* cur=old.data();
    assert(migrated.loadState(cur,old.data()+old.size(),19)&&cur==old.data()+old.size());
    assert(migrated.chrMem().size()==32768);assert(rd(migrated,0x1000)==0);reg(migrated,2,0);assert(rd(migrated,0x1000)==0x43);
    image("absent.nes",true,0);Cartridge a("absent.nes");assert(a.imageValid()&&a.chrMem().empty());assert(rd(a,0x1437)==0x37);assert(!a.ppuWrite(0x1437,0x55));
    image("rom.nes",true,0,true);Cartridge r("rom.nes");assert(r.imageValid()&&r.chrMem().size()==8192);assert(!r.ppuWrite(0x1234,0x55));assert(rd(r,0x1234)==0);
    // Explicit sub-1KiB physical chips mirror the byte address within a bank.
    image("small.nes",true,2);Cartridge s("small.nes");assert(s.imageValid()&&s.chrMem().size()==256);assert(s.ppuWrite(0x1001,0x7e));assert(rd(s,0x1301)==0x7e);
    for(const char* f:{"ram.nes","legacy.nes","absent.nes","rom.nes","small.nes","migrate.nes"})std::remove(f);
    std::printf("PASS MMC3 CHR RAM geometry: %u register/inversion cases, 1/8/32/256 KiB; sub-KiB mirror; absent/legacy/ROM; state round-trip\n",checked);
}
