#include "cartridge.h"
#include "Mappers/MapperDxROM.h"
#include <cassert>
#include <fstream>
#include <vector>

static std::shared_ptr<Cartridge> create(const char* path,uint8_t p,uint8_t c,uint8_t sub,uint8_t misc=0,uint8_t console=0,uint8_t wram=0) {
    std::vector<uint8_t> image(16+16384u*p+8192u*c);
    image[0]='N';image[1]='E';image[2]='S';image[3]=0x1a;
    image[4]=p;image[5]=c;image[6]=0xe0|misc;image[7]=0xc8|console;
    image[8]=sub<<4;image[10]=wram;
    for(unsigned n=0;n<p*2u;n++) image[16+8192u*n]=n;
    for(unsigned n=0;n<c*8u;n++) image[16+16384u*p+1024u*n]=n;
    {std::ofstream f(path,std::ios::binary);f.write((const char*)image.data(),image.size());}
    return std::make_shared<Cartridge>(path);
}
int main(){
    uint8_t d=0;
    auto cart=create("dx.nes",8,8,0);
    assert(cart->imageValid()&&!cart->isVsUniSystem()&&!cart->canAssertIrq()&&cart->prgRamMem().empty());
    assert(!cart->cpuRead(0x6000,d)&&!cart->cpuWrite(0x6000,9));
    assert(cart->cpuRead(0xe000,d)&&d==15);
    for(unsigned sel=0;sel<8;++sel)for(unsigned value=0;value<256;++value){
        assert(cart->cpuWrite(0x9ffe,sel|0xf8)&&cart->cpuWrite(0x9fff,value));
        if(sel<2) {
            assert(cart->ppuRead(sel*0x800,d)&&d==(value&62));
            assert(cart->ppuRead(sel*0x800+0x400,d)&&d==((value&62)|1));
        } else if(sel<6)assert(cart->ppuRead(0x1000+(sel-2)*0x400,d)&&d==(value&63));
        else assert(cart->cpuRead(0x8000+(sel-6)*0x2000,d)&&d==(value&15));
        assert(cart->cpuRead(0xc000,d)&&d==14&&cart->cpuRead(0xe000,d)&&d==15);
    }
    assert(!cart->cpuWrite(0xa000,0)&&!cart->cpuWrite(0xc000,0)&&!cart->cpuWrite(0xe001,0));
    assert(!cart->ppuWrite(0,0x55));
    std::vector<uint8_t> saved;cart->saveState(saved);
    cart->resetMapper(false);assert(cart->cpuRead(0x8000,d)&&d==15);
    cart->resetMapper(true);assert(cart->cpuRead(0x8000,d)&&d==0);
    const uint8_t* in=saved.data();assert(cart->loadState(in,in+saved.size(),23)&&in==saved.data()+saved.size());
    assert(cart->cpuRead(0x8000,d)&&d==15);
    auto fixed=create("fixed.nes",2,4,1,1);
    assert(fixed->imageValid());assert(fixed->cpuWrite(0x8000,6)&&fixed->cpuWrite(0x8001,3));
    for(unsigned i=0;i<4;++i)assert(fixed->cpuRead(0x8000+i*0x2000,d)&&d==i);
    assert(!create("wrong.nes",4,4,1)->imageValid());
    assert(!create("wram.nes",2,4,0,0,0,5)->imageValid());
    assert(!create("chr-ram.nes",2,0,0)->imageValid());
    assert(!create("large.nes",16,8,0)->imageValid());
    assert(!create("unknown.nes",2,8,2)->imageValid());
    assert(!create("arcade.nes",2,4,0,0,1)->imageValid());
}
