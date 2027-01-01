<a id="cp132--mmc1mmc3-archival-conversion-development"></a>
# MMC1/MMC3 archival conversion development

Baseline CP131 archive SHA-256 `a1fc24029549d8213a790e03e4f78b9751aace03f5d7df46c0c6e0312eea40eb`; source archive integrity verified. Version 1.3.2 unchanged.

Reassembled MMC1 (57,898,142 bytes) and MMC3 (79,864,745 bytes) archives; matched every extracted original against the SHA-256 register: 2,756 and 2,601 identities respectively. Replayed 23 unlabelled mapper-1 problem originals and 28 unlabelled mapper-4 problem originals for 600 frames with repeated Start pulses and ten captures; all completed. Replayed all 23 MMC1 candidates with explicit zero RAM. No MMC1 verdict change. No full-collection recertification.

Four private header-only experiments explicitly selected the existing mapper 100 for trainer-bearing conversions (M0004-000533, M0004-000866, M0004-000054, M0004-001292). Family Pinball and Jarinko Chie remained stalled. Ai Sensei reached recognizable name entry; Minelvaton Saga reached its recognizable title/menu. Added only the latter two exact full-image SHA-256, header and length matches to `LegacyMmc3ConversionProfiles.h`; no general mapper/CPU/PPU change. Untouched originals automatically routed to mapper 100 and matched all ten samples each against the explicit experimental headers. No claim of physical board identification, full gameplay or full graphics fidelity. Existing savestates for these two originals should be restarted. Original files and labels remain unchanged. See [verdicts](PROBLEM_SWEEP_CP132.csv) and [frame digests](CP132_REPLAY_EVIDENCE.csv).

Investigated unlabelled MMC1 loader failures: 24-in-1 [a4] lacks its declared CHR, Mega Man Plus V1.0 is 496 bytes shorter than declared PRG, RoadBlasters [a1] is 11,083 bytes shorter than declared payload. Retained LOAD_FAIL; no missing bytes fabricated. Chinese translation variants have 18 PRG banks (non-power-of-two geometry); a supported banking interpretation is not yet established. No damage reclassifications.

Counts: 9,750 PASS, 95 GRAPHICS_FAIL, 187 LOAD_FAIL, 667 INCONCLUSIVE, 84 BAD_ROM; 10,783 original identities; 949 active unresolved; 90.42% overall, 91.13% excluding confirmed damage. Another 63 PASS identities needed for 91% overall.

## Final verification

Fresh baseline non-LTO desktop build passed, followed by incremental cartridge recompile and desktop relink. All 101 isolated ROM-free regression executables passed on both baseline and final core (assertions enabled in test translation units). AccuracyCoin final 6,000-frame SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` exactly matches the documented 147/147 reference. Full physical GUI, PAL/FDS diagnostics, LTO, full game completion and whole-collection replay remain unverified in this pass. Existing historical diagnostic counts preserved.

Clean-runtime repeat: each original was replayed with the baseline core, explicit experimental header, and final automatic profile in its own empty working directory. All six runs completed; each final matched its experimental ten samples and differed from its baseline. This rules out shared working-directory battery saves as the cause of the two new verdicts. Initial broad exploratory runs used a shared working directory and are retained only as exploratory evidence. Per-test results: [ROM-free regression ledger](CP132_REGRESSION_RESULTS.csv).
