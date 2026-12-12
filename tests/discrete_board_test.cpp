// ROM-free tests for explicit NES 2.0 CNROM RAM and 512 KiB UxROM address line.
#include "cartridge.h"
#include "Mappers/Mapper002.h"
#include "Mappers/Mapper015.h"
#include "Mappers/Mapper184.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, unsigned mapper, uint8_t prg, uint8_t chr, uint8_t ram, bool nes2=true) {
    std::vector<uint8_t> rom(16+size_t(prg)*16384+size_t(chr)*8192,0xFF);
    for(unsigned i=0;i<16;++i)rom[i]=0;
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=prg;rom[5]=chr;rom[6]=uint8_t(mapper<<4);
    if(nes2){rom[7]=8;rom[8]=0x10;rom[10]=ram;if(!chr)rom[11]=7;}
    for(unsigned b=0;b<prg;++b)rom[16+b*16384]=uint8_t(b);
    for(unsigned b=0;b<chr;++b)rom[16+size_t(prg)*16384+b*8192]=uint8_t(b);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
static void fixture15(const char* path, bool nes2, bool trainer, uint8_t ram = 0) {
    const size_t off = 16 + (trainer ? 512 : 0);
    std::vector<uint8_t> rom(off + 16*16384, 0xFF);
    for (unsigned i=0;i<16;++i) rom[i]=0;
    rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=16;
    rom[6]=uint8_t(0xF0 | (trainer ? 4 : 0));
    if (nes2) { rom[7]=8; rom[10]=ram; rom[11]=7; }
    if (trainer) for (unsigned i=0;i<512;++i) rom[16+i]=uint8_t(i ^ 0x69u);
    for (unsigned b=0;b<32;++b) rom[off+b*8192]=uint8_t(b);
    std::ofstream f(path,std::ios::binary); f.write(reinterpret_cast<const char*>(rom.data()),rom.size());
}
static void mapper15Tests() {
    uint8_t d=0;
    fixture15("m15_legacy_physical.nes",false,false);
    Cartridge strict("m15_legacy_physical.nes");
    assert(strict.imageValid() && strict.mapperId()==15);
    assert(!strict.cpuWrite(0x7000,0x42) && !strict.cpuRead(0x7000,d));
    assert(!strict.ppuWrite(0x1234,0x55)); // mode 0: locked
    assert(strict.cpuWrite(0x8001,0x01));
    assert(strict.ppuWrite(0x1234,0x55) && strict.ppuRead(0x1234,d) && d==0x55);
    assert(strict.cpuRead(0x8000,d) && d==2 && strict.cpuRead(0xC000,d) && d==14);
    assert(strict.cpuWrite(0x8002,0x82));
    for(uint16_t a:{0x8000,0xA000,0xC000,0xE000}) assert(strict.cpuRead(a,d) && d==5);
    assert(strict.ppuWrite(0x1234,0x66));
    assert(strict.cpuWrite(0x8003,0x03) && !strict.ppuWrite(0x1234,0x77));
    assert(strict.ppuRead(0x1234,d) && d==0x66);
    fixture15("m15_conversion.nes",false,true);
    Cartridge conv("m15_conversion.nes"); assert(conv.imageValid() && conv.prgRamMem().size()==8192);
    conv.resetMapper(true);
    assert(conv.cpuRead(0x7000,d) && d==0x69 && conv.cpuRead(0x71FF,d) && d==uint8_t(0xFF^0x69));
    assert(conv.cpuWrite(0x7000,0xB2) && conv.cpuRead(0x7000,d) && d==0xB2);
    assert(conv.cpuWrite(0x6000,0x31) && conv.cpuRead(0x6000,d) && d==0x31);
    for (uint16_t a=0x8000;a<0x8004;++a) {
        assert(conv.cpuWrite(a,0)); assert(conv.ppuWrite(0x1234,uint8_t(a)));
        assert(conv.ppuRead(0x1234,d) && d==uint8_t(a));
    }
    std::vector<uint8_t> state; conv.saveState(state);
    assert(conv.cpuWrite(0x7000,0xDD) && conv.ppuWrite(0x1234,0xFE));
    const uint8_t* pos=state.data(); assert(conv.loadState(pos,state.data()+state.size()) && pos==state.data()+state.size());
    assert(conv.cpuRead(0x7000,d) && d==0xB2 && conv.ppuRead(0x1234,d) && d==3);
    conv.resetMapper(true); assert(conv.cpuRead(0x7000,d) && d==0x69);
    fixture15("m15_nes2.nes",true,false);
    Cartridge explicitBoard("m15_nes2.nes"); assert(explicitBoard.imageValid() && explicitBoard.prgRamMem().empty());
    assert(!explicitBoard.cpuWrite(0x7000,0x42) && !explicitBoard.ppuWrite(0x1234,0x55));
    fixture15("m15_nes2_ram.nes",true,false,5);
    Cartridge small("m15_nes2_ram.nes"); assert(small.imageValid() && small.prgRamMem().size()==2048);
    assert(small.cpuWrite(0x6000,0xA7) && small.cpuRead(0x7800,d) && d==0xA7);
    assert(!small.ppuWrite(0x1234,0x55));
    for (const char* f:{"m15_legacy_physical.nes","m15_conversion.nes","m15_nes2.nes","m15_nes2_ram.nes"}) std::remove(f);
    std::puts("PASS Mapper 15 strict PRG modes / CHR protection, declared legacy conversion RAM and trainer preload, state roundtrip and explicit NES2 RAM geometry");
}
static void mapper184Tests() {
    // All latch values, both 4 KiB windows, and physical CHR mirroring.
    for (uint16_t count : {2,4,16}) {
        Mapper184 m(2,count);
        uint32_t off=0;
        assert(m.ppuMapRead(0,off) && off==0);
        assert(m.ppuMapRead(0x1000,off) && off==(4u%(2u*count))*4096u);
        for (unsigned v=0;v<256;++v) {
            assert(m.cpuMapWrite(uint16_t(0x6000+(v*31)%8192),off,uint8_t(v)));
            for (uint16_t a : {0,0xfff,0x1000,0x1fff}) {
                unsigned bank=(a&0x1000)?(4u|((v>>4)&3u)):(v&7u);
                assert(m.ppuMapRead(a,off) && off==(bank%(2u*count))*4096u+(a&0xfff));
                assert(!m.ppuMapWrite(a,off,0xff));
            }
            assert(m.cpuMapRead(0x8000,off) && off==0);
            assert(m.cpuMapRead(0xffff,off) && off==0x7fff);
        }
        assert(m.cpuMapWrite(0x6000,off,0x23));
        assert(!m.cpuMapWrite(0x5fff,off,0xff));
        assert(m.cpuMapWrite(0x8000,off,0xff)); // PRG write does not latch CHR.
        assert(m.ppuMapRead(0x1000,off) && off==(6u%(2u*count))*4096u);
        std::vector<uint8_t> state; m.saveState(state);
        assert(state.size()==4);
        m.reset(); const uint8_t* pos=state.data();
        assert(m.loadState(pos,state.data()+state.size()) && pos==state.data()+4);
        assert(m.ppuMapRead(0x1000,off) && off==(6u%(2u*count))*4096u);
        // Legacy encoding: upper bank 0x82 was the old representation of register $23.
        const uint8_t old[]={3,0,0x82,0}; pos=old;
        assert(m.loadState(pos,old+4) && pos==old+4);
        assert(m.ppuMapRead(0x1000,off) && off==(6u%(2u*count))*4096u);
        pos=old; assert(!m.loadState(pos,old+3));
        assert(m.ppuMapRead(0x1000,off) && off==(6u%(2u*count))*4096u);
    }
    std::puts("PASS mapper 184 upper bank bit, 3072 CHR translations, reset and legacy state migration");
}
int main(){
    mapper15Tests();
    mapper184Tests();
    uint8_t d=0;
    fixture("cnrom_empty.nes",3,2,4,0);
    Cartridge c("cnrom_empty.nes");assert(c.imageValid()&&c.prgRamMem().empty());
    assert(!c.cpuRead(0x6000,d)&&!c.cpuWrite(0x7000,0x55));
    assert(c.cpuWrite(0x8000,3)&&c.ppuRead(0,d)&&d==3);
    assert(c.cpuRead(0xC000,d)&&d==1);
    fixture("cnrom_2k.nes",3,2,4,5);
    Cartridge m("cnrom_2k.nes");assert(m.imageValid()&&m.prgRamMem().size()==2048);
    assert(m.cpuWrite(0x6000,0x55));for(uint16_t a:{0x6000,0x6800,0x7000,0x7800})assert(m.cpuRead(a,d)&&d==0x55);
    assert(m.cpuWrite(0x7FFF,0xA3)&&m.cpuRead(0x67FF,d)&&d==0xA3);
    fixture("cnrom_legacy.nes",3,2,4,0,false);
    Cartridge l("cnrom_legacy.nes");assert(l.imageValid()&&l.prgRamMem().size()==8192);
    assert(l.cpuWrite(0x6000,0xAA)&&l.cpuWrite(0x6800,0xBB)&&l.cpuRead(0x6000,d)&&d==0xAA);
    fixture("uxrom_512.nes",2,32,0,0);
    Cartridge u("uxrom_512.nes");assert(u.imageValid());
    for(unsigned bank=0;bank<32;++bank){assert(u.cpuWrite(0x8001,uint8_t(bank)));assert(u.cpuRead(0x8000,d)&&d==bank);assert(u.cpuRead(0xC000,d)&&d==31);}
    assert(u.cpuWrite(0x8001,0xFF)&&u.cpuRead(0x8000,d)&&d==31);
    Mapper002 old(16,0,1,0);uint32_t off=0;assert(old.cpuMapWrite(0x8000,off,0x10)&&old.cpuMapRead(0x8000,off)&&off==0);
    fixture("axrom_empty.nes",7,8,0,0);
    Cartridge a("axrom_empty.nes");assert(a.imageValid()&&a.prgRamMem().empty());
    assert(a.mirroring()==Cartridge::Mirror::ONE_SCREEN_LO);
    assert(a.ppuWrite(0x1FFF,0xA6)&&a.ppuRead(0x1FFF,d)&&d==0xA6);
    for(unsigned bank=0;bank<4;++bank){assert(a.cpuWrite(0x8001,uint8_t(bank|0x10)));assert(a.cpuRead(0x8000,d)&&d==2*bank);assert(a.cpuRead(0xC000,d)&&d==2*bank+1);assert(a.mirroring()==Cartridge::Mirror::ONE_SCREEN_HI);}
    assert(a.cpuWrite(0xFFFF,2)&&a.mirroring()==Cartridge::Mirror::ONE_SCREEN_LO);
    fixture("axrom_legacy_chr.nes",7,8,1,0,false);
    Cartridge unknown("axrom_legacy_chr.nes");assert(unknown.imageValid()&&unknown.chrBanks()==1);
    assert(!unknown.ppuWrite(0x1FFF,0xA6)); // Unknown payload must not match PC10 repair.
    std::remove("axrom_empty.nes");std::remove("axrom_legacy_chr.nes");
    std::puts("PASS AxROM one-screen startup and latch, PRG bank selection, CHR RAM, explicit absent SRAM, unknown legacy CHR ROM preserved");
    std::remove("cnrom_empty.nes");std::remove("cnrom_2k.nes");std::remove("cnrom_legacy.nes");std::remove("uxrom_512.nes");
    std::puts("PASS CNROM absent SRAM, 2 KiB mirrors, legacy SRAM and CHR banks; all 32 UxROM PRG banks and fixed last bank");
}
