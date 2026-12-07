# CipherNES v1.2.2 CP002 — compatibility and RGB VS PPU

Restored CP001 from the authoritative Drive source (2,013,649 bytes, SHA-256 `35482d08001735878e008b04b7ff0646f82569494f7a1ae236fc6b07879f9f45`). Verified the downloaded bytes before extracting. No GitHub actions or source merges. Local development, not a release.

## Implementation

- Added hardware DAC RGB palette tables for 2C03/2C05 and four RP2C04 variants; RGB grayscale masks the index, emphasis forces the respective channel, RGB timing does not skip the odd-frame dot. Implemented 2C05 swapped writes and documented status signatures. RC2C05-01 signature is not established and remains open bus.
- Scoped selection to the CP001 single-system VS mapper 99 profile. Explicit NES 2.0 PPU information wins; four known legacy stored-image CRC32/size identities supply omitted board metadata. Unknown profiles retain previous behavior. No ROM modification, game-code bypass or guessed global fallback.
- Added ROM-free `vs_rgb_ppu_test` for palette/model values, RGB emphasis/grayscale, timing, swapped registers, status signatures, metadata isolation and save-state roundtrip. API/state format stays 20/22; old cross-version real save states not explicitly tested.
- Added explicit `--pal` to startup probe and manifest timing field; no NROM core change.
- Hardware references: https://www.nesdev.org/wiki/PPU_palettes ; https://www.nesdev.org/wiki/PPU_variants ; https://www.nesdev.org/wiki/NES_2.0 ; https://www.nesdev.org/wiki/PPU_registers ; https://www.nesdev.org/wiki/Vs._System ; https://johnsarcade.com/nintendo_vs_ppu_info.php . Hardware data and behavioral facts, not imported emulator implementation code.

## Evidence and outcomes

Retrieved exact mapper 99 (43 images) and mapper 0 (1,878 images) archives from ROMDump; see private checkpoint `checkpoint_evidence/cp002_input_archives.sha256`. Ran all 43 mapper 99 images for 1,200 frames, all 120 previously unresolved primary mapper 0 images for 600 frames, and 7 NROM follow-ups for 1,200 frames (four additional controls). 167 distinct identities, 170 principal executions, 142 previously unresolved identities. Every input matched its original register SHA-256. 169 executions ran successfully; one previously known loader rejection (Mario 2001, missing trainer) remains. Exit success is not a visual pass. Fresh per-ROM runtime directories; default NTSC except explicit PAL follow-up. All five common sampled framebuffer hashes of 39/43 VS images matched CP001; four changed due to the scoped RGB profiles. Candidate output was visually reviewed; no screenshot or commercial ROM is bundled. Preliminary development executions are not included in the principal count.

| ID | Legacy stored CRC32 (49168-byte image where SMB) | Prior | Current | Evidence |
|---|---|---|---|---|
| M0099-000042 | 354be14c | GRAPHICS_FAIL | PASS | VS SMB RP2C04-0004 title |
| M0099-000038 | d1572992 | GRAPHICS_FAIL | PASS | VS SMB alternate RP2C04-0004 title |
| M0099-000039 | 024779e5 | GRAPHICS_FAIL | PASS (excluded) | VS SMB bad-dump-label alternate, RGB title |
| M0099-000025 | eb1edf13 | INCONCLUSIVE | PASS | Ninja Jajamaru Kun RC2C05-01 high-score/title and attract-mode play |
| M0000-001709 | — | INCONCLUSIVE | PASS (PAL) | Tank Demo PAL coherent display with explicit PAL, compared with NTSC sibling |
| M0000-001851 | — | INCONCLUSIVE | GRAPHICS_FAIL | YY-SMB2 alternate missing title tiles compared with two same-family controls; emulator defect not established |

Full exact SHA-256 identities and sample hashes: `CP002_STARTUP_RETESTS.csv`, original raw probe JSONL in private checkpoint `checkpoint_evidence/`. The PAL result is region-qualified; initial NTSC evidence is retained. Zero Pong V3 and other uncertain images remain inconclusive. Compatibility register changes are not a new full sweep or gameplay certification.

| Scope | PASS | GRAPHICS_FAIL | LOAD_FAIL | INCONCLUSIVE | Total |
|---|---:|---:|---:|---:|---:|
| Primary | 5082 | 52 | 18 | 701 | 5853 |
| Excluded | 3483 | 176 | 258 | 1013 | 4930 |

Primary startup rate 86.83%, up from 86.76%. 771 primary and 1447 excluded unresolved (2218 combined); 2081 of the remaining unresolved were not retested in CP002. All 10783 identities retained. The full outstanding queue and CP001/CP002 retest status are in `CP002_UNRESOLVED.csv` (archived privately).

## Accuracy and build

Clean Linux build and all 49 ROM-free regression executables passed (private checkpoint `checkpoint_evidence/cp002_final_regressions.log`). Final clean-build probe reran AccuracyCoin for 6,000 frames: exact reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147 reference). External diagnostic register unchanged: 227 PASS / 9 FAIL / 1 LOAD_FAIL / 55 UNVERIFIED; PAL and FDS registers unchanged. No full diagnostic sweep or interactive GUI/physical hardware acceptance.

## Remaining work

Investigate large MMC3/MMC1 groups (297/107 primary unresolved), smaller FFE and mapper clusters, remaining VS cabinet inputs/security/dual systems and unknown legacy metadata. Early RGB OAM and readback quirks are not complete. No unsupported title-specific patches. NROM demos, conversions and questionable dumps require intended-output references; use region-qualified checks. ROM archive retrieval details and checkpoint rules remain in the private development archive.
