# CP048 — program-data and legacy-header variant integrity

Parent CP047: 8,456,162 bytes, SHA-256 `3afa0ef4b2e93e2a72a5f784270da431f8ef9c0c22e2cc3b40f527adca4a8f6f`; all 21 manifest entries and both nested archive hashes verified. No GitHub changes. Version 1.2.3.

Indexed 10,210 exact ROM identities, including all 219 LOAD_FAIL originals. The exact-header audit selected six runtime controls from nine prefix-matched PRG-short originals. A second audit considered same-title/revision exact stored prefixes across compatible legacy headers (same nominal mapper, PRG size and trainer; mirroring/battery flags or dirty reserved bytes, and CHR counts only when program data is incomplete). Complete declared payload-prefix matching at offsets 0,15,16,17,528 flagged four originals, including two misleading cross-title matches; no override accepted. The 15 header-variant runtime controls and six PRG controls were tested for 900 NTSC frames with mode-4 input (eight-frame pulses every 80 frames, 120–759). The original was freshly rejected, and loaded control PRG/CHR bytes checked against stored bytes. Require >=4 distinctive absent 16-byte PRG blocks and >=16 accessed bytes, or >=16 distinctive missing CHR tiles with both plane bytes accessed; all qualified results have identical final framebuffer against uninstrumented controls in separate directories. These are observed cartridge accesses, not proof of instruction execution or rendered pixels. No original bytes modified, no padding or substitution.

15 additional BAD_ROM classifications (one exact-header PRG, 14 header-variant); Actual remaining: 204 LOAD_FAIL. No new startup PASS or production code edits. All 10,783 identities and non-status metadata preserved. PASS 9,144 (84.80%), GRAPHICS_FAIL 128, LOAD_FAIL 204, BAD_ROM 66, INCONCLUSIVE 1,241; 1,573 active unresolved, 332 active confirmed failures, 1,639 non-PASS.

| Original | Missing PRG bytes | Missing CHR bytes | Distinct missing blocks/tiles accessed |
|---|---:|---:|---:|
| Day Dreamin' Davey (U) [b1].nes | 28672 | 131072 | 285 |
| Baseball Star - Mezase Sankanou!! (J) [b2].nes | 49152 | 131072 | 172 |
| Darkwing Duck (U) [b3].nes | 92104 | 131072 | 525 |
| Faxanadu (U) [b2].nes | 32784 | 0 | 141 |
| Faxanadu (U) [b4].nes | 157276 | 0 | 614 |
| Ikari Warriors II - Victory Road (U) [b1].nes | 163856 | 0 | 1522 |
| Ultima - Exodus (U) [b2].nes | 4112 | 0 | 54 |
| Bugs Bunny Birthday Blowout, The (U) [b1].nes | 31944 | 131072 | 270 |
| Captain America and The Avengers (U) [b1].nes | 32784 | 131072 | 206 |
| Gold Medal Challenge '92 (U) [b3].nes | 0 | 32784 | 340 |
| Nakajima Satoru - F-1 Hero (J) [b2].nes | 0 | 61456 | 382 |
| Rockman 3 - Dr. Wily no Saigo! (J) [p1][b3].nes | 0 | 117948 | 397 |
| Simpsons, The - Bartman Meets Radioactive Man (U) [b2].nes | 0 | 127912 | 195 |
| Castlevania III - Dracula's Curse (U) [b2].nes | 65552 | 139264 | 323 |
| Wagyan Land 3 (J) [b4].nes | 0 | 131088 | 315 |

[PRG audit](CP048_PRG_AUDIT.csv) · [header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv). Fresh non-LTO build, 60/60 assertion-enabled regression executables, exact 6,000-frame AccuracyCoin reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`; original test hash `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`. No LTO, physical hardware or full game sweep. No new production fixes; the header comparisons do not establish that the remaining rejected files are intact.

Reproduce from CP047 with CP048 scripts and geometry probe copied in. Build using `CIPHERNES_LTO=0 bash build_ubuntu.sh`, generate trace sources via `python scripts/cp047_build_trace_sources.py /tmp/trace` and compile as in CP047 report. Compile `tests/accuracy/cp048_prg_geometry_probe.cpp` against all core objects; run `python scripts/cp048_prg_audit.py ROM_ROOT OUTPUT.csv WORK_DIR PLAIN_PROBE TRACE_PROBE GEOMETRY_PROBE`, then `python scripts/cp048_header_variant_audit.py ROM_ROOT OUTPUT.csv WORK_DIR PLAIN_PROBE TRACE_PROBE GEOMETRY_PROBE`. All paths must refer to restored exact original archives; do not distribute raw trace bytes or ROMs. Continue remaining loader failures, favor evidence-supported corrections and avoid repeating rejected trials without new evidence.
