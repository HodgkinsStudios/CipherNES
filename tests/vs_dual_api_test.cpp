#include "ciphernes_core.h"
#include <cassert>
#include <vector>
#include <limits>
#include <fstream>
int main(){
    assert(ciphernes_get_api_version()==CIPHERNES_API_VERSION);
    auto* h=ciphernes_vs_dual_create();assert(h);
    CIPHERNES_VsDualInput in{};std::vector<uint8_t> fake(49168),ram(2048);
    fake[0]='N';fake[1]='E';fake[2]='S';fake[3]=0x1a;
    assert(!ciphernes_vs_dual_is_loaded(h));
    assert(!ciphernes_vs_dual_load_pair_images(h,fake.data(),fake.size(),fake.data(),fake.size()));
    assert(!ciphernes_vs_dual_load_pair_images(h,fake.data(),1,fake.data(),1));
    assert(!ciphernes_vs_dual_load_pair_images(h,nullptr,49168,fake.data(),49168));
    assert(!ciphernes_vs_dual_load_pair(h,"missing.nes","missing2.nes"));
    std::ofstream f("synthetic.nes",std::ios::binary);f.write(reinterpret_cast<char*>(fake.data()),fake.size());f.close();
    assert(!ciphernes_vs_dual_load_pair(h,"synthetic.nes","synthetic.nes"));
    assert(!ciphernes_vs_dual_run_frame(h,&in,&in));assert(!ciphernes_vs_dual_reset(h,1));
    assert(!ciphernes_vs_dual_framebuffer(h,0));assert(!ciphernes_vs_dual_framebuffer(h,2));
    assert(!*ciphernes_vs_dual_get_sha256(h,0));assert(!ciphernes_vs_dual_state_size(h));
    assert(!ciphernes_vs_dual_export_ram(h,ram.data(),ram.size()));assert(!ciphernes_vs_dual_import_ram(h,ram.data(),ram.size()));
    assert(!ciphernes_vs_dual_load_state(h,ram.data(),ram.size()));assert(!ciphernes_vs_dual_save_state(h,ram.data(),ram.size()));
    assert(!ciphernes_vs_dual_set_audio_rate(h,std::numeric_limits<double>::quiet_NaN()));
    assert(!ciphernes_vs_dual_set_audio_rate(h,7999));assert(ciphernes_vs_dual_set_audio_rate(h,48000));
    assert(!ciphernes_vs_dual_set_audio_rate(nullptr,48000));assert(!ciphernes_vs_dual_run_frame(nullptr,&in,&in));
    ciphernes_vs_dual_unload(h);ciphernes_vs_dual_destroy(h);ciphernes_vs_dual_destroy(nullptr);
}
