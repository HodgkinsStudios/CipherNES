// Requires caller-owned hash-validated firmware. No Game Genie ROM distributed.
// Uses real controller polling, not injected firmware variables or writes.
#include "ciphernes_core.cpp"
#include <cassert>
#include <iostream>
#include <algorithm>
#include <fstream>

static void fixture(){
    std::vector<uint8_t> v(16+32768+8192,0);v[0]='N';v[1]='E';v[2]='S';v[3]=26;v[4]=2;v[5]=1;
    std::fill(v.begin()+16,v.begin()+16+32768,0xea);v[16]=0x55;v[16+0x10]=0x66;v[16+0x20]=0x77;v[16+4]=0x88;v[16+0x40]=0x99;
    const uint8_t code[]={0xad,0,0x80,0x85,0x10,0xad,0x10,0x80,0x85,0x11,0xad,0x20,0x80,0x85,0x12,0x4c,0,0xc1};
    std::copy(std::begin(code),std::end(code),v.begin()+16+0x4100);
    for(int i=0;i<3;++i){v[16+0x7ffa+i*2]=0;v[16+0x7ffb+i*2]=0xc1;}
    std::ofstream f("synthetic.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(v.data()),v.size());
}
int main(int argc,char**argv){
    if(argc<2||argc>3)return 2;const bool pal=argc==3&&std::string(argv[2])=="pal";
    std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t> gg((std::istreambuf_iterator<char>(f)),{});
    assert(ciphernes_validate_game_genie_boot_rom(gg.data(),gg.size()));auto changed=gg;changed.back()^=1;assert(!ciphernes_validate_game_genie_boot_rom(changed.data(),changed.size()));
    fixture();auto h=ciphernes_create();assert(ciphernes_set_pal_timing(h,pal));
    int16_t audio[4096];auto run=[&](int n,uint8_t key=0){while(n--){assert(ciphernes_run_frame_with_input(h,key,0));while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}}};
    auto press=[&](uint8_t key){run(3,key);run(25);};
    auto begin=[&](const char* persistent=nullptr){assert(ciphernes_load_rom(h,"synthetic.nes"));assert(!ciphernes_game_genie_boot_stage(h)&&!h->bus.hasPatches);if(persistent)assert(ciphernes_set_game_genie_codes(h,&persistent,1)==1);assert(ciphernes_begin_game_genie_boot(h,gg.data(),gg.size()));assert(ciphernes_game_genie_boot_stage(h)==1&&!ciphernes_get_state_size(h));run(120);assert(h->bus.genieMenu);};
    auto start=[&](int count){run(5,CIPHERNES_BTN_START);run(60);assert(ciphernes_game_genie_boot_stage(h)==2&&ciphernes_game_genie_boot_code_count(h)==count&&h->cpu.PC>=0xc100&&h->cpu.PC<=0xc112);};
    auto expect=[&](uint16_t a,uint8_t v,bool compare,uint8_t c){const auto& p=h->bus.geniePatches[0];assert(p.addr==a&&p.value==v&&p.hasCompare==compare&&(!compare||p.compare==c));};
    begin();std::ofstream raw("menu.raw",std::ios::binary);raw.write(reinterpret_cast<const char*>(ciphernes_get_framebuffer(h)),256*240*4);raw.close();start(0);assert(h->bus.ram[0x10]==0x55);std::puts("PASS no-code boot");
    begin();for(int i=0;i<6;i++)press(128);start(1);expect(0x8000,0,false,0);assert(h->bus.ram[0x10]==0);std::puts("PASS original menu AAAAAA six-character code");
    auto cap=ciphernes_get_state_size(h);std::vector<uint8_t> saved(cap);assert(ciphernes_save_state(h,saved.data(),cap)==cap);assert(ciphernes_load_state(h,saved.data(),cap));assert(h->bus.geniePatchCount==1);ciphernes_reset_soft(h);run(20);assert(h->bus.ram[0x10]==0&&ciphernes_game_genie_boot_stage(h)==2);ciphernes_reset_hard(h);run(120);assert(h->bus.genieMenu&&!h->bus.geniePatchCount);start(0);assert(h->bus.ram[0x10]==0x55);assert(ciphernes_load_state(h,saved.data(),cap));assert(!h->bus.geniePatchCount);run(20);assert(h->bus.ram[0x10]==0x55);std::puts("PASS state/soft reset/clean hard power cycle, no saved boot codes");
    auto enter8=[&](){for(auto key:{1,128,2,128,1,128,2,128,128,128,128,128})press(uint8_t(key));};
    begin();enter8();start(1);expect(0x8000,0x80,true,0);assert(h->bus.ram[0x10]==0x55);std::puts("PASS EAEAAAAA eight-character compare miss");
    begin("AAAAAA");enter8();start(1);expect(0x8000,0x80,true,0);assert(h->bus.ram[0x10]==0x80);ciphernes_clear_game_genie(h);run(20);assert(h->bus.ram[0x10]==0x55&&h->bus.geniePatchCount==1);const char* code="AAAAAA";assert(ciphernes_set_game_genie_codes(h,&code,1)==1);run(20);assert(h->bus.ram[0x10]==0x80);std::puts("PASS compare against pre-cheated value and independent layers");
    begin();for(int i=0;i<6;++i)press(128);for(auto key:{128,128,4,128,8,128,128,128,128,128,128,128,4,128,8,128})press(uint8_t(key));start(3);assert(h->bus.cpuRead(0x8000,true)==0&&h->bus.cpuRead(0x8040,true)==0&&h->bus.cpuRead(0x8004,true)==0);std::puts("PASS all three real menu slots AAAAAA/AAGAAA/AAAAGA");
    assert(ciphernes_load_rom(h,"synthetic.nes"));run(20);assert(!h->bus.genieSession&&!h->bus.geniePatchCount&&h->bus.ram[0x10]==0x55);assert(ciphernes_load_state(h,saved.data(),cap));run(20);assert(h->bus.ram[0x10]==0x55&&!h->bus.genieSession);ciphernes_unload_rom(h);assert(!ciphernes_game_genie_boot_stage(h));ciphernes_destroy(h);std::puts("PASS reload, state from previous boot, unload");
}
