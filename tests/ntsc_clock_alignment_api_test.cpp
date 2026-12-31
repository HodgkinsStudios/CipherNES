// Public cold-profile contract: independent generated executable cartridges.
#include "ciphernes_core.h"
#include <cassert>
#include <array>
#include <iostream>
#include <vector>
static std::vector<uint8_t> image(unsigned mapper=0){
    std::vector<uint8_t> b(16+16384+8192,0); b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=1;b[5]=1;b[6]=uint8_t(mapper<<4);b[7]=uint8_t(mapper&0xf0);
    // Ordinary guest code: initialize, enable PPU, increment private RAM, loop.
    const uint8_t code[]={0x78,0xd8,0xa2,0xff,0x9a,0xa9,0x00,0x8d,0x00,0x20,0x8d,0x01,0x20,0xe6,0x00,0x4c,0x0d,0x80};
    for(unsigned i=0;i<sizeof(code);++i)b[16+i]=code[i];
    for(unsigned i=0;i<3;++i){b[16+16384-6+2*i]=0x00;b[16+16384-5+2*i]=0x80;}return b;
}
static bool load(CIPHERNES_Handle* h,const std::vector<uint8_t>& b){return ciphernes_load_rom_image(h,b.data(),uint32_t(b.size()),"generated-ntsc-clock.nes")==1;}
int main(){
    auto* h=ciphernes_create();assert(h);auto nrom=image(),cnrom=image(3),uxrom=image(2);ciphernes_set_audio_enabled(h,0);
    assert(ciphernes_get_api_version()>=26&&ciphernes_get_ntsc_clock_alignment(h)==0);
    assert(!ciphernes_set_ntsc_clock_alignment(h,-1)&&!ciphernes_set_ntsc_clock_alignment(h,5));
    assert(ciphernes_set_timing_region(h,1)&&!ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_set_timing_region(h,0));
    assert(ciphernes_set_compatibility_mode(h,1)&&!ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_set_compatibility_mode(h,0));
    assert(ciphernes_set_console_model(h,1)&&!ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_set_console_model(h,0));
    assert(ciphernes_set_four_score(h,1)&&!ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_set_four_score(h,0));
    assert(ciphernes_set_zapper_connected(h,0,1)&&!ciphernes_set_ntsc_clock_alignment(h,1));assert(ciphernes_set_zapper_connected(h,0,0));
    assert(load(h,nrom));assert(ciphernes_run_frame(h)>0);std::vector<uint8_t> legacy(ciphernes_get_state_size(h));assert(!legacy.empty());assert(ciphernes_save_state_transient(h,legacy.data(),legacy.size())==legacy.size());assert(ciphernes_load_state(h,legacy.data(),legacy.size()));ciphernes_unload_rom(h);
    unsigned executed=0;for(int mode=1;mode<=4;++mode){
        assert(ciphernes_set_ntsc_clock_alignment(h,mode)&&ciphernes_get_ntsc_clock_alignment(h)==mode&&!ciphernes_active_ntsc_clock_alignment(h));
        assert(!ciphernes_set_timing_region(h,1)&&!ciphernes_set_compatibility_mode(h,1)&&!ciphernes_set_console_model(h,1)&&!ciphernes_set_four_score(h,1));
        assert(!ciphernes_set_zapper_connected(h,0,1)&&!ciphernes_set_power_pad_connected(h,0,1)&&!ciphernes_set_family_keyboard_connected(h,1));
        assert(!load(h,uxrom));CIPHERNES_RomLoadDiagnostic d{};assert(ciphernes_get_last_rom_load_diagnostic(h,&d)&&d.code==CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED);
        auto foreign=nrom;foreign[7]=8;foreign[12]=1;assert(!load(h,foreign));assert(ciphernes_get_last_rom_load_diagnostic(h,&d)&&d.code==CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED);
        auto four=nrom;four[6]=8;assert(!load(h,four));
        for(const auto* cart:{&nrom,&cnrom}){
            assert(load(h,*cart)&&ciphernes_active_ntsc_clock_alignment(h)==mode);
            assert(!ciphernes_set_ntsc_clock_alignment(h,0));assert(!ciphernes_set_standard_pad_connected(h,0,0));
            assert(!ciphernes_get_state_size(h)&&!ciphernes_save_state(h,legacy.data(),legacy.size())&&!ciphernes_save_state_transient(h,legacy.data(),legacy.size())&&!ciphernes_load_state(h,legacy.data(),legacy.size()));
            assert(!ciphernes_run_vblank_frame_with_input(h,0,0)&&ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_UNSUPPORTED);
            for(unsigned f=0;f<6;++f){assert(ciphernes_run_frame_with_input(h,0,0)>0&&!ciphernes_ntsc_clock_fault(h));++executed;}
            assert(!load(h,uxrom)&&ciphernes_active_ntsc_clock_alignment(h)==mode&&ciphernes_run_frame(h)>0);++executed;
            ciphernes_reset_soft(h);ciphernes_reset_hard(h);assert(ciphernes_active_ntsc_clock_alignment(h)==mode&&ciphernes_run_frame(h)>0);++executed;
            ciphernes_unload_rom(h);assert(!ciphernes_active_ntsc_clock_alignment(h)&&ciphernes_get_ntsc_clock_alignment(h)==mode);
        }
    }
    CIPHERNES_NtscClockConfig got{},reference{2,1,0,0};
    assert(ciphernes_set_ntsc_clock_reference(h,&reference)&&ciphernes_get_ntsc_clock_alignment(h)==CIPHERNES_CLOCK_REFERENCE);
    assert(ciphernes_get_ntsc_clock_config(h,&got)&&got.subdot==2&&got.extra_lead_dots==1&&!got.first_get&&!got.oam_row_copies);
    auto invalid=reference;invalid.extra_lead_dots=3;assert(!ciphernes_set_ntsc_clock_reference(h,&invalid));
    invalid=reference;invalid.oam_row_copies=2;assert(!ciphernes_set_ntsc_clock_reference(h,&invalid));
    assert(load(h,nrom)&&ciphernes_active_ntsc_clock_alignment(h)==CIPHERNES_CLOCK_REFERENCE&&!ciphernes_set_ntsc_clock_reference(h,&reference));
    assert(ciphernes_run_frame(h)>0&&!ciphernes_ntsc_clock_fault(h)&&!ciphernes_get_state_size(h));ciphernes_unload_rom(h);
    assert(ciphernes_set_ntsc_clock_alignment(h,0)&&!ciphernes_get_ntsc_clock_config(h,&got)&&load(h,nrom)&&ciphernes_run_frame(h)>0&&ciphernes_get_state_size(h)>0);assert(ciphernes_load_state(h,legacy.data(),legacy.size()));
    ciphernes_destroy(h);std::cout<<"Measured public API contract passed; "<<executed<<" actual NROM/CNROM frames across four cold alignments, rejected unsupported media/hardware, restored Legacy state\n";
}
