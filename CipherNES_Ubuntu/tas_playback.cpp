#include "tas_playback.h"
#include "image_identity.h"
namespace tas {
static bool fail(std::string& e,const char* why){e=why;return false;}
std::string hash(const Bytes& b){return ciphernes_image::sha256(b.data(),b.size());}
uint64_t runRow(CIPHERNES_Handle* h,const TasInputFrame& r,tas_movie::FrameBoundary b){
    if(!h||(r.commands&~3u))return 0;
    if(r.commands&2)ciphernes_reset_hard(h);else if(r.commands&1)ciphernes_reset_soft(h);
    return b==tas_movie::FrameBoundary::Vblank ? ciphernes_run_vblank_frame_with_input(h,r.port1,r.port2)
                                               : ciphernes_run_frame_with_input(h,r.port1,r.port2);
}
bool prepareCore(CIPHERNES_Handle* next,const Bytes& rom,const Origin& o,std::string& e){
    if(rom.size()>64u<<20||rom.size()<16||o.region<0||o.region>2||o.connected<0||o.connected>3||
       (!o.romSha.empty()&&hash(rom)!=o.romSha))return fail(e,"Cartridge image hash, region or pad layout does not match the movie.");
    if(!o.initialState.empty()&&!o.initialBattery.empty())return fail(e,"Conflicting native origins.");
    if(!next||!ciphernes_set_timing_region(next,o.region)||!ciphernes_set_power_on_ram_profile(next,o.ramProfile)||
       !ciphernes_movie_load_private_seeded(next,rom.data(),uint32_t(rom.size()),o.initialBattery.data(),uint32_t(o.initialBattery.size())))
        return fail(e,"Not an eligible strict Legacy-clock ordinary home cartridge.");
    for(int p=0;p<2;++p)if(!ciphernes_set_standard_pad_connected(next,p,(o.connected>>p)&1))
        return fail(e,"This controller topology is unsupported.");
    if(!o.initialState.empty()){
        if(!ciphernes_load_state(next,o.initialState.data(),uint32_t(o.initialState.size())))return fail(e,"Incompatible native origin state.");
        if(ciphernes_get_timing_region(next)!=o.region)return fail(e,"State-start region mismatch.");
        for(int p=0;p<2;++p)if(ciphernes_get_standard_pad_connected(next,p)!=((o.connected>>p)&1))return fail(e,"State-start wiring mismatch.");
    }
    return true;
}
}
