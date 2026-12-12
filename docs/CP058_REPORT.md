# CP058 — CipherNES v1.2.3 final local release preparation

Parent CP057 archive: 12,568,578 bytes; SHA-256 `7d3471a34c839ffa661858120e2c9b51c80793589cd1c9845d8ccf4da431f719`. Local archive matches Drive metadata; all 81 manifest entries verified. CP057 remains the compatibility evidence baseline. No ROM verdict changes, GitHub operations, tag creation or release publication.

## Release contents

- Version 1.2.3, core API 20, game state format 23 retained. Core, frontend, test and asset file contents and all CSV records byte-identical to CP057.
- Complete register: 9,497/10,783 PASS (88.07%); 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 889 INCONCLUSIVE. Active unresolved 1,217; non-PASS 1,286. Unflagged-only reference 5,507/5,853 (94.09%). All original hashes, names, labels and stable IDs retained. CP055–CP057 sweep covered all 1,083 originally inconclusive images, with 194 startup passes in CP056–CP057; remaining ambiguous/unreviewed cases stay inconclusive.
- README and current documentation refreshed; historical checkpoint reports and machine-readable evidence retained. Restored executable permission on all 15 shell scripts lost in the previous source ZIP; no shell script content changes.
- Manual-only v1.2.3 GitHub Actions workflow retained; requires confirmation on main and refuses to overwrite an existing tag/release. Publication is not authorized by this preparation. Historical workflows retained unchanged.

## Fresh verification

- Host: Debian 13 x86-64 (not Ubuntu 24.04). Fresh non-LTO build and all 60 assertion-enabled ROM-free regression executables passed using `bash tests/build_all_regressions.sh` (exit 0). Non-LTO executable SHA-256 `a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8`, byte-identical to CP057 executable.
- Fresh default optimized O3/LTO Linux build succeeded. The initial temporary LTO build omitted the assets directory and failed to compile the frontend; restored assets and reran the complete build successfully.
- Independent public API probe on both builds: exact user-supplied AccuracyCoin ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; NTSC 6,000 frames, Start held 301–305, drain audio after each frame. Both final 245,760-byte framebuffers SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact 147/147 reference.
- Optimized binary SDL2 symbol test, 180-frame headless validation (API 20, state round-trip), and isolated Xvfb UI preview passed. This is a smoke test, not full GUI/audio/input or gameplay acceptance.
- Release documentation consistency, relative file links and source hygiene validated; shell syntax and executable permissions checked. Source staged only in a temporary Git repository with no remote; release archives contain no ROMs, BIOS, raw frames or private checkpoint rules. Public workflow still needs actual Ubuntu CI and user-authorized dispatch.

No new full commercial or external diagnostic sweep; CP057 compatibility and cumulative diagnostic verdicts remain unchanged. The 147/147 reference is an accuracy suite result, not a claim of perfect hardware accuracy or full-game compatibility. Physical hardware and legacy-state migration remain unverified. Local optimized binaries are not Ubuntu CI artifacts.
