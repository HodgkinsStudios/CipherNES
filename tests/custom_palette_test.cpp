#include "ppu2C02.h"
#include "custom_palette.h"
#include <cassert>
#include <cstdio>
#include <vector>
static void finish(PPU2C02& p) { p.frame_complete=false; while(!p.frame_complete)p.clock(); }
int main() {
    using namespace ciphernes_palette;
    Table table{};
    std::vector<uint8_t> base(BaseBytes,0);
    for(unsigned i=0;i<64;++i){base[i*3]=i;base[i*3+1]=128;base[i*3+2]=240;}
    assert(!decode(nullptr,BaseBytes,table));
    assert(!decode(base.data(),BaseBytes-1,table));
    assert(decode(base.data(),base.size(),table));
    assert(color(table,0x21,0,false)==0xff2180f0);
    assert(color(table,0x21,1,false)==0xff2080f0);
    assert(color(table,0x21,0x20,false)==0xff2160b4);
    assert(color(table,0x21,0x20,true)==0xff1980b4);
    std::vector<uint8_t> full(FullBytes);
    for(unsigned e=0;e<8;++e)for(unsigned i=0;i<64;++i){full[(e*64+i)*3]=e;full[(e*64+i)*3+1]=i;full[(e*64+i)*3+2]=55;}
    assert(decode(full.data(),full.size(),table));
    assert(color(table,0x21,0xe0,false)==0xff072137);
    assert(color(table,0x21,0x21,true)==0xff022037);
    PPU2C02 canonical, custom;
    canonical.reset();custom.reset();
    canonical.ppuWrite(0x3f00,0x21);custom.ppuWrite(0x3f00,0x21);
    assert(custom.setCustomPalette(base.data(),base.size()));
    finish(canonical);finish(custom);
    assert(canonical.getFrame()==custom.getFrame());
    assert(custom.getPresentationFrame()[256*100+100]==0xff2180f0);
    std::vector<uint8_t> a,b; canonical.saveState(a);custom.saveState(b);
    assert(a==b);
    assert(!custom.setCustomPalette(base.data(),17));
    assert(custom.getPresentationFrame()[256*100+100]==0xff2180f0);
    assert(custom.setCustomPalette(nullptr,0));
    assert(custom.getPresentationFrame()==custom.getFrame().data());
    assert(custom.setCustomPalette(full.data(),full.size()));
    assert(custom.getPresentationFrame()==custom.getFrame().data());
    finish(custom);assert(custom.getPresentationFrame()[256*100+100]==0xff002137);
    const uint8_t* pos=b.data();
    assert(custom.loadState(pos,b.data()+b.size()));
    assert(custom.getPresentationFrame()==custom.getFrame().data());
    PPU2C02 pal;pal.setPalTiming(true);pal.reset();pal.ppuWrite(0x3f00,0x21);
    assert(pal.setCustomPalette(base.data(),base.size()));finish(pal);
    assert(pal.getPresentationFrame()[0]==0xff000000);
    assert(pal.getPresentationFrame()[256*100+100]==0xff2180f0);
    std::puts("PASS custom palette bounds, emphasis banks, grayscale, PAL border, raw/state parity, disable/restore");
}
