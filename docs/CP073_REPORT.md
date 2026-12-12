# CP073 — CPU instruction classification optimization

## Provenance and changes
Continued only from CP072; checkpoint SHA-256 `7f518b9b7f4e166ee0472b3e2f6a419fee218d418ac7947571a229788a00e7cb` matched the previous independently verified Drive receipt. The outer manifest and all 748 source entries passed. CP072 reference working tree manifest was verified again and the reference benchmark executable was byte-identical to the packaged non-LTO binary. No GitHub changes, version/API/state format changes or ROM verdict promotions.

CPU lookup initialization now derives compact address-mode and special-operation tags from the existing canonical member-function pointers. The cycle executor, upcoming DMA bus classifier, interrupt polling conditions, fetch and accumulator operations use the derived tags instead of repeated member-pointer comparisons. Actual instruction handlers remain the original member-function-pointer dispatch; no changes to microcycle sequencing, timing or bus effects. Derived tags are not serialized. The test probe `tests/accuracy/cp073_cpu_cycle_probe.cpp` exercises all 256 opcodes in eight synthetic register/address/interrupt scenarios for sixteen CPU cycles each. The aggregate digest (CPU serialization, internal RAM, predicted bus address/write direction and observed CPU bus state) is identical: `ac6cfb5b7efa2aa9`. The probe is differential evidence, not an independent hardware correctness oracle.

## Fresh verification — non-LTO
Clean GCC 14.2.0 build; 65/65 assertion-enabled internal regression tests. Exact 147/147 AccuracyCoin reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` after 6,000 frames. All 292 primary diagnostic originals (60 frames each), all 16 PAL diagnostic originals (120 frames each) and 56 selected Mapper 1 commercial originals (120 frames each) matched CP072 for sampled RGB/composite frames, audio samples, frame clocks and serialized state. Eight cross-version state replay checks (four workloads, both directions) pass, with matching serialized state hashes per workload. These are bounded differential checks, not fresh full-length certification or a full commercial collection sweep. Original compatibility and accuracy verdicts unchanged: primary 237 PASS / 4 FAIL / 51 UNVERIFIED; commercial 9,525/10,783 PASS; PAL and FDS verdicts inherited. No FDS BIOS located in the active ROM extraction; no fresh FDS test claimed.

## Performance
Median of three paired 300-frame runs per workload, rotated ordering, pinned CPU 0, non-LTO portable builds in the same container. No fast-math or native processor flags. Identical framebuffer CRC, master clock totals and successful state round trips for every benchmark.

| Workload | CP072 FPS | CP073 FPS | Change |
|---|---:|---:|---:|
| MMC1 A12 | 185.361 | 187.309 | +1.05% |
| Dr. Mario | 174.002 | 186.001 | +6.90% |
| MMC3 scanline | 301.696 | 299.681 | -0.67% |
| AccuracyCoin | 218.707 | 229.619 | +4.99% |
| MMC5 | 164.936 | 180.290 | +9.31% |

Host variation is visible (especially Dr. Mario and MMC3); these are measured workload medians, not universal speedups or user-laptop results. Retain the candidate on the strength of exact differential gates and mostly favorable medians. Full commercial library testing, physical laptop timing, FDS testing, PGO and further bus/PPU dispatch work remain outstanding. No optimization involves skipped cycles or game-specific hacks.

## Default LTO release configuration
Clean LTO build (same GCC and portable flags) succeeded. Its 292 primary and 16 PAL exact-hash sampled differential comparisons matched the verified CP072 reference digests; 6,000-frame AccuracyCoin reproduced the exact reference SHA-256. Both binaries are packaged. No separate LTO performance measurement was made in this checkpoint, so the reported speedups are non-LTO only. The first documentation validation ran before the new report was written and failed its missing-link assertion; after adding the report the complete validator passed. No emulator defect resulted.
