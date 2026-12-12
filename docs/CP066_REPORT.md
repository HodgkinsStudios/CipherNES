# CP066 — Optional NTSC composite and original diagnostic failure retest

Parent CP065 archive SHA-256 `328d0fe1a867301ae49abc3732c83437a08c11454f7cdcf12fdd7fe169099974`, ZIP integrity, outer checksums and source manifest verified. Local v1.2.3, API 20/state 23 unchanged; no GitHub changes. Fresh Linux non-LTO build.

## Production change

Optional experimental 2C02 composite waveform decoder captures original PPU palette/emphasis codes and phase on visible pixels, integrates luma and demodulates chroma. Native RGB framebuffer remains unchanged, capture is opt-in, unsupported PAL/VS or incomplete frames use RGB fallback. Saved master clock reconstructs presentation phase without changing serialized state format. Core API additions: `ciphernes_enable_composite_video`, `ciphernes_get_composite_framebuffer`. Linux CLI `--video=composite` selects presentation/capture; `--video=rgb` is default. Frontend compiled but no interactive desktop certification. Signal filtering, voltage and emphasis are approximations; no calibrated physical capture or analog fidelity claim. Reference: https://www.nesdev.org/wiki/NTSC_video ; original TV diagnostic author criterion https://www.nesdev.org/wiki/Emulator_tests .

## Nine originals and controls

| ID | Diagnostic | Default | Supported profile | Evidence |
|---|---|---|---|---|
| 126 | MMC3 rev A | FAIL | PASS alternate | Exact prior reference; rev B control opposite. |
| 133 | MMC6 | FAIL #3 | PASS alternate | Result 0 stable 30 frames. |
| 139 | MMC3 alt | FAIL #2 | PASS alternate | Result 0 stable 30 frames. |
| 183 | LINUS.NSF | FAIL | FAIL | All 45 tracks silent, one PLAY call/return; CP025 incorrect PLAY address $9A8B vs $9A7B evidence. Original unchanged. |
| 233 | test28 | FAIL #2 | FAIL | Original result reproduced; CP065 inverted branch evidence. Fresh exhaustive 1,572,864 synthetic bank combinations pass. No altered ROM scored. |
| 290 | StarsSE | FAIL | FAIL | 15,904 IRQ handler entries, 0/240 scroll, 0 nonzero PCM; diagnostic-only $4017 inhibit restores 240/240 scroll, 199/240 changed frames and 180,018 nonzero PCM. No production workaround. |
| 293 | NEStress | FAIL | FAIL | Stale sprite hit at frame 242, vblank dot 93, status $40; dependent OAM setup. Exact physical reference remains unavailable. |
| 295 | TV pass/fail | FAIL | PASS composite | Original hash, 320 frames, Start held 120–124; authored flickering lettering visually verified. |
| 307 | nested TV pass/fail | FAIL | PASS composite | Distinct original hash, same method. |

The three alternate IRQ profiles were previously supported; no new promotion for them. Identical legacy headers do not specify silicon revision. Two original TV scoped PASS verdicts are new; default RGB outcomes stay FAIL. No test-specific core behavior. Other four unresolved on intended profiles; probable test/ROM issues are not definitive physical-hardware certifications. No ROMs/BIOS/raw framebuffer data distributed. See CP065 and CP025 for older diagnostic-only trials. Further references: https://www.nesdev.org/wiki/MMC3 ; https://www.nesdev.org/wiki/Action_53 ; https://github.com/pinobatch/little-things-nes/tree/master/test28 .

## Verification

16 fresh profile/control runs, including AccuracyCoin. 61/61 assertion-enabled ROM-free regression executables PASS; new composite regression tests phase/crosstalk, colors/emphasis, timing/native capture isolation, state replay and fallback. Exact native AccuracyCoin reference `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, 6000 frames, 147/147. The 320-frame TV probe records separate native and decoded hashes at nine selected frames each; the cropped comparison depicts original frame 150 (295) and frame 180 (307). Reproduce after non-LTO build via `python3 tests/accuracy/cp066_retest.py /path/to/extracted/test-roms /private/output`; outputs are private and not packaged. All tested ROM hashes checked against the register.

Primary NTSC register: 230 PASS, 7 FAIL, 0 LOAD_FAIL, 55 UNVERIFIED (292 total); 230/237 (97.05%) scored, with composite scopes explicit. Strict default count 228/237; including all three previously supported alternate-profile outcomes gives 233/237 (98.31%). Not full hardware accuracy. PAL 11 PASS, 1 FAIL, 4 UNVERIFIED; FDS 2 PASS; commercial 9525/10783 (88.33%), all inherited, not freshly rerun. No full diagnostic sweep. Next investigate independent NEStress hardware evidence and PAL NMI timing, validate analog model against independent physical captures, and work through 55 unverified originals. Never promote corrupted or modified diagnostic images as original passes.

Evidence: [diagnostic runs](CP066_DIAGNOSTIC_RETESTS.csv), [TV frame hashes](CP066_TV_FRAMES.csv), [regressions](CP066_REGRESSIONS.csv), [AccuracyCoin](CP066_ACCURACYCOIN.log).

Packaged frontend headless smoke: same original TV ROM, 180 frames in each mode, identical master clocks 16081473, native CRC32 217D29DC, audio counts and 23383-byte state; both state round-trips PASS. Saved PNG hashes differ, confirming actual display/capture selection. Desktop interaction not certified. Executable SHA-256 `2fcd33a3b19174c2a4bf7c6d8b58fbd23864a11304ecd5d059bd40618799ac72`.
