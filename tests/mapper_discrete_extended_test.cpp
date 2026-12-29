#include "Mappers/MapperNewDiscrete.h"
#include "cartridge.h"
#include <cassert>
#include <fstream>
#include <vector>
#include <array>

static void wr(Mapper& m,uint16_t a,uint8_t d=0){uint32_t x;assert(m.cpuMapWrite(a,x,d));}
static uint32_t read(Mapper& m,uint16_t a){uint32_t x=~0u;assert(m.cpuMapRead(a,x));return x;}
static uint32_t chr(Mapper& m,uint16_t a){uint32_t x=~0u;assert(m.ppuMapRead(a,x));return x;}
static std::shared_ptr<Cartridge> make(const char* name,unsigned id,unsigned p,unsigned c,unsigned flags=0){
    std::vector<uint8_t> b(16u+p*16384u+c*8192u,0xff);std::fill_n(b.begin(),16,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=p;b[5]=c;b[6]=uint8_t((id&15u)<<4|flags);b[7]=uint8_t((id&0xf0u)|8u);
    if(id==156)b[10]=7;
    for(unsigned n=0;n<p;++n)b[16+n*16384u]=n;
    for(unsigned n=0;n<c;++n)b[16+p*16384u+n*8192u]=n;
    {std::ofstream f(name,std::ios::binary);f.write((const char*)b.data(),b.size());}
    return std::make_shared<Cartridge>(name);
}
int main(){
    uint8_t data=0;
    MapperNewDiscrete m63(192,0,63,0);wr(m63,0x8000+12u);
    assert(read(m63,0x8000)==3*16384u&&read(m63,0xc000)==3*16384u);
    wr(m63,0x8000+15u);assert(read(m63,0x8000)==2*16384u&&read(m63,0xc000)==3*16384u&&m63.mirroringOverride()==0);
    uint32_t x;wr(m63,0x8000+4u*192u);assert(!m63.cpuMapRead(0x8000,x));
    wr(m63,0x8400);assert(!m63.ppuMapWrite(0x1234,x,0xaa));wr(m63,0x8000);assert(m63.ppuMapWrite(0x1234,x,0xaa)&&x==0x1234);
    MapperNewDiscrete a143(2,1,143,0);
    data=0xc0;assert(a143.cpuReadDirect(0x4123,data)&&data==0xdc);
    data=0x80;assert(a143.cpuReadDirect(0x5101,data)&&data==0xbe);
    assert(!a143.cpuReadDirect(0x5000,data));
    auto conflict=make("m148.nes",148,4,8);assert(conflict->imageValid());
    assert(conflict->cpuWrite(0xc001,0xf)&&conflict->cpuRead(0x8000,data)&&data==2);
    assert(conflict->ppuRead(0,data)&&data==7);
    assert(conflict->cpuWrite(0x8000,0xf)); // PRG bank2 byte 02 masks data to 2
    assert(conflict->cpuRead(0x8000,data)&&data==0&&conflict->ppuRead(0,data)&&data==2);
    MapperNamcot3453 n154(8,16);wr(n154,0x8000,6);wr(n154,0x8001,11);
    assert(read(n154,0x8000)==11*8192u&&read(n154,0xe000)==15*8192u);
    wr(n154,0xc000,0x40);assert(n154.mirroringOverride()==4);
    wr(n154,0x8000,2);wr(n154,0x8001,7);assert(chr(n154,0x1000)==71*1024u);
    MapperDaou156 n156(8,64,8192);wr(n156,0xc010,5);
    assert(read(n156,0x8000)==5*16384u&&read(n156,0xc000)==7*16384u);
    wr(n156,0xc009,0x24);wr(n156,0xc00d,1);assert(chr(n156,0x1400)==0x124u*1024u);
    wr(n156,0xc014,1);assert(n156.mirroringOverride()==0);
    wr(n156,0xc014,3);assert(n156.mirroringOverride()==3);
    assert(n156.cpuMapWrite(0x6002,x,0x77)&&x==(Mapper::PRG_RAM_FLAG|2));
    MapperNewDiscrete a213(8,8,213,0);wr(a213,0x8009);assert(read(a213,0x8000)==5*16384u&&read(a213,0xc000)==5*16384u);assert(chr(a213,0)==5*8192u);
    wr(a213,0x8006);assert(read(a213,0x8000)==2*16384u&&read(a213,0xc000)==3*16384u&&a213.mirroringOverride()==0);
    MapperNewDiscrete a214(4,4,214,0);wr(a214,0x800e);assert(read(a214,0x8000)==3*16384u&&read(a214,0xc000)==3*16384u&&chr(a214,0)==2*8192u);
    MapperNewDiscrete a217(8,8,217,0);wr(a217,0x800d);assert(read(a217,0x8000)==6*16384u&&read(a217,0xc000)==7*16384u&&chr(a217,0)==5*8192u);
    // 64 KiB PRG and 32 KiB CHR: board address latch drives fewer connected chip pins.
    assert(MapperNewDiscrete::geometry(4,4,217,0)); MapperNewDiscrete small217(4,4,217,0);
    for(unsigned n=0;n<16;++n){wr(small217,0x8000|n);unsigned pg=(2*((n>>2)&3))&3;assert(read(small217,0x8000)==pg*16384u&&read(small217,0xc000)==(pg|1u)*16384u&&chr(small217,0)==(n&3)*8192u);}
    assert(!MapperNewDiscrete::geometry(4,8,217,0));
    for(unsigned wire=0;wire<4;++wire){
        bool bit0=wire&1,bit3=wire&2;unsigned addrLine=bit3?(bit0?13:12):(bit0?10:11);
        auto c=make("m218.nes",218,1,0,(bit0?1:0)|(bit3?8:0));assert(c->imageValid()&&c->prgRamMem().empty());
        for(unsigned a=0;a<0x3f00;a+=0x400){
            uint8_t v=uint8_t(a>>10);assert(c->ppuWrite(a+17,v));assert(c->ppuRead(a+17,data)&&data==v);
            for(unsigned q=0;q<0x3f00;q+=0x400)if(((a>>addrLine)&1)==((q>>addrLine)&1))
                assert(c->ppuRead(q+17,data)&&data==v);
        }
    }
    MapperNewDiscrete a221(32,0,221,0);wr(a221,0x8122);wr(a221,0xc003);
    assert(read(a221,0x8000)==11*16384u&&read(a221,0xc000)==15*16384u);
    wr(a221,0xc00b);assert(!a221.ppuMapWrite(0,x,8));
    wr(a221,0xc003);assert(a221.ppuMapWrite(0x1234,x,8)&&x==0x1234);
    wr(a221,0x8200);assert(!a221.cpuMapRead(0x8000,x));
    a221.reset(false);assert(read(a221,0x8000)==0);
    auto c=make("m221.nes",221,64,0);assert(c->imageValid());
    assert(c->cpuWrite(0x8022,0)&&c->cpuWrite(0xc003,0)&&c->cpuRead(0x8000,data)&&data==10);
    std::vector<uint8_t> v;c->saveState(v);c->resetMapper(false);
    auto p=v.data();const uint8_t* pc=p;assert(c->loadState(pc,v.data()+v.size(),23)&&pc==v.data()+v.size());
    assert(c->cpuRead(0x8000,data)&&data==10);
}
