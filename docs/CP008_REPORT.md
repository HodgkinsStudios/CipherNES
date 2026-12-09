# CipherNES CP008 — local post-release development

Authoritative parent CP007 source SHA-256 `22a4bc16c0cabeca771980cd385f080343eab760abdc30a332a987ee502d0491` verified locally; ZIP integrity verified. Five available CP007 files matched the checksum list; three separately stored CP007 logs were not locally available, not needed to restore source. No GitHub actions or changes. Version remains 1.2.2 as directed by handoff. Linux headless build succeeded; no physical GUI/peripheral acceptance.

## Implementation

- MMC3 constructor retains 16-bit cartridge counts; PRG/CHR counts use full-width arithmetic rather than wrapping at 128 16KiB banks or 256 8KiB CHR banks. Standard six-bit PRG register mask retained; oversized legacy mapping uses the existing eight-bit register extension and full-width fixed indices. This is a legacy-extension consistency fix, not physical support for oversized genuine MMC3 boards. Existing saved four-byte cached PRG fields remain; full-width cache recomputed after load. Old state compatibility is synthetic only.
- MMC6 CPU direct and debugger peek paths now share the const RAM-half decode; zero driven when other half readable, otherwise undriven. Added all 16 high-nibble protection combinations against live/peek results. Normal IRQ profiles unchanged.
- Expanded existing mapper regressions to test PRG bank counts 6 through 512 16KiB banks (selected cases), large CHR count, fixed banks and save-state roundtrip. Full 53/53 ROM-free executables passed.

## Evidence

Baseline and candidate 6000-frame NTSC AccuracyCoin exact SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`; 147/147. Nine additional diagnostic images, 13 profile combinations each on both builds (26 executions); matching protocol output and native framebuffer hashes. Revision A, MMC6 and alternate MMC3 tests fail default but pass alternate; revision B passes default and fails alternate. Mapper 28 failure #2 remains unchanged; no speculative bus conflict override. External register retains 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292 NTSC-focused); PAL/FDS unchanged.

17 SHA-256 matched primary mapper-4 problems from reassembled existing ROMDump archive; 1800 frames each with repeated Start, explicit PAL for E images, isolated homes; 34 executions. All 510 captured native framebuffer samples matched CP007 (30 per ROM). Five promotions are verification gains, not demonstrated core-caused fixes: F-117A Stealth Fighter (USA), two God Slayer Japanese images, two Hunt for Red October regional images (Europe PAL, USA NTSC). Four existing conversion graphics failures reproduced; twelve remaining entries retain original status. Crystalis prototype stripes and Bugs Bunny prototype static output warrant investigation. Golgo 13 and Kabuki variants still in lengthy cinematic; no promotion. Exact hashes and observations in CSVs. No ROM binaries or commercial screenshots bundled.

Primary register: 5317 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 468 INCONCLUSIVE = 5853 (90.84%). 536 primary unresolved, 1447 excluded unresolved; excluded counts unchanged. Mapper 4 unresolved 176 (158 inconclusive, 15 graphics, 3 load). Overall 1983 unresolved including exclusions. 17 targeted images tested, 12 remain unresolved. No complete resweep or gameplay certification. Release v1.2.2 official GitHub remains unchanged (5312 at release).

## References

NESdev MMC3: https://www.nesdev.org/wiki/MMC3 ; Action 53: https://www.nesdev.org/wiki/INES_Mapper_028 . Revision-specific test results retained separately; no guess-based profile changes.

Next: trace MMC3 conversion CHR address/mode differences; investigate mapper 28 test program vs documented hardware and independent reference; extend long cinematic runs, continue remaining specialist mapper groups. Preserve exact-hash evidence and region choices.
