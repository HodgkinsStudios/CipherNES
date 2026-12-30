// Optional deterministic FM2 integration probe. Supply your own ROM and movie;
// writes only 2 KiB CPU RAM per executed movie frame, for external comparison.
#include "ciphernes_core.h"
#include "state_io.h"
#include "tas_movie.h"
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 5 || (std::string(argv[4]) != "zero" && std::string(argv[4]) != "default")) {
        std::cerr << "Usage: tas_fm2_trace ROM FM2 OUTPUT.bin zero|default\n";
        return 1;
    }
    tas_movie::Movie movie;
    std::string error;
    if (!tas_movie::load(argv[2], movie, error) || movie.boundary != tas_movie::FrameBoundary::Vblank) {
        std::cerr << "FM2 import failed: " << error << "\n";
        return 2;
    }
    std::unique_ptr<CIPHERNES_Handle, decltype(&ciphernes_destroy)> core(ciphernes_create(), ciphernes_destroy);
    if (!core || !ciphernes_set_timing_region(core.get(), movie.region) ||
        !ciphernes_set_power_on_ram_profile(core.get(), std::string(argv[4]) == "zero" ?
            CIPHERNES_RAM_POWER_ZERO : CIPHERNES_RAM_POWER_AUTO) ||
        !ciphernes_load_rom(core.get(), argv[1])) return 3;
    std::ofstream out(argv[3], std::ios::binary);
    if (!out) return 4;
    std::vector<uint8_t> snapshot;
    std::vector<int16_t> audio(8192);
    uint64_t ticks = 0;
    for (const auto& input : movie.frames) {
        if (input.commands & 2u) ciphernes_reset_hard(core.get());
        else if (input.commands & 1u) ciphernes_reset_soft(core.get());
        const auto step = ciphernes_run_vblank_frame_with_input(core.get(), input.port1, input.port2);
        if (!step) return 5;
        ticks += step;
        while (ciphernes_take_audio_samples_i16(core.get(), audio.data(), audio.size())) {}
        snapshot.resize(ciphernes_get_state_size(core.get()));
        if (ciphernes_save_state_transient(core.get(), snapshot.data(), snapshot.size()) != snapshot.size()) return 6;
        // State header as documented in ciphernes_core.cpp, followed by Bus RAM.
        const uint8_t* p = snapshot.data();
        const uint8_t* end = p + snapshot.size();
        uint32_t magic, version; uint8_t region; bool turbo; uint64_t until; std::string message;
        using namespace ciphernes_state;
        if (!read_u32(p,end,magic) || !read_u32(p,end,version) || !read_u8(p,end,region) ||
            !read_bool(p,end,turbo) || !read_u64(p,end,until) || !read_string(p,end,message) ||
            end-p < 2048) return 7;
        out.write(reinterpret_cast<const char*>(p), 2048);
        if (!out) return 8;
    }
    std::cout << "FM2 frames: " << movie.frames.size() << "; PPU ticks: " << ticks << "\n";
    return 0;
}
