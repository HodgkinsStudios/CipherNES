#include "cartridge.h"
#include "Mappers/MapperUnrom512.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

// Synthetic image with independent bank sentinels, no copyrighted ROM content.
static std::shared_ptr<Cartridge> make(const char* name,uint8_t p,uint8_t sub,uint8_t flags,uint8_t shift,uint8_t wram=0) {
    std::vector<uint8_t> image(16+16384u*p,0xff);
    std::fill_n(image.begin(),16,0);
    image[0]='N';image[1]='E';image[2]='S';image[3]=0x1a;
    image[4]=p;image[6]=0xe0|flags;image[7]=0x18;image[8]=sub<<4;image[10]=wram;image[11]=shift;
    for(unsigned n=0;n<p;n++) image[16+16384u*n]=n;
    {std::ofstream f(name,std::ios::binary);f.write((const char*)image.data(),image.size());}
    return std::make_shared<Cartridge>(name);
}
static void unlock(Cartridge& c) {
    assert(c.cpuWrite(0xc000,1));assert(c.cpuWrite(0x9555,0xaa));
    assert(c.cpuWrite(0xc000,0));assert(c.cpuWrite(0xaaaa,0x55));
}
static void command(Cartridge& c,uint8_t d) {
    unlock(c);assert(c.cpuWrite(0xc000,1));assert(c.cpuWrite(0x9555,d));
}
int main() {
    uint8_t d=0,poll0=0,poll1=0;
    auto ordinary=make("conflict.nes",16,0,0,8);
    assert(ordinary->imageValid()&&ordinary->prgRamMem().empty());
    for(unsigned n=0;n<16;++n){
        assert(ordinary->cpuWrite(0x8001,n));assert(ordinary->cpuRead(0x8000,d)&&d==n);
        assert(ordinary->cpuRead(0xc000,d)&&d==15);
    }
    assert(ordinary->cpuWrite(0x8000,0x73));assert(ordinary->cpuRead(0x8000,d)&&d==3); // 0x73 & 0x0f
    assert(ordinary->cpuWrite(0xc001,0x33)&&ordinary->ppuWrite(0x1234,77));
    assert(ordinary->cpuWrite(0xc001,0x03)&&ordinary->ppuRead(0x1234,d)&&d==0);
    assert(ordinary->cpuWrite(0xc001,0x33)&&ordinary->ppuRead(0x1234,d)&&d==77);
    ordinary->resetMapper(false);assert(ordinary->cpuRead(0x8000,d)&&d==3);
    auto single=make("single.nes",8,0,8,9);
    assert(single->imageValid()&&single->mirroring()==Cartridge::Mirror::ONE_SCREEN_LO);
    assert(single->cpuWrite(0xc001,0x80)&&single->mirroring()==Cartridge::Mirror::ONE_SCREEN_HI);
    auto four=make("four.nes",32,0,9,9);
    assert(four->imageValid()&&four->mirroring()==Cartridge::Mirror::FOUR_SCREEN);
    for(unsigned n=0;n<4;++n)assert(four->ppuWrite(0x2000+n*1024,17+n));
    assert(four->cpuWrite(0xc001,0x60));
    for(unsigned n=0;n<4;++n)assert(four->ppuRead(0x2000+n*1024,d)&&d==17+n);
    assert(four->ppuRead(0,d)&&d==17&&four->ppuRead(0x400,d)&&d==18);
    // UNROM-512 cartridge VRAM exposes independent scratch RAM above
    // $3000, not CIRAM's conventional $2000-$2FFF mirror.
    assert(four->ppuWrite(0x3000,0xcd)&&four->ppuRead(0x3000,d)&&d==0xcd);
    assert(four->ppuRead(0x2000,d)&&d==17&&four->ppuRead(0x1000,d)&&d==0xcd);
    // Flash commands addressed to the physical flash bus, not CPU address alone.
    auto flash=make("flash.nes",32,0,2,9);assert(flash->imageValid());
    assert(!flash->cpuRead(0x6000,d)&&!flash->cpuWrite(0x6000,0x11));
    command(*flash,0x90);assert(flash->cpuWrite(0xc000,0));
    assert(flash->cpuRead(0x8000,d)&&d==0xbf&&flash->cpuRead(0x8001,d)&&d==0xb7);
    assert(flash->cpuWrite(0x8000,0xf0));
    command(*flash,0xa0);assert(flash->cpuWrite(0xc000,2));
    assert(flash->cpuWrite(0x8123,0x3c));
    assert(flash->cpuRead(0x8123,poll0,true)&&flash->cpuRead(0x8123,poll1,true)&&poll0==poll1);
    assert(flash->cpuRead(0x8123,poll0)&&flash->cpuRead(0x8123,poll1)&&(poll0^poll1)==0x40);
    assert(poll0&0x80);
    std::vector<uint8_t> state;flash->saveState(state);
    for(unsigned i=0;i<25;++i)flash->cpuClock();
    assert(flash->cpuRead(0x8123,d)&&d==0x3c);
    const uint8_t* in=state.data();assert(flash->loadState(in,in+state.size(),23)&&in==state.data()+state.size());
    for(unsigned i=0;i<25;++i)flash->cpuClock();assert(flash->cpuRead(0x8123,d)&&d==0x3c);
    command(*flash,0xa0);assert(flash->cpuWrite(0xc000,2));assert(flash->cpuWrite(0x8123,0xa5));
    for(unsigned i=0;i<25;++i)flash->cpuClock();assert(flash->cpuRead(0x8123,d)&&d==0x24);
    command(*flash,0x80);unlock(*flash);assert(flash->cpuWrite(0xc000,2));assert(flash->cpuWrite(0x8123,0x30));
    for(unsigned i=0;i<32216;++i)flash->cpuClock();assert(flash->cpuRead(0x8123,d)&&d==0xff);
    assert(flash->cpuRead(0x8000,d)&&d==0xff);assert(flash->cpuWrite(0xc000,3)&&flash->cpuRead(0x8000,d)&&d==3);
    command(*flash,0x80);command(*flash,0x10);
    for(unsigned i=0;i<125284;++i)flash->cpuClock();
    for(unsigned n=0;n<32;++n){assert(flash->cpuWrite(0xc000,n));assert(flash->cpuRead(0x8000,d)&&d==0xff);}
    flash->flushSave();
    auto reopen=std::make_shared<Cartridge>("flash.nes");assert(reopen->imageValid()&&reopen->cpuRead(0x8000,d)&&d==0xff);
    std::ifstream file("flash.nes",std::ios::binary);file.seekg(16);assert(file.get()==0); // source ROM never programmed.
    assert(!make("badprg.nes",12,0,0,7)->imageValid());
    assert(!make("badfour.nes",8,0,9,7)->imageValid());
    assert(!make("badram.nes",8,0,0,7,7)->imageValid());
    assert(!make("badsub.nes",8,5,0,7)->imageValid());
}
