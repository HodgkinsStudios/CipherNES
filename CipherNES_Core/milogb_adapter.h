#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>
#if defined(CIPHERNES_EMBED_MILOGB)
#include "../vendor/MiloGB/include/milogb.h"
extern "C" unsigned ciphernes_milogb_take_vblank(MiloGB*);
extern "C" uint32_t ciphernes_milogb_step_observed(MiloGB*);
extern "C" int ciphernes_milogb_export_eram(MiloGB*,uint8_t*,uint32_t);
extern "C" int ciphernes_milogb_import_eram(MiloGB*,const uint8_t*,uint32_t);
namespace ciphernes_demoboy {
class Handheld {
    std::vector<uint8_t> rom_;
    using Instance=std::unique_ptr<MiloGB,decltype(&milogb_destroy)>;
    Instance core_{nullptr,milogb_destroy};
public:
    static constexpr unsigned RamBytes=0x8000;
    using Battery=std::array<uint8_t,RamBytes>;
    using Audio=std::array<int16_t,2048>;
    Handheld()=default;
    Handheld(const Handheld&)=delete;
    Handheld& operator=(const Handheld&)=delete;
    bool load(std::vector<uint8_t> data){
        // Reject sizes that can reach the upstream oversized-ROM probe with
        // fewer than eight bytes remaining in the second bank.
        if(data.size()<32768||data.size()>8u*1024u*1024u||data.size()%16384||
           data[0x143]==0xc0)return false;
        uint8_t checksum=0;for(unsigned i=0x134;i<=0x14c;++i)checksum=uint8_t(checksum-data[i]-1);
        const unsigned type=data[0x147],romSize=data[0x148],ramSize=data[0x149];
        uint64_t expected=romSize<=8?(32768ull<<romSize):romSize==0x52?72ull*16384:romSize==0x53?80ull*16384:romSize==0x54?96ull*16384:0;
        if(checksum!=data[0x14d]||expected!=data.size())return false;
        if(type!=0&&!(type>=1&&type<=3)&&type!=5&&type!=6&&!(type>=0x19&&type<=0x1b))return false;
        if(ramSize>3||ramSize==1)return false;
        Instance candidate(milogb_create(),milogb_destroy);
        if(!candidate||milogb_load_rom(candidate.get(),data.data(),data.size()))return false;
        core_.reset();rom_=std::move(data);core_=std::move(candidate);return true;
    }
    bool valid()const{return bool(core_);}
    bool exportBattery(Battery& b){return core_&&ciphernes_milogb_export_eram(core_.get(),b.data(),b.size())==0;}
    bool importBattery(const Battery& b){return core_&&ciphernes_milogb_import_eram(core_.get(),b.data(),b.size())==0;}
    bool resetPreservingBattery(){
        Battery b;if(!exportBattery(b))return false;
        milogb_reset(core_.get());return importBattery(b);
    }
    uint32_t step(){return core_?milogb_step(core_.get()):0;}
    uint32_t stepObserved(){return core_?ciphernes_milogb_step_observed(core_.get()):0;}
    uint64_t cycles()const{return core_?milogb_get_total_cycles(core_.get()):0;}
    unsigned lcdLine()const{MiloGBCpuState s{};if(core_)milogb_get_cpu_state(core_.get(),&s);return s.ly;}
    bool takeVblank(){return core_&&ciphernes_milogb_take_vblank(core_.get())!=0;}
    const uint8_t* shades()const{return core_?milogb_get_framebuffer(core_.get()):nullptr;}
    void input(uint8_t activeLow){if(core_)milogb_set_joypad(core_.get(),activeLow);}
    uint32_t audio(Audio& a){return core_?milogb_get_audio_samples(core_.get(),a.data(),a.size()):0;}
};
inline const char* embeddedCoreVersion(){return milogb_get_version();}
}
#else
namespace ciphernes_demoboy {
inline const char* embeddedCoreVersion(){return "Unavailable on this build";}
}
#endif
