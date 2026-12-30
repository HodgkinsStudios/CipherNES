#include "ppu2C02.h"
#include "cartridge.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <memory>
#include <vector>

static std::shared_ptr<Cartridge> cart(unsigned mapper) {
    std::vector<uint8_t> image(16+32768+8192);
    image[0]='N';image[1]='E';image[2]='S';image[3]=26;
    image[4]=2;image[5]=1;image[6]=uint8_t((mapper&15)<<4);image[7]=uint8_t(mapper&0xf0);
    auto chr=image.data()+16+32768;
    for(unsigned bank=0;bank<8;++bank){
        auto b=chr+bank*1024;
        for(unsigned row=0;row<8;++row){
            b[1*16+row]=0xff; // opaque low-plane tile
            b[3*16+row]=0xff; // opaque background tile
        }
        b[4*16]=0x80; b[4*16+7]=0x01; // asymmetric vertical and horizontal flip
        b[6*16]=0x80; b[7*16+8+7]=0x01; // 8x16 bottommost row, high plane
    }
    auto c=std::make_shared<Cartridge>(image,"sprite-fixture.nes",Cartridge::MetadataMode::Strict);
    assert(c->imageValid());
    return c;
}
static std::vector<uint8_t> palette(){
    std::vector<uint8_t> p(192);
    for(unsigned i=0;i<64;++i){p[i*3]=i;p[i*3+1]=0xa0;p[i*3+2]=0x90;}
    return p;
}
static uint32_t rgb(unsigned i){return 0xff000000u|(i<<16)|0xa090u;}
static void sprite(PPU2C02& p,unsigned i,unsigned y,unsigned tile,unsigned attr,unsigned x){
    p.oam[i*4]=y;p.oam[i*4+1]=tile;p.oam[i*4+2]=attr;p.oam[i*4+3]=x;
}
static void configure(PPU2C02& p,const std::shared_ptr<Cartridge>& c,bool bg,bool big,bool left){
    p.connectCartridge(c);p.reset();p.oam.fill(0xfe);
    p.ppuWrite(0x3f00,0x0f);p.ppuWrite(0x3f01,0x12);
    p.ppuWrite(0x3f11,0x21);p.ppuWrite(0x3f15,0x26);p.ppuWrite(0x3f19,0x2a);p.ppuWrite(0x3f1a,0x2b);
    if(bg)for(unsigned a=0x2000;a<0x23c0;++a)p.ppuWrite(uint16_t(a),3);
    while(p.currentCycle()<30)p.clock();
    p.cpuWrite(0x2000,big?0x20:0);
    p.cpuWrite(0x2001,uint8_t(0x10|(left?4:0)|(bg?0x0a:0)));
}
static void finish(PPU2C02& p) {p.frame_complete=false;while(!p.frame_complete)p.clock();}
static void parity(PPU2C02& a,PPU2C02& b,const std::shared_ptr<Cartridge>& ac,const std::shared_ptr<Cartridge>& bc){
    assert(a.getFrame()==b.getFrame());
    std::vector<uint8_t> x,y;a.saveState(x);b.saveState(y);a.saveVideoPipeline(x);b.saveVideoPipeline(y);
    assert(x==y);
    x.clear();y.clear();ac->saveState(x);bc->saveState(y);assert(x==y);
}
static void crowded(unsigned mapper,bool bg,bool left,bool custom){
    auto ac=cart(mapper),bc=cart(mapper);PPU2C02 a,b;
    for(auto* p:{&a,&b}){
        configure(*p,p==&a?ac:bc,bg,false,left);
        for(unsigned i=0;i<8;++i)sprite(*p,i,8,i==1?2:1,0,20+14*i);
        sprite(*p,8,8,1,1,160);
        sprite(*p,9,8,1,2,160); // earlier extra wins
        sprite(*p,10,8,1,1,20); // hardware opaque pixel wins
        sprite(*p,11,8,1,1,34); // hardware transparent slot admits extra
        sprite(*p,12,8,1,0x21,180); // behind background
        sprite(*p,13,8,1,2,180); // blocked by earlier extra, even if behind BG
        sprite(*p,14,8,4,2,200); // no flip: column 0
        sprite(*p,15,8,4,0x42,208); // horizontal flip: column 7
        sprite(*p,16,8,4,0x82,216); // vertical flip: column 7
        sprite(*p,17,8,4,0xc2,224); // both flips: column 0
        sprite(*p,18,8,1,1,0); // left clip
        sprite(*p,19,8,1,1,255); // rightmost pixel
        // Another native sprite with behind-BG priority remains top of the
        // OAM ordering even when invisible.
        sprite(*p,2,8,1,0x20,48);
        sprite(*p,20,8,1,1,48);
        if(custom){auto v=palette();assert(p->setCustomPalette(v.data(),v.size()));}
    }
    assert(b.spriteLimitRemovalSupported());b.setSpriteLimitRemoval(true);
    finish(a);finish(b);finish(a);finish(b);parity(a,b,ac,bc);
    const auto* raw=a.getPresentationFrame();const auto* out=b.getPresentationFrame();
    const unsigned y=9*256;
    assert(out[y+160]!=raw[y+160]);assert(out[y+160]==out[y+34]);
    assert(out[y+20]==raw[y+20]);assert(out[y+48]==raw[y+48]);
    assert((out[y+180]==raw[y+180])==bg);
    assert(out[y+200]!=raw[y+200] && out[y+201]==raw[y+201]);
    assert(out[y+208]==raw[y+208] && out[y+215]!=raw[y+215]);
    assert(out[y+216]==raw[y+216] && out[y+223]!=raw[y+223]);
    assert(out[y+224]!=raw[y+224] && out[y+231]==raw[y+231]);
    assert((out[y]==raw[y])==!left);
    assert(out[y+255]!=raw[y+255]);
    if(custom){assert(out[y+160]==rgb(0x26));assert(out[y+200]==rgb(0x2a));}
    b.setSpriteLimitRemoval(false);
    if(!custom)assert(b.getPresentationFrame()==b.getFrame().data());
}
static void all64AndSize(){
    auto ac=cart(0),bc=cart(0);PPU2C02 a,b;
    for(auto* p:{&a,&b}){
        configure(*p,p==&a?ac:bc,false,true,true);
        for(unsigned i=0;i<63;++i)sprite(*p,i,30,0,0,20);
        sprite(*p,63,30,6,0xc2,200); // bottommost high-plane pixel, both flips
        auto v=palette();assert(p->setCustomPalette(v.data(),v.size()));
    }
    b.setSpriteLimitRemoval(true);finish(a);finish(b);finish(a);finish(b);parity(a,b,ac,bc);
    assert(b.getPresentationFrame()[31*256+200]==rgb(0x2b));
    assert(a.getPresentationFrame()[31*256+200]!=rgb(0x2b));
    assert(b.getPresentationFrame()[31*256+201]==a.getPresentationFrame()[31*256+201]);
    std::vector<uint8_t> state;a.saveState(state);
    const auto* q=state.data();assert(b.loadState(q,state.data()+state.size()));
    assert(b.getPresentationFrame()==b.getFrame().data());
}
int main(){
    for(unsigned mapper:{0u,4u})for(bool bg:{false,true})for(bool left:{false,true})
        for(bool custom:{false,true})crowded(mapper,bg,left,custom);
    all64AndSize();
    auto exotic=cart(9);PPU2C02 p;p.connectCartridge(exotic);p.reset();p.setSpriteLimitRemoval(true);
    assert(!p.spriteLimitRemovalSupported());finish(p);assert(p.getPresentationFrame()==p.getFrame().data());
    std::puts("PASS sprite enhancement: 16 NROM/MMC3 crowded-scene matrices, 64th 8x16 sprite, priority, transparency, masks, H/V flips, native RGB and serialized PPU/mapper parity, unsupported MMC2 fallback");
}
