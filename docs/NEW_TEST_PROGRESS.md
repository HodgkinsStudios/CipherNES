# Extended diagnostics — v0.4.1 development results

The [original baseline](NEW_TEST_BASELINE.md) was measured on the unchanged v0.4.1 source before the corrective changes. It remains a historical record. This report records targeted, independently verified follow-ups on the current development source; it does not constitute a new sweep of the full ROM library or a new universal accuracy percentage.

- [Current filename and SHA-256 register](NEW_TEST_CURRENT_FILES.csv) retains all 145 initial configuration runs plus six separately tested hardware configurations. It includes historical and current status, exact source archive identity, scenario and measured scope.
- [RAMBO-1 subtest follow-up](NEW_TEST_CURRENT_RAMBO_SUBTESTS.csv) retains all 65 individual authored checks alongside their baseline verdicts.
- [Original file/configuration and individual subtest registers](NEW_TEST_BASELINE.md) remain available without overwriting the original values.

## File/configuration results

| Outcome | Initial baseline | Current development |
|---|---:|---:|
| PASS | 44 | 52 |
| PASS_SCOPED | 17 | 37 |
| MATCH_NATIVE | 2 | 2 |
| FAIL | 9 | 3 |
| GEOMETRY_MISMATCH | 3 | 0 |
| LOAD_REJECTED | 4 | 1 |
| DEPENDENCY_UNMET | 19 | 0 |
| MANUAL_MEASUREMENT | 46 | 50 |
| TIMING_FOLLOWUP | 1 | 0 |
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

## Experimental measured NTSC timing qualification

The optional **System → NTSC CPU/PPU clock alignment** mode selects four explicit cold measured positions and keeps Legacy deterministic timing as the default. The actual tested scope is strict ordinary NROM/CNROM, NES-001 standard/absent controllers, and a separate explicit cold reference API for the supplied switch-level evaluator experiment. Unsupported media, conflicting hardware, timeline serialization, reset, rewind, TAS, cheats and recording are explicitly rejected rather than silently falling back. See [clock alignment](NTSC_CLOCK_ALIGNMENT.md).

| Independent previously unavailable phase configuration scope | Exact actual matches |
|---|---:|
| Authored clock-edge programs and elapsed power-on boot | 804/804 (201 per measured position) |
| Authored evaluator-stop reference marker and calibrated beam | 270/270 |
| Authored directed INC / INC,X | 8/8 |
| Supplied original console timing/raster programs | 20/20 |
| Authored CNROM bank latch | 4/4 (30,592 actual tile pairs) |
| **Previously unavailable phase configurations** | **1,106/1,106** |

The [phase result register](NEW_TEST_PHASE_RESULTS.csv) includes each exact fixture SHA and actual observed result. Independent actual original `2nd2006.nes` execution additionally matches all 36 phase/input-offset runs, 160/160 independently calculated t/v copy events and 80/80 authored staircase raster checks. The `INC2007Alignment.nes` G0 original and `RMW2007Test.nes` report PASS at all four measured positions. The three distinct original board-revision variants retain actual failures at all four and are deferred; [exact revision results](NEW_TEST_REVISION_RESULTS.csv). The supplied `scanline.nes` passes the four real leaked-coordinate patterns. Results on optional measured configurations are not substituted for the historical default observations.

An additional actual AccuracyCoin run of 6,000 frames in each measured position passed 147/147 with zero skips in all four. The previously observed independent NMI-at-vblank-end and stale sprite-shifter failures were resolved using actual stable bus select/clear aperture and the physical X-field load gate, verified through actual guest result bytes and counter traces. The 804 and 270 actual bytes remained identical after both corrections. No test-specific ROM identity, guest state, expected-answer table or revision-specific fallback influences the scheduler. These results are scoped digital and raster evidence; they do not imply perfect physical hardware, every board/mapper, or electrical/acoustic equivalence.

## Production validation

The qualified portable optimized Ubuntu production build passed 192/192 configured native regressions. Four original-cartridge-dependent and three separately scoped historical exclusions remain explicit. Actual 6,000-frame AccuracyCoin runs pass **147/147** in strict and compatibility-enabled-but-unlisted modes, including both optional RGB presentation controls. The canonical RAM SHA-256 is `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`; native RGB is `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`; configured presentation is `7e74ea965c342573bdd2bd4c1214325756ca9e23169fe8b79b6bc0b9b7767988`. The qualified desktop tests passed 68 clock-selection checks, 172 workspace, 37 extended-input, 29 Family BASIC, 52 external FM2/BK2, 72 console/controller, 13 virtual replacement and 33 game/11 NSF library checks. Firmware-dependent Game Genie testing requires supported user-supplied firmware and remains excluded. Physical monitor, controller, acoustic and alternate hardware-revision acceptance is separate.

## Unresolved and deferred scope

- The three remaining file-configuration failures are the original `INC2007Alignment_A.nes`, `INC2007Alignment_A10.nes` and `INC2007Alignment_B.nes` alternative physical board variants. They were actually run in all four measured positions and retain their terminal failures, for 12 separate deferred revision configurations. No alternate-chip/revision implementation is claimed or begun.
- Fifty authored physical/acoustic/manual-measurement cases remain unqualified. Sixteen separate audio aspects of digitally qualified cases are recorded without withdrawing scoped digital evidence or claiming physical sound fidelity. The [deferred scope register](NEW_TEST_DEFERRED_SCOPE.csv) lists exact filenames, hashes and authored criteria; it also retains the three alternate revisions and one unsupported geometry. No acoustic comparison or alternate revision development has begun in this development update.
- The fixed-aperture NROM fixture requesting 32 KiB CHR RAM remains a deliberate geometry load rejection, not a scored guest pass. The board has no physical extra bank selector.
- The historical 310-entry diagnostic register, 15,903-image startup compatibility register and 116 previously open expanded-sweep follow-ups remain unchanged. No new full-game compatibility sweep.

Version 0.4.1 remains a source-development version. The current source includes the qualified experimental timing implementation; no new release package has been published.
