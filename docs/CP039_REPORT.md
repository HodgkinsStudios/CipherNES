# CP039 — VS VRC1 hardware and graphics verification

Parent CP038 verified SHA-256 `f2f75a8e18465f102a2026756311060be68a3f62368ae3a1d9e7476b2f78c2f7` and all 14 manifest entries. Local development only, version 1.2.2.1 unchanged. No GitHub changes. All 10,783 ROM identities retained.

## Results

9,116 PASS (84.54%), 156 GRAPHICS_FAIL, 270 LOAD_FAIL, 1,241 INCONCLUSIVE, 1,667 unresolved. Four original graphics failures verified as startup PASS (not hardware repairs); no load or inconclusive changes. 74 original graphics probes, seven final input probes, seven metadata/control trials, 17 rejected CHR initialization experiments and four VRC1 diagnostic trials. Original data unchanged. The four promotions and residual defects are in CP039_STARTUP_RETESTS.csv. Startup PASS is a usable title/menu/equivalent, not full gameplay or defect-free rendering. Urban Champion control hashes differed 0/15; no exact-control claim.

## Hardware changes

Mapper 75/151 VRC1 gets optional mirrored 2 KiB arcade RAM and existing VS motherboard four-screen, RGB PPU and idle cabinet inputs, activated only by explicit NES 2.0 single-system metadata, submapper 0, hardware type 0, supported PPU, 2 KiB volatile PRG RAM and no battery/trainer. Home and legacy modes unchanged. Tests cover 16,384 mirrored read checks, bank behavior, state roundtrip and exclusions for unsupported configurations. No legacy Goonies override. Four temporary header-only trials preserved original PRG/CHR; [o1] payload matches both published set E SHA-1s and reports ROM 1 OK / ROM 2 OK. Mapper98 [b2] reports ROM 1 OUT / ROM 2 OK and differs in both hashes from set E; retains LOAD_FAIL. Other trial self-tests not sufficient to promote. Sources: https://data.spludlow.co.uk/mame/machine/goonies ; https://www.nesdev.org/wiki/VRC1 ; https://www.nesdev.org/wiki/Vs._System . No coin/DIP/service or physical hardware certification.

## Namco conversions

Trainer-bearing hM04 images contain executable 6502 routines and patched PRG calls, so ordinary Namco remapping is not justified. 36 complete images reproduced all 512 trainer bytes at $7000–$71FF on hard reset, 17 rejected as invalid; synthetic MMC3 test covers trainer copy, hard/soft reset and RAM protection. Experimental contiguous CHR-ROM power-on initialization changed output but yielded no clean startup on 17 trials; discarded. Ganbare Goemon trial also rejected. No global trainer changes or runtime hacks.

## Regression evidence and limitations

Fresh Linux build; final 60/60 ROM-free tests compiled and passed in isolated clean directories. Intermediate rerun reused old fixture save files and failed an MMC5 WRAM assertion; all 60 rerun from clean directories and passed. Fresh 6,000-frame AccuracyCoin matches reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147). No full sweep, full gameplay, physical hardware, GUI, cabinet controls, independent audio fidelity or save-state migration certification. CP038 full loader evidence retained; CP039 targeted Goonies investigation appended. CP035 inconclusive queue untouched. No copyrighted ROM/BIOS, raw frames, or PCM in checkpoint.

## Next

CP040: prioritize remaining 426 confirmed failures, especially independently reproducible board defects and unresolved trainer conversions; trace patched bank-switch routines, validate on reference cores, investigate Crawlin geometry without padding. Preserve all 1,241 inconclusive cases until requested. Keep explicit VS profile separate from legacy identification; investigate cabinet input and exact payload identity before proposing any legacy mapping. Retain previous failed trials. Verify baseline and every checkpoint manifest.
