# Public Vs. DualSystem core API (v23)

The separate opaque `CIPHERNES_VsDualHandle` owns two consoles and a shared motherboard. The existing single-console API remains source/ABI compatible apart from its version number; single-console save-state version is 27; paired VDS1 nested payload remains v23. Include `CipherNES_Core/ciphernes_core.h` (C++17 declarations, exported C-linkage symbols). Serialize calls on a given handle. Independent handles do not share cabinet RAM or input state.

```cpp
#include "ciphernes_core.h"
#include <vector>
// Paths are supplied by the caller; either input order is accepted.
auto* pair = ciphernes_vs_dual_create();
if (pair && ciphernes_vs_dual_load_pair(pair, primaryPath, secondaryPath)) {
    ciphernes_vs_dual_set_audio_rate(pair, 48000);
    CIPHERNES_VsDualInput primary{}, secondary{};
    primary.coin_contacts = 1;
    if (ciphernes_vs_dual_run_frame(pair, &primary, &secondary)) {
        // Read each 256x240 framebuffer, drain each mono PCM stream.
        auto* left = ciphernes_vs_dual_framebuffer(pair, 0);
        auto* right = ciphernes_vs_dual_framebuffer(pair, 1);
        int16_t pcm[4096];
        for (unsigned side = 0; side < 2; ++side)
            while (ciphernes_vs_dual_take_audio(pair, side, pcm, 4096) > 0) { /* consume */ }
        std::vector<uint8_t> state(ciphernes_vs_dual_state_size(pair));
        if (!state.empty()) ciphernes_vs_dual_save_state(pair, state.data(), state.size());
    }
    // On next frame explicitly release coin contacts; host owns pulse duration.
}
ciphernes_vs_dual_destroy(pair);
```

The legacy split-image loader requires one of the five verified original pairs. Combined-image formats are described below. The memory loader copies both inputs into sealed Linux memfd files. The path loader reads bounded originals into the same immutable representation; closing, deleting or changing caller files after a successful load does not affect restoration. No user-visible temporary ROM is written. Linux memfd and `/proc/self/fd` must be available; failure preserves the previous session. Roles are resolved by verified chip-derived whole-image identity rather than the order or filenames. No BIOS/game program modification. Unknown, mismatched and malformed pairs are rejected.

The two per-frame input records represent all four controller ports, independent DIP switches, coins and service. The API validates both before applying either. A scheduler fault may leave an unhealthy machine and requires reset or valid restore. Borrowed framebuffer and SHA pointers must not be retained across successful load, restore, unload or destruction; copy framebuffer pixels before the next step. Host sample rate is configurable 8–192 kHz and persists across loads. PCM streams are independent, not mixed. Drain audio before capture; queues aren't saved; replay at the same sample rate for exact PCM. VDS1 at completed frame boundaries only; max 2 MiB; never interchange with single-console state. Restore stages both nodes and commits only on success; checksums detect accidental corruption, not authentication. Use trusted local state data. DIP/coin/service levels are host inputs and reapplied by the next frame. Shared RAM import/export is exactly 2 KiB; host chooses persistence path and policy.

Original-pair verification: 5 exact original pairs, 180 frames per pair, direct internal comparison and 60-frame state continuation per pair at 48 kHz; exact video, PCM and RAM. Both load orders and immutable in-memory/file lifetime, failed replacement, malformed input/state and cross-pair rejection tested. This does not establish electrical arbitration or complete gameplay. The desktop also supports paired TAS/rewind and four-port mapping.

## Combined NES 2.0 support (ABI 22)

`ciphernes_vs_dual_load_combined_image(handle, bytes, size)` and `ciphernes_vs_dual_load_combined(handle, path)` accept explicit mapper99.0 Vs. type5 combined images. Geometry: 64 or 48 KiB PRG, 16 KiB shared or 32 KiB separate CHR, or 48+8 KiB Mahjong. Sparse first PRG sockets are open bus. Type 5 rejects trainers, CHR RAM, miscellaneous ROMs, PAL, reserved PPU codes and extra/truncated data. Type 6 is described below. Legacy two-file exact identity path remains. Combined and split source identities differ; save states/movies/persistence are intentionally separate. Desktop command `--vs-dual-combined path` and `--vs-dual-combined-ui-test path frames`. Actual combined files are immutable in-memory source; caller may remove file after load.

## Raid type 6 and coin output (ABI 23)
Explicit combined NES2 mapper99.0 type6 accepts 40 KiB PRG and 16 KiB CHR, with actual 8 KiB secondary CPU program at E000-FFFF and absent secondary CHR. Synthetic verification only. ABI23: `ciphernes_get_vs_coin_line` and `ciphernes_vs_dual_coin_line` return 0/1 current electrical output latch level, or -1 invalid. Not host coin insertion counts or a mechanical meter total. Single-console v27 stores standalone latch; older states initialize it cleared. Paired VDS1 format unchanged.

## Automatic split-ROM selection

The desktop ordinary file load and explicit paired loader search the selected original’s directory for its verified partner using exact SHA-256 and byte count, not names or suffixes. Pair configuration and roles remain in `CipherNES_Core/vs_dual_profiles.h`. The partner must exist as a distinct verified original; manual selection remains available. No recursive or ZIP-member discovery. All five pairs tested from renamed secondary files with `--vs-dual-auto-ui-test`; missing, wrong and mutated companions rejected. See [verification history](VERIFICATION_HISTORY.md).
