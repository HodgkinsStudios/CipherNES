// Check payload bounds before allocation; no commercial ROMs required.
#include "cartridge.h"
#include "ciphernes_core.h"
#include "Mappers/LegacyMapperIdentity.h"
#include "Mappers/LegacyHeaderRepair.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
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
    fixture("trainer_missing.nes",size,true);
    { std::ostringstream diagnostic; auto* previous=std::cerr.rdbuf(diagnostic.rdbuf());
      const bool valid=Cartridge("trainer_missing.nes").imageValid(); std::cerr.rdbuf(previous);
      assert(!valid && diagnostic.str().find("exactly 512 bytes short")!=std::string::npos); }
    fixture("trainer_short.nes",size+511,true);
    { std::ostringstream diagnostic; auto* previous=std::cerr.rdbuf(diagnostic.rdbuf());
      const bool valid=Cartridge("trainer_short.nes").imageValid(); std::cerr.rdbuf(previous);
      assert(!valid && diagnostic.str().find("exactly 512 bytes short")==std::string::npos); }
    std::remove("trainer_short.nes");
    fixture("trainer_ok.nes",size+512,true);assert(Cartridge("trainer_ok.nes").imageValid());
    // Diagnostic API must reflect the attempted image, not the active cart.
    auto* h=ciphernes_create(); auto* otherHandle=ciphernes_create();
    CIPHERNES_RomLoadDiagnostic d{};
    auto check=[&](uint32_t code){assert(ciphernes_get_last_rom_load_diagnostic(h,&d));assert(d.code==code);};
    assert(ciphernes_load_rom(h,"payload_ok.nes"));check(CIPHERNES_ROM_LOAD_NONE);
    assert(!ciphernes_load_rom(h,"payload_short.nes"));check(CIPHERNES_ROM_LOAD_TRUNCATED_PAYLOAD);
    assert(d.mapper==0 && d.requiredBytes==size && d.actualBytes==size-1);
    assert(!ciphernes_load_rom(h,"trainer_missing.nes"));check(CIPHERNES_ROM_LOAD_TRAINER_OR_PAYLOAD_SHORT);
    assert(d.requiredBytes-d.actualBytes==512);
    assert(ciphernes_run_frame_with_input(h,0,0)); // failed replacement leaves active image usable
    assert(ciphernes_get_last_rom_load_diagnostic(otherHandle,&d)&&d.code==CIPHERNES_ROM_LOAD_NONE);
    assert(!ciphernes_load_rom(h,"nonexistent_diagnostic_file.nes"));check(CIPHERNES_ROM_LOAD_IO);
    assert(!ciphernes_load_rom(h,nullptr));check(CIPHERNES_ROM_LOAD_INVALID_ARGUMENT);
    std::vector<uint8_t> data(size,0);assert(!ciphernes_load_rom_image(h,data.data(),data.size(),"invalid.nes"));check(CIPHERNES_ROM_LOAD_INVALID_HEADER);
    data[0]='N';data[1]='E';data[2]='S';data[3]=26;data[4]=2;data[5]=1;data[6]=0x20;data[7]=0x60;
    assert(!ciphernes_load_rom_image(h,data.data(),data.size(),"unknown_mapper.nes"));check(CIPHERNES_ROM_LOAD_UNSUPPORTED_MAPPER);assert(d.mapper==98);
    data[6]=0;data[7]=0;
    assert(ciphernes_load_rom_image(h,data.data(),data.size(),"valid.nes"));check(CIPHERNES_ROM_LOAD_NONE);
    assert(!ciphernes_load_rom_image(h,data.data(),8,"short.nes"));check(CIPHERNES_ROM_LOAD_INVALID_HEADER);
    assert(!ciphernes_get_last_rom_load_diagnostic(nullptr,&d));assert(!ciphernes_get_last_rom_load_diagnostic(h,nullptr));
    ciphernes_destroy(h);ciphernes_destroy(otherHandle);
    std::puts("PASS structured diagnostics: short payload, trainer ambiguity, invalid magic, IO, unsupported mapper, memory loads, active-cart and handle isolation");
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
    std::memcpy(exact,legacy_mapper_identity::nromFromRamboHeader,16);
    constexpr uint32_t nromPayload=0x51EF1F93u,nromImage=0xC12E0922u;
    assert(legacy_mapper_identity::nromFromRambo(exact,size,nromPayload,nromImage));
    rejected=0;
    for(unsigned i=0;i<16;++i){const auto old=exact[i];for(unsigned v=0;v<256;++v){if(v==old)continue;exact[i]=uint8_t(v);assert(!legacy_mapper_identity::nromFromRambo(exact,size,nromPayload,nromImage));++rejected;}exact[i]=old;}
    for(unsigned i=0;i<32;++i){assert(!legacy_mapper_identity::nromFromRambo(exact,size,nromPayload^(1u<<i),nromImage));assert(!legacy_mapper_identity::nromFromRambo(exact,size,nromPayload,nromImage^(1u<<i)));rejected+=2;}
    for(size_t n=size-128;n<=size+128;++n)if(n!=size){assert(!legacy_mapper_identity::nromFromRambo(exact,n,nromPayload,nromImage));++rejected;}
    unrelated.assign(size,0);std::memcpy(unrelated.data(),exact,16);
    {std::ofstream f("other_mapper64.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(unrelated.data()),unrelated.size());}
    Cartridge rambo("other_mapper64.nes");assert(rambo.imageValid()&&rambo.mapperId()==64);std::remove("other_mapper64.nes");
    std::printf("PASS NROM identity: %u rejected near-matches and unrelated mapper64 fixture\n",rejected);
    std::memcpy(exact,legacy_mapper_identity::a9711FromMmc1Header,16);
    constexpr size_t a9711Size=524304u;
    constexpr uint32_t a9711Payload=0x318E5502u,a9711Image=0xB76FBEC1u;
    assert(legacy_mapper_identity::a9711FromMmc1(exact,a9711Size,a9711Payload,a9711Image));
    rejected=0;
    for(unsigned i=0;i<16;++i){const auto old=exact[i];for(unsigned v=0;v<256;++v){if(v==old)continue;exact[i]=uint8_t(v);assert(!legacy_mapper_identity::a9711FromMmc1(exact,a9711Size,a9711Payload,a9711Image));++rejected;}exact[i]=old;}
    for(unsigned i=0;i<32;++i){assert(!legacy_mapper_identity::a9711FromMmc1(exact,a9711Size,a9711Payload^(1u<<i),a9711Image));assert(!legacy_mapper_identity::a9711FromMmc1(exact,a9711Size,a9711Payload,a9711Image^(1u<<i)));rejected+=2;}
    for(size_t n=a9711Size-128;n<=a9711Size+128;++n)if(n!=a9711Size){assert(!legacy_mapper_identity::a9711FromMmc1(exact,n,a9711Payload,a9711Image));++rejected;}
    unrelated.assign(a9711Size,0);std::memcpy(unrelated.data(),exact,16);
    {std::ofstream f("other_mapper1.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(unrelated.data()),unrelated.size());}
    Cartridge mmc1Other("other_mapper1.nes");assert(mmc1Other.imageValid()&&mmc1Other.mapperId()==1);std::remove("other_mapper1.nes");
    std::printf("PASS A9711 identity: %u rejected near-matches and unrelated mapper1 fixture\n",rejected);
    std::puts("PASS NeCo/WIN legacy stamp: complete geometry, exact signature, truncation and trailing-data guards");
    // Every exact-image correction must reject header, length, and CRC near matches.
    unsigned cp036Rejected = 0;
    for (const auto& e : legacy_header_repair::entries) {
        uint8_t h[16]; std::memcpy(h,e.original,16);
        assert(legacy_header_repair::match(e,h,e.imageSize,e.imageCrc,e.payloadCrc));
        assert(e.canonical[6] % 8u < 4u); // no trainer offset change
        assert(e.payloadSize == size_t(e.canonical[4])*16384u + size_t(e.canonical[5])*8192u);
        for(unsigned i=0;i<16;++i){auto old=h[i];for(unsigned j=0;j<256;++j){if(j==old)continue;h[i]=uint8_t(j);assert(!legacy_header_repair::match(e,h,e.imageSize,e.imageCrc,e.payloadCrc));++cp036Rejected;}h[i]=old;}
        for(unsigned i=0;i<32;++i){assert(!legacy_header_repair::match(e,h,e.imageSize,e.imageCrc^(1u<<i),e.payloadCrc));assert(!legacy_header_repair::match(e,h,e.imageSize,e.imageCrc,e.payloadCrc^(1u<<i)));cp036Rejected+=2;}
        for(size_t n=e.imageSize-128;n<=e.imageSize+128;++n)if(n!=e.imageSize){assert(!legacy_header_repair::match(e,h,n,e.imageCrc,e.payloadCrc));++cp036Rejected;}
    }
    std::printf("PASS exact legacy header repair: %u rejected near matches\n",cp036Rejected);
    // CP061: physically mirrored 16 KiB NROM PRG and an identical duplicated
    // 32 KiB stored PRG must expose the same CPU/PPU bytes and mirroring.
    // Fixtures contain only deterministic synthetic bytes, not commercial data.
    for (uint8_t mirrorFlag : {uint8_t(0),uint8_t(1)}) {
        std::vector<uint8_t> small(16+16384+8192), doubled(16+32768+8192);
        small[0]='N';small[1]='E';small[2]='S';small[3]=26;
        small[4]=1;small[5]=1;small[6]=mirrorFlag;
        for(size_t i=0;i<16384;++i)small[16+i]=uint8_t((i*17)^(i>>5));
        for(size_t i=0;i<8192;++i)small[16+16384+i]=uint8_t((i*29)^(i>>3));
        std::memcpy(doubled.data(),small.data(),16+16384);doubled[4]=2;
        std::memcpy(doubled.data()+16+16384,small.data()+16,16384);
        std::memcpy(doubled.data()+16+32768,small.data()+16+16384,8192);
        auto writeFixture=[](const char* path,const std::vector<uint8_t>& b){std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());};
        writeFixture("nrom128_cp061.nes",small);writeFixture("nrom256_cp061.nes",doubled);
        Cartridge a("nrom128_cp061.nes"),b("nrom256_cp061.nes");
        assert(a.imageValid()&&b.imageValid()&&a.mapperId()==0&&b.mapperId()==0&&a.mirroring()==b.mirroring());
        for(unsigned i=0x8000;i<0x10000;++i){uint8_t x=0,y=0;assert(a.cpuRead(i,x,true)&&b.cpuRead(i,y,true)&&x==y);}
        for(unsigned i=0;i<8192;++i){uint8_t x=0,y=0;assert(a.ppuRead(i,x)&&b.ppuRead(i,y)&&x==y);}
        std::remove("nrom128_cp061.nes");std::remove("nrom256_cp061.nes");
    }
    std::puts("PASS CP061 mirrored NROM equivalence: 65536 CPU and 16384 PPU comparisons");
    // Invalid magic must not become a permissive iNES signature fallback.
    // Use a complete 32 KiB unrelated NROM image with the same bad signature.
    std::vector<uint8_t> invalidSignature(16u+32768u,0);
    invalidSignature[0]='N'; invalidSignature[1]='E'; invalidSignature[2]='S';
    invalidSignature[3]=0x1B; invalidSignature[4]=2;
    {std::ofstream f("bad_magic_unrelated.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(invalidSignature.data()),invalidSignature.size());}
    Cartridge badMagic("bad_magic_unrelated.nes");assert(!badMagic.imageValid());
    std::remove("bad_magic_unrelated.nes");

    std::remove("diskaster.nes");std::remove("diskaster_short.nes");
    for(auto f:{"payload_ok.nes","payload_tail.nes","payload_short.nes","trainer_missing.nes","trainer_ok.nes","nes2_oversized.nes"})std::remove(f);
}
