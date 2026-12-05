#pragma once
#include "Mappers/MapperVrc6.h"
#include "Mappers/Mapper085.h"
#include "Mappers/Mapper020.h"
#include "Mappers/Mapper005.h"
#include "Mappers/Mapper019.h"
#include "Mappers/Mapper069.h"
#include <memory>
#include <array>
#include <algorithm>

// NSF-only register adapter. Cartridge banking, PPU hooks and disk transport
// are deliberately not connected to the playback CPU. Reuse the existing
// chip synthesis; no game mapper state is shared with the NSF machine.
struct NsfExpansion {
    std::array<std::unique_ptr<Mapper>,6> chips{};
    uint8_t n163Address=0;
    double rate=44100,clock=1789773;
    void reset(uint8_t mask) {
        for(auto& c:chips)c.reset(); n163Address=0;
        if(mask&1)chips[0]=std::make_unique<MapperVrc6>(2,1,24);
        if(mask&2)chips[1]=std::make_unique<Mapper085>(2,1);
        if(mask&4){chips[2]=std::make_unique<Mapper020>(2,1,std::vector<uint8_t>{},"");chips[2]->cpuWriteDirect(0x4023,0x02);}
        if(mask&8){chips[3]=std::make_unique<Mapper005>(2,1);chips[3]->cpuWriteDirect(0x5104,2);}
        if(mask&16)chips[4]=std::make_unique<Mapper019>(2,1);
        if(mask&32)chips[5]=std::make_unique<Mapper069>(2,1);
        configure(rate,clock);
    }
    void configure(double r,double hz){rate=r;clock=hz;for(auto& c:chips)if(c)c->setAudioSampleRate(r*1789773.0/hz);}
    void tick(){for(auto& c:chips)if(c)c->cpuClock();}
    std::array<float,6> samples(){std::array<float,6> out{};for(int i=0;i<6;++i)if(chips[i])out[i]=chips[i]->audioSample();return out;}
    void stepN163(){if(n163Address&128)n163Address=uint8_t(128|((n163Address+1)&127));}
    bool read(uint16_t a,uint8_t& v,bool peek){
        if(chips[2]&&a>=0x4040&&a<=0x4092)return chips[2]->cpuReadDirect(a,v);
        if(chips[4]&&a==0x4800){std::array<uint8_t,128> ram{};chips[4]->copyPersistentRam(ram.data(),ram.size());v=ram[n163Address&127];if(!peek)stepN163();return true;}
        if(chips[3]&&(a==0x5010||a==0x5015||a==0x5205||a==0x5206||(a>=0x5c00&&a<0x5ff6)))return peek?chips[3]->cpuPeekDirect(a,v):chips[3]->cpuReadDirect(a,v);
        return false;
    }
    void observeRead(uint16_t a,uint8_t v){if(chips[3]&&a>=0x8000&&a<=0xbfff)chips[3]->afterCpuRead(a,v);}
    void write(uint16_t a,uint8_t v){uint32_t ignored=0;
        if(chips[0]&&((a>=0x9000&&a<=0x9003)||(a>=0xa000&&a<=0xa002)||(a>=0xb000&&a<=0xb002)))chips[0]->cpuMapWrite(a,ignored,v);
        if(chips[1]&&(a==0x9010||a==0x9030))chips[1]->cpuMapWrite(a,ignored,v);
        if(chips[2]&&(a==0x4023||(a>=0x4040&&a<=0x4092)))chips[2]->cpuWriteDirect(a,v);
        if(chips[3]&&((a>=0x5000&&a<=0x5015)||a==0x5205||a==0x5206||(a>=0x5c00&&a<0x5ff6)))chips[3]->cpuWriteDirect(a,v);
        if(chips[4]&&a==0xf800)n163Address=v;
        if(chips[4]&&a==0x4800){chips[4]->cpuMapWrite(0xf800,ignored,n163Address&127);chips[4]->cpuMapWrite(a,ignored,v);stepN163();}
        if(!chips[5]&&a==0xe000){if(chips[1])chips[1]->cpuMapWrite(a,ignored,v);if(chips[4])chips[4]->cpuMapWrite(a,ignored,v);}
        if(chips[5]&&(a==0xc000||a==0xe000))chips[5]->cpuMapWrite(a,ignored,v);
    }
};
