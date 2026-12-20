#include "ppu2C02.h"
#include "cartridge.h"
#include <cassert>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
#include <filesystem>
#include <chrono>

// ROM-free: original synthetic sprite pattern data. The RP2C02 uses OAM2,
// sprite row, and PPUCTRL for these addresses, not current scroll v.
static unsigned checks = 0;
static void waitAt(PPU2C02& p, int line, int dot) {
    for (unsigned n=0;n<110000;n++) { if (p.currentScanline()==line && p.currentCycle()==dot) return; p.clock(); }
    assert(false);
}
static std::vector<unsigned char> fixture() {
    std::vector<unsigned char> b(16+16384+8192);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=1;b[5]=1;
    for(unsigned a=0;a<8192;a++) b[16+16384+a]=(a&8)?0x55:0xaa;
    return b;
}
static uint16_t vreg(PPU2C02& p) {
    std::vector<uint8_t> s;p.saveState(s);return uint16_t(s[6]|(s[7]<<8));
}
static void checkSlot(const std::shared_ptr<Cartridge>& c,bool big,int slot,int plane) {
    PPU2C02 p;p.reset();p.connectCartridge(c);p.setCompositeCapture(true);
    p.oam.fill(0xfe);
    for(int i=0;i<8;i++) {p.oam[4*i]=8;p.oam[4*i+1]=uint8_t(0x41+17*i);p.oam[4*i+2]=0;p.oam[4*i+3]=uint8_t(24*i+16);}
    p.ppuWrite(0x3f00,15);p.ppuWrite(0x3f11,1);p.ppuWrite(0x3f12,0x16);
    waitAt(p,0,5);p.cpuWrite(0,big?0x20:0x08);
    waitAt(p,0,30);p.cpuWrite(1,0x14); // sprites, including left edge
    waitAt(p,10,230);p.cpuWrite(6,0x2a);
    int readDot=262+slot*8+plane*2;
    waitAt(p,10,readDot-2);p.cpuWrite(6,0x51);
    waitAt(p,10,readDot+1);assert(vreg(p)==0x2a51);
    waitAt(p,12,0);
    auto& pix=p.getCompositeCodes();
    for (int i=0;i<8;i++) for(int dx=0;dx<8;dx++) {
        const unsigned want=(dx&1)?0x16:1;
        unsigned got=pix[11*256+24*i+16+dx]&63;
        if(got!=want) {std::fprintf(stderr,"size %d slot %d plane %d sprite %d x+%d: %u != %u\n",big?16:8,slot,plane,i,dx,got,want);std::abort();}
        ++checks;
    }
}
int main(){
    auto tmp=std::filesystem::temp_directory_path()/("ciphernes-ppu-pattern-fixture-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".nes");
    auto bytes=fixture();{std::ofstream f(tmp,std::ios::binary); f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());assert(f.good());}
    auto c=std::make_shared<Cartridge>(tmp.string());std::filesystem::remove(tmp);assert(c->imageValid());
    for(bool big:{false,true})for(int slot=0;slot<8;slot++)for(int plane=0;plane<2;plane++)checkSlot(c,big,slot,plane);
    // Forced blank must still transfer v and direct $2007 to the reloaded address.
    PPU2C02 p;p.reset();p.connectCartridge(c);waitAt(p,10,230);p.cpuWrite(6,0x21);waitAt(p,10,302);p.cpuWrite(6,0x51);
    waitAt(p,10,307);assert(vreg(p)==0x2151);p.cpuWrite(7,0xa5);waitAt(p,10,320);assert(p.ppuRead(0x2151)==0xa5);
    std::printf("PASS %u sprite-pixel checks, 8x8 / 8x16, all slots and both planes, plus forced-blank $2006/$2007 control\n", checks);
}
