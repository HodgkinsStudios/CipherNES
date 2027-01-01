<a id="cp161--copier-metadata-long-intro-verification-and-chr-damage-isolation"></a>
# Copier metadata, long-intro verification and CHR damage isolation

Base: CP160 full source SHA-256 `f22f3a7bfd5da706df1ef06d3796f70907e3df7b7334df0657b455998c71c88d`. Local development only; published v0.3.4 and GitHub main unchanged. 55 graphics failures at entry; 19 resolved, 36 remain. The 115 load failures and 628 inconclusive identities were not reclassified.

## Verified startup recoveries

- Ganbare Goemon 2 [hM04][b4] (M0000-000637): original header claims NROM with no trainer, but complete 512-byte executable trainer accesses Magic Card $43FE and uses PRG-to-CHR transfers. Exact size/header/SHA profile correctly declares mapper 6, 256 KiB PRG data and trainer. No bytes changed. All 128 KiB CHR-source bytes equal native VRC2 reference M0023-000018; only 125 PRG bytes differ, including deliberate zeroing of three publisher tilemap spans and copier bank-selection changes. Original profile reproduces all ten metadata-trial frame hashes, including responsive gameplay to frame 1800. Converted and native timing/positions differ; not claimed pixel-identical throughout.
- Lipple Island [hM02][b1] (M0002-000599): the apparent vertical stripes are a long curtain intro, not a graphics fault. Passive 30-second run: all ten sampled frame hashes exactly match both the matching mapper-2 conversion and native MMC1 original; completed title displayed at 900+ frames. Eight interactive frame samples match native; title/attract and story gameplay confirmed. Only one PRG bit differs from same-title passing conversion; retained unchanged and not evidence of a startup failure.

## Exact hardware profiles and remaining FFE issues

Four exact original identities now auto-configure: Goemon above; Cadillac M0002-000144 (mapper 6 rather than misleading UNROM); Garfield M0006-000037 (160 KiB program/graphics preload in PRG DRAM, not 128 KiB PRG plus 32 KiB fixed CHR; NES 2.0 mode 1 with 256 KiB physical DRAM); Quinty M0006-000080 (vertical initial nametable mirroring as on native board). Each exact original passes SHA/size/header matching and one-byte/truncated negative controls, and all four pass 180-frame deterministic audio/video state replay.

Garfield's title and initial gameplay are clear, with native framebuffer exact at samples 180, 300, 600 and 1200, but later black screens at frames 1500/1800 differ from the native run. Quinty's title and early stage are improved, but the stage develops horizontal pattern defects at frame 1200+. Both retain GRAPHICS_FAIL, not credited as resolved. No game-specific runtime logic or register bypass introduced.

## Proven defective input data

15 labeled bad originals have the exact entire PRG data of at least two distinct passing same-title identities, but missing distinct consensus graphics windows. For each, reference graphics windows of 256 bytes agree at the same CHR offset across references and are absent anywhere in the entire source file (including trailers). The evidence stores original/reference SHA-256, PRG hash, first absent-window SHA-256/offset, missing distinct nontrivial window counts, and fresh paired framebuffer hashes. Visual pairs exhibit actual graphic corruption, not merely different header names. Bank reordering or mirroring cannot create missing data. This covers Donkey Kong, two Racket Attack dumps, Snoopy, Street Cop, Hottaaman, Bugs Bunny, two Tecmo NBA, Zombie Nation, Heisei Tensai Bakabon, VS SMB and three Satomi Hakkenden dumps. The latter references differ in one CHR byte, so only agreed windows are counted. No data is taken from other images by the emulator.

Goemon [hM04][b5] is the exact 262,160-byte prefix of the complete FFE original, missing 512 terminal CHR-data bytes (331 nonzero). The complete reference CHR equals native cartridge CHR. This is verified truncation.

Cadillac [hM02][b1] is a proven defective *software conversion*, not a claim of physical dump decay. Its own stock trainer writes $B0 to $42FF, choosing horizontal mirroring, while the native CNROM game uses vertical. Correct FFE metadata alone reveals duplicated HUD and board corruption. In a private diagnostic only, changing the trainer immediate's D4 to select vertical made the pause framebuffer at frame 900 exactly equal native (14,837 differing pixels reduced to zero) and removed the visible later board corruption. Other differences include the converter's deliberately blanked publisher logo and timing. The original trainer is never patched by CipherNES. FFE register semantics: [NESdev Super Magic Card](https://www.nesdev.org/wiki/Super_Magic_Card) and [Mapper 006](https://www.nesdev.org/wiki/INES_Mapper_006). The diagnostic ROM is not included.

## Verification and cumulative totals

- 103/103 assertions-enabled ROM-free regressions completed successfully, including exact profile mutation checks.
- AccuracyCoin 6000-frame final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` exactly reproduces the verified 147/147 score.
- 192/192 unchanged control samples versus CP160; no changes to unrelated original identities.
- Local Linux build completed. Startup verification is not full-game certification. No ROMs, firmware, raw screenshots, modified ROMs, or private URIs in source archive.

**9,813 PASS; 36 GRAPHICS_FAIL; 115 LOAD_FAIL; 628 INCONCLUSIVE; 191 BAD_ROM; total 10,783.** 91.00% overall, 92.65% excluding proven defective originals. 779 active unresolved; 41 of the initial 77 graphics failures resolved (8 PASS, 33 proven damaged/defective). Actual new PASS count includes one long-intro correction, not an emulator fix.

[Verdicts](PROBLEM_SWEEP_CP161.csv) · [Damage proof](CP161_DAMAGE_EVIDENCE.csv) · [Comparison hashes](CP161_DAMAGE_REPLAY_HASHES.csv) · [FFE profiles](CP161_PROFILE_EVIDENCE.csv) · [Profile replay hashes](CP161_PROFILE_REPLAY_HASHES.csv) · [Lipple Island replay](CP161_LIPPLE_REPLAY_HASHES.csv) · [Control frames](CP161_CONTROL_FRAME_HASHES.csv) · [ROM-free regressions](CP161_REGRESSION_RESULTS.csv).
