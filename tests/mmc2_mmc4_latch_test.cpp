// Cartridge-level MMC2/MMC4 CHR latch sequence (synthetic ROM, no retail bytes).
// Reference: https://www.nesdev.org/wiki/MMC2 and https://www.nesdev.org/wiki/MMC4
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>
static unsigned reads=0;
static void run(unsigned mapper,bool nes2){
    const char* path="mmc_latch_fixture.nes";
    std::vector<uint8_t> r(16+8*16384+16*8192,0);
    r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=8;r[5]=16;r[6]=uint8_t(mapper<<4);if(nes2)r[7]=8;
    for(unsigned b=0;b<32;++b)for(unsigned i=0;i<4096;++i)r[16+8*16384+b*4096+i]=uint8_t(b);
    {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());}
    Cartridge c(path);assert(c.imageValid()&&c.mapperId()==mapper);
    auto read=[&](uint16_t addr,unsigned expected){uint8_t v=255;assert(c.ppuRead(addr,v));if(v!=expected){std::fprintf(stderr,"mapper %u read %04X expected bank %u got %u\n",mapper,addr,expected,v);std::abort();}++reads;};
    auto configure=[&](){assert(c.cpuWrite(0xB000,3));assert(c.cpuWrite(0xC000,7));assert(c.cpuWrite(0xD000,11));assert(c.cpuWrite(0xE000,19));};
    configure();
    uint8_t ignored=0;
    // Exhaustively check every address in both trigger tiles and adjacent bytes,
    // in each pattern table, from a known opposite latch selection.
    for(unsigned half=0;half<2;++half){
        unsigned base=half*0x1000,fd=half?11:3,fe=half?19:7;
        for(unsigned offset=0xFC0;offset<=0xFFF;++offset){
            bool fdt=(offset>=0xFD8&&offset<=0xFDF)&&(mapper==10||half||offset==0xFD8);
            bool fet=(offset>=0xFE8&&offset<=0xFEF)&&(mapper==10||half||offset==0xFE8);
            assert(c.ppuRead(base+0xFE8,ignored));read(base+0x010,fe);
            read(base+offset,fe);read(base+0x010,fdt?fd:fe);
            assert(c.ppuRead(base+0xFD8,ignored));read(base+0x010,fd);
            read(base+offset,fd);read(base+0x010,fet?fe:fd);
        }
        // Writes and mirrored nametable addresses do not clock CHR latches.
        assert(c.ppuRead(base+0xFE8,ignored));read(base+0xFD8,fe);read(base+0x010,fd);
        c.ppuWrite(base+0xFE8,0xFF);read(base+0x010,fd);
        c.ppuRead(base+0x2FE8,ignored);read(base+0x010,fd);
        c.ppuWrite(base+0x2FE8,0);read(base+0x010,fd);
        read(base+0xFE8,fd);read(base+0x010,fe);
    }
    // Latches independent and serialized with their current bank registers.
    read(0x0FD8,7);read(0x0010,3);read(0x1010,19);
    std::vector<uint8_t> state;c.saveState(state);read(0x0FE8,3);read(0x1FD8,19);
    const uint8_t* p=state.data();assert(c.loadState(p,state.data()+state.size(),22)&&p==state.data()+state.size());read(0x0010,3);read(0x1010,19);
    c.resetMapper(true);configure();read(0x0010,7);read(0x1010,19);
    std::remove(path);
}
int main(){for(unsigned m:{9u,10u})for(bool nes2:{false,true})run(m,nes2);std::printf("PASS %u MMC2/MMC4 CHR reads; trigger ordering, address ranges, no write clock, independence and state\n",reads);}
