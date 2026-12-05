#include "ppu2C02.h"
#include "bus.h"
#include <cassert>
#include <cstdio>

// 2A03 DMA PUT cycles target $2004, not a separate OAM RAM write port.
// Verify blocked visible/pre-render writes, accessible blanking writes,
// address wrapping, attribute masking and PPU IO bus refresh.
static void waitAt(PPU2C02& p, int sl, int dot) {
    for (int i=0;i<180000;++i) {
        if (p.currentScanline()==sl && p.currentCycle()==dot) return;
        p.clock();
    }
    assert(false && "PPU position not reached");
}
static void waitBusAt(Bus& b,int sl,int dot) {
    for (int i=0;i<180000;++i) {
        if(b.ppu.currentScanline()==sl && b.ppu.currentCycle()==dot) return;
        b.clock();
    }
    assert(false && "Bus PPU position not reached");
}
static void dmaTransfer(Bus& b) {
    b.cpuWrite(0x4014,2);
    for(int i=0;i<1600 && b.dmaTransfer;++i) b.clock();
    assert(!b.dmaTransfer && b.dmaAddr==0);
}
static void checkFullTransfers() {
    Bus b; b.reset(true);
    for(unsigned i=0;i<256;++i)b.ram[0x200+i]=0x00;
    b.ram[0x2FF]=0x67;
    b.ppu.oam.fill(0xFF);
    b.ppu.cpuWrite(3,0x00); dmaTransfer(b);
    for(unsigned i=0;i<255;++i)assert(b.ppu.oam[i]==0);
    assert(b.ppu.oam[255]==0x67 && b.ppu.cpuRead(0)==0x67);
    // Full DMA wholly within rendering: OAM must not change at all.
    b.ppu.oam.fill(0xFF); b.ppu.cpuWrite(1,0x18);
    waitBusAt(b,20,100); const auto active=b.ppu.oam;
    dmaTransfer(b); assert(b.ppu.oam==active);
    // A transfer straddling the last visible line must discard the PUTs
    // during rendering, but permit the remaining bytes during blanking.
    waitBusAt(b,239,100); b.ppu.oam.fill(0xFF);
    dmaTransfer(b); unsigned written=0,untouched=0;
    for(auto byte:b.ppu.oam) { if(byte==0xFF)++untouched; else ++written; }
    assert(written>0 && untouched>0 && written+untouched==256);
    std::printf("PASS $4014 full transfers (crossing blanking: %u written, %u untouched)\n",written,untouched);
}
static void checkAddressBits(bool pal) {
    PPU2C02 p; p.setPalTiming(pal); p.reset();
    p.oam.fill(0xA5); p.cpuWrite(1,0x18); waitAt(p,10,100);
    const auto before=p.oam;
    for(unsigned a=0;a<256;++a) {
        p.cpuWrite(3,uint8_t(a));p.cpuWrite(4,0xFF);
        assert(p.cpuRead(3,true)==uint8_t((a+4)&0xFC) && p.oam==before);
        p.cpuWrite(3,uint8_t(a));p.dmaWriteOam(0xFF);
        assert(p.cpuRead(3,true)==uint8_t((a+4)&0xFC) && p.oam==before);
    }
    if(pal) {waitAt(p,265,100);p.cpuWrite(3,0xFF);p.cpuWrite(4,0x55);assert(p.cpuRead(3,true)==0);}
    // Physical attribute RAM has only five implemented bits for CPU and DMA.
    waitAt(p,240,10);p.cpuWrite(3,2);p.cpuWrite(4,0xFF);assert(p.oam[2]==0xE3);
    p.cpuWrite(3,6);p.dmaWriteOam(0xFF);assert(p.oam[6]==0xE3);
    std::printf("PASS %s all 256 blocked addresses (CPU and DMA) and physical attribute bits\n",pal?"PAL":"NTSC");
}
int main() {
    PPU2C02 p; p.reset(); p.oam.fill(0xA5);
    p.cpuWrite(3,0xFE);
    p.dmaWriteOam(0xFF);
    assert(p.oam[0xFE]==0xE3);
    assert(p.cpuRead(3,true)==0xFF);
    p.dmaWriteOam(0x64);
    assert(p.oam[0xFF]==0x64 && p.cpuRead(3,true)==0);
    assert(p.cpuRead(0)==0x64); // write-only register exposes PPU open bus
    p.cpuWrite(1,0x08); waitAt(p,10,100);
    p.cpuWrite(3,0x15); const auto before=p.oam;
    p.dmaWriteOam(0x59);
    assert(p.oam==before && p.cpuRead(3,true)==0x18);
    assert(p.cpuRead(0)==0x59);
    // DMA and CPU stores obey the same blocked address increment.
    p.cpuWrite(3,0x15); p.cpuWrite(4,0x59);
    assert(p.oam==before && p.cpuRead(3,true)==0x18);
    // Vblank/post-render line: rendering bits may remain set, but OAM is writable.
    waitAt(p,240,10); p.cpuWrite(3,0x24); p.dmaWriteOam(0x12);
    assert(p.oam[0x24]==0x12 && p.cpuRead(3,true)==0x25);
    waitAt(p,241,10); p.cpuWrite(3,0x25); p.dmaWriteOam(0x34);
    assert(p.oam[0x25]==0x34 && p.cpuRead(3,true)==0x26);
    waitAt(p,261,100); p.cpuWrite(3,0x15); const auto prerender=p.oam;
    p.dmaWriteOam(0x99);
    assert(p.oam==prerender && p.cpuRead(3,true)==0x18);
    p.cpuWrite(1,0); for(int i=0;i<8;++i)p.clock();
    p.cpuWrite(3,0x15); p.dmaWriteOam(0x77);
    assert(p.oam[0x15]==0x77 && p.cpuRead(3,true)==0x16);
    checkFullTransfers();
    checkAddressBits(false); checkAddressBits(true);
    std::puts("PASS DMA OAM port access, rendering restriction, address wrap, attribute and open bus");
}
