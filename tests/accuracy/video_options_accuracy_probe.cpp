// Optional authorized AccuracyCoin fixture; no ROM is bundled. Compile with assertions enabled.
#include "ciphernes_core.h"
#include "state_io.h"
#include "image_identity.h"
#include <cstdio>
#include <cassert>
#include <vector>
#include <string>
#include <cstdlib>
#include <fstream>
#include <iterator>
int main(int argc,char** argv){
    if(argc!=3 || (std::string(argv[2])!="strict" && std::string(argv[2])!="enabled-unlisted")){
        std::fprintf(stderr,"Usage: video_options_accuracy_probe <AccuracyCoin.nes> <strict|enabled-unlisted>\n");return 2;
    }
    std::ifstream input(argv[1],std::ios::binary);
    std::vector<uint8_t> image((std::istreambuf_iterator<char>(input)),{});
    if(image.empty() || ciphernes_image::sha256(image.data(),image.size())!="76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622") {
        std::fprintf(stderr,"Unrecognized fixture SHA-256\n");return 2;
    }
    CIPHERNES_Handle* h=ciphernes_create();assert(h);
    assert(ciphernes_set_compatibility_mode(h,std::string(argv[2])=="enabled-unlisted"));
    assert(ciphernes_set_timing_region(h,0));
    std::vector<uint8_t> pal(192,0x63);
    assert(ciphernes_set_custom_palette(h,pal.data(),pal.size()));
    ciphernes_enable_sprite_limit_removal(h,1);
    assert(ciphernes_load_rom(h,argv[1]));
    assert(ciphernes_sprite_limit_removal_supported(h));
    ciphernes_set_audio_sample_rate(h,44100.0);
    std::vector<int16_t> audio(8192);
    for(int i=0;i<6000;++i){
        assert(ciphernes_run_frame_with_input(h,(i>=300&&i<=304)?CIPHERNES_BTN_START:0,0)>0);
        ciphernes_take_audio_samples_i16(h,audio.data(),audio.size());
    }
    std::vector<uint8_t> state(ciphernes_get_state_size(h));
    assert(ciphernes_save_state_transient(h,state.data(),state.size())==state.size());
    const uint8_t* p=state.data();const uint8_t* end=p+state.size();
    uint32_t magic=0,version=0;uint8_t region=255;bool turbo=false;uint64_t until=0;std::string message;
    using namespace ciphernes_state;
    assert(read_u32(p,end,magic)&&magic==0x53545047u);
    assert(read_u32(p,end,version)&&version>=28&&version<=31);
    assert(read_u8(p,end,region)&&region==0);
    assert(read_bool(p,end,turbo)&&read_u64(p,end,until)&&read_string(p,end,message)&&size_t(end-p)>=2048u);
    unsigned total=0,passed=0,skip=0;
    for(unsigned i=0x403;i<=0x498;++i){if(i==0x418||i==0x421||i==0x464)continue;++total;if(p[i]==255)++skip;else if(p[i]&1u)++passed;}
    auto ram=ciphernes_image::sha256(p,2048u);
    auto raw=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(ciphernes_get_framebuffer(h)),256*240*4);
    auto enhanced=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(ciphernes_get_rgb_presentation_framebuffer(h)),256*240*4);
    std::printf("BOTH VIDEO OPTIONS ENABLED: %s\nCOIN\t%u\t%u\t%u\nRAM\t%s\nRGB\t%s\nPRESENTATION\t%s\n",argv[2],total,passed,skip,ram.c_str(),raw.c_str(),enhanced.c_str());
    assert(total==147&&passed==147&&skip==0);
    assert(ram=="41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e");
    assert(raw=="ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f");
    assert(enhanced!=raw);
    ciphernes_destroy(h);
}
