// Check payload bounds before allocation; no commercial ROMs required.
#include "cartridge.h"
#include "Mappers/LegacyMapperIdentity.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
static void fixture(const char* name, size_t bytes, bool trainer, bool nes2=false) {
    std::vector<uint8_t> data(bytes,0);
    data[0]='N';data[1]='E';data[2]='S';data[3]=26;
    data[4]=2;data[5]=1;data[6]=trainer?4:0;
    if(nes2){data[7]=8;data[9]=0xEE;}
    std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(data.data()),data.size());
}
int main(){
    constexpr size_t size=16+32768+8192;
    fixture("payload_ok.nes",size,false);assert(Cartridge("payload_ok.nes").imageValid());
    fixture("payload_tail.nes",size+128,false);assert(Cartridge("payload_tail.nes").imageValid());
    fixture("payload_short.nes",size-1,false);assert(!Cartridge("payload_short.nes").imageValid());
    fixture("trainer_missing.nes",size,true);assert(!Cartridge("trainer_missing.nes").imageValid());
    fixture("trainer_ok.nes",size+512,true);assert(Cartridge("trainer_ok.nes").imageValid());
    fixture("nes2_oversized.nes",size,false,true);assert(!Cartridge("nes2_oversized.nes").imageValid());
    fixture("diskaster.nes",size+127,false);
    { std::fstream f("diskaster.nes",std::ios::in|std::ios::out|std::ios::binary); f.seekp(7);f.write("Diskaster",9); }
    Cartridge stamped("diskaster.nes");assert(stamped.imageValid()&&stamped.mapperId()==0);
    fixture("diskaster_short.nes",size-1,false);
    { std::fstream f("diskaster_short.nes",std::ios::in|std::ios::out|std::ios::binary); f.seekp(7);f.write("Diskaster",9); }
    assert(!Cartridge("diskaster_short.nes").imageValid());
    // Full nine-byte legacy stamp must not turn a mapper-1 image into
    // mapper 33 or treat ASCII 'N' as 78 banks of PRG RAM.
    auto neco = [](const char* path, size_t bytes, const char* stamp) {
        fixture(path, bytes, false);
        std::fstream f(path,std::ios::in|std::ios::out|std::ios::binary);
        f.seekp(6); f.put(char(0x11)); f.write(stamp,9);
    };
    neco("neco.nes",size," NeCo/WIN");
    Cartridge necoGood("neco.nes");
    assert(necoGood.imageValid() && necoGood.mapperId()==1);
    neco("neco_near.nes",size," NeCo/WIX");
    Cartridge necoNear("neco_near.nes");
    assert(necoNear.imageValid() && necoNear.mapperId()==33);
    neco("neco_short.nes",size-1," NeCo/WIN");
    assert(!Cartridge("neco_short.nes").imageValid());
    neco("neco_tail.nes",size+128," NeCo/WIN");
    Cartridge necoTail("neco_tail.nes");
    assert(necoTail.imageValid() && necoTail.mapperId()==1);
    neco("neco_long.nes",size+129," NeCo/WIN");
    Cartridge necoLong("neco_long.nes");
    assert(necoLong.imageValid() && necoLong.mapperId()==33);
    for (auto f : {"neco.nes","neco_near.nes","neco_short.nes","neco_tail.nes","neco_long.nes"}) std::remove(f);
    // Test every alternate byte at every header position, both CRC guards,
    // and near-size cases. No original ROM data in the synthetic suite.
    uint8_t exact[16];std::memcpy(exact,legacy_mapper_identity::mmc1Header,16);
    constexpr uint32_t payload=0x3AAFF278u,image=0x74CE0ADAu;
    assert(legacy_mapper_identity::mmc1(exact,262160,payload,image));
    unsigned rejected=0;
    for(unsigned i=0;i<16;++i){const auto old=exact[i];for(unsigned v=0;v<256;++v){if(v==old)continue;exact[i]=uint8_t(v);assert(!legacy_mapper_identity::mmc1(exact,262160,payload,image));++rejected;}exact[i]=old;}
    for(unsigned i=0;i<32;++i){assert(!legacy_mapper_identity::mmc1(exact,262160,payload^(1u<<i),image));assert(!legacy_mapper_identity::mmc1(exact,262160,payload,image^(1u<<i)));rejected+=2;}
    for(size_t n=262032;n<=262288;++n)if(n!=262160){assert(!legacy_mapper_identity::mmc1(exact,n,payload,image));++rejected;}
    std::vector<uint8_t> unrelated(262160,0);std::memcpy(unrelated.data(),exact,16);
    {std::ofstream f("other_mapper33.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(unrelated.data()),unrelated.size());}
    Cartridge other("other_mapper33.nes");assert(other.imageValid()&&other.mapperId()==33);std::remove("other_mapper33.nes");
    std::printf("PASS legacy mapper identity: %u rejected near-matches and unrelated mapper33 fixture\n",rejected);
    std::puts("PASS NeCo/WIN legacy stamp: complete geometry, exact signature, truncation and trailing-data guards");
    std::remove("diskaster.nes");std::remove("diskaster_short.nes");
    for(auto f:{"payload_ok.nes","payload_tail.nes","payload_short.nes","trainer_missing.nes","trainer_ok.nes","nes2_oversized.nes"})std::remove(f);
}
