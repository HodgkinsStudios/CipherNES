// Private original-ROM integration; arguments are the two exact alternate
// images and one normal passing GNROM control. No ROM bytes are distributed.
#include "cartridge.h"
#include "Mappers/LegacyGxromProfiles.h"
#include "Mappers/Mapper066.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
static std::vector<uint8_t> bytes(const char* path) {
    std::ifstream f(path,std::ios::binary); return {std::istreambuf_iterator<char>(f),{}};
}
static void mappedWrite(Cartridge& c,bool free) {
    fprintf(stderr,"board valid=%d mapper=%u chr=%u\n", c.imageValid(),c.mapperId(),c.chrBanks()); assert(c.imageValid()&&c.mapperId()==66&&c.chrBanks()>=2);
    c.resetMapper(true);
    const auto& p=c.prgRom(); const auto& chr=c.chrMem();
    uint16_t a=0,t=0; bool found=false;
    for(unsigned i=0;i<0x8000;i++) if(!(p[i]&1)){a=uint16_t(0x8000+i);found=true;break;}
    assert(found); found=false;
    for(unsigned i=0;i<8192;i++) if(chr[i]!=chr[i+8192]){t=uint16_t(i);found=true;break;}
    assert(found);uint8_t actual=0;assert(c.cpuWrite(a,1));assert(c.ppuRead(t,actual));assert(actual==chr[t+(free?8192:0)]);
    std::vector<uint8_t> s;c.saveState(s);c.resetMapper(true);const uint8_t* q=s.data();assert(c.loadState(q,q+s.size()));assert(c.ppuRead(t,actual)&&actual==chr[t+(free?8192:0)]);
    c.resetMapper(false);assert(c.cpuWrite(a,1));assert(c.ppuRead(t,actual)&&actual==chr[t+(free?8192:0)]);
}
int main(int argc,char**argv){assert(argc==4);
    Mapper066 retail(8,4), compatible(8,4,false);assert(retail.capabilities()&MAPPER_CAP_BUS_CONFLICT);assert(!(compatible.capabilities()&MAPPER_CAP_BUS_CONFLICT));
    for(int i=1;i<=3;i++){
        auto b=bytes(argv[i]);assert(legacy_gxrom_profiles::usesConflictFree(b.data(),b.size())==(i!=3));
        Cartridge c(argv[i]);mappedWrite(c,i!=3);printf("PASS exact original %d; mapped writes, state restore and soft reset\n",i);
        if(i<3){std::string name="renamed_"+std::to_string(i)+".nes";{std::ofstream f(name,std::ios::binary);f.write((char*)b.data(),b.size());}Cartridge renamed(name);mappedWrite(renamed,true);std::remove(name.c_str());
            b.back()^=1;assert(!legacy_gxrom_profiles::usesConflictFree(b.data(),b.size()));std::string m="mutated_"+std::to_string(i)+".nes";{std::ofstream f(m,std::ios::binary);f.write((char*)b.data(),b.size());}Cartridge changed(m);mappedWrite(changed,false);std::remove(m.c_str());printf("PASS renamed original %d and one-byte negative control\n",i);}
    }
    assert(!legacy_gxrom_profiles::usesConflictFree(nullptr,163856));puts("PASS null guard, standard capability and explicit conflict-free capability");
}
