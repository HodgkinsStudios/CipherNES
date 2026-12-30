# Extended diagnostics — v0.4.1 development results

The [original baseline](NEW_TEST_BASELINE.md) was measured on the unchanged v0.4.1 source before the corrective changes. It remains a historical record. This report records targeted, independently verified follow-ups on the current development source; it does not constitute a new sweep of the full ROM library or a new universal accuracy percentage.

- [Current filename and SHA-256 register](NEW_TEST_CURRENT_FILES.csv) retains all 145 initial configuration runs plus six separately tested hardware configurations. It includes historical and current status, exact source archive identity, scenario and measured scope.
- [RAMBO-1 subtest follow-up](NEW_TEST_CURRENT_RAMBO_SUBTESTS.csv) retains all 65 individual authored checks alongside their baseline verdicts.
- [Original file/configuration and individual subtest registers](NEW_TEST_BASELINE.md) remain available without overwriting the original values.

## File/configuration results

| Outcome | Initial baseline | Current development |
|---|---:|---:|
| PASS | 44 | 52 |
| PASS_SCOPED | 17 | 34 |
| MATCH_NATIVE | 2 | 2 |
| FAIL | 9 | 5 |
| GEOMETRY_MISMATCH | 3 | 0 |
| LOAD_REJECTED | 4 | 1 |
| DEPENDENCY_UNMET | 19 | 0 |
| MANUAL_MEASUREMENT | 46 | 50 |
| TIMING_FOLLOWUP | 1 | 1 |
| **Fixed configuration denominator** | **145** | **145** |

The register contains 135 distinct executable identities. Six additional home-console/adapter configurations, formerly unavailable, now pass their explicitly scoped virtual-controller tests; they remain outside the 145-run denominator. Two supplemental empty-connector scenarios also passed. File/configuration counts, separate guest subtests, repetitions and measured hardware-specific criteria have different denominators and must not be added together. A scoped digital pass does not establish acoustic, analog or physical hardware fidelity.

## Qualified improvements

| Area | Current observed result |
|---|---|
| NSF2 optional metadata | Three previously rejected supplied originals now load and pass their respective digital INIT, PLAY and IRQ protocols. EOF is accepted only for complete optional metadata; malformed/truncated chunks and missing required termination remain rejected. |
| Holy Mapperel | 34/35 actual generated fixtures pass their authored memory geometry and error words; 31/35 initially passed. Mapper 118 NES2 absent WRAM and explicitly declared 32 KiB banked CHR RAM for mapper 11 and 78.3 are corrected. All 12 genuine battery restart cases passed. |
| RAMBO-1 | Six actual originals, 65/65 individual guest checks, compared with 33/65 initially passing (14 failed, 18 dependent skips). Generic mapper 64/158 IRQ and bank logic retains the distinct 158 CIRAM wiring. Warm/cold reset, A12 filtering, delayed IRQ, latch/zero behavior and state continuation were qualified. Historical state v28 migration is supported, but cannot recover unrecorded historical internal phase. |
| Console controller I/O | Both original allpads and mapper 218 builds pass NES-101, HVC-001, Four Score and empty port tests (8 actual scenarios). Actual desktop route passed 72/72 including virtual SDL gamepads, independent player input, hot-unplug, configuration persistence, state replay and topology rejection. Default NES-001 remains unchanged. |
| Virtual cartridge replacement | All 19 previous dependencies now have genuine operational paths, not necessarily a fully passed diagnostic. N163 manual/automatic address controls pass the documented saturation behavior; 18 NROM audio test originals complete their authored control loops using authentic native-target virtual replacements. Actual desktop confirmation/cancel, safe boundary and state restriction checks passed. |
| VRC7 digital test-register control | Three actual native, NSF and virtual replacement originals pass the measured digital LFO/phase-control comparisons and 6,600 frame-end comparisons each. 18 within-frame reset/clear sequences were independently observed; 19,800 frame-end states match. The underlying approximate FM model remains; no acoustic or complete OPLL equivalence claim. |
| Sunsoft 5B | Seven originals pass independently calculated digital period, envelope/reset and continued-clock behavior over 28,863 measured frames. Six additional noise/sweep originals complete digital counter measurements without detected numerical discrepancies, but their analog criteria remain unmeasured. No change to 5B production code was needed for these observations. |
| N163 long-wave numeric controls | 12 authored length configurations, 3,782 numerical oscillator-control comparisons across native, NSF and virtual-replacement measurements, including 1,246 after genuine replacement. |
| Triangle length/linear controls | Two exact supplied originals pass 70,948 aggregate digital counter/control comparisons across 37 authored delays each. This is not an acoustic measurement. |
| NSF2 non-returning INIT | Two actual 600-frame runs of the exact supplied diagnostic each pass 2,400 digital scheduling/IRQ/vector comparisons. Its physical acoustic criterion remains unmeasured. |

See [home-console controller I/O](CONTROLLER_HARDWARE.md) and [virtual cartridge replacement](VIRTUAL_CARTRIDGE.md) for operation and supported boundaries. Author and hardware references include [Namco 163 audio](https://www.nesdev.org/wiki/Namco_163_audio), [VRC7 audio](https://www.nesdev.org/wiki/VRC7_audio) and [Sunsoft 5B audio](https://www.nesdev.org/wiki/Sunsoft_5B_audio). Audio-related diagnostic results are based on aggregate register, control-flow and counter observations, not exported sound, samples or waveforms.

## Production validation

The qualified portable optimized Ubuntu production build passed 189/189 configured native regressions. Four original-cartridge-dependent and three separately scoped historical exclusions remain explicit. Actual 6,000-frame AccuracyCoin runs pass **147/147** in strict and compatibility-enabled-but-unlisted modes, including both optional RGB presentation controls. The canonical RAM SHA-256 is `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`; native RGB is `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`; configured presentation is `7e74ea965c342573bdd2bd4c1214325756ca9e23169fe8b79b6bc0b9b7767988`. The qualified desktop tests passed 172 workspace, 37 extended-input, 29 Family BASIC, 52 external FM2/BK2, 72 console/controller, 13 virtual replacement and 33 game/11 NSF library checks. Firmware-dependent Game Genie testing requires supported user-supplied firmware and remains excluded. Physical monitor, controller, acoustic and alternate hardware-revision acceptance is separate.

## Unresolved and unqualified scope

- Five initial production diagnostic failures remain: the four original INC2007 alignment variants and the scanline diagnostic. Three INC variants expressly represent distinct hardware revisions. The separate `2nd2006.nes` nine-offset timing follow-up remains open.
- The 1,106 previously unavailable phase-specific configurations remain unqualified on the published production model. There is no new selectable CPU/PPU clock-alignment or PPU-revision implementation in this source update.
- The fixed-aperture NROM fixture requesting 32 KiB CHR RAM remains a deliberate geometry load rejection; the board has no hardware for the extra bank selection.
- Fifty physical/manual measurement cases remain unqualified; scoped digital results do not establish their acoustic/analog aspects.
- The historical 310-entry diagnostic register, the 15,903-image startup-compatibility register, and the existing 116 open follow-up cases remain separate and unchanged. This source update provides no new full-game compatibility sweep.

Version 0.4.1 remains a source-development version. This update does not create a release, tag or downloadable package.
