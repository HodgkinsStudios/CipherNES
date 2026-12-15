#include "ppu2C02.h"
#include "cartridge.h"
#include "vs_ppu.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static std::shared_ptr<Cartridge> image(uint8_t model, bool vs=true, bool nes2=true) {
    std::vector<uint8_t> b(16+32768+8192,0);
    b[0]='N'; b[1]='E'; b[2]='S'; b[3]=26; b[4]=2; b[5]=1; b[6]=0x30;
    b[7]=0x60 | (vs?1:0) | (nes2?8:0); b[13]=model;
    const std::string name="rgb-"+std::to_string(model)+".nes";
    { std::ofstream f(name,std::ios::binary); f.write(reinterpret_cast<const char*>(b.data()), b.size()); }
    auto c=std::make_shared<Cartridge>(name); assert(c->imageValid()); return c;
}
int main(){
    const uint8_t models[]={0,2,3,4,5,8,9,10,11};
    const uint32_t first[]={0xff6d6d6d,0xffffb6b6,0xff000000,0xffb600ff,0xff916d00,0xff6d6d6d,0xff6d6d6d,0xff6d6d6d,0xff6d6d6d};
    for(unsigned j=0;j<9;++j){
        auto c=image(models[j]); assert(c->vsPpuModel()==models[j]);
        PPU2C02 p; p.connectCartridge(c); p.reset();p.ppuWrite(0x3f00,0);
        while(p.currentCycle()<4)p.clock();p.clock();assert(p.getFrame()[0]==first[j]);
        const uint16_t mask=vs_ppu::swapped(models[j])?0x2000:0x2001;
        p.cpuWrite(mask,0x20);for(int i=0;i<4;++i)p.clock();assert(p.getFrame()[4]==(first[j]|0x00ff0000));
        p.ppuWrite(0x3f00,0x21);p.cpuWrite(mask,1);for(int i=0;i<4;++i)p.clock();assert(p.getFrame()[8]==vs_ppu::color(models[j],0x20,0));
        p.cpuWrite(mask,0);p.clock();assert(p.getFrame()[9]==vs_ppu::color(models[j],0x21,0));
        if(vs_ppu::statusMask(models[j])) { p.cpuWrite(0x2003,0); assert((p.cpuRead(0x2002)&vs_ppu::statusMask(models[j]))==vs_ppu::statusValue(models[j])); }
        std::vector<uint8_t> state;p.saveState(state);p.saveVideoPipeline(state);PPU2C02 q;q.connectCartridge(c);q.reset();const uint8_t* ptr=state.data();assert(q.loadState(ptr,ptr+state.size()));assert(q.loadVideoPipeline(ptr,state.data()+state.size(),true));p.clock();q.clock();assert(p.getFrame()[10]==q.getFrame()[10]);
    }
    auto rgb=image(5); PPU2C02 p;p.connectCartridge(rgb);p.reset();p.cpuWrite(0x2001,0x18);
    for(int f=0;f<3;++f){unsigned dots=0;p.frame_complete=false;while(!p.frame_complete){p.clock();++dots;}assert(dots==341*262);}
    assert(image(1)->vsPpuModel()==vs_ppu::Unknown);assert(image(5,false)->vsPpuModel()==vs_ppu::Unknown);assert(image(5,true,false)->vsPpuModel()==vs_ppu::Unknown);
    assert(vs_ppu::legacyModel(49168,0xd1572992)==5);assert(vs_ppu::legacyModel(49168,0xeb1edf13)==8);assert(vs_ppu::legacyModel(49169,0xd1572992)==vs_ppu::Unknown);
    constexpr const char* skater="e89d2a745beab1979e89ff0e47b38530c17cb4810efd6858850661d2280ddcc2";
    constexpr const char* bad2="b020f7f8c31d8292bb9b5279f53ccbe8b0f4a80709128326b3f91f62f74387cb";
    assert(vs_ppu::legacyDerivativeDigest(49168,skater)==5 && vs_ppu::legacyDerivativeDigest(40976,bad2)==5);
    assert(vs_ppu::legacyDerivativeDigest(40976,skater)==vs_ppu::Unknown);
    assert(vs_ppu::legacyDerivativeDigest(49168,bad2)==vs_ppu::Unknown);
    assert(vs_ppu::legacyDerivativeDigest(49168,"e89d2a745beab1979e89ff0e47b38530c17cb4810efd6858850661d2280ddcc3")==vs_ppu::Unknown);
    assert(ciphernes_image::sha256(nullptr,0)=="e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    const uint8_t abc[]={'a','b','c'};
    assert(ciphernes_image::sha256(abc,3)=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    for (unsigned n:{40976u,49168u}) {
        std::vector<uint8_t> fixture(n,0); const uint8_t hdr[]={0x4e,0x45,0x53,0x1a,2,uint8_t(n==49168u?2:1),0x31,0x61};
        for(unsigned i=0;i<8;++i)fixture[i]=hdr[i];
        assert(vs_ppu::legacyDerivativeModel(fixture.data(),n)==vs_ppu::Unknown);
        fixture[7]=0x60; assert(vs_ppu::legacyDerivativeModel(fixture.data(),n)==vs_ppu::Unknown);
    }
    assert(vs_ppu::legacyDerivativeModel(nullptr,49168)==vs_ppu::Unknown);
    constexpr const char* missingVs="ded9969c877df04c86937a16ac2e959cd3d72bfec05b94f33463442377be6b5a";
    assert(vs_ppu::legacyMissingVsDigest(49232,missingVs)==5);
    constexpr const char* blink="4f873bc6a4f398b29807031a399bb9b43e8562d3b1259180c204fc732987a5a3";
    constexpr const char* blinkOver="d4afc81627d5046cccf0b69c518cd0d6097b25990be6d7291574380795635067";
    assert(vs_ppu::legacyMissingVsDigest(49168,blink)==5);
    assert(vs_ppu::legacyMissingVsDigest(49232,blinkOver)==5);
    assert(vs_ppu::legacyMissingVsDigest(49232,blink)==vs_ppu::Unknown);
    assert(vs_ppu::legacyMissingVsDigest(49168,blinkOver)==vs_ppu::Unknown);
    assert(vs_ppu::legacyMissingVsDigest(49168,missingVs)==vs_ppu::Unknown);
    assert(vs_ppu::legacyMissingVsDigest(49232,"ded9969c877df04c86937a16ac2e959cd3d72bfec05b94f33463442377be6b5b")==vs_ppu::Unknown);
    std::vector<uint8_t> missingFixture(49232,0);
    const uint8_t missingHeader[]={0x4e,0x45,0x53,0x1a,2,2,0x31,0x60};
    for(unsigned i=0;i<8;++i)missingFixture[i]=missingHeader[i];
    assert(vs_ppu::legacyMissingVsModel(missingFixture.data(),missingFixture.size())==vs_ppu::Unknown);
    missingFixture[7]=0x61;
    assert(vs_ppu::legacyMissingVsModel(missingFixture.data(),missingFixture.size())==vs_ppu::Unknown);
    assert(vs_ppu::legacyMissingVsModel(nullptr,49232)==vs_ppu::Unknown);
    puts("PASS exact VS derivative digest matches, negative identity and header checks, shared SHA-256 known vectors");
    puts("PASS all documented VS RGB palette models, emphasis, grayscale, register swap, signatures, fixed frame length, save state and metadata isolation");
}
