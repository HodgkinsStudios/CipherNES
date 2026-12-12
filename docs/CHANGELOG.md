# CipherNES release notes

## v1.3

- Complete desktop visual refresh: compact six-menu shell, system fonts, light/dark/system appearance, unified preferences, two-port controller configuration and redesigned specialist tools/NSF player. All 77 existing menu commands retained.
- File → Import Game Genie ROM; same verified image validation and install location.
- Default generated runtime files and temporary ZIP extraction under `~/.local/share/HodgkinsStudios/CipherNES/`; preserve existing saves/settings and explicit output overrides.
- Primary diagnostics: 237 PASS, 5 FAIL, 50 UNVERIFIED (97.93% scored); PAL 14 PASS, 1 FAIL, 1 UNVERIFIED; FDS 2 PASS (inherited). Three new PAL scoped passes and one confirmed MMC5 failure since the v1.2.3.1 verification baseline.
- Historical startup compatibility 9,525/10,783 (88.33%); 116 graphics failures, 191 load failures, 81 BAD_ROM, 870 inconclusive. Not a fresh full ROM sweep.
- Retains API 20, save-state format 23, low-level emulation and the preceding performance optimizations. Linux x86-64 source and binary release packages; manual publication workflow only. [Verification and limitations](CP078_REPORT.md).

### Desktop interface redesign

- New system-font desktop styling, light/dark themes, compact six-menu shell, unified preferences, controller tabs, restyled specialist tools and NSF. Existing core and ROM registers unchanged. [Report](CP077_REPORT.md).

### MMC5 scanline ruler investigation

- One exact original MMC5 diagnostic confirmed FAIL; 237 PASS/5 FAIL/50 UNVERIFIED primary. The experimental mapper correction was rejected after a long-repeat regression failure. No production changes. All 51 remaining original identities available and hash matched. [Report](CP076_REPORT.md).

### PAL window-family raster verification

- Three PAL window-family original diagnostics verified against the source raster table; PAL 14 PASS, 1 FAIL, 1 UNVERIFIED. Primary, commercial and FDS results retained. No core or frontend changes. [Report](CP075_REPORT.md).

## v1.2.3.1

- 28 additional verified startup passes since v1.2.3: 9,525/10,783 (88.33%); 81 confirmed BAD_ROM, 116 graphics failures, 191 load failures, 870 inconclusive.
- Primary diagnostics: 237 PASS, 4 FAIL, 51 UNVERIFIED; 98.34% of scored files on intended supported profiles. PAL 11 PASS, 1 FAIL, 4 UNVERIFIED; FDS 2 PASS (inherited).
- Optional experimental NTSC composite output and automatic verified legacy MMC3 IRQ profile selection, with manual override.
- Exact-output PPU decay, composite caching, rewind compression, mapper PRG caching and CPU decode optimizations. Portable LTO default; no fast-math or skipped hardware cycles.
- AccuracyCoin exact 147/147 reference, 65 ROM-free regressions, bounded differential evidence; full commercial and physical hardware retesting outstanding. API 20 and state format 23 unchanged.
- Linux x86-64 binary and source ZIPs with checksums, explicit manual release workflow. [Verification and limitations](CP074_REPORT.md).

### CPU decode optimization

- Predecoded CPU address-mode and special-operation tags; original cycle handlers retained. [Report](CP073_REPORT.md).

### Mapper PRG optimization and LTO

- MMC1 PRG window cache for both A12 levels; MMC3 direct PRG slot lookup. 65 fresh ROM-free regressions and exact AccuracyCoin, with 292 primary, 16 PAL and 56 selected Mapper 1 original differential comparisons. [Report](CP072_REPORT.md).

### PPU, composite and rewind optimization

- Lazy PPU open-bus decay, exact composite decode/cache and lossless rewind optimization; 292 primary and 16 PAL exact comparisons, 64 regressions and exact AccuracyCoin. [Report](CP071_REPORT.md).

### Unverified diagnostic sweep

- Four scoped diagnostic promotions after all 55 unverified originals were exercised. No production core changes. 63/63 regressions, exact AccuracyCoin. [Report](CP070_REPORT.md).

### Automatic MMC3 IRQ profile selection

- Exact SHA-256 legacy Mapper 4 IRQ-profile fallback for three verified original diagnostics; preserve explicit metadata and manual overrides. Fresh 18/18 automatic MMC3 diagnostic passes, 63/63 regressions and exact AccuracyCoin. [Report](CP069_REPORT.md).

### MMC3 and MMC6 hardware profiles

- NES 2.0 explicit MMC6 alternate IRQ selection; session-wide `--mmc3-irq=auto|nec|sharp` for desktop and headless. Three original profile-specific diagnostic passes, 233/237 scored on intended profiles. Fresh 63/63 regressions and exact 147/147 AccuracyCoin. [Report](CP068_REPORT.md).

### NEStress and Stars SE investigation

- NEStress and Stars SE legacy investigation; original failures retained, new hardware-contract regression. [Report](CP067_REPORT.md).

### Experimental NTSC composite output

- Optional experimental NTSC composite decoder based on PPU color, emphasis and signal phase; default RGB unchanged, PAL/VS fallback, deterministic saved-clock phase. Two original TV diagnostics now PASS in composite mode. 61/61 fresh regression tests and exact 147/147 AccuracyCoin. [Report](CP066_REPORT.md).

Prepared and published release entries are listed newest first. Historical development evidence is retained in expandable sections and the [verification history](VERIFICATION_HISTORY.md). See [GitHub Releases](https://github.com/HodgkinsStudios/CipherNES/releases) for downloadable artifacts.

### Diagnostic failure audit

- One original diagnostic register PASS, inherited signature-only correction confirmed by audio and START interaction; 228/292 primary diagnostic files PASS. Expanded Mapper 28 regression, 147/147 AccuracyCoin and 60/60 regression tests. No production change. [Report](CP065_REPORT.md).

### MMC1 interactive retests and missing-data evidence

- Four verification-only MMC1 startup passes and one confirmed missing-data original. No hardware changes. [Report](CP064_REPORT.md).

### MMC1 paired startup and CHR integrity

- Three verification-only MMC1 startup passes and eight confirmed damaged originals. No hardware edits. [Report](CP063_REPORT.md).

### MMC1 confirmed-failure investigation

- README presentation refresh and MMC1 confirmed-failure investigation; two damaged originals classified BAD_ROM, no startup gains or hardware changes. [Report](CP062_REPORT.md).

### NROM metadata repairs and integrity evidence

- Repair two legacy NROM metadata identities: duplicated PRG geometry and fixed nametable mirroring. No original ROM edits or API/state/version changes. 9,518/10,783 startup passes; 125 graphics failures, 200 load failures, 70 BAD_ROM, 870 inconclusive. [Report](CP061_REPORT.md).

### Paired and extended startup retests

- 15 verification-only startup gains; 9,516/10,783 (88.25%); 870 inconclusive. No version or hardware changes. [Report](CP060_REPORT.md).

### Extended startup retests

- Four verification-only startup gains; 9,501/10,783 (88.11%); 885 inconclusive. No version or hardware changes. [Report](CP059_REPORT.md).

## v1.2.3

Release candidate includes verification record 57 compatibility evidence and verification record 58 release preparation. The headline rate counts every original ROM identity. Compared with verification record 44 (the initial v1.2.3 release preparation), 353 additional startup passes have been verified and 69 original files have been classified BAD_ROM. These include verification-only gains; not every change is an emulator fix.

- Full collection: **9,497/10,783 PASS (88.07%)**; 128 graphics failures, 200 load failures, 69 confirmed BAD_ROM and 889 inconclusive (1,217 unresolved; 1,286 non-PASS).
- **Inconclusive sweep (completed executions):** full inconclusive execution sweep complete; 1,083/1,083 original-hash executions recorded, 182 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP057_REPORT.md) · [startup evidence](CP057_SWEEP_STARTUP.csv) · [sweep queue](CP057_SWEEP_QUEUE.csv).
- **Inconclusive sweep (interim results):** full inconclusive sweep in progress; 661/1,083 original-hash executions recorded, 12 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP056_REPORT.md) · [startup evidence](CP056_SWEEP_STARTUP.csv) · [sweep queue](CP056_SWEEP_QUEUE.csv).
- **Multi-mapper inconclusive retests:** 67 inconclusive originals verified PASS (35 exact-image pairs and 32 direct visual startup retests); no production changes. [Report](CP055_REPORT.md) · [paired evidence](CP055_PAIRED_STARTUP.csv) · [direct evidence](CP055_DIRECT_STARTUP.csv).
- **MMC3 exact-image retests (fourth series):** 36 inconclusive MMC3 originals verified PASS with exact declared-image controls; 650 matching sampled frame pairs across 47 paired runs. No production changes. [Report](CP054_REPORT.md) · [startup evidence](CP054_PAIRED_STARTUP.csv) · [remaining pair queue](CP054_REMAINING_PAIR_QUEUE.csv).
- **MMC3 exact-image retests (third series):** 17 inconclusive MMC3 originals verified PASS with exact declared-image controls; 530 matching sampled frame pairs across 31 paired runs. No production changes. [Report](CP053_REPORT.md) · [startup evidence](CP053_PAIRED_STARTUP.csv) · [remaining pair queue](CP053_REMAINING_PAIR_QUEUE.csv).
- **MMC3 exact-image retests (second series):** 18 inconclusive MMC3 originals verified PASS with exact declared-image controls; 410 matching sampled frame pairs across 27 paired runs. No production changes. [Report](CP052_REPORT.md) · [startup evidence](CP052_PAIRED_STARTUP.csv) · [remaining pair queue](CP052_REMAINING_PAIR_QUEUE.csv).
- **MMC3 exact-image retests (first series):** 20 inconclusive MMC3 originals verified PASS with exact declared-image passing controls, 470 matching sampled frame pairs across 29 paired runs (600 or 1,800 NTSC frames). No production changes. [Report](CP051_REPORT.md) · [startup evidence](CP051_PAIRED_STARTUP.csv) · [remaining exact-image queue](CP051_REMAINING_PAIR_QUEUE.csv).
- **Interior CHR deletion and FDS diagnostics:** one exact interior CHR deletion confirmed (54 bytes, shifted accessed graphics data); both separate FDS IRQ diagnostics passed all 21 displayed cases using verified user-supplied BIOS. 9,145 PASS, 200 LOAD_FAIL, 69 BAD_ROM; no production code changes. [Report](CP050_REPORT.md) · [deletion audit](CP050_INTERNAL_DELETION_AUDIT.csv) · [FDS diagnostic evidence](CP050_FDS_IRQ_EVIDENCE.csv).
- **FDS startup and shortage evidence:** verified one FDS startup and initial gameplay using independently checksum-verified user-supplied firmware; two further exact-prefix runtime-backed BAD_ROM classifications. 9,145 PASS, 201 LOAD_FAIL, 68 BAD_ROM; no production code changes. [Report](CP049_REPORT.md) · [shortage audit](CP049_SHORTAGE_AUDIT.csv) · [FDS evidence](CP049_FDS_EVIDENCE.csv).
- **PRG and header-variant integrity:** 15 additional confirmed missing-data originals; nine exact-header PRG candidates screened (six runtime traces) and 15 header-variant control traces. 66 cumulative BAD_ROM, 204 LOAD_FAIL; no production code changes or startup gains. [Report](CP048_REPORT.md) · [PRG audit](CP048_PRG_AUDIT.csv) · [header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv).
- **Bank-aligned CHR integrity:** 14 additional BAD_ROM verdicts using observed missing CHR tile reads in complete exact-hash controls. No emulator code changes or startup promotions. [Report](CP047_REPORT.md).
- **Trainer-tail integrity classification:** eight trainer-bearing originals confirmed truncated, 73 fresh rejection checks; no emulator code changes or startup promotions. [Report](CP046_REPORT.md).
- **Loader integrity classification:** exact-hash structural audit of all 270 former loader failures; 29 proven truncations, no emulator code changes or startup promotions. [Report](CP045_REPORT.md). All exact ROM identities retained; unflagged subset 5,490/5,853 (93.80%), up 30 since the v1.2.2.1 release baseline. The denominator expansion is not a claim of new hardware fixes.
- Board and loader improvements from verification record 29–verification record 43 include exact NROM, MMC3 variants, MMC5 ETROM, Namco 175/340 and other identity corrections, VS VRC1 motherboard and trainer behavior, corrected Sunsoft-1 CHR banking and scoped VS RGB PPU profiles. Verification gains are distinguished from actual repairs in the reports below.
- API 20 and game state format 23 retained. AccuracyCoin 147/147 and 60/60 ROM-free regressions retained. Experimental PAL/Dendy and partial VS coverage remain scoped; no full-game or diagnostic re-sweep claimed.
- **v1.2.3 release verification:** fresh non-LTO and optimized LTO builds, exact AccuracyCoin reference on both, all 60 ROM-free regressions, release documentation and packaging validation. [Report](CP058_REPORT.md).
- **Initial v1.2.3 release verification:** version synchronization, documentation validation, Linux packaging and manually dispatched release workflow; prepared locally, not published by this verification record. See [release verification](CP044_REPORT.md).

### Development evidence since v1.2.2.1

- **VS derivative metadata:** two exact original SHA-256 VS RGB PPU profiles corrected, shared existing SHA-256 helper; no startup promotions. Thirteen graphics and nine additional loader investigations; fresh 60/60 regressions and exact AccuracyCoin. [Report](CP043_REPORT.md).
- **Sunsoft-1 hardware correction:** corrected mapper 184 upper CHR bank selection and prior state decoding. Five verification-only graphics passes; 9,144/10,783 (84.80%). All 60 regressions and exact AccuracyCoin preserved. [Report](CP042_REPORT.md).
- **Extended interaction and metadata trials:** seven graphics failures verified PASS through extended paired input tests; 9,139/10,783 (84.75%). All 270 loader failures reproduced; fresh 60/60 regressions and exact AccuracyCoin. No production emulator changes. [Report](CP041_REPORT.md).
- **Cartridge structure and reference comparison:** 16 graphics failures repaired through exact stored-image metadata, including 11 Namco 175/340 profiles; 9,132/10,783 (84.69%). Fresh 60/60 regressions and exact AccuracyCoin. Regenerated mapper and problem summaries and expanded documentation checks. [Report](CP040_REPORT.md).
- **VS VRC1 motherboard:** four graphics verification gains, explicit NES 2.0 VS VRC1 motherboard profile and trainer tests; 9,116/10,783 (84.54%), 60/60 regressions, exact AccuracyCoin. [Report](CP039_REPORT.md).
- **Loader and startup retests:** 15 previously failing ROMs now PASS through exact metadata repairs. 9,112/10,783 (84.50%); 60/60 regressions and exact AccuracyCoin. [Report](CP038_REPORT.md).
- **Extended graphics and loader retests:** 20 previously failing ROMs now PASS (18 metadata repairs, two verification gains). 9,097/10,783 (84.36%). 60/60 regressions, exact AccuracyCoin. [Report](CP037_REPORT.md).
- **Graphics and loader retests:** 34 previously failing ROMs now PASS; 26 exact header repairs, general Namco metadata lookup for overdumps, five verification gains. 9,077/10,783 (84.18%). 60/60 regressions, exact AccuracyCoin. [Report](CP036_REPORT.md).
- **Verification record 35:** 49 inconclusive overdumps verified PASS, 9,043/10,783 (83.86%); no production changes. See [Verification record 35 report](CP035_REPORT.md).
- **Verification record 34:** 27 inconclusive overdumps verified PASS, 8,994/10,783 (83.41%); no emulator changes. See [Verification record 34 report](CP034_REPORT.md).
- **All-ROM inventory expansion:** all 10,783 ROMs now count in the headline compatibility rate (8,967 PASS, 83.16%). Unified all-ROM worklist and CSV; all verification record 32 verdicts unchanged; no code or version changes. See [All-ROM inventory expansion report](CP033_REPORT.md).
- **Verification record 32:** exact MMC5 ETROM board metadata for L'Empereur alternate; one repaired startup. See [Verification record 32 report](CP032_REPORT.md).
- **Verification record 31:** exact A9711 mapper121 identity correction and 11 other MMC1 archive startup verification gains. See [Verification record 31 report](CP031_REPORT.md).
- **AxROM RAM variants:** ten newly verified startup milestones (eight MMC5 and two CNROM); no production code changes. See [AxROM RAM variants report](CP030_REPORT.md).
- **Legacy NROM metadata recognition:** exact NROM payload identification corrects one mislabelled mapper-64 image; one startup PASS. See [Legacy NROM metadata recognition report](CP029_REPORT.md). Published release remains unchanged.

## v1.2.2.1

- Incorporates verification record 8–verification record 25: MMC3/MMC6 and Action 53 memory geometry, mapper 34 extended BNROM, SS88006 RAM/IRQ, NROM CHR RAM, T9552 address scrambling and standard MMC3 CHR-RAM startup mapping.
- Scoped mapper 198 Waixing-F support for three verified Tenchi title screens; scoped VS Namco 108 (mapper 206), RGB PPU, motherboard RAM and serial Zapper for Freedom Force attract mode; experimental manual Dendy timing.
- Compatibility: **5,460/5,853 (93.29%)**, +148 since v1.2.2; 50 graphics failures, 18 load failures and 325 inconclusive (393 unresolved). MMC3 archive: 1,365/1,406 (97.08%), 41 unresolved. Historical screening plus targeted retests, not a full gameplay sweep.
- verification record 25 evidence: exact 147/147 AccuracyCoin and 60/60 ROM-free regressions; diagnostic counts unchanged. API 20, state format 23. Back up old states; corrected mapper identities may reject them, and actual legacy-file migration is not certified. Dendy physical hardware, full arcade controls and first Tenchi post-Start graphics remain unresolved or unverified.
- Linux x86-64 source and binary release with checksums; no ROMs or BIOS bundled. See [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md), [verification history](VERIFICATION_HISTORY.md) and [user guide](USER_GUIDE.md).

<details>
<summary>Development history (verification record 8–verification record 25)</summary>

### VS Namco 108 support

- Verified VS Namco 108 profile (mapper 206), RGB palette, four-screen motherboard RAM, mirrored work RAM, and serial lightgun reports. One new startup PASS: Freedom Force (VS). All 60 ROM-free regressions and exact AccuracyCoin; full cabinet input/play remains unverified.

### Waixing-F variant and Power Pad tests

- Third Chinese Tenchi variant identified as compatible with mapper 198 from shared PRG banks and controlled runtime tests; exact stored-image metadata normalization only, one new title/menu PASS. First variant post-Start graphics corruption unresolved; 59/59 ROM-free regressions and exact AccuracyCoin.

### Dendy timing and MMC3 startup mapping

- Experimental distinct Dendy timing (manual region selection, 312 lines, 3 PPU dots/CPU cycle, delayed vblank), additive API20 timing functions, state format 23.
- Standard 8 KiB MMC3 CHR-RAM deterministic initial mapping; one original ROM title/menu PASS, 103 matched startup controls, 59/59 ROM-free tests, exact AccuracyCoin. No full gameplay certification.

### Waixing-F mapper 198

- Added scoped 640 KiB mapper 198 Waixing-F support and exact legacy header normalization; two verified original-ROM title passes, 58/58 ROM-free regressions and exact AccuracyCoin. Gameplay remains unverified.

### MMC3 integrity audit

- Added a separate forensic MMC3 integrity register for all 46 remaining primary problems, with exact historical catalogue identities, external hardware metadata and local byte-level evidence. No startup status, exclusion policy or core change.

### Music and CHR integrity investigation

- Capcom OST functional player startup verified, one confirmed CHR dump graphics defect and two IRQ-sensitive modified ROMs diagnosed. No retained core changes.

### Extended startup sampling

- Six additional verified MMC3 title/menu startup passes, using dense extended sampling. No retained core changes.

### Remaining MMC3 retests

- All 61 remaining primary MMC3 problem ROMs retested; eight new verified startup passes; no core changes.

### Additional startup verification

- 19 additional verified problem ROM startup gains; no core changes.

### MMC3 compatibility retests

- 18 additional verified problem ROM startup gains; no core changes.

### Additional MMC3 startup verification

- Nine additional verified problem ROM startup gains; no core changes.

### Extended MMC3 startup testing

- 17 verified problem ROM startup gains; no core changes.

### Waixing T9552 address scrambling

- Explicit mapper 4:5 T9552 address scrambling, mirrored control register, state migration.
- King's Quest V and Kabuki US extended startup verification gains; 57/57 ROM-free regressions and exact 147/147 AccuracyCoin.

### NROM CHR RAM

- NROM explicit NES 2.0 volatile CHR RAM geometry and physical mirroring; absent CHR RAM undriven, oversized geometry rejected. Legacy iNES behavior preserved.
- 56/56 ROM-free regressions, exact AccuracyCoin reference, three startup verification gains from 119 unresolved NROM images.

### SS88006 mapper 18

- SS88006 mapper 18 PRG RAM geometry and $9002 access/write protection; IRQ asserted on borrow rather than on zero; tagged latch in unused state byte bits with old-state fallback.
- 55/55 ROM-free regressions, exact 147/147 AccuracyCoin. 26 startup verification gains; all 19 primary mapper18 images now have recorded startup passes.

### Mapper 34 memory geometry

- Optional mapper34 NES 2.0 PRG RAM, NINA register overlay independent of RAM, oversize BNROM full latch and widened bank count.
- 54/54 ROM-free regressions, exact 147/147 AccuracyCoin. 15 new startup passes (one hardware fix; 14 verification gains).

### Action 53 memory geometry

- Action 53 explicit NES 2.0 volatile CHR RAM and optional PRG RAM geometry, physical aliasing and absent-memory behavior; configured geometry retained on state restoration.
- 53/53 ROM-free regressions and exact 147/147 AccuracyCoin on both builds; test28 failure #2 unchanged. 14 startup verification gains, 5,331/5,853 (91.08%). No commercial hardware-caused fix established.

### MMC3 and MMC6 edge cases

- MMC3 extended bank-count arithmetic and full-width fixed bank indices; MMC6 non-mutating inspection reads reproduce RAM zero/open-bus behavior. State format unchanged.
- 53/53 ROM-free regressions; exact AccuracyCoin 147/147. 17 primary MMC3 images tested against both cores, five verification gains; 5,317/5,853 (90.84%). Nine diagnostic images tested under 13 profiles per build; verdicts unchanged.

</details>

## v1.2.2

### Hardware improvements

- Add partial VS UniSystem support: mapper 99 PRG/CHR socket decoding, mirrored arcade RAM, fixed motherboard mirroring and idle inputs; RGB PPU palettes, emphasis/grayscale, RGB frame timing and 2C05 signatures/register routing.
- Correct exact legacy VS Super Mario Bros., Ninja Jajamaru Kun, VS Platoon (Sunsoft-3) and VS Top Gun (UNROM) board profiles. These images now have verified clean startup milestones. No ROM binaries are changed or distributed.
- Correct NES 2.0 MMC1 volatile CHR RAM geometry and standard MMC3 PRG address-line masking; retain the established extended legacy-clone behavior.
- Implement FFE mapper 6/8 writable PRG DRAM, write protection, reset semantics and state migration. No commercial startup fix has yet been demonstrated for that change.
- Extend startup probes with optional repeated Start input and frame sampling. API 20 and game-state format 22 remain unchanged; keep backups of older VS states.

### Verification and compatibility

- AccuracyCoin: **147/147**, exact native 6,000-frame NTSC framebuffer reference. **53/53** ROM-free regression executables at verification record 6 and the clean release-preparation rebuild.
- Primary startup compatibility: **5,312/5,853 (90.76%)**, up 234 passes from 5,078/5,853 (86.76%) in v1.2.1. Remaining: 50 GRAPHICS_FAIL, 18 LOAD_FAIL, 473 INCONCLUSIVE. All 10,783 ROM identities retained; 4,930 bad/overdump-labeled entries counted separately. Most gains are extended verification, not distinct core fixes.
- External diagnostic register: 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292); PAL 11 PASS, 1 FAIL, 4 UNVERIFIED (16); FDS 2 UNVERIFIED. These cumulative counts are not a fresh full sweep; verification record 6 re-exercised 12 diagnostics without changing their verdicts.
- Startup PASS means recognizable expected title/menu/equivalent, not full gameplay. VS cabinet inputs, protection, shared RAM/dual systems, physical peripherals, analog behavior, remaining diagnostic failures and broad gameplay remain unverified or incomplete.
- Linux x86-64 distribution and clean source; no ROMs or BIOS files bundled. See [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md), [user guide](USER_GUIDE.md) and [verification history](VERIFICATION_HISTORY.md).

<details>
<summary>Development history (verification record 1–verification record 6)</summary>

### VS UNROM daughterboard

- VS UNROM arcade profile, RC2C05-04 metadata for exact VS Top Gun legacy image; clean arcade title now verified.
- 53/53 internal regressions; added VS UNROM and dedicated FFE6/8 soft-reset assertions.
- 19 primary startup promotions, 5,312/5,853 (90.76%); 62 problem images, 94 commercial executions including two controls.
- Exact 147/147 AccuracyCoin; 12 additional diagnostic images retested, verdicts unchanged.
- See [VS UNROM daughterboard report](CP006_REPORT.md).

### FFE latch-board PRG DRAM

- FFE6/8 writable PRG DRAM, protection, hard reset and old-state migration; expanded synthetic regression.
- Optional repeated Start startup probe with samples every 60 frames.
- 60 primary startup promotions, 5,293/5,853 (90.43%); 186 distinct problem images, 225 completed executions.
- 52/52 internal regressions, exact 147/147 AccuracyCoin reference.
- See [FFE latch-board PRG DRAM report](CP005_REPORT.md).

### VS Sunsoft-3 motherboard

- VS Sunsoft-3 fixed motherboard four-screen VRAM, RGB profile and exact legacy VS Platoon board metadata; new ROM-free regression.
- 58 primary startup promotions; 5,233/5,853 (89.41%). 146 primary exact-hash problem ROMs plus four controls; 194 executions.
- 52/52 internal regressions, exact 147/147 AccuracyCoin reference; no full external diagnostic resweep.
- See [VS Sunsoft-3 motherboard report](CP004_REPORT.md).

### MMC1 and MMC3 memory geometry

- NES 2.0 MMC1 CHR RAM geometry and standard MMC3 PRG address-line behavior; two new regression executables.
- 93 primary startup promotions; 5,175/5,853 (88.42%). 404 distinct exact-hash ROMs, 551 executions.
- 51/51 internal regressions, exact 147/147 AccuracyCoin reference; no full external diagnostic resweep.
- See [MMC1 and MMC3 memory geometry report](CP003_REPORT.md).

### VS RGB PPU behavior

- Scoped VS RGB PPU variants, grayscale/emphasis and 2C05 register behavior; exact legacy metadata where known.
- Four primary and one excluded startup passes, one new confirmed graphics failure; 5,082/5,853 primary passes (86.83%).
- 49/49 internal regression executables and exact 147/147 AccuracyCoin reference; external diagnostic register unchanged.
- 167 distinct ROMs retested, no full commercial resweep; [VS RGB PPU behavior report](CP002_REPORT.md).

### VS UniSystem mapper 99

- Correct mapper 99 PRG sockets and CHR open-bus/latch behavior; explicit VS UniSystem cartridges use four-screen mirroring, mirrored dedicated RAM and scoped idle input bits.
- Three formerly blank VS Super Mario Bros. images reach recognizable titles but RGB palettes remain incorrect; five inconclusive startup verdicts refined to GRAPHICS_FAIL (three primary, two excluded). No new clean PASS.
- 48/48 ROM-free regression executables and exact 147/147 AccuracyCoin reference; external diagnostic register unchanged.
- verification record only; no GitHub publishing. See [VS UniSystem mapper 99 report](CP001_REPORT.md).

</details>

## v1.2.1

### Peripherals and desktop

- NES Power Pad and Famicom Family Trainer sides A/B, twelve simultaneous sensors and remapping. Family BASIC 72-key keyboard, virtual keys, digital Data Recorder with CNT1 and WAV interchange.
- Optional authentic Game Genie firmware boot: hash-verified user import, three temporary code slots layered above enabled persistent cheats, no firmware bundled. Original TAS unchanged; boot sessions cannot record/play legacy TAS.
- API 20 and save-state format 22; keep backups of previous states.

### Hardware accuracy and completeness

- Extended UxROM and AxROM bank selection, AxROM trainer/declared RAM, explicit MMC3 MC-ACC IRQ prescaler, MMC1 hardwired nametable variant, MMC2/MMC4 CHR latch timing and RAM decode.
- Rendering-time PPUDATA scrolling, legacy Sachen CHR image layout, exact fixed-mirroring and MMC1 metadata corrections, NeCo/WIN legacy header handling, Sunsoft-3 IRQ acknowledge decoding and non-mutating Namco 163 inspection.
- Opt-in CPU/PPU/mapper tracing and external reference replay harnesses for diagnosing remaining failures.

### Validation and limitations

- 147/147 AccuracyCoin, exact reference hash; 47 ROM-free regression executables; scoped Game Genie, peripheral and controller acceptance. Release preparation repeats the exact AccuracyCoin run, all 47 regressions and eight frontend acceptance runs. Historical NSF results unchanged.
- 5,078/5,853 recorded startup passes (86.76%), 50 GRAPHICS_FAIL, 18 LOAD_FAIL, 707 INCONCLUSIVE; 4,930 excluded dump-label entries and all 10,783 exact identities retained. Compared with v1.2: +268 passes, 45 fewer graphics failures and 223 fewer inconclusive entries.
- Primary diagnostic register: 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292); PAL 11 PASS, 1 FAIL, 4 UNVERIFIED; FDS two UNVERIFIED. Cumulative, not a fresh full sweep.
- Physical hardware, analog timing/output, broad Game Genie gameplay, cross-version real states and full gameplay remain outstanding. See [Accuracy](ACCURACY.md), [Compatibility](COMPATIBILITY.md) and [User guide](USER_GUIDE.md).

## v1.2

### NSF music player

- Add standard NTSC NSF v1, NSF2 and NSFe playback, bank switching, header-defined default tracks and extended labels/time/fade metadata; model NSF2 IRQ and non-returning INIT/PLAY modes.
- Reuse six legacy expansion synthesis adapters (VRC6, VRC7, FDS, MMC5, Namco 163 and Sunsoft 5B); fix signed N163 waveform arithmetic in the shared mapper model.
- Integrate six player tabs, direct/ZIP loading, multitrack playback, channel activity, playback settings and WAV capture. File → Load NSF is the sole NSF-specific menubar entry.
- Independent live CPU/APU clock and PLAY frequency, linked presets, exact inputs, output sample-rate negotiation, isolated persistent preferences.
- Add optional stereo gain/pan/solo, raw channel scopes, programmed note/register display, register logging, mapped DMC extraction, replay-based seeking, within-file repeat/shuffle, batch WAV and isolated channel/chip stems. No playlists or favorites; offline exports use original mono mixing.

### Hardware accuracy and completeness

- Add a three-dot PPU video-output pipeline and align Zapper sampling; unify CPU and DMA OAM writes with rendering restrictions and open-bus handling.
- Support standard NROM-128/256 UNIF declarations, validate complete cartridge payloads and improve targeted board identification (NINA-06, CNROM, legacy headers and PlayChoice-10 instruction payloads); correct mapper 113 PRG mirroring and Sachen register inspection.
- Honor explicit mapper-4 volatile CHR RAM geometry; add core-level NES/Famicom Vaus controller protocol. Desktop paddle controls are not implemented.
- Experimental selectable PAL timing: 312 scanlines, 5:16 CPU/PPU divider, PAL APU periods/sequencer, OAM refresh restrictions, color emphasis, fixed video borders, DMA/controller protection and region-aware frontend pacing. NTSC remains default; PAL NMI alignment and analog details remain unresolved.
- Core API 18 and game save-state format 20. Older supported state formats retain their documented migration limits; states across different regions are rejected. Keep backups.

### Validation and limitations

- AccuracyCoin 147/147, exact final reference framebuffer; 32 ROM-free regression executables pass. Original 13 NSF diagnostics and 62 tracks exercised; 12 NSF entries pass and LINUS.NSF retains FAIL. 233 frontend control checks on a virtual display/dummy audio in the packaged optimized Linux build.
- Primary test register: 206 PASS, 6 FAIL, 1 LOAD_FAIL, 79 UNVERIFIED (292 entries); PAL register separate (16 entries); two additional FDS diagnostics are separately recorded as BIOS-blocked and unverified. Scoped tests are not a guarantee of complete hardware accuracy.
- Historical startup compatibility 4,810/5,853 (82.18%) after 16 documented targeted promotions from the v1.1 baseline. All 10,783 original hashes retained; 4,930 catalog-labeled bad ROMs/overdumps reported separately. No fresh full commercial sweep.
- Extended NSF/expansion conformance and analog output are not exhaustive. PAL-only NSF, uncommon extended flags, some optional metadata and per-expansion-voice mixing remain unsupported. See [Accuracy](ACCURACY.md), [Compatibility](COMPATIBILITY.md) and [User guide](USER_GUIDE.md).

## v1.1.1

### Desktop frontend

- Adopt the CipherSMS-inspired nine-menu desktop layout, refreshed visual style, responsive panels and edge-clamped submenus.
- Add separate keyboard and gamepad remapping cells, independent Unassign, Save and discard-on-Return behavior, and pause while configuring input.
- Add explicit Windowed and Pause Emulation commands, five persistent save-state slots, a native GTK3 file chooser with fallbacks, FDS BIOS import, and persistent video-recording preferences.
- Preserve NES Game Genie, FDS disk controls, digital TAS, screenshots, AVI capture, rewind and fast-forward.

### NES Zapper

- Select a standard controller, mouse-controlled Zapper or unplugged device on either port. Aim with the mouse and fire with the left button.
- Approximate optical response with beam-timed PPU pixels, active-low light sensing and active-high trigger bits. No game-specific hit detection.
- Core API 13 and save-state format 17 add Zapper state. Older supported state formats 11–16 remain readable. Digital TAS files remain pad-only.

### Validation and limitations

- AccuracyCoin regression matched the 147/147 reference result. ROM-free peripheral tests passed.
- Startup compatibility results are inherited from v1.1; no new full commercial ROM sweep was performed. Commercial Zapper gameplay and hardware calibration remain unverified.

## v1.1 — 2026-12-03

- Return to the native Linux/Ubuntu desktop target and remove non-Linux frontend, build and platform-specific host code.
- Keep the existing Linux build, launcher, Code::Blocks project, native emulation core, runtime features and ROM-free regression sources.
- Publish the complete verification record 67 startup screening results (10,783 ROM candidates) in `COMPATIBILITY.md`, with original SHA-256 and verdict for every entry.
- Update the application About panel, core version string and VERSION to 1.1; API 12 and state format 16 are unchanged.
- Source-only distribution; no bundled ROMs, BIOS, build products or internal sweep journals.

The compatibility results are inherited from CP056/verification record 67, not a fresh full sweep of the release tree. No hardware emulation changes were intended during release cleanup. Historical accuracy-suite counts are not newly verified v1.1 measurements.
