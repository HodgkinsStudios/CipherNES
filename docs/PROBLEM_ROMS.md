# CipherNES v0.4.0 — Unresolved ROMs and damaged images

[Compatibility](COMPATIBILITY.md) · [CSV worklist](ROM_PROBLEMS.csv)

1,349 non-PASS originals: 698 unresolved, 633 proven defective and 18 hardware-incompatible. Inconclusive entries are not confirmed emulator failures. The historical v1.3.1 resweep covered the then-known problem set; subsequent CP131–CP185 targeted replays updated individual verdicts. The 29 historically active cold-start cases need new evidence rather than another identical sweep; three have verified normal-reset routes and four accessory/kiosk identities are deferred. See [remaining cases](REMAINING_STARTUP.md) and the [exact per-image CSV](REMAINING_STARTUP.csv). Use ROM_PROBLEMS.csv as the evaluated-problem worklist; the 7 remaining UNVERIFIED identities are tracked separately in [ROM_UNVERIFIED.csv](ROM_UNVERIFIED.csv); INCONCLUSIVE_ROMS.csv is a frozen historical snapshot.

The December 29, 2026 sweep tested 5,113 of the 5,120 newly cataloged originals on the unchanged v0.4.0 release. It recorded 4,448 startup passes (86.99% of those tested): 3,855 through passive release execution, 561 through independently matched controller routes, 29 through corroborated normal FDS side changes, and three through keyboard routes. Of the 665 remaining tested cases, 371 are inconclusive, 262 were rejected by the loader, and 32 show material graphics failures. Seven oversized UNIF originals could not be transferred for testing and remain UNVERIFIED. No previously recorded verdict was changed. See the new [per-image follow-up evidence](INVENTORY_FOLLOWUP_RESULTS.csv).

CP133: all 187 LOAD_FAIL identities were verified and replayed with specific diagnostic reasons. See [loader audit](LOAD_DIAGNOSTICS_CP133.md) and [per-image results](CP133_LOADER_REPLAY.csv). No automatic damage reclassification.

CP134: eight historical MMC3 conversions removed from the active worklist after verified startup. [Evidence](PROBLEM_SWEEP_CP134.md).

CP135: 64 archived exact-prefix truncation findings reclassified as BAD_ROM; see [evidence](PROBLEM_SWEEP_CP135.md).

CP136: four new startup passes. [Evidence](PROBLEM_SWEEP_CP136.md).

CP137: two mislabeled homebrew images verified at actual startup/gameplay; no emulator hardware changes. [Evidence](PROBLEM_SWEEP_CP137.md).

CP138: corrected Bandai EEPROM resolved-bus ACK handling; three new startup passes. [Evidence](PROBLEM_SWEEP_CP138.md).

CP139: two additional startup passes, one exact-image mapper-159 correction; new explicit mapper-163 FC-001 implementation with synthetic board verification. [Evidence](PROBLEM_SWEEP_CP139.md).

CP140: one verified Magic Card 4M mapper-12.1 startup correction. [Evidence](PROBLEM_SWEEP_CP140.md).

CP141: four verified Vs. VRC1 arcade configuration corrections. [Evidence](PROBLEM_SWEEP_CP141.md).

CP142: resumable startup batch tooling and targeted triage; no verdict changes. [Evidence](PROBLEM_SWEEP_CP142.md).

CP143: three exact-image Vs. console/RGB metadata corrections verified at startup and gameplay. [Evidence](PROBLEM_SWEEP_CP143.md).

CP144: one verified original mapper-245 CHR-RAM geometry correction; archival Dragon Quest II label actually contains exact doubled Dragon Quest V PRG. [Evidence](PROBLEM_SWEEP_CP144.md).

CP145: two verified FFE conversion corrections: mapper 17.1 trainer address and mapper 6.1 PRG geometry. [Evidence](PROBLEM_SWEEP_CP145.md).

CP146: one verified FFE inverted UNROM reset-latch configuration (mapper 6.3); original title and gameplay restored. [Evidence](PROBLEM_SWEEP_CP146.md).

CP147: one MMC3 geometry repair and six exact deletion findings. [Evidence](PROBLEM_SWEEP_CP147.md).

CP151: one same-header 512-byte truncation confirmed. [Evidence](PROBLEM_SWEEP_CP151.md).

CP152: two mapper-184 graphics failures restored. [Evidence](PROBLEM_SWEEP_CP152.md).

CP153: 30 original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. 614 of the original 644 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP153.md).

CP154: 100 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. Cumulative 130/644 tested; 514 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP154.md).

CP155: 12 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. All 514 pending identities were retrieved and hash-matched, but local execution throughput prevented completing the requested full batch. Cumulative 142/644 tested; 502 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP155.md).

CP156: 121 additional original inconclusive ROMs completed the 30-second passive startup sweep; one new PASS (Flying Warriors (U) [b1], matching known-good reference). Cumulative 263/644 tested; 381 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP156.md).

CP157: 146 additional original inconclusive ROMs completed the 30-second passive startup sweep; nine new PASS (two each of Ultima - Exodus, Batman 3, Batman Returns and Bram Stoker’s Dracula, plus Hissatsu Shigoto Nin; all 17/17 exact reference frames). Cumulative 409/644 tested; 235 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP157.md).

CP158: 235 additional original inconclusive ROMs completed the 30-second passive startup sweep; 6 new PASS. Cumulative 644/644 tested; 0 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP158.md).

CP159: five graphics recoveries and three proven damaged originals. [Evidence](PROBLEM_SWEEP_CP159.md).

CP160: all 77 prior graphics failures freshly replayed; six exact-image bank/socket-order recoveries and 16 independently proven damaged originals. [Evidence](PROBLEM_SWEEP_CP160.md).

CP161: one FFE copier-board startup recovery, one long-intro false positive resolved, 17 proven defective originals (including one faulty software conversion); two partially improved copier cases remain open. [Evidence](PROBLEM_SWEEP_CP161.md).

CP162: recovered one archival CHR layout and classified six independently proven damaged originals; graphics failures 36 → 29. [Evidence](PROBLEM_SWEEP_CP162.md).

CP163: 56 startup recoveries (33 exact archival bank views and 23 input-driven startups) and 18 independently supported damaged originals; inconclusive 628 → 554. [Evidence](PROBLEM_SWEEP_CP163.md).

CP164: 26 startup recoveries (15 exact metadata/archival profiles and 11 extended interactive starts), one demonstrated graphics failure; inconclusive 554 → 527. [Evidence](PROBLEM_SWEEP_CP164.md).

CP165: 6 new verified startup passes and 2 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP166: 7 new verified startup passes and 11 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP167: 14 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP168: 5 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP169: 6 new verified startup passes and 10 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP170: 12 new verified startup passes and 13 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP171: 13 new verified startup passes and 10 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP172: 8 new verified startup passes and 7 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP173: 4 new verified startup passes and 1 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP174: 2 new verified startup passes and 6 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP175: 5 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP176: 7 new verified startup passes and 8 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP177: 9 new verified startup passes and 1 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP178: 5 new verified startup passes and 19 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP179: 3 new verified startup passes and 4 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP180: 4 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP181: 2 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP183: 18 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP184: 11 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](PROBLEM_SWEEP_CP185.md)).

CP185: 2 new verified startup passes and 6 independently supported damaged originals. [Evidence](PROBLEM_SWEEP_CP185.md).

STARTUP001: one loader failure reclassified as confirmed source damage. [Evidence](PROBLEM_SWEEP_STARTUP001.md).

STARTUP002: two verified startup-equivalent menus and one proved truncated program dump. [Evidence](PROBLEM_SWEEP_STARTUP002.md).

STARTUP003: two translated images with malformed reset code and one confirmed truncated program dump. [Evidence](PROBLEM_SWEEP_STARTUP003.md).

STARTUP004: verified Mechanized Attack [b5] title and normal Start transition, with minor pixel differences explicitly retained. [Evidence](PROBLEM_SWEEP_STARTUP004.md).

STARTUP020 restored the qualified commercial-workline build and reproduced 147/147 AccuracyCoin; exact compatibility verdicts are unchanged. [Evidence summary](PROBLEM_SWEEP_STARTUP020.md).

## Priority by mapper archive (all ROMs)

Use known-good sibling comparisons, header/payload checks and hardware evidence. Filename labels are not proof of corruption.

| Group | Non-PASS | LOAD_FAIL | BAD_ROM | GRAPHICS_FAIL | INCONCLUSIVE | HARDWARE_INCOMPATIBLE |
|---|---:|---:|---:|---:|---:|---:|
| M0000 | 320 | 0 | 90 | 13 | 213 | 4 |
| M0004 | 226 | 0 | 166 | 4 | 54 | 2 |
| M0001 | 180 | 0 | 155 | 4 | 19 | 2 |
| SUNIF_UNKNOWN | 86 | 86 | 0 | 0 | 0 | 0 |
| M0002 | 62 | 0 | 51 | 0 | 11 | 0 |
| M0206 | 52 | 52 | 0 | 0 | 0 | 0 |
| M0176 | 30 | 30 | 0 | 0 | 0 | 0 |
| M0005 | 26 | 0 | 6 | 0 | 18 | 2 |
| M0003 | 24 | 0 | 22 | 1 | 1 | 0 |
| SFDS | 23 | 0 | 0 | 1 | 22 | 0 |
| M0006 | 18 | 0 | 14 | 0 | 4 | 0 |
| M0007 | 17 | 0 | 15 | 0 | 2 | 0 |
| M0019 | 17 | 0 | 11 | 0 | 6 | 0 |
| M0030 | 17 | 17 | 0 | 0 | 0 | 0 |
| M0212 | 17 | 17 | 0 | 0 | 0 | 0 |
| M0015 | 16 | 1 | 7 | 0 | 4 | 4 |
| M0017 | 15 | 0 | 12 | 0 | 3 | 0 |
| M0064 | 11 | 0 | 11 | 0 | 0 | 0 |
| M0034 | 7 | 0 | 5 | 0 | 1 | 1 |
| M0011 | 6 | 1 | 3 | 0 | 2 | 0 |
| M0065 | 6 | 0 | 4 | 2 | 0 | 0 |
| M0066 | 6 | 0 | 6 | 0 | 0 | 0 |
| M0221 | 6 | 6 | 0 | 0 | 0 | 0 |
| M0068 | 5 | 0 | 1 | 0 | 4 | 0 |
| M0090 | 5 | 0 | 3 | 0 | 2 | 0 |
| M0099 | 5 | 0 | 4 | 0 | 1 | 0 |
| M0203 | 5 | 1 | 0 | 4 | 0 | 0 |
| M0217 | 5 | 5 | 0 | 0 | 0 | 0 |
| M0245 | 5 | 0 | 1 | 0 | 4 | 0 |
| M0016 | 4 | 0 | 1 | 0 | 0 | 3 |
| M0018 | 4 | 0 | 4 | 0 | 0 | 0 |
| M0021 | 4 | 0 | 4 | 0 | 0 | 0 |
| M0023 | 4 | 0 | 0 | 0 | 4 | 0 |
| M0024 | 4 | 0 | 0 | 0 | 4 | 0 |
| M0547 | 4 | 4 | 0 | 0 | 0 | 0 |
| M0013 | 3 | 0 | 0 | 0 | 3 | 0 |
| M0022 | 3 | 0 | 3 | 0 | 0 | 0 |
| M0027 | 3 | 3 | 0 | 0 | 0 | 0 |
| M0031 | 3 | 3 | 0 | 0 | 0 | 0 |
| M0071 | 3 | 0 | 3 | 0 | 0 | 0 |
| M0116 | 3 | 3 | 0 | 0 | 0 | 0 |
| M0133 | 3 | 0 | 0 | 3 | 0 | 0 |
| M0243 | 3 | 0 | 0 | 3 | 0 | 0 |
| M3870 | 3 | 3 | 0 | 0 | 0 | 0 |
| M0010 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0025 | 2 | 0 | 1 | 0 | 1 | 0 |
| M0033 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0075 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0088 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0091 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0178 | 2 | 2 | 0 | 0 | 0 | 0 |
| M0193 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0205 | 2 | 0 | 0 | 0 | 2 | 0 |
| M0218 | 2 | 2 | 0 | 0 | 0 | 0 |
| M0219 | 2 | 2 | 0 | 0 | 0 | 0 |
| M0228 | 2 | 1 | 1 | 0 | 0 | 0 |
| M0232 | 2 | 0 | 2 | 0 | 0 | 0 |
| M0249 | 2 | 0 | 0 | 0 | 2 | 0 |
| M0256 | 2 | 2 | 0 | 0 | 0 | 0 |
| SOTHER | 2 | 2 | 0 | 0 | 0 | 0 |
| M0008 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0009 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0045 | 1 | 0 | 0 | 1 | 0 | 0 |
| M0046 | 1 | 0 | 0 | 1 | 0 | 0 |
| M0052 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0063 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0067 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0069 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0070 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0074 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0076 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0078 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0079 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0082 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0098 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0118 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0126 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0134 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0143 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0148 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0150 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0151 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0154 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0156 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0162 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0163 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0169 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0175 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0182 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0184 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0185 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0186 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0187 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0204 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0213 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0214 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0220 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0225 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0235 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0251 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0252 | 1 | 0 | 1 | 0 | 0 | 0 |
| M0254 | 1 | 0 | 0 | 0 | 1 | 0 |
| M0268 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0355 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0369 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0400 | 1 | 1 | 0 | 0 | 0 | 0 |
| M0555 | 1 | 1 | 0 | 0 | 0 | 0 |
| SINVALID | 1 | 0 | 1 | 0 | 0 | 0 |

## GRAPHICS_FAIL (37)

| ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000356 | Crap Demo Shooter by Jandar (PD).nes | No bad/overdump label | `c408c78de15a3696cb2a2a0c3f2643286e00630a08e298cbaac29e0a60443e35` | GRAPHICS_FAIL |
| M0000-001102 | Mouser (Beta 1.0) (PD).nes | No bad/overdump label | `40bf806b2cf9021b8d6f4ae5a367fd5d6d94780010af4077c4409d789c425c37` | GRAPHICS_FAIL |
| M0000-001220 | PasoFami Demo 2 (TwinBee) (PD).nes | No bad/overdump label | `3341e1506174087e2f67b80ba6030af92c17093363d2ce24ccd14ff49e255215` | GRAPHICS_FAIL |
| M0000-001763 | Unknown Demo (PD).nes | No bad/overdump label | `cab6df4b80db3aabce1cfe1a0b0d4a7548412e226f1ff4603e843bb49c067e04` | GRAPHICS_FAIL |
| M0001-002515 | Time Conquest (Hack).nes | No bad/overdump label | `19e637f77325753b5516caba83e1511cee77ca6a9d3ca026d5307d84e12f520b` | GRAPHICS_FAIL |
| M0000-001890 | 126-in-1 (5-in-1, 16-in-1, 22-in-1, 42-in-1, 56-in-1, 62-in-1) [p1][b1].nes | Bad dump only | `60bcc458585a405aa1d006f2df24f3ebe94d10d693d4cf70b981f0cc14442b84` | GRAPHICS_FAIL |
| M0000-001894 | 190-in-1 [p1][b1].nes | Bad dump only | `8bab6b1c545f64c09b7aa9c84717d06c5bc97156ab5dfc831d1f6a5aa9fed49d` | GRAPHICS_FAIL |
| M0000-001929 | 46-in-1 (D1038) [p1][b1].nes | Bad dump only | `e8ba027404f930285c269338496b5b6707d248f722126517ec5316b91199e3d3` | GRAPHICS_FAIL |
| M0000-001937 | 64-in-1 Y2K [p1][b1].nes | Bad dump only | `c4fd32d901522155df9f61566617f723e7d4c9c9b693829e94bfe7a2a20b43c7` | GRAPHICS_FAIL |
| M0000-001938 | 65-in-1 (NT766) [p1][b1].nes | Bad dump only | `63e90c8146f96775b033be2cb44aa17a12f8d09a4b9be10fe810cc828f435f3d` | GRAPHICS_FAIL |
| M0000-001942 | 74-in-1 (NT886) [p1][b1].nes | Bad dump only | `5930b2478b6fa6d4566e009b9893d538e1c6f287e149356b0d5375b9ea1ca62a` | GRAPHICS_FAIL |
| M0000-001943 | 77-in-1 (NT141) [p1][b1].nes | Bad dump only | `05112278d7064ee7263538a89cea54c4c9b8295fe4d88db938d643825d588cf1` | GRAPHICS_FAIL |
| M0000-002661 | Shui Guo Li [a2].nes | No bad/overdump label | `ffb5a54c60be487d74a6bd1a2317ee76ca9cc2e79d4996428905496a5f38e221` | GRAPHICS_FAIL |
| M0000-002822 | Wei Jing - Ji Suan Sheng Xiao (The Lunar Year Mascots of China) (V2009-04-12) (PD).nes | No bad/overdump label | `90dfcbb4f418933cb609dac48fcace5553463fd95bb7d7893e5a2944c6d5e747` | GRAPHICS_FAIL |
| M0001-002989 | Dr Mario (PC10) [a1].nes | No bad/overdump label | `0a178cc6dfe9ead0f08271befc74a745a69544922f7beaed7e7984caffbd7beb` | GRAPHICS_FAIL |
| M0001-003599 | Time Conquest V1 by _Demo_ and EFX (PD).nes | No bad/overdump label | `92866d8366b4d70a83480701009e67d2a4ae62482c3615ec00e293b40c2f3017` | GRAPHICS_FAIL |
| M0001-003600 | Time Conquest V2 by _Demo_ and EFX (PD).nes | No bad/overdump label | `bdd85d6a3be227e8d26a8bc9a438cb5c4396c1d06caf0654c760e01f3dfa9709` | GRAPHICS_FAIL |
| M0003-000930 | VS Super Mario Bros (VS).nes | No bad/overdump label | `95a9c2b6d1456f5b460fdb3d1a2908e438afa4e493b9aaded21647e6e06735c0` | GRAPHICS_FAIL |
| M0004-002872 | FS Demo by KZ-S (PD).nes | No bad/overdump label | `15ea6924501c8e33d063fa600b4126e7d6f7daacbc3ba1e1d3f1eb1a897a6b16` | GRAPHICS_FAIL |
| M0004-002881 | Final Fantasy 3 (J) [T-Eng][a5].nes | No bad/overdump label | `e3f10288769a7fa48c0fbec66cd95bcb89c2cf18abf1aea83fc11eda6826e16b` | GRAPHICS_FAIL |
| M0004-002934 | Guardian Legend, The (U) [f1] (SRAM).nes | No bad/overdump label | `760da1a300c4fd797295841d37418b54110f5140831c62a913bbeee6cb569337` | GRAPHICS_FAIL |
| M0004-003084 | Mario Family 10-in-1 [p1][b1].nes | Bad dump only | `08c6822a50a7af03115bfefd00ec9640a7788f231427a93bb3f26e6660631dae` | GRAPHICS_FAIL |
| M0045-000031 | Small Game 15-in-1 (Unl).nes | No bad/overdump label | `e0b1581aaaeb577e2d49db613053586920ca21f7f887a5f046b3c04f5971285e` | GRAPHICS_FAIL |
| M0046-000002 | RumbleStation 15-in-1 (Unl) [b1].nes | Bad dump only | `930a94bffa1a5518792a781045c33ce5545dd2ce66c9fbbce53eee8a7ddceea3` | GRAPHICS_FAIL |
| M0065-000032 | Adventures in the Magic Kingdom (U) [a1].nes | No bad/overdump label | `42c8172d49872998dee37d0272431f71038c4f4461d27d7165a47d24c8f7f9bf` | GRAPHICS_FAIL |
| M0065-000034 | Dr Blario (Dr Mario Hack).nes | No bad/overdump label | `5008a89ac70392d4c030e30e87cf1e79004f2626ccd54e06087ca2f7c1f9a1df` | GRAPHICS_FAIL |
| M0133-000002 | 21-in-1 [p1][!].nes | No bad/overdump label | `c85bcc30f7848add954daed8e4126637d49cb85822c899a67b0d846a9fb1b613` | GRAPHICS_FAIL |
| M0133-000003 | 21-in-1 [p1][f1].nes | No bad/overdump label | `046208e0e9e431c9f9f9cdf13f2a39a2b95356a3ce76c6f7fb479a56ab2d2a2d` | GRAPHICS_FAIL |
| M0133-000004 | 21-in-1 [p2].nes | No bad/overdump label | `206b46e2124df05cb1b4961af3926a1b1a204bb37d981e7cca57ba0d24438836` | GRAPHICS_FAIL |
| M0203-000003 | 35-in-1 [p1][b1].nes | Bad dump only | `f23395fe7f56f3cba7ac5a4d0c0b5fc1cf9524df339bb3bf126b4679399b4f3d` | GRAPHICS_FAIL |
| M0203-000004 | 35-in-1 [p1][b2].nes | Bad dump only | `be897b2c993e1066fbd2e81d650b83ab1bd07e59f7b8390879f39ab738af2fb3` | GRAPHICS_FAIL |
| M0203-000005 | 35-in-1 [p1][b3].nes | Bad dump only | `fc4cd091505bd720a8001ddef76aa58d207c7014c7f837307749e072ea68da35` | GRAPHICS_FAIL |
| M0203-000007 | 35-in-1 [p1][b5].nes | Bad dump only | `3b2302d2b26f73e58ffcae2dc84d9b19553fd07ed70961a2eacbdcaa612c699a` | GRAPHICS_FAIL |
| M0243-000005 | 2-in-1 - Cosmo Cop + Cyber Monster (Sachen) [!].nes | No bad/overdump label | `3ad6388994d89b8d42f93a79f2942161373dadb363f0bab69b3004ebd2b720e9` | GRAPHICS_FAIL |
| M0243-000006 | 2-in-1 - Tough Cop + Super Tough Cop (Sachen) [!].nes | No bad/overdump label | `b2bd3ac6a86ccf7fe4b0a4fcfcc2e75afe9b3df36da8daab9711cebf84f2d1ab` | GRAPHICS_FAIL |
| M0243-000007 | Poker III 5-in-1 (Sachen) [!]_1.nes | No bad/overdump label | `27007bb372a6b8c831e710bb2858d4bae4e4d86b3d05c3510f0ff011c697898f` | GRAPHICS_FAIL |
| SFDS-000360 | Quick Hunter (JP).fds | No bad/overdump label | `6984e5f5225c9e8f91ed562fbc638d595440ea1f4b3bf8ea332467b2363d3c04` | GRAPHICS_FAIL |

## LOAD_FAIL (262)

| ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0011-000132 | TTT (PD) [b1].nes | Bad dump only | `bd3b2a78b0181ff753ce9035f9e0964b2d98971e6f0500d15a48bb9170e60b95` | LOAD_FAIL |
| M0015-000048 | 100-in-1 Contra Function 16 [p1][b6]_1.nes | Bad dump only | `a1c7b4b39c8e81fead5f323f51c2a6e9a95bb6f67712f6a55964a4888a40170d` | LOAD_FAIL |
| M0027-000001 | Mi Hun Che (Asia) (Unl).nes | No bad/overdump label | `00327209f02b35d3c523b9eef5dd9317759aa5bf6ddeccb6dc5f47ce1b8a4793` | LOAD_FAIL |
| M0027-000002 | Mihu Che (Asia) (Unl).nes | No bad/overdump label | `a449106b1094701e4b8cc80b29f42957289250cd6f49dfc8b056b29de5b89215` | LOAD_FAIL |
| M0027-000003 | Super Car (Asia) (Unl).nes | No bad/overdump label | `8b4a3475a26ee0a8532c30f2ab96ec34245c2f0b1ed6efa2c080b7d1d4d5647c` | LOAD_FAIL |
| M0030-000001 | 8-bit Xmas 2013 (PD).nes | No bad/overdump label | `722703d16cf397a63aef6642b05ffba036d47adc3d8d3c20bfdf0c20c336f0a5` | LOAD_FAIL |
| M0030-000002 | 8-bit Xmas 2014 (PD).nes | No bad/overdump label | `1a6cdf0dffe14a5420c8c63c504c3a05e00292662e0403cf973d41ec14186159` | LOAD_FAIL |
| M0030-000003 | 8-bit Xmas 2016 (PD).nes | No bad/overdump label | `7d2cca4bc723c7dc648d2468ce4cf1dd2409fd85424847d8d8d1882e6eb91fc3` | LOAD_FAIL |
| M0030-000004 | 8-bit Xmas 2016 Demo (PD).nes | No bad/overdump label | `e66b7d4c920b9b2ddcf356b2eabcd094e3fa5eb469fdb70db6d62255175065a1` | LOAD_FAIL |
| M0030-000005 | 8-bit Xmas 2020 (PD).nes | No bad/overdump label | `c63b7a8ce9544c6c82e6fb94b1e41524ef04a5481c3850b7af9eebadc175acde` | LOAD_FAIL |
| M0030-000006 | Battle Kid - Fortress of Peril (Japan) (En,Ja) (v2.000) (Aftermarket) (Unl).nes | No bad/overdump label | `cf25464e16b8b953a58a5691290393cceecd28aae245a8ef1e44c35f7a7182c3` | LOAD_FAIL |
| M0030-000007 | Battle Kid - Fortress of Peril (World) (v2.100) (Aftermarket) (Unl).nes | No bad/overdump label | `503de0bbb691f9a148962a8280b182e5321a8063695a435c85be0c99e068bdfe` | LOAD_FAIL |
| M0030-000008 | Battle Kid - Fortress of Peril (World) (v2.110) (Aftermarket) (Unl).nes | No bad/overdump label | `f772410d4a4009a641b5ea64cbbdad374281fb7a0e0615aba4b0d7e45f664a21` | LOAD_FAIL |
| M0030-000009 | Battle Kid 2 - Mountain of Torment (USA) (V1.000) (Aftermarket) (Unl).nes | No bad/overdump label | `751110bef779f054f7eacbe4be8a7b993b590b00e5ff4bbd34110905bccf94a9` | LOAD_FAIL |
| M0030-000010 | Carpet Shark (PD).nes | No bad/overdump label | `2a3a1a9b8a1826a80d175bf458607cd8005e728faa7dfebfedc3cbc2566b7939` | LOAD_FAIL |
| M0030-000011 | Larry and the Long Look for a Luscious Lover (USA) (Aftermarket) (Unl).nes | No bad/overdump label | `c2e260e81cbcea1863fe300de33ef9fb2dc2ed88edc58d09ebe0c7a1ab798dd1` | LOAD_FAIL |
| M0030-000012 | Proto Dere (PD).nes | No bad/overdump label | `b2b192460af81eeec817e70785fef322879635164df77621a57366f5879b66dd` | LOAD_FAIL |
| M0030-000013 | Slow Mole (V1.2b) (PD).nes | No bad/overdump label | `92d05e282a178eab36a7dbc4261ca527af9937c5ac15b8cf6623910449348f96` | LOAD_FAIL |
| M0030-000014 | Super Tilt Bro. (PAL) (Alpha, V2.1) (PD).nes | No bad/overdump label | `6f02e278bc41e49896e0b042e8ec7b612c698c181f2d7736847e19fa3cb880b2` | LOAD_FAIL |
| M0030-000015 | Super Tilt Bro. (PAL) (Alpha, V2.2) (PD).nes | No bad/overdump label | `453b9431754122a4e73c64413fe348d80ecf4ae55ee3dd703932b24ad909dcbc` | LOAD_FAIL |
| M0030-000016 | babelblox.nes | No bad/overdump label | `78234282c9220afdc873cfadf8daea043945aff1e431012d6b9bd5b1dab43975` | LOAD_FAIL |
| M0030-000017 | blackboxchallenge.nes | No bad/overdump label | `0b988e5aff8b44f9eb9f20988111b7767f6316a5bd78dabc0a2b566c07ff9a62` | LOAD_FAIL |
| M0031-000001 | Super Mario Bro-Op OST Music (PD).nes | No bad/overdump label | `8c8e367fa68094ef813168facb240fc0fa6f5f51e078976e5b7dc894cf9c0c8e` | LOAD_FAIL |
| M0031-000002 | Super Mario Co-Op Coin Challenge OST Music (PD).nes | No bad/overdump label | `a01219248dc65c07d8239aedeb3588b3eff0f039de0f4c7c362d66668842b969` | LOAD_FAIL |
| M0031-000003 | Teenage Super Ninja Plumbers OST Music (PD).nes | No bad/overdump label | `fb2a62ca4cd719e869d17e234844fdd47f337a3206f9ff61da9e87db5a6b89e8` | LOAD_FAIL |
| M0063-000001 | 255-in-1 (As) [!].nes | No bad/overdump label | `4db2cc54471a97f3a091fe5820d97ae86f1a72c4ead38b235370da9897f4f49e` | LOAD_FAIL |
| M0116-000001 | Kart Fighter (Asia) (En) (Pirate).nes | No bad/overdump label | `ed2aa2452433c6fee41ccdd2191e70811743468deb3c0aced8327d536a0a7fdb` | LOAD_FAIL |
| M0116-000002 | Somari (Asia) (En) (v1.0) (Pirate).nes | No bad/overdump label | `66b13cffba6b29acfe28843d79b03d4b3052e54afd5594e07aa2658b47f5b990` | LOAD_FAIL |
| M0116-000003 | Somari (Asia) (En) (v1.1) (Pirate).nes | No bad/overdump label | `80fd4e1c33fb2a99d29e3efc32687f7e5b55961dd29a0f8a6681689e9ce3bc42` | LOAD_FAIL |
| M0126-000001 | PowerJoy 84-in-1 (PJ-008) (Unl) [!].nes | No bad/overdump label | `1c74160bcd68be0151913d1b66d0be233585967d9029023f999037ee3655346b` | LOAD_FAIL |
| M0134-000001 | 2-in-1 - Family Kid & Aladdin 4 (Ch) [!].nes | No bad/overdump label | `67a281b543fedc693ccecd7a2b4c9e8b6be3b2d493f99ab803627aa765f67fe8` | LOAD_FAIL |
| M0143-000001 | Magical Mathematics (Asia) (En) (NTSC) (Unl).nes | No bad/overdump label | `cbd8e6e442340d933b6acdfb12a390dc9ae6ab214f5f7ad8db2be1321e0b6d7f` | LOAD_FAIL |
| M0148-000001 | Pyramid - Cleopatra Kikiippatsu (Japan) (Unl).nes | No bad/overdump label | `ec23726baae018818145cb0bf3438b146e832f3ffcfeaf5759a831735ef82445` | LOAD_FAIL |
| M0154-000001 | Devil Man (J) [!].nes | No bad/overdump label | `b81f3a2ebf5c7452aec4d75153752586f5741fcd994c9cc1d17c96fc0335d852` | LOAD_FAIL |
| M0156-000001 | Buzz & Waldog (U) (Proto) [!].nes | No bad/overdump label | `067cd721f8bfb412d8f1178e2a76307c62a48b0a02f9d32d8b23e34f7612be41` | LOAD_FAIL |
| M0169-000001 | 168-in-1 [p1][!].nes | No bad/overdump label | `d857848f763837e8009aa87ecbfaa4d710269cd12202ce1eb4882e6d00a1a4cf` | LOAD_FAIL |
| M0175-000001 | 15-in-1 (Kaiser - KS-122) (Unl).nes | No bad/overdump label | `42016b42cbe1375f61b9b3b51af824a9e746c918361b79b24cd71b26d39b829a` | LOAD_FAIL |
| M0176-000001 | 12-in-1 Console TV Game Cartridge (Unl) [!].nes | No bad/overdump label | `65e79d0f50ae040473da64b9140fc41c22055a83bd194613ae5d0ac5017e0a13` | LOAD_FAIL |
| M0176-000002 | 3-in-1 (ES-Q800C PCB) [p1].nes | No bad/overdump label | `d39bb82fef1894ec473f77bf99508bafb80ec76afeaf486be7512813109ef83e` | LOAD_FAIL |
| M0176-000003 | 4-in-1 (BS-8088) [p1][!].nes | No bad/overdump label | `c478dbc0fcb25855c15578c49bada10235c0a18114e889d01a187ec6637c1113` | LOAD_FAIL |
| M0176-000004 | 4-in-1 (FK-8008) [p1][!].nes | No bad/overdump label | `03ab7d5258225702effcbdfda8dd8000a5ac40f3464a50e099a8e0cf44fcdfd7` | LOAD_FAIL |
| M0176-000005 | 4-in-1 (FK-8050) [p1][!].nes | No bad/overdump label | `77246c05fa79af0a4c93459ad1fae45ab22e5297ae623fa469be091140411ab6` | LOAD_FAIL |
| M0176-000006 | 4-in-1 (FK23C8021) [p1][!].nes | No bad/overdump label | `816a28331b10d9e92f360eda0deb51a4adce82677e459e26bc9809972f117952` | LOAD_FAIL |
| M0176-000007 | 4-in-1 (FK23C8026) [p1][!].nes | No bad/overdump label | `d6c5aa3383fbe0ef3ae52d767f168b2f18b7cfc5284a9988c73ebe07c203e3ff` | LOAD_FAIL |
| M0176-000008 | 4-in-1 (FK23C8033) [p1][!].nes | No bad/overdump label | `c7b8d4d0bcc72142c081b09d2cf4e864342a3dbd8cf0de03a516c1fdf1698df1` | LOAD_FAIL |
| M0176-000009 | 4-in-1 (FK23C8043) [p1][!].nes | No bad/overdump label | `2d3fa608aca786e6f563e0ac2966a6707d8cddca38295164d6890fdd1d73a805` | LOAD_FAIL |
| M0176-000010 | 4-in-1 (FK23C8045) [p1][!].nes | No bad/overdump label | `e300315d03aae912a77b485cf52d9dd464b4b876c3eb7e2710b32c3796b38fa0` | LOAD_FAIL |
| M0176-000011 | 4-in-1 (FK23C8052) [p1][!].nes | No bad/overdump label | `d86bf87a572f633f385f56c29422cb71cf79f7542295df188bda4bc939031920` | LOAD_FAIL |
| M0176-000012 | 4-in-1 (FK23C8056) [p1][!].nes | No bad/overdump label | `b3aeb7a8ef9e8fc5c82ef2f474764621c30f24c8680ac94368b2d4bd182d48b2` | LOAD_FAIL |
| M0176-000013 | 4-in-1 (FK23C8078) (Ch) [p1].nes | No bad/overdump label | `0a1fa66855eb3a954043b2c05a1483aa68562d84c7f0c4d177384ef58552bc10` | LOAD_FAIL |
| M0176-000014 | 4-in-1 (FK23C8079) [p1][!].nes | No bad/overdump label | `b57c0ea9a1d7f0aea7b61880808bc64eeb381bfa16638fd77466b208bdc38005` | LOAD_FAIL |
| M0176-000015 | 4-in-1 (FK23Cxxxx, S-0210A PCB) [p1][!].nes | No bad/overdump label | `bb6df52b529b46430b166edf1b5040801a2f968f85e55748824ee454baf09f2c` | LOAD_FAIL |
| M0176-000016 | 4-in-1 (KT-3445AB) [p1].nes | No bad/overdump label | `1b48ce57e98e2ff81d71181cc93355afda89018a580d71ebf79f06fbcae4dca3` | LOAD_FAIL |
| M0176-000017 | 4-in-1 (KT-443B) [p1].nes | No bad/overdump label | `36685627f575ed83d8ff7c8236ba38bd046e10ffc9361c235c98820456c59a35` | LOAD_FAIL |
| M0176-000018 | 4-in-1 (VT087) [p1][!].nes | No bad/overdump label | `5ce84fe9fac2d07359e61e29a2d07c945e1c091ac333ada9745835c030386e57` | LOAD_FAIL |
| M0176-000019 | 4-in-1 (VT089) [p1][!].nes | No bad/overdump label | `c3f3f768921c3bf4780b4729173134bd0f838fc4d8f1f0b556a72b2d6659927c` | LOAD_FAIL |
| M0176-000020 | 4-in-1 (VTxxx, 0208 PCB) [p1][!].nes | No bad/overdump label | `ce26ba3fee75da346d1a8a90c6650d32d135563697818b54a3c37a806b4f5ce9` | LOAD_FAIL |
| M0176-000021 | 4-in-1 (YH-4102) [p1].nes | No bad/overdump label | `d8f4a365c50c3126660db193b669287b68eb537991d820b49e803ca7161c7b83` | LOAD_FAIL |
| M0176-000022 | 4-in-1 (YH4237) [p1].nes | No bad/overdump label | `91fe8c0089b7c91ad9991254d5edd84d2d4af9ec58928be29d2291a7bb6a4fc0` | LOAD_FAIL |
| M0176-000023 | 4-in-1 Fighter (ES-Q800C1 PCB) [p1].nes | No bad/overdump label | `6222d925c8b14309536847e077f5d2105f5b1e4098f8f21ec0531240634e199e` | LOAD_FAIL |
| M0176-000024 | 44-in-1 (Super Game KT-A) [p1][!].nes | No bad/overdump label | `09e6bd2c96c54dfb0ef0b5e4f0d21170095b30676a26f3ade435916fa7ef23f0` | LOAD_FAIL |
| M0176-000025 | 5-in-1 (K5003) [p1][!].nes | No bad/overdump label | `383bd6bdc4b75b40cd60e141917eeab97d1466b37efaa031caa84a005d0e2fe4` | LOAD_FAIL |
| M0176-000026 | 6-in-1 (FK-3004) [p1][!].nes | No bad/overdump label | `4cb61adfa6edb1acd41b3e5c83801d9e931cc3e32c43501b77cc54140a7c54e0` | LOAD_FAIL |
| M0176-000027 | 9-in-1 (KY-9005) [p1][U].nes | No bad/overdump label | `57efec5dc49d2a0d93beb76b7635320ce592211e7b035984cba4cd2fa4cbbced` | LOAD_FAIL |
| M0176-000028 | Diguo Fengbao - Napoleon's War (China) (980340) (Unl).nes | No bad/overdump label | `e673c00060c343b2eed7350a05db497786985374f197298c32da733de53c3c60` | LOAD_FAIL |
| M0176-000029 | Super 3-in-1 (KT-4403) [p1].nes | No bad/overdump label | `35989672e5c65e3db738f90b305c621ef1cf1184820dd0d2c3a22f9201817368` | LOAD_FAIL |
| M0176-000030 | Super 4-in-1 (BRC-4) [p1].nes | No bad/overdump label | `96bed62c5a3e454e8b7e45f9629c987124f30333f70e686b6ac61c089d1d5dea` | LOAD_FAIL |
| M0178-000001 | Education Computer 32-in-1 (Game Star) [!].nes | No bad/overdump label | `0d494e1174d651a3dc0808eced79357cd9a055685c69af85d191f5202fa5c435` | LOAD_FAIL |
| M0178-000002 | Education Computer 48-in-1 (Game Star) [!].nes | No bad/overdump label | `44e141e35140a9b4d156f8764a4ae67495f8ef64e738e23e077d143a1ae0c399` | LOAD_FAIL |
| M0186-000001 | Study Box (J) [!].nes | No bad/overdump label | `a1ab96cba2efd69da352f56159c8ef9841a45b04c98f77fa2fe5f5462d30a5ec` | LOAD_FAIL |
| M0203-000006 | 35-in-1 [p1][b4].nes | Bad dump only | `e16a16d83b46cf7a6a73306b586de705dbd8a9afca2b680c6f71c40112f02fc1` | LOAD_FAIL |
| M0206-000001 | Babel no Tou (J) (V1.0) (Namcot Collection) [!].nes | No bad/overdump label | `725464d462eaa7b14d15df1423a3f46897340e7ee957d98453622e9a8cd2f33e` | LOAD_FAIL |
| M0206-000002 | Babel no Tou (J) (V1.0) [!].nes | No bad/overdump label | `ca7a449e3bbb58cc27d1bacbc674bff21a0e9bfac6c2bccb0b38aedc5a6ad283` | LOAD_FAIL |
| M0206-000003 | Babel no Tou (J) (V1.1) (Namcot Collection) [!].nes | No bad/overdump label | `548c05ab294916fe1306a5f703b6037232ac7db859a667bf999a5b5fed4590a1` | LOAD_FAIL |
| M0206-000004 | Dragon Buster II - Yami no Fuuin (J) (Namco Museum Archives Vol 2) [!].nes | No bad/overdump label | `80e9b97ceda4862102cb7a70ecfba8fa1fd2a5f5a17b39625b583a0143d20306` | LOAD_FAIL |
| M0206-000005 | Dragon Buster II - Yami no Fuuin (J) [!].nes | No bad/overdump label | `8704317c8a4595ebe5511fecb16371213252ed1490f74e95af75925cd90df34c` | LOAD_FAIL |
| M0206-000006 | Dragon Slayer IV - Drasle Family (J) [!].nes | No bad/overdump label | `93eb0f901d4b3d66061c0ee9cae97b58e7a664b9ef6383f20acf264c5495e4f9` | LOAD_FAIL |
| M0206-000007 | Family Boxing (J) [!].nes | No bad/overdump label | `8800d57d348af3ac48d0d373718cd571e790618652b2fe5f509e0eaf8a8313c9` | LOAD_FAIL |
| M0206-000008 | Family Circuit (J) (Namcot Collection) [!].nes | No bad/overdump label | `4b034f661dc6bb2e484385e56fc3777d29b815a9950ad7bd472056495cff9139` | LOAD_FAIL |
| M0206-000009 | Family Circuit (J) [!].nes | No bad/overdump label | `4dfbb8ecda1e2b758cf470252a53a8fbd4990e0d433ca5b0a5aec2df777ec2c2` | LOAD_FAIL |
| M0206-000010 | Family Jockey (J) (Namcot Collection) [!].nes | No bad/overdump label | `d67afeecc27d6e99da7af2e02fd885f9d771503080366bf16f0f3bb14436a084` | LOAD_FAIL |
| M0206-000011 | Family Jockey (J) [!].nes | No bad/overdump label | `dfc15e2b835f2acfd555a7c1bb88d9f7350666dc8273b8207fe153e67215c93a` | LOAD_FAIL |
| M0206-000012 | Family Mahjong (J) (V1.0) [!].nes | No bad/overdump label | `2ef3c3e4f742b724c70564c0c19604fb1e0678b5d32984edda4fd3bd755b5cca` | LOAD_FAIL |
| M0206-000013 | Family Mahjong (J) (V1.1) [!].nes | No bad/overdump label | `41ffca6fa1a6067ecd0ba9d1cf8938799f84b83b151dde679a65bd57c5210daf` | LOAD_FAIL |
| M0206-000014 | Family Mahjong II - Shanghai e no Michi (J) [!].nes | No bad/overdump label | `8a071c1c0acf3d3893033ef5cc22cd98a56dedfe48bd50810c14a3ca9a7f10f1` | LOAD_FAIL |
| M0206-000015 | Family Pinball (J) (Namcot Collection) [!].nes | No bad/overdump label | `a2c34aa252f61efc484594edf40fee07136bb3a7ab5c0887a156b6cb5f17ad4a` | LOAD_FAIL |
| M0206-000016 | Family Pinball (J) [!].nes | No bad/overdump label | `fc71bd49704abe6aa2dc69832f0197da1b93bd3c9a3c08ad7df22b649de1a483` | LOAD_FAIL |
| M0206-000017 | Family Tennis (J) [!].nes | No bad/overdump label | `fcda2f7e9e610286ba5845b78d97caa0ebcb54c14f576f6289e2093edd36c8d2` | LOAD_FAIL |
| M0206-000018 | Famista '89 - Kaimaku Ban!! (J) [!].nes | No bad/overdump label | `c91684a219a51d44036b5a75be6f548635546b313b4c031b20a01eaab1dfe9b3` | LOAD_FAIL |
| M0206-000019 | Genpei Touma Den - Computer Boardgame (J) [!].nes | No bad/overdump label | `f361a593f0cab08d365ae48c3884d97217b93c0b9f068fe277b32e54f2d66d61` | LOAD_FAIL |
| M0206-000020 | Jikuu Yuuden - Debias (J) [!].nes | No bad/overdump label | `9f20a4c81dca19afe6bdca115e19e33732792ec4b636423e5cafacf4a608d65d` | LOAD_FAIL |
| M0206-000021 | Karnov (J) (V1.0) [!].nes | No bad/overdump label | `35dc8db31f150aa3beb4aae9b9e8241d0c23aab6826b527ebb2504c4a95a58b5` | LOAD_FAIL |
| M0206-000022 | Karnov (J) (V1.1) [!].nes | No bad/overdump label | `41107f43537926e0ad9b47878c385838ae9f93c945d90438ec8ab0daecc6ff8b` | LOAD_FAIL |
| M0206-000023 | Karnov (U) [!].nes | No bad/overdump label | `0d49c1120fc13ead1efe4429f7cbb4f01b90e2486c66661c46e922dda6dc830a` | LOAD_FAIL |
| M0206-000024 | Ki no Bouken - The Quest of Ki (J) (Namcot Collection) [!].nes | No bad/overdump label | `525aa1a40a0cf8830125c2dc0a4379ccc41c08b56850719695797b9cfe50157b` | LOAD_FAIL |
| M0206-000025 | Ki no Bouken - The Quest of Ki (J) [!].nes | No bad/overdump label | `76722a414255659f48f7bed76ad9f80903739545f092e6c5e60f6e6fb88b8a6d` | LOAD_FAIL |
| M0206-000026 | LaSalle Ishii no Child's Quest (J) [!].nes | No bad/overdump label | `b7f8ac2332d787385e1651fc03ad8d858be2491505bf8be5ab5c379cd1ab97fb` | LOAD_FAIL |
| M0206-000027 | LaSalle Ishii's KAIZO Quest [p1].nes | No bad/overdump label | `ef7da739d0561e4b9d26a61635d40512b0521b1fde60dc8c498819dfdc64dac6` | LOAD_FAIL |
| M0206-000028 | Lupin Sansei - Pandora no Isan (J) [!].nes | No bad/overdump label | `bbedc7b8735c8cdbb6f313011df7ca87d520dcedd21a252131641cf4bf77171a` | LOAD_FAIL |
| M0206-000029 | Mappy-Land (J) (Namco Museum Archives Vol 2) [!].nes | No bad/overdump label | `f381f1f9ad0bb01546e703b66972455997fea8cedd2129a1f714ca3ff2121d62` | LOAD_FAIL |
| M0206-000030 | Mappy-Land (J) [!].nes | No bad/overdump label | `d12bcda317d22f92f848cfa4f47760e9dafaadf17ddffc4759a9647e9e555ab6` | LOAD_FAIL |
| M0206-000031 | Metro-Cross (J) (Namcot Collection) [!].nes | No bad/overdump label | `941c3f8ba56c55247ce0b3f4f413cd6ecfbd16c7d5077ae9713af6c5fbd16560` | LOAD_FAIL |
| M0206-000032 | Metro-Cross (J) [!].nes | No bad/overdump label | `974ad23c1998f17c3d5c7f3232a8d1467207c0d3fbaa55f0503278beab9c4985` | LOAD_FAIL |
| M0206-000033 | Pro Yakyuu - Family Stadium '87 (J) [!].nes | No bad/overdump label | `9438aa510cfe93d3ca6236dde8b0a444e70939eddab992c86f67370e4583b5a6` | LOAD_FAIL |
| M0206-000034 | Pro Yakyuu - Family Stadium '88 (J) [!].nes | No bad/overdump label | `613fd1e594cbe4173e3813d9cab4adaa2b720aa93b78c02d4277ea658d232aca` | LOAD_FAIL |
| M0206-000035 | Pro Yakyuu - Family Stadium (J) [!].nes | No bad/overdump label | `628a9144d2d33e59d3301168d1608d53bf07b6e716ae6888a3fd3a972496463f` | LOAD_FAIL |
| M0206-000036 | R.B.I. Baseball (U) [!].nes | No bad/overdump label | `233d55cc8dfc3405e3702994f55e09f84f0c2f1c7b424ad6f4a75ba9130e6695` | LOAD_FAIL |
| M0206-000037 | Ring King (USA).nes | No bad/overdump label | `e4b5989bc51d4c970ce52a6bf50c215a1edf58eba025b3882f97b835b3a6b452` | LOAD_FAIL |
| M0206-000038 | Sanma no Meitantei (J) [!].nes | No bad/overdump label | `e07c0a6a2142b251f95e2d1be8b379cbe2390ccbbf27cbb9b20b8f9a8e05cf88` | LOAD_FAIL |
| M0206-000039 | Side Pocket (J) [!].nes | No bad/overdump label | `5954bbe3b716f6a36d3e0279fdb0959af69b214efe37d8367ad676ce9e170f1c` | LOAD_FAIL |
| M0206-000040 | Sky Kid (J) (Namcot Collection,Namco Museum Archives Vol 1) [!].nes | No bad/overdump label | `405e3e30bf4ea4b1371e914c430fac59f9ea936e97f8001b8667bdaa449b63a5` | LOAD_FAIL |
| M0206-000041 | Sky Kid (J) (VC) [!].nes | No bad/overdump label | `a29e067b0a0f513f1501b5cf432e9185bf6d65500137cdeec615cbb38c02ab1e` | LOAD_FAIL |
| M0206-000042 | Sky Kid (J) [!].nes | No bad/overdump label | `0441d82fc542424025fa1fec181e5b5a963fca1b25d331091b26f012bad481a7` | LOAD_FAIL |
| M0206-000043 | Super Chinese (J) [!].nes | No bad/overdump label | `d621e639f24758b5a67cb262a409a2db25fd1ebdac0aa51ec4a896be7913174b` | LOAD_FAIL |
| M0206-000044 | Super Xevious - Gump no Nazo (J) (Namco Museum Archives Vol 2) [!].nes | No bad/overdump label | `9bfea55dec32db4a2f9dfb659bfd7d824acff4624c87be3fa51f0f4192845a66` | LOAD_FAIL |
| M0206-000045 | Super Xevious - Gump no Nazo (J) [!].nes | No bad/overdump label | `6fff9e82a223330e68dfb631227d016d2ece2d237916ef10a592ba09a10379fb` | LOAD_FAIL |
| M0206-000046 | Tenkaichi Bushi - Keru Naguuru (J) (Namcot Collection) [!].nes | No bad/overdump label | `e7ece758b3f52c9b225c6911394c70eb282babc8be07c16859417543df5c96e7` | LOAD_FAIL |
| M0206-000047 | Tenkaichi Bushi - Keru Naguuru (J) [!].nes | No bad/overdump label | `d2f3daa866ee3b4c64d41480eb9a1e772a0c42ec43c7e860bc4ceaeabe75cb6c` | LOAD_FAIL |
| M0206-000048 | Valkyrie no Bouken - Toki no Kagi Densetsu (J) (Namcot Collection) [!].nes | No bad/overdump label | `65813499151842c48f43f560ce91ce074a0fed0de55de6b7d961a81142827efa` | LOAD_FAIL |
| M0206-000049 | Valkyrie no Bouken - Toki no Kagi Densetsu (J) (VC) [!].nes | No bad/overdump label | `6957e03f72e70da8cee244f5bf3cfefdc4fefa17b29b0c5f08942e9d2a373e4c` | LOAD_FAIL |
| M0206-000050 | Valkyrie no Bouken - Toki no Kagi Densetsu (J) [!].nes | No bad/overdump label | `ebc7d8a42e374c77770165cca941baaa5cf18933140a516c787e08adba323789` | LOAD_FAIL |
| M0206-000051 | Wagyan Land (J) (Namcot Collection) [!].nes | No bad/overdump label | `b7a2e96328a0acfb704f8af5fadc94ca651b3211117deae22ba852fcb9b7dc3c` | LOAD_FAIL |
| M0206-000052 | Wagyan Land (J) [!].nes | No bad/overdump label | `07c321274afbcf72b14b2ce4eb50fe32a72ec3654f12e869bad99d39cd4c5d0d` | LOAD_FAIL |
| M0212-000001 | 100-in-1 (MG109) [p1][!].nes | No bad/overdump label | `60cf5f81ebd0192a0bedfb87fc317fcb6d34f920a7339ebe79b1644f1e6844f4` | LOAD_FAIL |
| M0212-000002 | 10000000-in-1 [p1][!].nes | No bad/overdump label | `aa5ea08e32bf5fac93c239bd2904eaafc5f4f11993999a7af0f2986e87a3f8ed` | LOAD_FAIL |
| M0212-000003 | 150-in-1 (Anim Splash, no rev)[p1][!].nes | No bad/overdump label | `1e0a6b2a356791e264058abce528939c96ad6e405a7f9eef3dd733ca6a39aac6` | LOAD_FAIL |
| M0212-000004 | 1993 Super HIK 300-in-1 (Anim Splash, protected, no rev)[p1][!].nes | No bad/overdump label | `785e2ad371031b532887f002886ec1ffd3949eb55cfd425f960c66e51ab2fbf7` | LOAD_FAIL |
| M0212-000005 | 1997-in-1 (Anim Splash, no rev)[p1][!].nes | No bad/overdump label | `4104bbe28d2255ceb7c45af79e365555ef178836d76a8aae140581571f74b3ef` | LOAD_FAIL |
| M0212-000006 | 1997-in-1 [p1][!].nes | No bad/overdump label | `d11a119325c97586799d53db243340fb29867c4694dee65f7d7d8bdef8fc8a80` | LOAD_FAIL |
| M0212-000007 | 200-in-1 (Unchained Melody)[p1][!].nes | No bad/overdump label | `a2742eb341254e7ad099c99c71eab8aaa92226bb2cb5f2856048972d617edbd7` | LOAD_FAIL |
| M0212-000008 | 50-in-1 [p1].nes | No bad/overdump label | `3933ab7a617972dbdf080addcdf7580b8bbef38662dc565336e5a94de53b91f8` | LOAD_FAIL |
| M0212-000009 | 66-in-1 (Mapper 212) [p1].nes | No bad/overdump label | `d38f00e1864f638b2eee78655334f5bdc16f81a2b75948c696784f7ac6f07c21` | LOAD_FAIL |
| M0212-000010 | 83-in-1 [p1].nes | No bad/overdump label | `831979d885c249200dc1bd64734aac04de9650e62fab98c0eca1246851c4b146` | LOAD_FAIL |
| M0212-000011 | 9999-in-1 (Anim Splash, rev 12)[p2][!].nes | No bad/overdump label | `6e22e529672fb03867259f9e5a4ca9c7e4b797da4616d2f895dc6cb7ac6081de` | LOAD_FAIL |
| M0212-000012 | 9999-in-1 (Anim Splash, rev 13)[p1][!].nes | No bad/overdump label | `5cd1d2308336046ea60ebdc2e3f2b18b57ce2ce621b039717076f753cee310c1` | LOAD_FAIL |
| M0212-000013 | 9999-in-1 [p1][!].nes | No bad/overdump label | `9fce49cf3bb42b082e58338b4ce234b21fad8368dcedfdb3e8179e2eabbf1eda` | LOAD_FAIL |
| M0212-000014 | 9999-in-1 [p2][!].nes | No bad/overdump label | `eb07ec6506ec1cbd3914fd449ce9d9b08f9dc46a885c473aa168e74d54a0434a` | LOAD_FAIL |
| M0212-000015 | 9999999-in-1 (Static Splash, rev 10)[p1].nes | No bad/overdump label | `d9e513b7b5cd42da22f465ba6414cf5d36f657c93f72a382a982284c3985027c` | LOAD_FAIL |
| M0212-000016 | 9999999-in-1 [p1].nes | No bad/overdump label | `7aa9646592f9079dd6a3ee034ad49240f0a3140d9b948dfdd72812ab18a1974b` | LOAD_FAIL |
| M0212-000017 | Super HIK 300-in-1 1994 [p1][!].nes | No bad/overdump label | `aa46b78527c6cdb6127129138d647e9b141051fc6c0eac7268d9686f97386f6b` | LOAD_FAIL |
| M0213-000001 | 9999999-in-1 [p2].nes | No bad/overdump label | `d7e3624c318a221b39346146a15f316156bbb1be4832d79787cf6dc33c64c6ff` | LOAD_FAIL |
| M0214-000001 | Super Gun 20-in-1 [p1][!].nes | No bad/overdump label | `ad32af817fcb829536cdc6d3103b065318a07c0b6128d317be87bc4baca620aa` | LOAD_FAIL |
| M0217-000001 | 2000-in-1 (No splash, no rev, Alt mapper)[p1][!].nes | No bad/overdump label | `50d5fb1157333ad645cc57e5d19d5024cf40e042f8aab2789bbc2764fc6996f5` | LOAD_FAIL |
| M0217-000002 | 500-in-1 (Anim Splash, no rev, Alt Mapper)[p1][!].nes | No bad/overdump label | `ff0816863fd1a78a950aeaf5253da9fd9058e705fbaeffd25917df8b2f7f3ee9` | LOAD_FAIL |
| M0217-000003 | 500-in-1 (Static Splash, no rev, Alt Mapper)[p1][!].nes | No bad/overdump label | `efc49788b04f601516841ef3575be6d6efe88a9d83654140c6b22ee6fd332932` | LOAD_FAIL |
| M0217-000004 | 9999999-in-1 (Static Splash, no rev, Alt Mapper)[p1][!].nes | No bad/overdump label | `671311cea20bb9ba3942c16e11bfa3f8362791c0aa3817839f49e6a0ed30d004` | LOAD_FAIL |
| M0217-000005 | Golden Card 6-in-1 (Unl) [!].nes | No bad/overdump label | `3ac233b4dfe5f51837c0d855135b5130c97c818441e46d6687b1645d532f7a23` | LOAD_FAIL |
| M0218-000001 | Magic Floor by Martin Korth (2012) (PC10 Version) (PD) [a1].nes | No bad/overdump label | `08ccb37ca8843168bd9d739e0961af3fdaf18b5eae6c31f3b2641bd22dff8cbb` | LOAD_FAIL |
| M0218-000002 | Magic Floor by Martin Korth (2012) (PC10 Version) (PD).nes | No bad/overdump label | `ad62b74460d06cb82e9b6bca78f996896240ed0ca05df04c736bc27a45c6f8ba` | LOAD_FAIL |
| M0219-000001 | Super 1997 4-in-1 [p1].nes | No bad/overdump label | `3cd84b4636dae201b1eaba34853df289e799672dc1a1afba85a0c143093edf01` | LOAD_FAIL |
| M0219-000002 | Toy Story (Asia) (En) (Pirate).nes | No bad/overdump label | `8990e80f9df690fd1633d6ceea87dc1adf27b4ec66991a42c18bdddba956b062` | LOAD_FAIL |
| M0220-000001 | 2-in-1 - Street Dance + Hit Mouse (Unl) [!].nes | No bad/overdump label | `3e9de7c02f152c52da5fe28daa4958ef1c6af99dd492f0d0a6563237dd9a0587` | LOAD_FAIL |
| M0221-000001 | 1000-in-1 (JPx72) [p1][!].nes | No bad/overdump label | `b2e9208f113486b43e3dadc06a2d6cd4185c28c27b8a81856bf77fe7ab1d0af2` | LOAD_FAIL |
| M0221-000002 | 320-in-1 [p1][!].nes | No bad/overdump label | `3b481fbba8c1dadc0f79ca94ff4a742983efc75601070f325587e22d2a7768f2` | LOAD_FAIL |
| M0221-000003 | 400-in-1 [p1][!].nes | No bad/overdump label | `1f44f9aa17800006c775dadd35e20e81ba6d4f7dc8342995d2b5adb27174a693` | LOAD_FAIL |
| M0221-000004 | 5000000-in-1 (JPx72) [p1][!].nes | No bad/overdump label | `33af3bc1043cb64bc7b1c56ba54ad7bae54fc01232ad0c7e5c95c55ff8080df8` | LOAD_FAIL |
| M0221-000005 | 700-in-1 [p1][!].nes | No bad/overdump label | `7ea683081e1809677ee6c919694b4539adaa46c356d3a24a46adeb2f8658dc82` | LOAD_FAIL |
| M0221-000006 | 800-in-1 (Unl) [p1].nes | No bad/overdump label | `244f56e1fab6bb37e71a35a318f14c84ec25338c08fb39dff72477a95192b038` | LOAD_FAIL |
| M0228-000011 | Action 52 (Active Enterprises) [b2].nes | Bad dump only | `dfe2a04cc7d4a7e8a6e44aeada6eb3e529d798ac7e1949b380a3c263d5f3c917` | LOAD_FAIL |
| M0235-000001 | 260-in-1 [p1][!].nes | No bad/overdump label | `9006bc5c0d6f206917ebd8cb17c1feb0c2e0a55c0cb0be1b1a4072746a80ae91` | LOAD_FAIL |
| M0256-000001 | 200 in 1 Retro TV Game (VT02).nes | No bad/overdump label | `a5b8cc46b78d47f44948df253c9c835ee28b5149f5f4ac74c1aa21b83bc176fa` | LOAD_FAIL |
| M0256-000002 | Monkey King (China) (En) (Aftermarket) (Unl).nes | No bad/overdump label | `720700a0380d55d19d5d54588838029fc4a2c79b133fdec9fa465ba7fd35b960` | LOAD_FAIL |
| M0268-000001 | Kirakira Star Night DX (U) (PD).nes | No bad/overdump label | `f4eb83f3ee1d942279b6d5638f2d3898085446a6dbb0fec8e9998e7621479260` | LOAD_FAIL |
| M0355-000001 | 3D Block (Asia) (En) (Hwang Shinwei) (Unl).nes | No bad/overdump label | `f5c7cff5cf49feb15c6fa07a3f21d63f793f726c732ce81c9146af37e1c17152` | LOAD_FAIL |
| M0369-000001 | Super Mario Bros Party 6-in-1 (Unl).nes | No bad/overdump label | `aba90882830d036b2a32bae79c33a4135c761a9c9a8c62efdb13acf73cd43e1a` | LOAD_FAIL |
| M0400-000001 | 8-bit Xmas 2017 (PD).nes | No bad/overdump label | `6f78adef84902d9d0adf476a7c67645e1464ee3e04e4bd05550e8c28938deae5` | LOAD_FAIL |
| M0547-000001 | Idemitsu - Space College - Kikenbutsu no Yasashii Butsuri to Kagaku (J) [!].nes | No bad/overdump label | `2eebb924af62409cd8eac1724f4777a55f6912101e9ea9faf5637480f1d0dae6` | LOAD_FAIL |
| M0547-000002 | NHK Gakuen - Space School - Sansu 5 Nen (Jou) (J) [!].nes | No bad/overdump label | `46bdf8ba5192484dba764109f1a992d9cab3d48773a9ab76470ea76cc6253830` | LOAD_FAIL |
| M0547-000003 | NHK Gakuen - Space School - Sansu 6 Nen (Ge) (J).nes | No bad/overdump label | `dccfe53e7d30c86c3263c9cf24f926e1ace59ce24cc34ba6832f7b61798f4c76` | LOAD_FAIL |
| M0547-000004 | NHK Gakuen - Space School - Sansu 6 Nen (Jou) (J).nes | No bad/overdump label | `81e14e90ad0809699b653b101d5fffeb41fddb4e3b50ac7ffd29f9969424abb4` | LOAD_FAIL |
| M0555-000001 | Nintendo Campus Challenge 1991 (U) [b1].nes | Bad dump only | `ef84049ce8ff2cab27b646d1ec543fa36ab347d7c8c1fcac0ab553cd2e883e6e` | LOAD_FAIL |
| M3870-000001 | Super Tilt Bro. (PAL) (Network) (Prototype 1) (PD).nes | No bad/overdump label | `00c624d0644a4f192dbd784e380bef726d64b20090e99a87da087e8e88782ad8` | LOAD_FAIL |
| M3870-000002 | Super Tilt Bro. (PAL) (Network) (Prototype 2) (PD).nes | No bad/overdump label | `34ecb7252f839729e47b75a5f34e24ec35d770d77979d45a3c7c629d1b444459` | LOAD_FAIL |
| M3870-000003 | Super Tilt Bro. (PAL) (Network) (Prototype 3) (PD).nes | No bad/overdump label | `e49a493b1c5de84d1b21d4b751178e313ff0514c3970e22d039ba948584a1f9f` | LOAD_FAIL |
| SOTHER-000001 | 2011 Super HiK 105-in-1 Turbo Edition [b1]_1_1_1.nes | Bad dump only | `eb72b193568a84dbb0a13c03a88b713a355a497428c40a76bfc8723f32707bcb` | LOAD_FAIL |
| SOTHER-000002 | Educational Computer 2000 (Ru) [U][!]_1_1_1.nes | No bad/overdump label | `6f212c5796c367652d9a3420df42d59dad4a6b42d5ed8b53dead5bbddba6794a` | LOAD_FAIL |
| SUNIF_UNKNOWN-000002 | 10-in-1 Omake Game (FC Mobile) [U][!].unf | No bad/overdump label | `1392495263e7494d7753790954e3e977faa5e0b405539f238bb9932e64c826ac` | LOAD_FAIL |
| SUNIF_UNKNOWN-000003 | 100-in-1 (D-CAT8 Console, v5.01.11-frd, BL 20041217) (Unl) [U][!].unf | No bad/overdump label | `5dc9d35da420c3235d8bc1a54392fabbb68e32ce7d485d02470fc644ee91e941` | LOAD_FAIL |
| SUNIF_UNKNOWN-000004 | 100-in-1 Arcade Action II (AT-103) (Unl) [U][!].unf | No bad/overdump label | `d893e56ff169e75a74026b208039127a4f2ab5e41dabc8ea2df7e8994a8a85f8` | LOAD_FAIL |
| SUNIF_UNKNOWN-000005 | 1000-in-1 (JPx72) [p1][U][!].unf | No bad/overdump label | `55141acbed2fdcb2ec969c55f9fe82e1c43053578497bd1baa611a16b451a56e` | LOAD_FAIL |
| SUNIF_UNKNOWN-000006 | 11-in-1 (A-042) (Unl) [p1][U][!].unf | No bad/overdump label | `78e107dac6506b952e2a899e13183dfc9158b50dacff67bdb58e16e0de00c6ad` | LOAD_FAIL |
| SUNIF_UNKNOWN-000007 | 126-in-1 (5-in-1, 16-in-1, 22-in-1, 42-in-1, 56-in-1, 62-in-1) [p1][U][!].unf | No bad/overdump label | `6d576274fb68b45ab1e2f4c24e6f53f4806a8b2674b81abcc606bcb44b9d3adc` | LOAD_FAIL |
| SUNIF_UNKNOWN-000008 | 138-in-1 CoolBaby (CoolBoy RS-5, PCB060-10009011V1.3) (Unl) [U][!].unf | No bad/overdump label | `1a8b3e345bce5ba98d164bd43abf4cb1860142f7a3ea1031152fda1c0b83afa0` | LOAD_FAIL |
| SUNIF_UNKNOWN-000009 | 150-in-1 Unchained Melody (FIGHT 150 ver LOVE) [p1][U][!].unf | No bad/overdump label | `5dce504339d04a1fdd40b3f097689a8585e7ba4d7e560b2fa67b7735cc62ea10` | LOAD_FAIL |
| SUNIF_UNKNOWN-000010 | 17-in-1 (60311C) (Unl) [U].unf | No bad/overdump label | `ebf2c2a7a32e717ba11c1602e385f7373cf8b76409cfe377305d81d4bea21fbd` | LOAD_FAIL |
| SUNIF_UNKNOWN-000011 | 180-in-1 (15-in-1, 18-in-1, 30-in-1, 52-in-1, 58-in-1, 160-in-1, 288-in-1) (SJ-0027) [p1][U][!].unf | No bad/overdump label | `5e7abf8c4a341d53b44eb2dd457d86d857b67af8590ee04cfca0930585bcb177` | LOAD_FAIL |
| SUNIF_UNKNOWN-000012 | 190-in-1 [p1][U][!].unf | No bad/overdump label | `7cfac8a8ec479e4fa0d65facc1843379fc478678e3b7f35c9b566a0cf00494be` | LOAD_FAIL |
| SUNIF_UNKNOWN-000013 | 1994 Super HIK 6-in-1 (EK-601) [p1][U][!].unf | No bad/overdump label | `3935e324a51bdf6e97b1973e4ce59ae4f3e43243aa5f53bd4327a686974108ec` | LOAD_FAIL |
| SUNIF_UNKNOWN-000014 | 1995 New Series Super 2-in-1 (Unl) [U].unf | No bad/overdump label | `3c2f5f06d8194f1cbb56c91e1dd5a981e7c10c70c5de51a830d10e0f95c52eec` | LOAD_FAIL |
| SUNIF_UNKNOWN-000016 | 2-in-1 - Sonic 5 + Earth Worm Jim 3 (Unl) [U][!].unf | No bad/overdump label | `c049594e90bcb02e7ec42f8d783fbbe0af9ff39b68c38a34361f3fdb5128e80e` | LOAD_FAIL |
| SUNIF_UNKNOWN-000017 | 2-in-1 - Street Dance + Hit Mouse (Unl) [U][!].unf | No bad/overdump label | `361ca7e62ffff469de05bdada632b7bfb6074f0521f6b9740b4ac6cbba763849` | LOAD_FAIL |
| SUNIF_UNKNOWN-000019 | 20-in-1 (15-in-1, 80-in-1, 160-in-1) [p1][U][!].unf | No bad/overdump label | `bd442d9c6ad139abef68f143cd9770754b6d52f0b8a0234c1538a276f8464f37` | LOAD_FAIL |
| SUNIF_UNKNOWN-000020 | 20-in-1 (Asder) [U][!].unf | No bad/overdump label | `78ae9a7a94eb7681f231894fbec77468c8147060c0ecf0fefdd892877956d063` | LOAD_FAIL |
| SUNIF_UNKNOWN-000021 | 200-in-1 - Elfland (Unl) [U][!].unf | No bad/overdump label | `e1e93f2344af1285c52bb094b9b11338af6474024452fa444a5228ef3e097db9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000022 | 200-in-1 - Elfland (Unl) [U][!][t1].unf | No bad/overdump label | `8a7bf35c2297229285242a97ce229f410ed32cd3e7e12ceb7315ad4c872d0867` | LOAD_FAIL |
| SUNIF_UNKNOWN-000023 | 2011 Super HiK 105-in-1 Turbo Edition [U][!].unf | No bad/overdump label | `38f55e2d86323a5b7fbf17fe5c284ba4076f27fcc247c2565e64896fbeaeb61d` | LOAD_FAIL |
| SUNIF_UNKNOWN-000024 | 2011 Super HiK 105-in-1 Turbo Edition [a1][U][!].unf | No bad/overdump label | `1218c09985abdd1393d397d4f9957e5dee73099791ddff6d07b1d8d41de8c6da` | LOAD_FAIL |
| SUNIF_UNKNOWN-000025 | 23 Plus 222-in-1 (Unl) [U][!].unf | No bad/overdump label | `c7c985677741cc953d9bc8a9583e916a1e83391a1099f55ba784a90d4567fafe` | LOAD_FAIL |
| SUNIF_UNKNOWN-000026 | 3-in-1 (N068) [p1][U][!].unf | No bad/overdump label | `8e60559d815a840e8101f3e1b3d4909decb37a214ad15093cc46974dd81789a4` | LOAD_FAIL |
| SUNIF_UNKNOWN-000027 | 3-in-1 - Lion King 5, The (Unl) [U][!].unf | No bad/overdump label | `e81030398db0c95125bb717045676551b54e46e0e94de4a81f049f41a5be33bb` | LOAD_FAIL |
| SUNIF_UNKNOWN-000028 | 35-in-1 (HM5511) [p1][U].unf | No bad/overdump label | `38154113a8ca25ad415c6746d6bfb062acc4960e8bb391b73ef1358a1627f114` | LOAD_FAIL |
| SUNIF_UNKNOWN-000029 | 4-in-1 (28-in-1 + 68-in-1 + 128-in-1) (BMC-BS-5) [U].unf | No bad/overdump label | `fff91a6cd842e374ea70e57edfb184008c7ca77f0cd9c5b296ae105bd2617018` | LOAD_FAIL |
| SUNIF_UNKNOWN-000030 | 4-in-1 (411120-C) [p1][U][!].unf | No bad/overdump label | `b7833feb59e325bc58b30308d68333aa973bce87a495d8acc4845647d63925e1` | LOAD_FAIL |
| SUNIF_UNKNOWN-000031 | 4-in-1 (D-010) [p1][U][!].unf | No bad/overdump label | `c35ce1054536b44b7f33efaf8a96134a52a57d7a97b634d3002762f589970389` | LOAD_FAIL |
| SUNIF_UNKNOWN-000032 | 4-in-1 (FK23C8078) (Ch) [p1][U][!].unf | No bad/overdump label | `8b4a4351d032431b7d5e7d5a6c377727f939c41d8d6e114ec3093bf73dd46cfa` | LOAD_FAIL |
| SUNIF_UNKNOWN-000033 | 4-in-1 (FK23C8244) (Ch) [p1][U][!].unf | No bad/overdump label | `a3d13148fea679aee70bb53867e581253989f00698628c02d7df33b622b47cfa` | LOAD_FAIL |
| SUNIF_UNKNOWN-000034 | 4-in-1 (JY-066) [p1][U][!].unf | No bad/overdump label | `e3128075442361dae26060d5401a53088c713aac2cd8c03d81f9be005d6e70a1` | LOAD_FAIL |
| SUNIF_UNKNOWN-000035 | 4-in-1 1993 (CK-001) [U][!].unf | No bad/overdump label | `3e562f5ad53ea717aff5629d85fc30b2c9c618250f21191bbbb5f2dce15caed9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000036 | 4-in-1 Bensheng (BS-7083) [U][!].unf | No bad/overdump label | `98a270b6353061370e70a840ba7f2406090784f47c96c7277f073688e988f59b` | LOAD_FAIL |
| SUNIF_UNKNOWN-000037 | 4-in-1 Bensheng (BS-7090) [U][!].unf | No bad/overdump label | `34478b51c9f8aa5f346756b38b798767153ed3b4d87272c1c4ee4f1ddef05982` | LOAD_FAIL |
| SUNIF_UNKNOWN-000038 | 4-in-1 Bensheng (BS-7092) [U][!].unf | No bad/overdump label | `a00e42c2b86c55174a83ec83e4536007709724b89fdc8ff54c0cacdc3e6153d6` | LOAD_FAIL |
| SUNIF_UNKNOWN-000039 | 4-in-1 Digital Adventure (Unl) [U][!].unf | No bad/overdump label | `540a4b2e9acfce87e621f2657bd00657af007c3c5032ecad0ae4e1d010930cfe` | LOAD_FAIL |
| SUNIF_UNKNOWN-000040 | 4-in-1 [p1][U][!].unf | No bad/overdump label | `2597d38595e6d3f10bdff1cea9b3b15c32bc3ce0a30a0e06ec959b5d888593f1` | LOAD_FAIL |
| SUNIF_UNKNOWN-000041 | 400-in-1 [p1][U][!] (PAL Mode).unf | No bad/overdump label | `c9b346c68e06acceb0dffb6304d0379ad18bea02b1efc01d550bb6a41d58fdef` | LOAD_FAIL |
| SUNIF_UNKNOWN-000042 | 400-in-1 [p1][U][!].unf | No bad/overdump label | `db89354d7d0274ab8164259f6604f0bfe759dd8adec0ade28264041ee81d11e0` | LOAD_FAIL |
| SUNIF_UNKNOWN-000043 | 42-in-1 (Reset Based) [U][p1][!].unf | No bad/overdump label | `9b86a762d8d8a1bc748b1a4a7496301f55cbda4e58f34ed5f4ff2220470f7d74` | LOAD_FAIL |
| SUNIF_UNKNOWN-000044 | 45-in-1 (JY-120A) (Unl) [U][!].unf | No bad/overdump label | `08ef139667ffd8585f86e761b578ae8f89ca55aee4440dec4086b6f198c421af` | LOAD_FAIL |
| SUNIF_UNKNOWN-000045 | 46-in-1 (D1038) [p1][U][!].unf | No bad/overdump label | `8338fd1d772ac89998859569c092f9186150f77230d68e3f11aeff6e550f3d9e` | LOAD_FAIL |
| SUNIF_UNKNOWN-000046 | 5000000-in-1 (JPx72) [p1][U][!] (PAL Mode).unf | No bad/overdump label | `b5bd52c983ffe15481ad0ef3041adb2348f0442d371589ce1c240d973009e463` | LOAD_FAIL |
| SUNIF_UNKNOWN-000047 | 6-in-1 (KY-6006) [p1][U][!].unf | No bad/overdump label | `6f63310923985ae9b9e28073fc11e6b85caf929b66e2cc22e50e7008cd02b671` | LOAD_FAIL |
| SUNIF_UNKNOWN-000048 | 6-in-1 (KY-6009) [p1][U][!].unf | No bad/overdump label | `7201ea9f690b92d73b70b78646bf7c539d05fd421e97594c6714a31810b2235a` | LOAD_FAIL |
| SUNIF_UNKNOWN-000049 | 6-in-1 Rockman (Unl) [U][!].unf | No bad/overdump label | `75c97b5e98b6889bf3862b9910e7f529e043d83bf5915eb2f5a6472373093d89` | LOAD_FAIL |
| SUNIF_UNKNOWN-000050 | 6-in-1 [ET40, 840726c, 43-203] [p1] [U][!].unf | No bad/overdump label | `77e35fa02634da9f8803ba4dbec3e85f83386994933f2408566af47256d5e939` | LOAD_FAIL |
| SUNIF_UNKNOWN-000051 | 6-in-1 [MGC-023] (Unl) [U][!].unf | No bad/overdump label | `a8735d113f07552773b7c9400c656a718d66558dca70435bf5a9520059b6123d` | LOAD_FAIL |
| SUNIF_UNKNOWN-000052 | 63-in-1 (Ghostbusters 63-in-1) [p1][U][!].unf | No bad/overdump label | `040dad1fdb378cc75e268f9dc4e84b8552fe4c6b743291c89c7401cb2b77742b` | LOAD_FAIL |
| SUNIF_UNKNOWN-000053 | 64-in-1 Y2K [p1][U][!].unf | No bad/overdump label | `7cea13107d7d4519b9fbd97b2304250a255f612c1ec052e551539e6cd011b688` | LOAD_FAIL |
| SUNIF_UNKNOWN-000054 | 65-in-1 (NT766) [p1][U][!].unf | No bad/overdump label | `3732865b563e6f3381834e3bf73904ae1c97250df23bb936da44e9273d7087c5` | LOAD_FAIL |
| SUNIF_UNKNOWN-000055 | 68-in-1 (HM5511) [p1][U].unf | No bad/overdump label | `0eafd0bec5307706b338ea5019866df2828debf910ca9d992bd396181a2a4a8a` | LOAD_FAIL |
| SUNIF_UNKNOWN-000056 | 7-in-1 (M-022) [p1][U][!].unf | No bad/overdump label | `e8bc2a295fe4bd038cf616a7a9f503e71626f70193b8055df0585adc2e392e09` | LOAD_FAIL |
| SUNIF_UNKNOWN-000057 | 7-in-1 (NS03) [p1][U][!].unf | No bad/overdump label | `27286ed81d9e31f28fd8fbd3d503d6737915b4b9e439a5aaf949919afd0b1d0b` | LOAD_FAIL |
| SUNIF_UNKNOWN-000058 | 70-in-1 [p1][U][!].unf | No bad/overdump label | `980173cedb93e99702968d9815267079e0ffe22f23328585421c5fde75dcc3ac` | LOAD_FAIL |
| SUNIF_UNKNOWN-000059 | 700-in-1 [p1][U][!] (PAL Mode).unf | No bad/overdump label | `5cfdfcb593274708193734fd08da291de598d38396f607b8202e046862dfc692` | LOAD_FAIL |
| SUNIF_UNKNOWN-000060 | 700-in-1 [p1][U][!].unf | No bad/overdump label | `fd362f4065d82d4331b696ba304585e608da0399e21e0cd217fa0e71c828a3a6` | LOAD_FAIL |
| SUNIF_UNKNOWN-000061 | 74-in-1 (NT886) [p1][U][!].unf | No bad/overdump label | `ade4ab80787ed40653feec42fc52da8fc57b73a58a0e033009b8b228bbd7be1b` | LOAD_FAIL |
| SUNIF_UNKNOWN-000062 | 77-in-1 (NT141) [p1][U][!].unf | No bad/overdump label | `2ac56077d63c2be908067299d6b946cb1030b35d962e6697e8a6038f92d6b35a` | LOAD_FAIL |
| SUNIF_UNKNOWN-000063 | 777777-in-1 (8 bit Slim Station, NEWPXP-DVT22-A PCB) (Unl) [U][!].unf | No bad/overdump label | `9b595f33cb27bb136b5ecad7dee683ab6476a4a4f8cee957b0b38e630ff29be7` | LOAD_FAIL |
| SUNIF_UNKNOWN-000064 | 8-in-1 (A-020) [p1][U][!].unf | No bad/overdump label | `3d00cf319748f97a038cff51fd58e1d8b3f055b4628d49d417a2eb35c0375471` | LOAD_FAIL |
| SUNIF_UNKNOWN-000065 | 8-in-1 Supergame (KY8002) [p1][U].unf | No bad/overdump label | `cb4568cba0d07b5eadbee34a7b88541bf3a897a0dc4255ad319aefe2f24ba3e9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000066 | 800-in-1 [p1][U][!].unf | No bad/overdump label | `da0ead11db591bc305d5d2063fbc47a5cf11f439c6a13e8a87c9bc0be1ecf8c3` | LOAD_FAIL |
| SUNIF_UNKNOWN-000067 | 888888-in-1 (8 bit Slim Station, NEWPXP-DVT22-A PCB) (Unl) [U][!].unf | No bad/overdump label | `7848608f4e9403b3114286747092bbc6971b4e4f0e8bb053aee9bb83963cc730` | LOAD_FAIL |
| SUNIF_UNKNOWN-000068 | 888888-in-1 [CoolBoy AEF-390 8bit Console, B8VPCBVer03 20130703 0401E2015897A] (Unl) [U][!].unf | No bad/overdump label | `2f35a63d89d9fb483defe5dfd5f6147154c0df76b67314e9ea99b97db3bf58f9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000069 | 9-in-1 (KY-9005) [p1][U][!].unf | No bad/overdump label | `c76307a526d0e23c4a8d70d09716ccb6857a2185234cec8d0c6ddf011ec57648` | LOAD_FAIL |
| SUNIF_UNKNOWN-000070 | 9-in-1 King001 (Unl) [U][!].unf | No bad/overdump label | `4305479b274fb5b56443861edb6a95b8096eb120e27bf11e6c213ba443433e5f` | LOAD_FAIL |
| SUNIF_UNKNOWN-000071 | 999999-in-1 (8 bit Slim Station, NEWPXP-DVT22-A PCB) (Unl) [U][!].unf | No bad/overdump label | `28b0242ad46887c1d6418dfa4488fc4e216e3d95a91feeb36f876d35e0624196` | LOAD_FAIL |
| SUNIF_UNKNOWN-000079 | DreamGEAR 101-in-1 (Unl) [U][!].unf | No bad/overdump label | `b4e123cb59a9d0d947d4da237f6cd5ebe94f0a52c425b4a42a89f62fefdfd762` | LOAD_FAIL |
| SUNIF_UNKNOWN-000080 | DreamGEAR 75-in-1 (Unl) [U][!].unf | No bad/overdump label | `5da6bddf4c4ac7466626283727d69db03ac0fcad2809a03b7d4038c7d1e80565` | LOAD_FAIL |
| SUNIF_UNKNOWN-000081 | Drip for NES Ported by quietust (2006-08-16) (PD) [U].unf | No bad/overdump label | `9bf93a3602892b246ff9cac5a49f1b6503bc4f5bce12c20538a34ae7a4767655` | LOAD_FAIL |
| SUNIF_UNKNOWN-000082 | Drip for NES Ported by quietust (2006-10) (PD) [U].unf | No bad/overdump label | `cae75fcad537bdaea33bd3165004d44dbf16c49dbdef9b0982c6e97db6cc6aa6` | LOAD_FAIL |
| SUNIF_UNKNOWN-000083 | Drip for NES Ported by quietust (2006-12) (PD) [U].unf | No bad/overdump label | `f1247cee155cd0e4eefae783605855ac1ac35b470d850de1e5b9bd70cebbe00f` | LOAD_FAIL |
| SUNIF_UNKNOWN-000084 | Drip for NES Ported by quietust (PD) [U].unf | No bad/overdump label | `6cd1791c0d6ed993edb2a9fd81ef685b5b28631483eb71c0419e45bba354c5f1` | LOAD_FAIL |
| SUNIF_UNKNOWN-000085 | He Jin Zhuang Bei 150-in-1 Real Game (Unl) [U][!].unf | No bad/overdump label | `118183fb088489625502cfe0ed80ebc2ab51a0d400135fda343a59f320ed7369` | LOAD_FAIL |
| SUNIF_UNKNOWN-000088 | New 4-in-1 Supergame (YH4239) [p1][U][!].unf | No bad/overdump label | `ea096d0be560f1a4606521ce4a4394e3778b5d6e9d22a6269d7ea6b0ee18c67c` | LOAD_FAIL |
| SUNIF_UNKNOWN-000092 | Power Joy Navigator 50-in-1 (Unl) [U][!].unf | No bad/overdump label | `3bcfd2906bc49580acce1e85fe1b336779be50d8ff301e2db84fe0a3f1e2da04` | LOAD_FAIL |
| SUNIF_UNKNOWN-000093 | Power Joy Supermax 30-in-1 (Unl) [U][!].unf | No bad/overdump label | `c3484a73fa91c227d0c9a2acd5a327400e34cd4f0c4425ae2b72a6200fcb970f` | LOAD_FAIL |
| SUNIF_UNKNOWN-000094 | Power Joy Supermax 60-in-1 (Unl) [U][!].unf | No bad/overdump label | `a70aae02e46373e84b9ac33c0211a762af4519b885c266844503eafd2bae3fd9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000095 | Prima Soft 9999999-in-1 (02 8807870-3) (Unl) [U][!].unf | No bad/overdump label | `414054d8cefb08f2e57d087e05a35b3628ee531cbff6aa13efbed348ec124fa8` | LOAD_FAIL |
| SUNIF_UNKNOWN-000097 | Shudu (5-in-1 + 15-in-1 + 138-in-1) (WX-105D, BS-5 PCB) (Unl) [U][!].unf | No bad/overdump label | `56e49ad37cb86d374d4b57d500bda2c18105f3612ab2b3fb995f64d6dd094b4f` | LOAD_FAIL |
| SUNIF_UNKNOWN-000098 | Sports Game 69-in-1 (Unl) [U][!].unf | No bad/overdump label | `48e6dc443bb99d758a71169b5c6b766d4be1ff4442c14ac6d44fc00144927987` | LOAD_FAIL |
| SUNIF_UNKNOWN-000109 | Super HIK 8-in-1 King Fighter [U][p1][!].unf | No bad/overdump label | `eb2c8fedc4b48e8bc9f6d2f1eecc62fcf34ff1e55388daba1730ea14d6ac73b4` | LOAD_FAIL |
| SUNIF_UNKNOWN-000112 | Tetris Family 12-in-1 (GS-2013) [U][!].unf | No bad/overdump label | `45874f8e1974a696cc888ed907251a615e126c9183718cabc77e0d16306349d9` | LOAD_FAIL |
| SUNIF_UNKNOWN-000113 | Tetris Family 6-in-1 (GS-2004) [U][!].unf | No bad/overdump label | `87838bd8cd881b0dbc296313bc1712c7910ca5bcde19373e9677336048eb66af` | LOAD_FAIL |
| SUNIF_UNKNOWN-000114 | Turbochk by Quietust (PD) [U].unf | No bad/overdump label | `347b58cbb88f1c0764053a53f6c08c518212cd256d0bc74d8989254dadb5823b` | LOAD_FAIL |

## BAD_ROM (633)

| ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000019 | 24-in-1 [p1][a1].nes | No bad/overdump label | `a27a6755400ca9fa0e7e76f91eb33ba89870f0f76f4d40a0e48a5f16f04ff74e` | BAD_ROM |
| M0000-000020 | 2600 Bros (SMB1 Hack) [o1].nes | Overdump only | `d1dcff84201c8fe89eb8cff54c4c2f5d5cd8e854ce3c6e61db2c29a8e898244f` | BAD_ROM |
| M0000-000021 | 2600 Bros (SMB1 Hack).nes | No bad/overdump label | `ef1708ecdec122bc91218f337416accc9e5a144bf5a54c66e867ee206f7064f1` | BAD_ROM |
| M0000-000040 | AV Poker (Hacker) [b2].nes | Bad dump only | `4dad1570534877dd39ed47918aca3a7a08cbeae6ce4651187103d8941ff11677` | BAD_ROM |
| M0000-000111 | Bald Mario (SMB1 Hack).nes | No bad/overdump label | `3a4f98d05e884e147b11cff80b7e8526cf0f18208b9db6ed39293cbae5155209` | BAD_ROM |
| M0000-000125 | Balloon Fight (JU) [b2].nes | Bad dump only | `cdc048d4a35f0fdb5be503ab6ad1a0575d16070d1839e94da41ae77acc4debf3` | BAD_ROM |
| M0000-000142 | Baltron (J) [b2].nes | Bad dump only | `2385423bcabf243319b5251685e52e8cabc2ff94490b599340e24b461921e7e9` | BAD_ROM |
| M0000-000195 | Bing Kuang Ji Dan Zi - Flighty Chicken (As) [b1].nes | Bad dump only | `4054fd709c78b5301629ffb3d2c536f25064c8b0e03405b42e6194ac932ab1a4` | BAD_ROM |
| M0000-000272 | Cadillac (J) [hM02][b2].nes | Bad dump only | `86f4fdfe649627e2718033c01a0f44d21af19d5dcade94bcee2efebe1b925d09` | BAD_ROM |
| M0000-000274 | Capless Mario and the Bottomless Pit (SMB1 Hack).nes | No bad/overdump label | `d30111794116a37a05170af2323061a24cf06ffef57aecab31626fca83e4490c` | BAD_ROM |
| M0000-000286 | Championship Bowling (U) [o1].nes | Overdump only | `9821c9c7a6f2ec0f86772e7fe9e777a80709b348e56769210c373615dc84bd2b` | BAD_ROM |
| M0000-000287 | Championship Bowling (U) [o2].nes | Overdump only | `370e6981a522335d98f2ae8de2f09843db2d258781d73315670b624cd17ec5f6` | BAD_ROM |
| M0000-000293 | Cheetah Men II (U) [b1].nes | Bad dump only | `eb60e539dea3dc949eb09b181e100d20c811e1be11629b8d42c3954db9738a8a` | BAD_ROM |
| M0000-000312 | Chu Han Zheng Ba - The War Between Chu & Han (As) [b1].nes | Bad dump only | `dd65bd4299daf8281ab796ee440858c5c1747d64aad1e8c1639496c676e389f0` | BAD_ROM |
| M0000-000338 | Clu Clu Land (J) (FDS Hack).nes | No bad/overdump label | `e50c4f74b1a89257d774453e0697e32bff8b8969041e5b64cad0a5aa6d412a08` | BAD_ROM |
| M0000-000412 | Dokuganryuu Masamune (J) [h1].nes | No bad/overdump label | `0cffbaadab355bed6b3282eecff3c6e200d7b647dd0482970f5e8ba219501ca5` | BAD_ROM |
| M0000-000421 | Donkey Kong (JU) [b2].nes | Bad dump only | `fa7ea5df72ede3dc17be37082b55d555aa6f5b2c3dfcb80ca28282dc18215203` | BAD_ROM |
| M0000-000431 | Donkey Kong 3 (JUE) [b4].nes | Bad dump only | `cd829844603c3a934c83b84d31f55fe9460b47a382484355491754442322cd1b` | BAD_ROM |
| M0000-000458 | Door Door (J) [b5].nes | Bad dump only | `8f07087e537b1cbda419007a1ba43a8b53ad80f201a6e9ed4584de62aa4cad16` | BAD_ROM |
| M0000-000470 | Dragon Buster II - Yami no Fuuin (J) [hFFE].nes | No bad/overdump label | `bcfc85ee72f7af0e0acd039db834cb2a0237d9438608b1517790e9a552c4e59b` | BAD_ROM |
| M0000-000472 | Dragon Quest II (J) [b2].nes | Bad dump only | `9344b8ab1310fc48e8af6c301083779d4f6d6817bc6ed38027ac02de3673086c` | BAD_ROM |
| M0000-000474 | Dragon, The (As) [b1].nes | Bad dump only | `236581677cd3ed07e70121618cb055219c1ba7df32d749b88167a2fec2993d48` | BAD_ROM |
| M0000-000551 | Famicom Disk System BIOS (J) [b1].nes | Bad dump only | `877422a2fe6aa8e99124d558d027073ae3d37abf109496c77d0918b8f4b5bbc4` | BAD_ROM |
| M0000-000570 | Final Fantasy Mario (Final) (SMB1 Hack).nes | No bad/overdump label | `7b01d47e10e2dfa0fab3ec658216de6c9a7f598cd50cb3480a58ccc09b1a9f3a` | BAD_ROM |
| M0000-000638 | Ganbare Goemon 2 (J) [hM04][b5].nes | Bad dump only | `1afa824db34630b8eef9302672ab183ce02468ce67abb7db2bdc943597a07911` | BAD_ROM |
| M0000-000680 | Hacked Mario Bros (SMB1 Hack).nes | No bad/overdump label | `71406f1c00d3c8590f783ce3abc19fdf4005209149ff9e1be97703af300355f6` | BAD_ROM |
| M0000-000683 | Hammer Bros (Final) (SMB1 Hack) [b1].nes | Bad dump only | `6a7ef93110141920f710021dee284cf36b62f19270a52bfb26f0040c8826c0a1` | BAD_ROM |
| M0000-000684 | Hammer Bros (Final) (SMB1 Hack) [b2].nes | Bad dump only | `a30a429fc3c8393fe812ab872ae6328cb39d04c4898bdfca6dea136b7e0ccc66` | BAD_ROM |
| M0000-000686 | Hansel & Gretel (SMB1 Hack).nes | No bad/overdump label | `6c630485529becf57da730923c6c8f71248261731db7f8234ea884839055a89f` | BAD_ROM |
| M0000-000688 | Happy Mario v1.0 (SMB1 Hack).nes | No bad/overdump label | `3308d912198b0422da389b0f21b738ab883d8a219d479cb9c13b7350d400bebd` | BAD_ROM |
| M0000-000694 | Hissatsu Shigoto Nin (J) [b2].nes | Bad dump only | `c29ceb2189050697767409cb90a4a1fa6fb31cdea4b51547b37b4f1a0df3213f` | BAD_ROM |
| M0000-000713 | Hydlide Special (J) [b2].nes | Bad dump only | `af6e6ce5ec04d8c11a0a3482cbab3160032e63c12cc7736865c61bd267deb81d` | BAD_ROM |
| M0000-000714 | Hydlide Special (J) [b3].nes | Bad dump only | `6d1e7be731cdb1fcd41714ed3211c0dcb74466de97141bfb232ea51ef2024057` | BAD_ROM |
| M0000-000733 | Ice Climber (J) (FDS Hack).nes | No bad/overdump label | `4d6668821a2fdcafa224585a87a35ddd53ccd44f9ef7090f1888a5cb254e3e70` | BAD_ROM |
| M0000-000744 | Ice Hockey (J) (FDS Hack).nes | No bad/overdump label | `34a4eb4ca459f55d213b379af073b5e4cd2e323ce2354d609750b656344a7b36` | BAD_ROM |
| M0000-000811 | Kinnikuman - Muscle Tag Match (J) [b5].nes | Bad dump only | `b954efed3b78e0b5f4180908d4bca628d616fa76c6029c01926435abe053e685` | BAD_ROM |
| M0000-000862 | Lost Levels 2, The (V03-07-2000) (SMB1 Hack).nes | No bad/overdump label | `ea0d71f810b00903ba6fdfa57d2352d886fca6686993396ea88551e2af1135c4` | BAD_ROM |
| M0000-000918 | Magic John (J) [b1].nes | Bad dump only | `bd39c708823ddd270ff4a6ba875bdbce384e70294640c140b9bcc45d9ee99839` | BAD_ROM |
| M0000-000954 | Marc McGuire Bros (SMB1 Hack).nes | No bad/overdump label | `e430f4b68ffe7fdd1748bc593753636120092e26160e7f1ad4fb3083646133fc` | BAD_ROM |
| M0000-000962 | Mario 2001 (SMB1 Hack).nes | No bad/overdump label | `f87e97ef2f0a19a070163ac51ef370db10986f1c92c2d8c5c6fe989d740bd99f` | BAD_ROM |
| M0000-000966 | Mario Ball (SMB1 Hack).nes | No bad/overdump label | `f8287ef111d5181334f61012c9f85eef552d95dddc174793c389b3b4f4ffad8e` | BAD_ROM |
| M0000-001024 | Mario W-256 (SMB1 Hack) [b1].nes | Bad dump only | `8be7504ae97d3c8f062561530a8fa31669b5cc96f2fc7efe918e21b274031051` | BAD_ROM |
| M0000-001026 | Mario W-256 (SMB1 Hack) [b3].nes | Bad dump only | `c8073aec9ecee9d207af95cc50fda7f7c4b4fad97d4231e6b0007246d304435c` | BAD_ROM |
| M0000-001042 | Mario's Castle (SMB1 Hack).nes | No bad/overdump label | `369db1338ee3be44f6c115df3a3e064dfd33f2d6c9440f587206ad4661548262` | BAD_ROM |
| M0000-001055 | Mashou (J) [p1].nes | No bad/overdump label | `8612da35620a195c92960a1212be3f61b21d809ddd11d9445520dffe43a689ac` | BAD_ROM |
| M0000-001095 | Mortal Kombat Bros (SMB1 Hack) [a2].nes | No bad/overdump label | `e37975e8bce0d43725b253bea127375e036d31f2415358d3d119639c9123f958` | BAD_ROM |
| M0000-001126 | NESmas '03 by Mic (PD).nes | No bad/overdump label | `12dff501f3fcfa6f6cc60e73b46521d9ce86377c35fd3630124707102f368e99` | BAD_ROM |
| M0000-001156 | Nintendo Test Cart (U) [b1].nes | Bad dump only | `b4c046a8bb30077e33968c3463070d73564af9978584ebfd3c367c9f89965f16` | BAD_ROM |
| M0000-001177 | Othello (J) (FDS Hack).nes | No bad/overdump label | `24293bf81984dc8c9b501433b98ef359e5777b8b25754a834e0385a2474782b0` | BAD_ROM |
| M0000-001189 | Paaman - Enban wo Torikaese!! (J) [b1].nes | Bad dump only | `38a8dd8d296ff5adb49e2cfd9d3af10d48b176a68cf33069f3f3c6c6b9bb8a9a` | BAD_ROM |
| M0000-001233 | Pikachu Bros V0.2 (SMB1 Hack).nes | No bad/overdump label | `7981aba38e0f87f54a0341f6234a0714499b378301b0eedc13edc48dbe122889` | BAD_ROM |
| M0000-001234 | Pikachu Bros Vx.x (SMB1 Hack).nes | No bad/overdump label | `f7c53d63c50827ccaaf3a9ed0bc8966a2209bd39173bc116e30e25e17cb36869` | BAD_ROM |
| M0000-001262 | Pooyan (J) [b5].nes | Bad dump only | `3a1e0e9e2e23ae19cf73d219c088913e708b6d1da4c56a890bfe90c03b500266` | BAD_ROM |
| M0000-001267 | Popeye (JU) (PRG0) [T+Ger].nes | No bad/overdump label | `de0116eae71c94c43062134ec43172b69fcc78824d846a35a1f9bfb155cb5bb0` | BAD_ROM |
| M0000-001271 | Popeye (JU) (PRG0) [b2].nes | Bad dump only | `940758a20d3f8ac8c058f86702c16710c532a09ae2abab3ad18f0528f19ed6cd` | BAD_ROM |
| M0000-001273 | Popeye (JU) (PRG0) [o1][T+Ger].nes | Overdump only | `6d9b9d3d3585b392c95fb0bf8cdb5b4276ba7e2214028860d3cba52ba07f0aa9` | BAD_ROM |
| M0000-001284 | Portopia Renzoku Satsujin Jiken (J) [h1].nes | No bad/overdump label | `ba119a0f69556f8109ef717d31e73ce48f553fd092ccb6ac300cdd1c29aa93e5` | BAD_ROM |
| M0000-001286 | Portopia Renzoku Satsujin Jiken (J) [h3].nes | No bad/overdump label | `75cf874ba0c347e6a213f3c7e8b0d8c798c55ade1d0d6e4fc3b730fafedd869c` | BAD_ROM |
| M0000-001294 | Pro Yakyuu - Family Stadium '87 (J) [b2].nes | Bad dump only | `a389a8dd0f4fdea2aa1aa8a64cff1481e4e78bf4f232e502836f5f524d4558eb` | BAD_ROM |
| M0000-001308 | R.C. Pro-Am (E) (PRG0) [b1].nes | Bad dump only | `3768b04731a09b0f9a83d12ab0f3a3774eee95cd9d2aff62637e126f84a44575` | BAD_ROM |
| M0000-001313 | Raid on Bungeling Bay (J) [b1].nes | Bad dump only | `ea6bb97d9b211af0b9dc6b7678db6f8d1d5302627cc761099c7b14f70b109984` | BAD_ROM |
| M0000-001322 | Rambo (J) [b2].nes | Bad dump only | `8a6a89279012acb5d92d2a3a2c0ee149425e852f61897a3d7b344b3298fe1092` | BAD_ROM |
| M0000-001356 | Rockman 3 - Dr. Wily no Saigo! (J) [hFFE][b1].nes | Bad dump only | `82dc8fa876264ab2ec47c1a568f8455a913a56062218393efc883ec3b92d5f9b` | BAD_ROM |
| M0000-001358 | Rolling Thunder (J) [b3].nes | Bad dump only | `2d9965d9fc0bfc4d9276dfd88d026a22487c789bb903aa80142723e1d8e2bf12` | BAD_ROM |
| M0000-001359 | Romancia (J) [p1][b1].nes | Bad dump only | `1f057dafd6a5b2460fba8697c38ef985bc5b8053e03d5fd5e55614f9bca0fe45` | BAD_ROM |
| M0000-001395 | Sesame Street 123 (U) [b2].nes | Bad dump only | `ff4d5fd2348f3fef9f5efd833e60dc5a0988acca46f1beffea5fc5f82acf29fe` | BAD_ROM |
| M0000-001413 | Sky Shark (U) [hFFE].nes | No bad/overdump label | `548bd9ab988fb28ae34a9bea8263deed536fff499a8a900fc98cb6035075fd34` | BAD_ROM |
| M0000-001423 | Soccer (J) (FDS Hack).nes | No bad/overdump label | `4ff11337f285ee61dba6879f1baa67994bd09c78daac0b4f758699dbd376e913` | BAD_ROM |
| M0000-001512 | Super Ball Bros (SMB1 Hack).nes | No bad/overdump label | `ba9d8034ee1c7a258c53b6697b6b43f85d22d2d8983480b2b24c3cfba9dbb616` | BAD_ROM |
| M0000-001521 | Super Bovine Battle (Final) (SMB1 Hack).nes | No bad/overdump label | `163bae53018d7b98ee98bd11e5aebe4671e9ce297bf85b55b6a66b4f6cf7a3be` | BAD_ROM |
| M0000-001574 | Super Mario Bros 1.5 V1.0 (SMB1 Hack).nes | No bad/overdump label | `b4e7f71e59d08d0314515feb450b671a0e05512bf71f5745bbd264ba7f63d004` | BAD_ROM |
| M0000-001597 | Super Mario Bros. (J) (FDS Hack).nes | No bad/overdump label | `66367a875bb31acbcef128ec68e5ce59936af71e68d748a9c21ff91b22d76798` | BAD_ROM |
| M0000-001616 | Super Mario Bros. (JU) (PRG0) [b1].nes | Bad dump only | `1081020db7885fc70477d56d1661f017f3af1057ddd467664298493a646c36ab` | BAD_ROM |
| M0000-001649 | Super Mario Bros. 2 (J) (FDS Hack).nes | No bad/overdump label | `7458c17eda715ba0b0d8b278ff91c16c636536fbe4d060bfb6f5153496a29767` | BAD_ROM |
| M0000-001691 | Super Trent Bros (SMB1 Hack) [o1].nes | Overdump only | `98095f2ee80e3ded5506eb01dbf69038654911fe8ace166bb514252e7f8fd87b` | BAD_ROM |
| M0000-001692 | Super Trent Bros (SMB1 Hack).nes | No bad/overdump label | `93642f17acb23cfec4d48debe9f0477d455e09b4d0cb4e909df7921f75beff59` | BAD_ROM |
| M0000-001703 | Takahashi Meijin no Bouken Shima (J) [b7].nes | Bad dump only | `bb51ddd6d7b9dc7481ae22ce26352de5fec4fef230d8e2a03bf2f2e850d4e50e` | BAD_ROM |
| M0000-001753 | Track & Field (U) [b2].nes | Bad dump only | `b91f8021074eaca5c4f98daba9e8ae5542f5af9ea5e18e8f91221a52de65d8dc` | BAD_ROM |
| M0000-001755 | TwinBee (J) (FDS Hack).nes | No bad/overdump label | `758340262a62e48517fccb5f53e6dcfa59947ca2b5ac7126f3884e452ad9a3d1` | BAD_ROM |
| M0000-001764 | Unknown Multi Cart 2 [p1].nes | No bad/overdump label | `60d7e1d092b9e4415b272cbeb6e045d7714fa123d140851b8be5cfe3a14eb9e3` | BAD_ROM |
| M0000-001768 | Unknown Multi Cart w-Gremlins 2 [p1].nes | No bad/overdump label | `ccd1ed63ae181704ce9d1ea0f5ed6c66ea011ea0271e26092a34dcc1324ef98c` | BAD_ROM |
| M0000-001776 | Urban Champion (JU) [b3].nes | Bad dump only | `6ed59c47fd474b3b419d77c2411d605fa09db3703a0801f993d68da1b00c06f4` | BAD_ROM |
| M0000-001785 | Valkyrie no Bouken - Toki no Kagi Densetsu (J) [b2].nes | Bad dump only | `ee3cbda79de6cde97e96f95193bfa3bdde1a3aaafc0aadd738c1f1b548b18f78` | BAD_ROM |
| M0000-001790 | Volleyball (J) (FDS Hack).nes | No bad/overdump label | `424fb23e64c96aff70e9fb3d7f27b8c6e023048ae25c07b43fc13800aca75c17` | BAD_ROM |
| M0000-001822 | Wing of Madoola, The (J) [h2].nes | No bad/overdump label | `15ec961082c4fee302a4d0cb20e713e3d212c31353e3d086dc9af7f7ef568db3` | BAD_ROM |
| M0000-001844 | Xevious (U) [b1].nes | Bad dump only | `6d32c3f6433d9dc01a02ae0a1535c7c61ea5df81d5a37c94fbf015205d6644d9` | BAD_ROM |
| M0000-001847 | Xing Ji Wu Shi - Super Fighter (As) [b1].nes | Bad dump only | `f882e29efd1a700041b494f661b932e0fdc1d3090aae69365a7ae7b5df29cd44` | BAD_ROM |
| M0000-001853 | Yang Jia Jiang - Yang's Troops (As) [b1].nes | Bad dump only | `4360b3b130946696b63e81eceb3fea634eff496cda88eb184781553fb34aa6c0` | BAD_ROM |
| M0000-001872 | Zhan Guo Qun Xiong Zhuan (As) [b1].nes | Bad dump only | `0c6a0153cdba67812169e239f3d0b0074e8bbf4fbaf49123a2361bc8e2ea472e` | BAD_ROM |
| M0000-001874 | Zhong Guo Xiang Qi (Chinese Cheese) (Unl) [b1].nes | Bad dump only | `4056a38a2e1336429cca3ed40dd38af641dc47b40c93e21b3a077a8ef349f1d9` | BAD_ROM |
| M0001-000005 | 24-in-1 [p1].nes | No bad/overdump label | `2dda0af1fd0a007801927ec7c0c8cd3adf03df715cd9e3c18e3d32664bf5c982` | BAD_ROM |
| M0001-000006 | 24-in-1 [p1][a2].nes | No bad/overdump label | `a87c10fa44c81ce263f948694f1766dd0cb9ca5d629c6105faf7416ff6598106` | BAD_ROM |
| M0001-000007 | 24-in-1 [p1][a3].nes | No bad/overdump label | `9220317f47917d985c294f330948454321786c1f2d7a0e07b90ec5c23c35029c` | BAD_ROM |
| M0001-000008 | 24-in-1 [p1][a4].nes | No bad/overdump label | `1ccfd958285e632de8458294f20fad63020f4f376e888d451f9a52f483810fed` | BAD_ROM |
| M0001-000012 | 52 Games [p1][b2].nes | Bad dump only | `6f6d3836816c24bde1bc44e9f0c47b5149578ea9a5c795eded28f8fd89310391` | BAD_ROM |
| M0001-000036 | Abadox (U) [b3].nes | Bad dump only | `af1243029e1ebfaf97d45c7ceba03743a2bced928c03dcbeca7b97450b4abd13` | BAD_ROM |
| M0001-000078 | Adventures of Bayou Billy, The (U) [b1].nes | Bad dump only | `f4c7369ec8885a11b568d76ddf637a1f36a71a960037150c2e4e2bd732b12bc0` | BAD_ROM |
| M0001-000104 | Adventures of Lolo (U) [bc].nes | Bad dump only | `cc68bdee48de748e65863dc4e7e117a394f0c1c95bb08bb33d646e53e7a8965f` | BAD_ROM |
| M0001-000181 | All-Pro Basketball (U) [ba].nes | Bad dump only | `016cccf7247044321ce7704eefb597e97c5ed90d9de5dde01999dc5c7c75e718` | BAD_ROM |
| M0001-000211 | Anticipation (U) [b6].nes | Bad dump only | `58b75ba55090cb5a208365ef12d9defaf9b9cc7e7402d6fe27093ce9125d0cac` | BAD_ROM |
| M0001-000226 | Attack of the Killer Tomatoes (U) [b1].nes | Bad dump only | `ba6505c5c65cf78a8d07819695d5a518fd2d01a2a897992694c971cba6bbccd7` | BAD_ROM |
| M0001-000227 | Attack of the Killer Tomatoes (U) [b2].nes | Bad dump only | `db1d6a4df6c4b500a682d9b3e1a99ed6767ab1d9a4791b12076170b1a9c25bb1` | BAD_ROM |
| M0001-000242 | Bad News Baseball (U) [b2].nes | Bad dump only | `55aaaa80c7270a7d250a9f296aead0b89350b0f0e7a48b3e427608199b20e871` | BAD_ROM |
| M0001-000272 | Barker Bill's Trick Shooting (U) [b2].nes | Bad dump only | `a18170d049db0998547472bcf35a4b452f800c38d1f17f51c1c32ff6ad5fa29a` | BAD_ROM |
| M0001-000280 | Baseball Star - Mezase Sankanou!! (J) [b1].nes | Bad dump only | `3d98436809985ad594f4ffa251b757dd07700ccdad4b072e4a0190810a27f879` | BAD_ROM |
| M0001-000281 | Baseball Star - Mezase Sankanou!! (J) [b2].nes | Bad dump only | `11fd9120d10803e12bc23a5c46b51736fbd1de5d897079854d8b35e5c36ae3a4` | BAD_ROM |
| M0001-000375 | Bio Miracle Bokutte Upa (J) [hM01][b1].nes | Bad dump only | `cc98e46abe60d180ca6bf9e78a560297f6ebe03cecfff89ebe17ed9516acd6b1` | BAD_ROM |
| M0001-000389 | Blaster Master (E) [b1].nes | Bad dump only | `ab7eb55d407e73cb5b102c7a82101a1d35e3ad97eeea9ef153f3736da51b4150` | BAD_ROM |
| M0001-000390 | Blaster Master (E) [b2].nes | Bad dump only | `101265cc7c2a51e06f29f4c04ceedc9ffe53cd3dee112674108500737eed9459` | BAD_ROM |
| M0001-000395 | Blaster Master (U) [b2].nes | Bad dump only | `0ae62a58134987e3f4e093db726fc8960bc03a437c96c7556e91aa8b08da6bb5` | BAD_ROM |
| M0001-000396 | Blaster Master (U) [b3].nes | Bad dump only | `170edba55eaf05c324f133b0c59f95da42de5527a521edb788fd9951f3a3c815` | BAD_ROM |
| M0001-000422 | Boulder Dash (U) [b7].nes | Bad dump only | `d32217aa6de1840d36d2590921bc9dbb2ac41dcad9e0e9f5122e443610cfdc6b` | BAD_ROM |
| M0001-000488 | Bugs Bunny Fun House (U) (Prototype) [b2].nes | Bad dump only | `574850c15b1f885a170aed960d4f06284d4ae1a9a5104a8259394b3cfaf14a24` | BAD_ROM |
| M0001-000506 | Captain Tsubasa (J) [b2].nes | Bad dump only | `721b4c8e1eaa3ec0764621f32d4070735494db9b86087c0526245bbcda8d2fa8` | BAD_ROM |
| M0001-000536 | Castlevania II - Simon's Quest (U) [b5].nes | Bad dump only | `5355c5a6c00e984b6be5a74c1b8ca3304c5c2be7aa0c5f2cbf204ce45f6cea6f` | BAD_ROM |
| M0001-000537 | Castlevania II - Simon's Quest (U) [b6].nes | Bad dump only | `d2a15536d5ee6bedac62fc1bb41327b38d2e6595fbad742edfbf60a69bbfa781` | BAD_ROM |
| M0001-000538 | Castlevania II - Simon's Quest (U) [b7].nes | Bad dump only | `f3cb703728d66732a2993cedc93b1dd25cef868d6ec8c0fb29556939c9e40f86` | BAD_ROM |
| M0001-000539 | Castlevania II - Simon's Quest (U) [b8].nes | Bad dump only | `6dc767e25abae394296dbbffe9ad2be9695ee371ed0827fff1c9e7367757ea4a` | BAD_ROM |
| M0001-000541 | Castlevania II - Simon's Quest (U) [bb].nes | Bad dump only | `0a61ba38f90cec1d3c09dbcb4959ca3167aa2e1f9a0d0d8b1e020bb9917b662d` | BAD_ROM |
| M0001-000542 | Castlevania II - Simon's Quest (U) [bc].nes | Bad dump only | `e3bbf1b0197854afca6858d08db723d50616e24b2c39132db3bd204fd50a465b` | BAD_ROM |
| M0001-000560 | Caveman Games (U) [b1].nes | Bad dump only | `5e10ca4432a0a714f85785d2425c8c7b0795a275da6e40b832f58a3cfc5f8ec9` | BAD_ROM |
| M0001-000561 | Caveman Games (U) [b2].nes | Bad dump only | `9631fa2235654fc13c38576710ac304d7369cd2284de6ae36fc0f8368aa2b025` | BAD_ROM |
| M0001-000580 | Chiisana Obake - Acchi Socchi Kocchi (J) [b2].nes | Bad dump only | `44d76ef54fe6624c04e4b807228a8f8479bcbc7b5cc162685c111240d9a22d50` | BAD_ROM |
| M0001-000595 | Chip 'n Dale Rescue Rangers (U) [b1].nes | Bad dump only | `c30855fd949175c2a4575a7d28861422c31e3500fe069fe7ac3cf8321b1a8ecf` | BAD_ROM |
| M0001-000596 | Chip 'n Dale Rescue Rangers (U) [b2].nes | Bad dump only | `5dd77a8f5bebaf1298bbc5e349280079f9ebda803bd0b072aa4107f42c082896` | BAD_ROM |
| M0001-000597 | Chip 'n Dale Rescue Rangers (U) [b3].nes | Bad dump only | `a86320b7c9d26dc01dfe9d54aea6962a8f85072c29c493e8258ad43b931f69dc` | BAD_ROM |
| M0001-000671 | Cosmic Wars (J) [b1].nes | Bad dump only | `2749da4ed2db9383e090a4b9ea4fb46754a855bc1cd44c2a0e4959271891f748` | BAD_ROM |
| M0001-000707 | Darkwing Duck (U) [b3].nes | Bad dump only | `5216db3a06644844cac6e5b2b5469a065545071c52677eb2ed532f6b44caf477` | BAD_ROM |
| M0001-000714 | Day Dreamin' Davey (U) [b1].nes | Bad dump only | `a11d2c08a39ff09758595203f6d59f6b2e3c8db679e6944a6fbced6b7f1b6766` | BAD_ROM |
| M0001-000717 | Day Dreamin' Davey (U) [b4].nes | Bad dump only | `3929d3d2cbfadb2d6539dd3f0a65793afad8fd2f15a56b8ccc354b7de3ccb9e4` | BAD_ROM |
| M0001-000775 | Dezaemon (J) [T-Eng0.6a_AGTP].nes | No bad/overdump label | `d615ccd887572b47ae12ab10f3fc03a8755b5d6099fe5f74defb1a8d764d273a` | BAD_ROM |
| M0001-000793 | Donald Land (J) [b1].nes | Bad dump only | `e6c5018bb4fb6397b090b8098d1730ec8e6654d81f6981c1b3a706463a434422` | BAD_ROM |
| M0001-000817 | Double Dragon (U) [b2].nes | Bad dump only | `7c921ade4d77d5a50f0b0948dc1dcb31e617eb0b0c1fd58ba796656e808480a8` | BAD_ROM |
| M0001-000818 | Double Dragon (U) [b3].nes | Bad dump only | `3d279072d968b2ae84b00f84bbd1d2d3d2e07b4df1bad1064e2f58715c478c5e` | BAD_ROM |
| M0001-000841 | Dr. Mario (JU) [b2].nes | Bad dump only | `03f113b8ae68fcad9f404691fd433f163474d7e3bf7911449d8713f4c8dfa5e4` | BAD_ROM |
| M0001-000842 | Dr. Mario (JU) [b3].nes | Bad dump only | `dffb504f028b87158cefb91f4a44f6e4a37b936326cecaa0b9cb7954f8adb25c` | BAD_ROM |
| M0001-000879 | Dragon Quest IV (J) [b1].nes | Bad dump only | `f7f2755b3255756fd55938e6c983b2e2cf943075dca62f0fa1e690c07c065986` | BAD_ROM |
| M0001-000911 | Dragon Warrior III (U) [b1].nes | Bad dump only | `075eaea608fbc87d9113b83358e797ceb72f7c08c87ac248a60ef04526ee2a77` | BAD_ROM |
| M0001-000914 | Dragon Warrior III (U) [b5].nes | Bad dump only | `3cfaedf6aed5ff52aa70edaba1a33f5e4efa90f2d9b3632e0491e1fd17585477` | BAD_ROM |
| M0001-000915 | Dragon Warrior III (U) [b6].nes | Bad dump only | `754f17e09da75b619cb5b620915d7226b6fd669041cc61b0368e093ae678210a` | BAD_ROM |
| M0001-000922 | Dragon Warrior IV (U) [o2].nes | Overdump only | `cb35c3022bf07665c54e1d81d4759020c381529d0ebba4cd72ed64b1a3534ace` | BAD_ROM |
| M0001-000950 | Dungeon Magic - Sword of the Elements (U) [b1].nes | Bad dump only | `634c564d13093827b807ddc5bbf83ca12377f771e9d0176a2a01a011a279921f` | BAD_ROM |
| M0001-000962 | Dynowarz - Destruction of Spondylus (U) [b3].nes | Bad dump only | `0a9ae832bc249c854ba11c8d5f3c8b34ae92dfe6aded1aff6d2c614ddff14109` | BAD_ROM |
| M0001-001029 | Faxanadu (U) [b1].nes | Bad dump only | `1d8f3338019524eeffaa0962c61f8cde39b4a14c17a7b7dfb6098a2128692872` | BAD_ROM |
| M0001-001030 | Faxanadu (U) [b2].nes | Bad dump only | `428ca1a4af308d9e7ddda5620310f00cbdb397a2a5d98a4aa6a781b8415c4047` | BAD_ROM |
| M0001-001031 | Faxanadu (U) [b3].nes | Bad dump only | `9f8ce1270c896133f21d9cebae0aec15c8b3fa551df0d7f5b789106e1d9332d1` | BAD_ROM |
| M0001-001032 | Faxanadu (U) [b4].nes | Bad dump only | `3016a67f38c0d462d4a22c0b7ee02f927f257a27d95e143ce74968bf7fcb9d63` | BAD_ROM |
| M0001-001058 | Final Fantasy (J) [b5].nes | Bad dump only | `b3b523b28eee65277a552bf26d055816d9207a045de934cb6a732eccef775fb7` | BAD_ROM |
| M0001-001074 | Final Fantasy (U) [T+Spa100%_PaladinKnights].nes | No bad/overdump label | `77e7f8d7e7322c272ea8032c3ab0d6ec199afd27ef292e40af183d73dbb08e58` | BAD_ROM |
| M0001-001118 | Final Fantasy II (J) [T+Eng1.03PasoFami_Demiforce].nes | No bad/overdump label | `eae728d8bb61814b962f48ba63ff9a06a3736d0617bf29a37bbe55c434861525` | BAD_ROM |
| M0001-001167 | Garfield - A Week of Garfield (J) [h1].nes | No bad/overdump label | `42328f812d6d46350197a4ec011256f6f2f8f2281d706c77cc0037f9659307e7` | BAD_ROM |
| M0001-001202 | Godzilla 2 - War of the Monsters (U) [b3].nes | Bad dump only | `9e9f87e2a5b50944fe5530b668bb3be43c0e6a854b7d1f60675efcec217654a4` | BAD_ROM |
| M0001-001203 | Godzilla 2 - War of the Monsters (U) [b4].nes | Bad dump only | `ac8d8998854d3569190bf37cb84173f25786ccb2908fe77ba955d1bbab769cf9` | BAD_ROM |
| M0001-001204 | Godzilla 2 - War of the Monsters (U) [b5].nes | Bad dump only | `7d1cad063fa6d312a65f202798595554c5d4a590408a7e20dd41350a13d2a8cc` | BAD_ROM |
| M0001-001212 | Golf '92, The (J) [b1].nes | Bad dump only | `b588d858cfe0d52659a2a2007438abcc3037776adeba7c66ac01129faaf2256e` | BAD_ROM |
| M0001-001218 | Golf Grand Slam (U) [b4].nes | Bad dump only | `b5dbd899a4fcf73e607889462f648d3f04aa825e5838ac7aeffc80b0ca962bc0` | BAD_ROM |
| M0001-001229 | Golgo 13 - Top Secret Episode (U) [b3].nes | Bad dump only | `086a7eb9d8c984f77bd55a8eaae8ec287124bbfe051676b8ddfd72bb116e5fef` | BAD_ROM |
| M0001-001230 | Golgo 13 - Top Secret Episode (U) [b4].nes | Bad dump only | `376679653abe6ad4234e441081b4c034c7ffdc08ed11c19e2b814007ea74e014` | BAD_ROM |
| M0001-001254 | Guevara (J) [b1].nes | Bad dump only | `e0223268b44cb908eabc4f7ff20e8d76afd71e6e8031cd6491a038acffea534b` | BAD_ROM |
| M0001-001255 | Guevara (J) [b2].nes | Bad dump only | `82f14816944d70603f8a35c73a50a69a5da9e80139c16e13da3ba61c7d22e931` | BAD_ROM |
| M0001-001256 | Guevara (J) [b3].nes | Bad dump only | `74e2f78db09d39b849e633d7a1082e449a709e836afb99ddd7e83aaa3c9ed4c5` | BAD_ROM |
| M0001-001277 | Heavy Shreddin' (U) [b3].nes | Bad dump only | `dfd0631f86a9b75bf91f15938c4b9957ec4ec9d436ec51ca487f94dbe4d49457` | BAD_ROM |
| M0001-001379 | Igo Shinan '92 (J) [b2].nes | Bad dump only | `9b4e4591e7b9d20f085545e6bf8ff89edf3ba16d78e56973adc8baf7fcd53914` | BAD_ROM |
| M0001-001380 | Igo Shinan '92 (J) [b3].nes | Bad dump only | `61c0590cba8dd829bd9df1d7cf11e750d232149e72daaa61d93a338aa2429be1` | BAD_ROM |
| M0001-001389 | Ikari III (J) [b1].nes | Bad dump only | `075be4b0dc8cec785d65d307b053241ab94beb5404987aa1fd95cac8a4818b80` | BAD_ROM |
| M0001-001395 | Ikari III - The Rescue (U) [b1].nes | Bad dump only | `e647afed9c5c0766279864e4862f2bc305da45b586b5a2f519a2002393740d22` | BAD_ROM |
| M0001-001402 | Ikari Warriors II - Victory Road (U) [b1].nes | Bad dump only | `c3afb2a8f2bdde81e92f49ba5edcf54c90c00af182cf610e2560ed80d9b94935` | BAD_ROM |
| M0001-001494 | Kujaku Ou (J) [b1].nes | Bad dump only | `141d7c771d196e5340204cc52928999d4815b8a57c571dae514b807c76712555` | BAD_ROM |
| M0001-001495 | Kujaku Ou (J) [b3].nes | Bad dump only | `d324c71b5a0362c257a77bdc54ca5d6776125669583118bf40d3b24dfe39db4c` | BAD_ROM |
| M0001-001498 | Lee Trevino's Fighting Golf (U) [b1].nes | Bad dump only | `840c536afc072389fd45546e2a59ae9d98077fec0bfd1e33f8787baaf2b68d5a` | BAD_ROM |
| M0001-001536 | Legend of Zelda, The (U) (PRG0) [b5].nes | Bad dump only | `f6c7a7ded43517e0a883df234af2524a6205bad6f434ffa16305147b15a4e518` | BAD_ROM |
| M0001-001541 | Legend of Zelda, The (U) (PRG1) [b1].nes | Bad dump only | `d5d496b383a4f9cf3822154b9d69fc305b475566915ba965f5dddf28c0fadea7` | BAD_ROM |
| M0001-001542 | Legend of Zelda, The (U) (PRG1) [b2].nes | Bad dump only | `b77f9a2b4e65705d6a212f7c18823fe50d81f6c4cd17f9b6ab0ddf620906e713` | BAD_ROM |
| M0001-001548 | Legend of the Ghost Lion (U) [b1].nes | Bad dump only | `4b9b9171745cdccc314483a0399e397b0db3a8011da2fcdc5dcab267da9a179a` | BAD_ROM |
| M0001-001549 | Legend of the Ghost Lion (U) [b2].nes | Bad dump only | `a333098ce45fe95843acb5c4818c84d1c15fc85032ac829859db31d2e5f264d6` | BAD_ROM |
| M0001-001559 | Lethal Weapon (U) [b1].nes | Bad dump only | `0fe97202221946841901c36b950bf94cb9163ebaebd0a6778c21b600cb45f687` | BAD_ROM |
| M0001-001566 | Little League Baseball - Championship Series (U) [b3].nes | Bad dump only | `f482ecb47a0842b2ff3a448778c2991dbea80a15c60fd99116b03ffa30281ca0` | BAD_ROM |
| M0001-001567 | Little League Baseball - Championship Series (U) [b4].nes | Bad dump only | `3c2b589bf7828c2301a1363b451cd341861676af4ba84066c8c3dbef2a12270b` | BAD_ROM |
| M0001-001578 | Magic Darts (U) [b2].nes | Bad dump only | `fde9dec24f5ac67ab2a0f6ffb3691df080b3556d8790ed00006ac5f8f8ef9d00` | BAD_ROM |
| M0001-001589 | Magic of Scheherazade, The (U) [b2].nes | Bad dump only | `248ee84b93afcdbd9ea538c77bab5e02a01c0edd987d95adc22070fd67c0669d` | BAD_ROM |
| M0001-001604 | Majin Eiyuu Den Wataru Gaiden (J) [b1].nes | Bad dump only | `651b674386f76ce78cb1554a760f7e97dea912eda474c23aaf3bcfe91ab69bc9` | BAD_ROM |
| M0001-001630 | Mechanized Attack (U) [b2].nes | Bad dump only | `ddfcecde1c5ea24a74d42e9966f46a737fb0f71ed5109b93edddd3d76b116c94` | BAD_ROM |
| M0001-001634 | Mechanized Attack (U) [b6].nes | Bad dump only | `1c79bca9b54071e7436e729b315c435f16f83d4162dff42b81db18dcbf41ef64` | BAD_ROM |
| M0001-001651 | Mega Man 2 (U) [T-Ger][a2].nes | No bad/overdump label | `023b7395ef9f0e429238b82360d0f4952ad17ac65e50362e1e611442ff9cdd04` | BAD_ROM |
| M0001-001662 | Mega Man Plus V1.0 by Clomax Dominion (Mega Man Hack).nes | No bad/overdump label | `1a5db7a07dcbd4a0c972114669edce1f00f98fc58f24d9ebf97d164dcc4469d8` | BAD_ROM |
| M0001-001778 | Mother (J) [b1].NES | Bad dump only | `01d4b7c6985417681eb4c9dbb5875cb044c78b973e4a5463bf6849064e210b78` | BAD_ROM |
| M0001-001864 | Nobunaga's Ambition (U) [b3].nes | Bad dump only | `6f55930f843c744111455fb53630500d81fb3f1f1c360c42b0a3da07ca50971b` | BAD_ROM |
| M0001-001879 | Operation Wolf (U) [b1].nes | Bad dump only | `8109263f48f8d712e82b4c965efc24de2d19ed326ed85d94b119baaab971efbc` | BAD_ROM |
| M0001-001882 | Operation Wolf (U) [b4].nes | Bad dump only | `f3921361165f9411b13c0a747394a46c0ee567bfd6e3ef1df4084bc2018e0b2b` | BAD_ROM |
| M0001-001927 | Peter Pan & The Pirates (U) [b2].nes | Bad dump only | `bade2066fd439c8b9fa52107f3ace7f0bcd8c7727d4fa98672bc4137c56375b7` | BAD_ROM |
| M0001-001952 | Pirates! (U) [b3].nes | Bad dump only | `4f6330a08a64604012da75c8ddf63127411b2a538096c2292d8f35c2a2ab3e07` | BAD_ROM |
| M0001-001965 | Predator (J) [b1].nes | Bad dump only | `b73baa8799dff029dc213da205dbcb7808e06b2b1bb5242a9a0b43f8c524bd40` | BAD_ROM |
| M0001-001966 | Predator (J) [b2].nes | Bad dump only | `0d9a39819052bdabc09d5473fb6c71e3e4f9fc46e3093eeaec96eb8c576247bc` | BAD_ROM |
| M0001-001981 | Princess Tomato in Salad Kingdom (U) [b1].nes | Bad dump only | `8949f61f3e7c421760f9e065536d995589732f638710c26deb4c4274ebf5311b` | BAD_ROM |
| M0001-001982 | Princess Tomato in Salad Kingdom (U) [b2].nes | Bad dump only | `c7dcc8e3c9f2e5a216809dbb7a4374cb5fd05e2171179fdb78dba70e13ba46ff` | BAD_ROM |
| M0001-001985 | Pro Wrestling (U) (PRG0) [b1].nes | Bad dump only | `0f207422d62a7571c3ae2a40fa2346eda3442d1c04dc8c19a495a7ed6f551f77` | BAD_ROM |
| M0001-001990 | Pyramid [p1][b1].nes | Bad dump only | `51b4cf02d07723be04c48d5a05109c8f2485407fb10f987a64fb3a4a518df731` | BAD_ROM |
| M0001-002001 | R.C. Pro-Am (U) (PRG1) [b1].nes | Bad dump only | `c28c3d7ce5915fe9192b40f6f0de7a0bd65f74c34ae31eacbe71bebc97706d38` | BAD_ROM |
| M0001-002009 | Racket Attack (U) [b1].nes | Bad dump only | `97e1e3676ccc8f57ce5caa74700e6f7ee130e71c64f5fbc55b66a5b5bdb2e915` | BAD_ROM |
| M0001-002011 | Racket Attack (U) [b3].nes | Bad dump only | `20949da1464279ff8e3a8ca82eb3ae1a8764c616e5c4cf8641cd957ad76bed64` | BAD_ROM |
| M0001-002013 | Racket Attack (U) [b5].nes | Bad dump only | `e2f98582c272cc999f86531cddc9b8c937129b8d856804819530a26a4689f70a` | BAD_ROM |
| M0001-002014 | Racket Attack (U) [b6].nes | Bad dump only | `1fb2812b9460221d44c360773875ee9e1932ceeb601054694c2cf4df74a32a67` | BAD_ROM |
| M0001-002015 | Racket Attack (U) [b7].nes | Bad dump only | `50fd9a2f1f2cee8a44f025eccc3a9a8781732d49f053a523b155bddc9a171433` | BAD_ROM |
| M0001-002022 | Rad Racer (U) [b1].nes | Bad dump only | `3da100d9a23c838be121aa5484ffd2baed3fe4a5dfee74ac32e7909a6070ac18` | BAD_ROM |
| M0001-002045 | RoadBlasters (U) [a1].nes | No bad/overdump label | `8db95f46acd1ba98702aac6089043898bd750de2932fd8866311e6794185c119` | BAD_ROM |
| M0001-002048 | RoadBlasters (U) [b4].nes | Bad dump only | `861f84960358202d31b8649c2cf7498cc9c8ff8e80efbf7cf928a15ef960c29b` | BAD_ROM |
| M0001-002129 | Satomi Hakkenden (J) [b1].nes | Bad dump only | `2557db9db23ca78772fa2b9f3796246c46d2ae625cd0b677fa95c025c9f11494` | BAD_ROM |
| M0001-002130 | Satomi Hakkenden (J) [b2].nes | Bad dump only | `219901e7038283fb6a7c6645a8c06e384d25434c4faf2418eeaed2bab27fc8b3` | BAD_ROM |
| M0001-002133 | Satomi Hakkenden (J) [b5].nes | Bad dump only | `1c5693f7884b0d0ae2b785845c41f6c38f000b7c50b1c974593c9e5271400adb` | BAD_ROM |
| M0001-002170 | Shingen The Ruler (U) [b2].nes | Bad dump only | `c96da478ad3f5c9e8ffe24818214d063fa98ead48e25b75425c8e0a2cf68c6ab` | BAD_ROM |
| M0001-002183 | Shoukoushi Ceddie (J) [b2].nes | Bad dump only | `1ecc6cd661c461fbba418f68edae39ef3f2369156c6d508cf08086da43c5189c` | BAD_ROM |
| M0001-002193 | Simpsons 4 (Swamp Thing Hack).nes | No bad/overdump label | `ad028f786f5d8ec4a33e3f374e2775c6a1e2aebc63e7c09a6fff0edbfeed512e` | BAD_ROM |
| M0001-002226 | Sky Kid (U) [b4].nes | Bad dump only | `26b0dda41efd47dc639ef896fef6644410275b1ea0e3f368fb89d2bd496dfede` | BAD_ROM |
| M0001-002258 | Snoopy's Silly Sports Spectacular (U) [b5].nes | Bad dump only | `6d2e275de31bef065618dbe534a7236549739f152128a4fb796c5a561ba88fe4` | BAD_ROM |
| M0001-002259 | Snoopy's Silly Sports Spectacular (U) [b6].nes | Bad dump only | `073f6a306151a7b6d48fdaa8488f78627fe1502c90f578ad769a2bb3a4813ed5` | BAD_ROM |
| M0001-002296 | Stealth ATF (U) [b2].nes | Bad dump only | `5a5261b434805ae35b7ebd9fad955b60cfd6b4ac77e797eb3e4b3fff46588b03` | BAD_ROM |
| M0001-002299 | Stealth ATF (U) [b5].nes | Bad dump only | `3bad12dcf7666817e0dfb468d6381cf0e3cf2e9fffba06e7d32aa840e6196b6d` | BAD_ROM |
| M0001-002312 | Street Cop (U) [b2].nes | Bad dump only | `c926f538ff3bd9ee30a57a13ddcedba780a111fda762f38afc0b580730606205` | BAD_ROM |
| M0001-002395 | Takahashi Meijin no Bouken Shima (J) [b3].nes | Bad dump only | `46db62607629fbfb34dac6a68baea56ca34c325487ed80cf5330c25e485e7b60` | BAD_ROM |
| M0001-002396 | Takahashi Meijin no Bouken Shima (J) [b4].nes | Bad dump only | `83bdeaed20d2950411f9983e734306e49b078075e40e7fc8f408dd94343d843a` | BAD_ROM |
| M0001-002447 | Tecmo Cup - Soccer Game (U) [b2].nes | Bad dump only | `ba95f268cddca3c20e8d42737d1dcfe032c1b41631c3564e4f82b983858c31ff` | BAD_ROM |
| M0001-002448 | Tecmo Cup - Soccer Game (U) [b3].nes | Bad dump only | `d32256bee69e51397db47a3607abedbb4ba2dbc5f39f9853ff17996d6ec1cd58` | BAD_ROM |
| M0001-002466 | Teenage Mutant Ninja Turtles (U) [b1].nes | Bad dump only | `52c33ea506646165df1328b42c58361bfbd375fdb667114494de2ff3f27dafff` | BAD_ROM |
| M0001-002471 | Teenage Mutant Ninja Turtles (U) [b6].nes | Bad dump only | `4a1bc1c98031afb03d5b916d0503152964d68343eba0b3879018b43200c381fc` | BAD_ROM |
| M0001-002472 | Teenage Mutant Ninja Turtles (U) [b7].nes | Bad dump only | `d8b60d741f2538093b2d1983d809c0d6a3b3d3467ecd212aa844e57d488932d7` | BAD_ROM |
| M0001-002508 | Thunderbirds (J) [b1].nes | Bad dump only | `e7fbd6701c9503c91ee13f6bcc8be83d24c96e6b48a1b92ffed4bafac842b37a` | BAD_ROM |
| M0001-002511 | Thunderbirds (U) [b1].nes | Bad dump only | `9a5926c98ddc1a35ba9cddb69a5526d0e1613d671804d0e10079ef54c2f14aba` | BAD_ROM |
| M0001-002528 | Top Rider (J) [p1].nes | No bad/overdump label | `2ba98fe0cc1f583b0ae5dab22d85418dc0b314fbb38a39610c711eb4536c6854` | BAD_ROM |
| M0001-002548 | Track & Field 2 (U) [b4].nes | Bad dump only | `b071d765e45b60fdcef5f9f48dea388a5aa78f74adf94d9f4eacb46da4daea3f` | BAD_ROM |
| M0001-002555 | Triathron, The (J) [b2].nes | Bad dump only | `b856af90407018a5fd14c552ecbd086a0898ca73b919b7b11a5a3516a1ed8c21` | BAD_ROM |
| M0001-002560 | Tsuppari Oozumou (J) [b3].nes | Bad dump only | `47f29254330a5e4342458aceedcaffa27a125a1a05ab69360534a5aacc1bffae` | BAD_ROM |
| M0001-002569 | Ultima - Exodus (U) [b2].nes | Bad dump only | `c29fcd2745b1508186664b0d27f14b041049e15d23f0d1e51d9c7aa776563e45` | BAD_ROM |
| M0001-002577 | Ultima - Kyoufu no Exodus (J) [b4].nes | Bad dump only | `d712a9466db6ef506770da8231fd2c2673e5a83035c95b5ed845d092b02efb22` | BAD_ROM |
| M0001-002587 | Unknown Multi Cart 4 [p1].nes | No bad/overdump label | `f3eff3d6908a842c3c338ca22670baa8e06880f8e37d87d4a993a8aa99749f14` | BAD_ROM |
| M0001-002591 | Untouchables, The (U) [b2].nes | Bad dump only | `b4239c264ef2eb703a38b0e8d9f50f79bb00f9be8f4a7d99aa46c65c8e112e6f` | BAD_ROM |
| M0001-002616 | Viva! Las Vegas (J) [b1].nes | Bad dump only | `87136486398548f79e2dc2ddc4ab0c274b9bb6a98fe71bb6186de520b10367ab` | BAD_ROM |
| M0001-002663 | Yo! Noid (U) [b3].nes | Bad dump only | `920bc4e2cdaf117466e1dcf656555d43a0831cc90135bb4e4cce016bfd17e09c` | BAD_ROM |
| M0001-002664 | Yo! Noid (U) [b4].nes | Bad dump only | `1def75e3c15701debd55dd3779410d40d601d31880dbc4be82c10f10863d14a5` | BAD_ROM |
| M0001-002685 | Ys (J) [b4].nes | Bad dump only | `0829937c0e015da147aea756e31ffa00b27262c8476f21ee92e7a89684d64ded` | BAD_ROM |
| M0001-002701 | Zelda II - The Adventure of Link (E) (PRG0) [b1].nes | Bad dump only | `28c3d95732b32180d0400887bbae5448d835de24233a66dad37305ed7c6d8b1a` | BAD_ROM |
| M0001-002702 | Zelda II - The Adventure of Link (E) (PRG0) [b2].nes | Bad dump only | `1b7730453d017b636d2783685fa9f4268e06f3d51bd4570dc60759542cd0529d` | BAD_ROM |
| M0001-002714 | Zelda II - The Adventure of Link (U) [T+Swe1.01_MH][b1].nes | Bad dump only | `0f38ac16f788d5c9f772830f1f8ef6b9bda5f766ad89664dc47427d87bb7d3c5` | BAD_ROM |
| M0001-002722 | Zelda II - The Adventure of Link (U) [b1].nes | Bad dump only | `863242ec41107c0140e109dbb1b18237b8af6e1c5435fe3caf31b8b7ce379e21` | BAD_ROM |
| M0001-002723 | Zelda II - The Adventure of Link (U) [b1][T+Gre1.1_Lugia_13gr].nes | Bad dump only | `c62dbc93661bc88742e7885500cf53e99baf6c49e70a1648a5bcb0066e3cc2fb` | BAD_ROM |
| M0001-002725 | Zelda II - The Adventure of Link (U) [b3].nes | Bad dump only | `ba0f85b22800d30005c801c5693aa5d532545ad240e40a8fe3c264acc145acb1` | BAD_ROM |
| M0002-000007 | 1943 - The Battle of Midway (U) [b1].nes | Bad dump only | `96cbbd50b15da7e9bf9f57bb8428df02b1c316b05cfbf6d27629ee767d379435` | BAD_ROM |
| M0002-000011 | 1943 - The Battle of Midway (U) [b5].nes | Bad dump only | `7e4efd7797dc0938c3231c19971fbcbaea9d587b77531ff2c0a653e048889007` | BAD_ROM |
| M0002-000075 | Attack Animal Gakuen (J) [b1].nes | Bad dump only | `3de61c1640d38ced3d7c5537b5046bcf428eeee3721c64a871ee37a3cd05905c` | BAD_ROM |
| M0002-000134 | Bomberman II (U) [b2].nes | Bad dump only | `26320e0694da2cebfc20421c1b4834afcd7ab9fd1096cd1b484fea5767a23dd1` | BAD_ROM |
| M0002-000144 | Cadillac (J) [hM02][b1].nes | Bad dump only | `c6a2f1bbb242eb3ba1e84f7f66baf9bd374de919bcb21091b8253dc9812e0cab` | BAD_ROM |
| M0002-000249 | Daiva - Imperial of Nirsartia (J) [b1].nes | Bad dump only | `681dbe2824e87fbb11799e26c63d93e50ee0ad9006313dfa624809d4066d19e9` | BAD_ROM |
| M0002-000266 | Double Dribble (U) (PRG0) [b1].nes | Bad dump only | `16e6721d4a665dd6fc71b3d7e92b7c34762e6599c5f3ff3ba238b13fcebfeeab` | BAD_ROM |
| M0002-000278 | Dragon Quest II (J) [a1].nes | No bad/overdump label | `1931cea700e5776a998084e712d5acef205054468d2108e8e407e29433d260b7` | BAD_ROM |
| M0002-000290 | Dragon Warrior III (U) [b3].nes | Bad dump only | `72ddaac3dd983c526170079a5812789b05a65f6dce65b7e75395f1b03a2084f3` | BAD_ROM |
| M0002-000291 | Dragon Warrior III (U) [b3][o1].nes | Both labels | `f4f4470b2cdcd8120cc976fc0be632c49310edda0eeff12841148631af8bae28` | BAD_ROM |
| M0002-000303 | Duck Tales (U) [b2].nes | Bad dump only | `d9906995147488670b7a73da22ba3a10e3d7fc69bc6c06f87e633b5ce16acd3d` | BAD_ROM |
| M0002-000304 | Duck Tales (U) [b3].nes | Bad dump only | `132387b5e55939d1528bb243c9da25f9aecbade16dda722237f0f99d187e52a7` | BAD_ROM |
| M0002-000340 | Final Fantasy II (J) [b2].nes | Bad dump only | `9ef89cd8ea91b1147823e781bdddae2b0f6d52ca87e583755e752cbb4df92803` | BAD_ROM |
| M0002-000365 | Final Fantasy II (J) [hM02][b2].nes | Bad dump only | `665067a4becb652811161086fbd0efde780d4ea280265fa8ee6ad26beba20376` | BAD_ROM |
| M0002-000428 | Gun.Smoke (U) [b1].nes | Bad dump only | `8600cca902ef41aa44d8062cfda4c9b3bd76e2f6181e27b4053bdb7c390e6968` | BAD_ROM |
| M0002-000435 | Hana no Star Kaidou (J) [b1].nes | Bad dump only | `5122c6d6c8a9c1bbcd752bd38bfecaee763949f48c50c1966ce9a43cfdab8f3d` | BAD_ROM |
| M0002-000436 | Hana no Star Kaidou (J) [b2].nes | Bad dump only | `b48925b50f9ff9b55bd9b75635c42ed95ff71b6f9dd6b5770a14312b6268706a` | BAD_ROM |
| M0002-000517 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b1].nes | Bad dump only | `499fba3624301870e15976599c953c7f529e4389cc89f9c848b0ccd5e364f3ad` | BAD_ROM |
| M0002-000518 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b2].nes | Bad dump only | `2ad2e8407cd8a3cdacda564e3e49d9a5c715445413958dc050f69bcfaa59ddb9` | BAD_ROM |
| M0002-000520 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b4].nes | Bad dump only | `c74c7cc8542a34d13bfccb915697cec097b1238153503c09e1ef9bc736bbfa87` | BAD_ROM |
| M0002-000533 | Jesus - Kyoufu no Bio Monster (J) [hM02].nes | No bad/overdump label | `7f8199ac4d697862f9115e54018d39ed99349857db3f34eda7744c9720656d4c` | BAD_ROM |
| M0002-000536 | Jesus - Kyoufu no Bio Monster (J) [p1][hM02][b2].nes | Bad dump only | `a91d09811c86edf2da6635a93bb0385a2f0bf8737514c03e747b825b3dca3e21` | BAD_ROM |
| M0002-000547 | Jovial Race (Sachen) [b2].nes | Bad dump only | `b9cb468f88376a70e1c38a6af36442e527e2808e62f60ef3e9d6513af983618e` | BAD_ROM |
| M0002-000557 | Kick Off (E) [b1].nes | Bad dump only | `cce14589ad94eddcb320bb305589b8cac0312af3f438e9a99df8c5ce697791e6` | BAD_ROM |
| M0002-000567 | Kujaku Ou (J) [b2].nes | Bad dump only | `bf55717a08a50dac527306954f91cec2df090bc604cba3ce7f8b403f377030e8` | BAD_ROM |
| M0002-000614 | Magic Johnson's Fast Break (U) [b5].nes | Bad dump only | `7d65b57881342946101418a42d136cfb7be62b3aa7d1165506e73d17a4df1c6b` | BAD_ROM |
| M0002-000622 | Majou Densetsu 2 - Daimashikyou Galious (J) [b1].nes | Bad dump only | `163a5ce3a7b61f019e52f719eac745d4af222766c9897436f976f3c136d1c4f5` | BAD_ROM |
| M0002-000623 | Majou Densetsu 2 - Daimashikyou Galious (J) [b3].nes | Bad dump only | `0acc82c776174cbe767105b03541a1f54d1b23a93d1bc66295b80a19188d2bdb` | BAD_ROM |
| M0002-000624 | Majou Densetsu 2 - Daimashikyou Galious (J) [b3][o1].nes | Both labels | `3e0c148767381f7f1649b373725fb654adea6a197439331b07edc309f8e26ddf` | BAD_ROM |
| M0002-000648 | Mega Girl V1.0 by Clomax Dominion (Hack) [b1].nes | Bad dump only | `eef147baff3583497ef4cadf75c66a9575ce788603ee22e0ac854dd3fa609654` | BAD_ROM |
| M0002-000666 | Mega Man (U) [b2].nes | Bad dump only | `a7aa143f94ada56963a6be829b707228c8cad287bec0874dd2b36c6084d5432f` | BAD_ROM |
| M0002-000668 | Mega Man (U) [b3].nes | Bad dump only | `ceabe164b228a3fd1f98d6d99a2463ab9ccd59b0468706d36c3d861fe7638928` | BAD_ROM |
| M0002-000669 | Mega Man (U) [b4].nes | Bad dump only | `f840a9d70136f90dc151501878282bad7b31c1bd6ce48e53d0e35c598029b0f0` | BAD_ROM |
| M0002-000703 | Mizushima Shinji no Dai Koushien (J) [p1][o2][t1][hM02].nes | Overdump only | `646ebfad978972b79105d7677ee0739b716c492b7b74b79850964025617efb36` | BAD_ROM |
| M0002-000713 | Mottomo Abunai Deka (J) [b2].nes | Bad dump only | `865b8631899e114d67e01afca1583e6c690227fb8fcdf173de976c30552898bb` | BAD_ROM |
| M0002-000746 | Paperboy 2 (U) [b1].nes | Bad dump only | `edf53e697b4b49cb9a55766f781063795bd191bf77c87849f3fd8ade1f40acd6` | BAD_ROM |
| M0002-000748 | Paperboy 2 (U) [b3].nes | Bad dump only | `ecf65c92acc0733e9e7e29843ff9d89be7561ba06ddff87ff821cd9f38c2a9f1` | BAD_ROM |
| M0002-000751 | Power Blade (U) [b1].nes | Bad dump only | `5ba8ba1c1b8620881cfa10dcbfb7d28f0fe0d97bdaf806987b43165a418e50ae` | BAD_ROM |
| M0002-000754 | Prince of Persia (U) [b1].nes | Bad dump only | `09814e02a7f6830ac5f600aa24542614e00fcdb78ece06e50bea2e0f9b36de8f` | BAD_ROM |
| M0002-000756 | Prince of Persia (U) [b3].nes | Bad dump only | `b392327db894f21b5acb5a77342d8ff20d6612f2e77f4603cb60422e97f57be1` | BAD_ROM |
| M0002-000762 | Pro Wrestling (U) (PRG0) [b3].nes | Bad dump only | `94fa7f9087089d60b2228147c6b7866e3d162ae9ffbe0b64ba48dd1f3721eb0d` | BAD_ROM |
| M0002-000837 | Rush'n Attack (U) [T+Swe1.0_TheTranslator].nes | No bad/overdump label | `16516e5d9b087ccc6e4436883538eb061c66928b4956a551436b889fba9a46b0` | BAD_ROM |
| M0002-000854 | Saiyuuki World (J) [b1].nes | Bad dump only | `70ac532fc85d549612dd402b00ddefdc02560492c8c44ced85c9f84449644134` | BAD_ROM |
| M0002-000857 | Salamander (J) [b2].nes | Bad dump only | `f9490cc2bd636c88878552ed4712dae4206e882c423a815abe1349221b63e1a2` | BAD_ROM |
| M0002-000865 | Section Z (U) [b3].nes | Bad dump only | `c85c73eb39097f9db57c9eb846f2d867e07fb0da1d0dd085ef1fd34cbeb19f74` | BAD_ROM |
| M0002-000871 | Seirei Gari (J) [b3].nes | Bad dump only | `f11afd30a05a88c2aa25e3c3db2407628398df3c7b1fe12b7a7afad2f09be153` | BAD_ROM |
| M0002-001017 | Trojan (U) [a1].nes | No bad/overdump label | `d9146b7782ee031c53ad8209c4a428ce1f09e0641d29fceb5120a8db15a364e6` | BAD_ROM |
| M0002-001035 | Ultimate Stuntman (U) [b1].nes | Bad dump only | `872db4e7a8af0551d820d8f87a4c29b681a6b5dfce340fdecdf930f6450d1a20` | BAD_ROM |
| M0002-001036 | VS Castlevania (VS) [b1].nes | Bad dump only | `47807d6cc472cffb880d3411ab9f2d3fc8c3dd392649787d34d230b166b2c0fc` | BAD_ROM |
| M0002-001042 | WWF Wrestlemania Challenge (J) [b1].nes | Bad dump only | `99ea6febf434c09abf3930b72f34c195a620b7328ecd14b77359e77f9d0550d3` | BAD_ROM |
| M0002-001045 | Wall Street Kid (U) [b1].nes | Bad dump only | `2c3da5fb57dfd231967dfafa1f2f608deb90a89eaa7bff5fd6fd87b15dd586dd` | BAD_ROM |
| M0003-000004 | 3-in-1 Supergun [p1][b1].nes | Bad dump only | `af93806c9b3a3b47dd7281d45c694319aa512fe7fe393bd755bbd8ff0f105f04` | BAD_ROM |
| M0003-000052 | Back to the Future (U) [b1].nes | Bad dump only | `243f6a61d02e7ed16540f83071d7ce663922048d55400600c6029f7501036113` | BAD_ROM |
| M0003-000054 | Back to the Future (U) [b3].nes | Bad dump only | `0b6cf2e588bc256d7608eb0fa624012bfa1b4d4a4a7191f5cd337d0fb0170f44` | BAD_ROM |
| M0003-000162 | Dragon Quest (J) [b1].nes | Bad dump only | `854af7d93f33e9cb27bb99b91ce1d674f684d9ccc9392da5f08835122e66f555` | BAD_ROM |
| M0003-000163 | Dragon Quest (J) [b2].nes | Bad dump only | `3f791607660beef541ca0eae5f7df386fec62fb2be6a2956880b14e150cd78b9` | BAD_ROM |
| M0003-000190 | Family Trainer - Jogging Race (J) [b1].nes | Bad dump only | `11b7b6e5e1e19e65f72fc2ca10bd3e6a76997a3e2c735d5e859ba60cf234697b` | BAD_ROM |
| M0003-000279 | Hayauchi Super Igo (J) [p1][b3].nes | Bad dump only | `565d51c54b808e71bb7d3c0515e65597910de86d580bfd45d43b0c49e7645062` | BAD_ROM |
| M0003-000280 | Hayauchi Super Igo (J) [p1][b4].nes | Bad dump only | `39d881194635712a7f6c7da873c9f9b4219b026d17320b513d8a5cdfa75b1005` | BAD_ROM |
| M0003-000297 | Hottaaman no Chitei Tanken (J) [b1].nes | Bad dump only | `cf6c694e8e6af5809761bc482f20d5705539c68d83093399f45fe9039dc6edf4` | BAD_ROM |
| M0003-000407 | Major League Baseball (U) (PRG1) [b2].nes | Bad dump only | `ea3703169b856b3cc1050b67f69c370cb6fb4abec0d1ace38a03873e1062a83a` | BAD_ROM |
| M0003-000440 | Mindseeker (J) [a1][o1].nes | Overdump only | `45b341780e16e10d3445fa6cdb5b23f033cb41b3010808c686ec4d8b1eea2134` | BAD_ROM |
| M0003-000481 | Orgada (TwinBee Hack) [b1].nes | Bad dump only | `ce398bb1183c907601854cc34d059a18c42d4cacd3bf3d02a1c1d5917a1efc07` | BAD_ROM |
| M0003-000510 | Puzzler (Unl).nes | No bad/overdump label | `8984e9d5a747a6e68eacd0df92da674f8348879f299216ba418a54c50cc5c11e` | BAD_ROM |
| M0003-000547 | Seifuku Hen - Shisen Mahjong (Unl).nes | No bad/overdump label | `63824ba14b45a96b8ce400ee4f0db0a55a45024c54233311f42c232efdda9874` | BAD_ROM |
| M0003-000569 | Smash Ping Pong (J) (FDS Hack).nes | No bad/overdump label | `7f307a53d5704ae3e5291cf665b041767e2f26ef5b325377499ba79f08311254` | BAD_ROM |
| M0003-000588 | Space Boy (Metal Fighter Hack) [p1][hM03][b1].nes | Bad dump only | `04b746830785d6db009b2c19e37ed6a439436b865bdbf7388812882d07191198` | BAD_ROM |
| M0003-000624 | Super Fighter Demo (PD) [b1].nes | Bad dump only | `735a7c69a12d3b845e5375dc5a7f25d013c9c5297e0ce5bbfc416d33ed3152df` | BAD_ROM |
| M0003-000644 | Takahashi Meijin no Bouken Shima (J) [b6].nes | Bad dump only | `7ba884d204aaa05b007ff855d20ed283353f0aa0f03e0cb0ee92b8bcb29fc4fd` | BAD_ROM |
| M0003-000646 | Takahashi Meijin no Bugutte Honey (J) [b2].nes | Bad dump only | `e68214986eb139d8e2d90cbd9c388438ce678dfa1b021675b061f6c01163d46e` | BAD_ROM |
| M0003-000650 | Tetris (J) [b1].nes | Bad dump only | `88edd4b8ad763e21a4645d31a4ac5b22163194ba6043d56588332154b85021f4` | BAD_ROM |
| M0003-000686 | Track & Field (U) [b1].nes | Bad dump only | `be01e519893d12b8974ca7c93a295efd7026a3b0a7be32febc171ca727607c0b` | BAD_ROM |
| M0003-000703 | TwinBee (J) [b1].nes | Bad dump only | `800c9ac9bf1f0ce636ae947fa84e8132de168b2c79859f4b8554f959434edf05` | BAD_ROM |
| M0004-000039 | Adventures of Lolo 2 (U) [b2].nes | Bad dump only | `8d9dd3a9c05eee781653c4c027a184f6cab3bd5c1c21717416864a95d3853239` | BAD_ROM |
| M0004-000044 | Adventures of Rocky and Bullwinkle and Friends, The (U) [b2].nes | Bad dump only | `d6ace224c919e7195fb879e8b66cc8063384f60bab527a5dc775846be7c5a56d` | BAD_ROM |
| M0004-000057 | Akira (J) [hM04][b1].nes | Bad dump only | `3a3749eb341f356d19ff916375567f480ab3d2be26141e37a06bfe5fd921abf1` | BAD_ROM |
| M0004-000089 | Astyanax (U) [b1].nes | Bad dump only | `3894120a810e3a0d34f5b08c538c54ca49a8550992632680c7dc4ef3c9c622d3` | BAD_ROM |
| M0004-000109 | Bakushou!! Jinsei Gekijou 3 (J) [p1][hM04][b2].nes | Bad dump only | `89fc3102d9ed75e82e1c5c308622317a350227fc0f3ddc61059e5c4490917e69` | BAD_ROM |
| M0004-000150 | Batman 3 [p1][b2].nes | Bad dump only | `6182442fbc5bd362361140a5fd49de4df5a69bdec3d55cdca6a83672e19a0c5d` | BAD_ROM |
| M0004-000187 | Blue Marlin, The (U) [b1].nes | Bad dump only | `859f4be7185028d8be29585c518bfc49613464a2705039d7f9ae36f86d0d09c8` | BAD_ROM |
| M0004-000237 | Bugs Bunny Birthday Bash (U) (Prototype) [a1].nes | No bad/overdump label | `2aeb4b9ae50f9b04c30f5abf9781d436df7dc7f4d0e7589866f829e1b1cf5c93` | BAD_ROM |
| M0004-000238 | Bugs Bunny Birthday Bash (U) (Prototype) [o1].nes | Overdump only | `d43d9e8ee38056fd4f4bad7707c3ebf00d66399778f91d38023abef0c59a9aae` | BAD_ROM |
| M0004-000239 | Bugs Bunny Birthday Bash (U) (Prototype).nes | No bad/overdump label | `df813c29049b422b95c450be84371dc816bda781610bdc968974252d5d447482` | BAD_ROM |
| M0004-000243 | Bugs Bunny Birthday Blowout, The (U) [b1].nes | Bad dump only | `7f9200371a7933a98f6922c5c4c90694cfa37fc27336c0a49f91fa5bc0a7f5a5` | BAD_ROM |
| M0004-000244 | Bugs Bunny Birthday Blowout, The (U) [b2].nes | Bad dump only | `af007ba8da409929c43041881c6adee802db96fd34c10b15e7609305bee0dff0` | BAD_ROM |
| M0004-000250 | Business Wars (J) [b1].nes | Bad dump only | `5608361a67b1f86b30a0edced248cadf3d6c1af3d8e5b0e2ef485d4c22d78d5a` | BAD_ROM |
| M0004-000259 | Captain America and The Avengers (U) [b1].nes | Bad dump only | `dbc1aae2cc48b5c3e048c5cdeda07c6e3aea44dc6ff49ea4b4032e4f102119cb` | BAD_ROM |
| M0004-000264 | Captain Planet and The Planeteers (U) [b1].nes | Bad dump only | `7810157e0f20ff8fa0bed6b2690cec012c9d2d4eff44bd2d55c95af7041ad4cd` | BAD_ROM |
| M0004-000273 | Captain Tsubasa Vol. II - Super Striker (J) [b3].nes | Bad dump only | `9ce82f7b05079ba0d5290af5352a85909018ad9891f00165c9172bc6bb26db3f` | BAD_ROM |
| M0004-000274 | Captain Tsubasa Vol. II - Super Striker (J) [b4].nes | Bad dump only | `ef8c4196fa44e7476a880fa8c065d7d23bfc2796be52d92281a0ce0e0dc8485c` | BAD_ROM |
| M0004-000281 | Carnage 3 (SMB3 Hack) (Old) [b1].nes | Bad dump only | `adb7323bbc9eea74508ef769593c227664c7ad75a4b8dcc50f100fb7df06491c` | BAD_ROM |
| M0004-000282 | Carnage 3 (SMB3 Hack) (Old) [b2].nes | Bad dump only | `97f244a99682d99d10d5db7f985daabdf754620f48d1c516e314d75a28373c8b` | BAD_ROM |
| M0004-000298 | Chibi Maruko-Chan - Uki Uki Shopping (J) [hM04][b1].nes | Bad dump only | `f60013178ce842fd19073a4531d2f54f8296557f67c1a503b113dcf38596d85c` | BAD_ROM |
| M0004-000344 | Crisis Force (J) [hM04][b1].nes | Bad dump only | `efac1095fcfccf8e9e45b649df8426c66e9f4d2ff1dbc96a53a75123298d8a48` | BAD_ROM |
| M0004-000351 | Crystalis (U) (Prototype) [o1].nes | Overdump only | `4dbfa2f89943e728585e53e24dc717eff81a9e1a886484c2c5204c5da10f6c35` | BAD_ROM |
| M0004-000352 | Crystalis (U) (Prototype).nes | No bad/overdump label | `213b6f47e8efde38064f4ecb98e0892874b24f89c36751d6d8cbe2695f4a19e0` | BAD_ROM |
| M0004-000360 | Cyberball (U) [b1].nes | Bad dump only | `50e7f181f2a1562506b5df6947659e80d92ccc3d5e4036e1010254327a3ea327` | BAD_ROM |
| M0004-000402 | Digital Devil Monogatari - Megami Tensei (J) (J) [hM04][b5].nes | Bad dump only | `88ecacbcf1341a5af682acef49ff086604d22593ba1619bab8e5aedb8a6414f8` | BAD_ROM |
| M0004-000404 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b1].nes | Bad dump only | `c554829c10d1d6a84436f6faf3d3598ae64382e7d23caf1d5874f59c6f433540` | BAD_ROM |
| M0004-000405 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b2].nes | Bad dump only | `c527d1daa5605d0d96fc5b0489317b4c58455f199ed88eb6bda32103f70579c3` | BAD_ROM |
| M0004-000406 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b4].nes | Bad dump only | `1903fbfa09d1dd9f53d07402e7c7ef22228f29fd8c445ddc1434b2ce8e60a66e` | BAD_ROM |
| M0004-000412 | Dirty Harry (U) [b2].nes | Bad dump only | `81c14e272f995368f76b72c32ddcc5dea603118f77583af8aeaf012a7088c7b1` | BAD_ROM |
| M0004-000414 | Dirty Harry (U) [b4].nes | Bad dump only | `0458f6cd6c603dc1cfe37fb996772ab235ea40f935c84123ddbef298c67c92e9` | BAD_ROM |
| M0004-000439 | Double Dragon II - The Revenge (U) [p1][b1].nes | Bad dump only | `58720c716c99d8504fb4b65548b422066af407d5067527d95827a32c6d26257a` | BAD_ROM |
| M0004-000448 | Double Dragon III - The Sacred Stones (U) [b2].nes | Bad dump only | `42933b4eeac0af0b348042c8f4c9b51be286f80d540058d80d13142ef6d6ce52` | BAD_ROM |
| M0004-000449 | Double Dragon III - The Sacred Stones (U) [b3].nes | Bad dump only | `9db2851b7d17745d84f9ae67ef101be2489b1f3c90b7f575d908399ab2354167` | BAD_ROM |
| M0004-000450 | Double Dragon III - The Sacred Stones (U) [b4].nes | Bad dump only | `cd5f862773b16190964bff369d4f58c918b35139dad15f49f51250acc68ed78a` | BAD_ROM |
| M0004-000502 | Earthbound Zero (Demiforce v1.01 Hack-1) (U) [b1].nes | Bad dump only | `0eaebafd5cecee5d779da59896955003570a7d6eed8b8db416f3d70c8458b899` | BAD_ROM |
| M0004-000533 | Family Pinball (J) [hFFE].nes | No bad/overdump label | `d0b9de71cf860bc184e46ab0580262cb8d610c7569914dc542ea093b8036cc76` | BAD_ROM |
| M0004-000534 | Family Pinball (J) [t1].nes | No bad/overdump label | `ed01347f2e800a56ffd0d085bac16d3f6cc4b9fea856557cd2c019d73abc9000` | BAD_ROM |
| M0004-000536 | Family Tennis (J) [b1].nes | Bad dump only | `a8f4fc390c88950ca4196532e03f3a313f6ad90f76bdc806013f21f39662580d` | BAD_ROM |
| M0004-000545 | Famista '93 (J) [hM04][b1].nes | Bad dump only | `fbf7c9f22e59314ec2a4e3b9711f2b1c505563892660243d0a5d70252c5649a2` | BAD_ROM |
| M0004-000547 | Famista '94 (J) [hM04][b1].nes | Bad dump only | `390722899a4ea1312ac7e32573c70679a3aea8b87b6cd4cc5c9e4d8ed817eb72` | BAD_ROM |
| M0004-000570 | Final Fantasy III (J) [T+Por1.0_Hexagon][b1].nes | Bad dump only | `14f50301d8d1676aa564d8ff1feb59cfd261c6566b7b8511ec82bee4cdfe78f1` | BAD_ROM |
| M0004-000595 | Final Fantasy III (J) [b2].nes | Bad dump only | `166e647c9aa1dd63d0b0a2877013fad8a7f578ff4f93cb82986178b2ce812bd9` | BAD_ROM |
| M0004-000596 | Final Fantasy III (J) [b3].nes | Bad dump only | `ecc098f1c45df5f713c71c244800ccd5e4c51d85fb41e078ede91f1af5082222` | BAD_ROM |
| M0004-000605 | Final Fighty (Hack) [b1].nes | Bad dump only | `6dbf82fbf4e973de40ceb3453fc82015a99c586f1aeb950fbeefe8e5b773b94e` | BAD_ROM |
| M0004-000611 | Fire Emblem Gaiden (J) [hM04].nes | No bad/overdump label | `bd3a88876c4e578685860e1cc2116ba9bd3a92df6df3dc37e421a4e3a93f524e` | BAD_ROM |
| M0004-000612 | Fire Emblem Gaiden (J) [hM04][T-Eng].nes | No bad/overdump label | `71436c4008d2278eb6d829af18821be2744a0dfb63ff0d74c6aeaf80a07ee91b` | BAD_ROM |
| M0004-000647 | G.I. Joe (U) [T+Spa_Chilensis][b1].nes | Bad dump only | `61aaa826ec1fc61fa1d7cffcf08ca6c31513bed177fe50ab4a3034a6de9c31b4` | BAD_ROM |
| M0004-000655 | Galaxy 5000 (U) [b2].nes | Bad dump only | `bfe189d5ef6b003b9187786b0cbe665cfebbb5c12976fc5735f6b2cbc33046cf` | BAD_ROM |
| M0004-000657 | Galaxy 5000 (U) [b3][o1].nes | Both labels | `dbd12e0939033613d33b13e5b2d900d07a407e04d276907b8b8617890fcb5811` | BAD_ROM |
| M0004-000662 | Ganbare Goemon 2 (J) [hM04][b1].nes | Bad dump only | `a1f1e01d0aec022ae5efa127c088067115eea728048465d83c32834e0006762c` | BAD_ROM |
| M0004-000670 | Garou Densetsu Special (As) [b3].nes | Bad dump only | `f660937ca68b907ceddc0352346b0eee9e0a5f3466e04946cbccd3bb321ae182` | BAD_ROM |
| M0004-000679 | Gauntlet (Unl) [b2].nes | Bad dump only | `c818fa2cfd562978239a3ef033bdd1734b2117efeec67232d492c23b9ee0b9ce` | BAD_ROM |
| M0004-000680 | Gauntlet (Unl) [b3].nes | Bad dump only | `3075f428529230ae1b72531b564e1d44cbedf0e2d3d7cdd93ad3548b826c9fc3` | BAD_ROM |
| M0004-000696 | Goal 2 (PAL) (PD).nes | No bad/overdump label | `c10491d334de7f56447da6f6567be5b0e2507c143fb853e8f763bf5447bc8cb2` | BAD_ROM |
| M0004-000701 | Gold Medal Challenge '92 (U) [b1].nes | Bad dump only | `3d6a28114375fe5310f4dd4a5cd5fb6c68acc733b650c461a743711a3b812ba6` | BAD_ROM |
| M0004-000702 | Gold Medal Challenge '92 (U) [b2].nes | Bad dump only | `4fbfbf95f6abe6182903af310ec0cafbaf1204b2a7a9973a3ec406f2f6ff1cba` | BAD_ROM |
| M0004-000703 | Gold Medal Challenge '92 (U) [b3].nes | Bad dump only | `a79e9a465f8bbb99c42e2f51e7ef64ff9a8aebb1a71fb9851e5cf4aa33fcee44` | BAD_ROM |
| M0004-000705 | Golf (JU) [b2].nes | Bad dump only | `c39a07cf287e9d843579ede0f6af1dac3c2f25da80ea26c153fe0ac661afaf15` | BAD_ROM |
| M0004-000706 | Golf (JU) [b3].nes | Bad dump only | `42055f2e7f7bbda7e1c05bd83bbbd6d23e8dadaa8e73dfb546a6d401d9f88dbf` | BAD_ROM |
| M0004-000708 | Golgo 13 - The Riddle of Icarus (J) [b2].nes | Bad dump only | `ba70464bf3c4a1b6cc463262c59872f188630d4d3e12222b0e5ac4a7229fbfa1` | BAD_ROM |
| M0004-000712 | Gorilla Man, The (J) [b2].nes | Bad dump only | `6f10abf48bc3b028029b5fdac37be9cb95eaa609bca430a36a26539d706c4e50` | BAD_ROM |
| M0004-000717 | Gradius II (J) [hM04][b1].nes | Bad dump only | `0375622d25125079f273f45f92dbd775cf05fbac5eef8ef2734b09d85890b3a7` | BAD_ROM |
| M0004-000718 | Gradius II (J) [hM04][b2].nes | Bad dump only | `2bad9db77d72cce60d55198342f3c0d4fe5e6258abac349edac23df6e8118bb4` | BAD_ROM |
| M0004-000726 | Gremlins 2 - The New Batch (U) [b2].nes | Bad dump only | `b1cdd2d3f3978a04a1e7538dcea3570386c257160e1cab94eae9e91cf46d1c98` | BAD_ROM |
| M0004-000727 | Gremlins 2 - The New Batch (U) [b3].nes | Bad dump only | `f2a06a998b29f2f91b94fe4dc8c07926909da794f1c474b42977bb4546d4eaf4` | BAD_ROM |
| M0004-000806 | Ikinari Musician (J) [b3].nes | Bad dump only | `578af4f31ad31534fd890c3b2e6459387d25d76b76906d98f28cfc1595c57cff` | BAD_ROM |
| M0004-000848 | Jackie Chan (J) [b1].nes | Bad dump only | `d12904b3002763d40c8a07cea42f08c7863bfc3f39fbb33e4957f19f0afdabd2` | BAD_ROM |
| M0004-000856 | Jackie Chan's Action Kung Fu (U) [b2].nes | Bad dump only | `9d9c00be4e1a13e33baa053b841490961ec0605522352fb8066806c2789d2334` | BAD_ROM |
| M0004-000861 | Jajamaru Ninpou Chou (J) [hM04][b1].nes | Bad dump only | `e22dd938e71edf77ce55f688f67671b72da4b42699e9ffd2a705f1153d6dc49b` | BAD_ROM |
| M0004-000866 | Jarinko Chie - Bakudan Musume no Shiawase Sagashi (J) [hM04].nes | No bad/overdump label | `7c2c2c808f143fec35cefc88b54481304ac7a466d7e20e28d40361c1130a63c8` | BAD_ROM |
| M0004-000880 | Jovial Race (Sachen) [b1].nes | Bad dump only | `625a980379b2f69e4052772a139e4475c9e8894475902fb6adf908f9d7cd615e` | BAD_ROM |
| M0004-000927 | Kaijuu Monogatari (J) [hM04][b1].nes | Bad dump only | `699463a269aaccf08a66e6cc3bd681de7625641e5038607acbce9f1d57ead90e` | BAD_ROM |
| M0004-000930 | Karnov (J) [b1].nes | Bad dump only | `f3036dbbcbcc79709bed5d2cfadf9e7948deb94be5f9d8cda1c922c40e910fda` | BAD_ROM |
| M0004-000931 | Karnov (J) [b2].nes | Bad dump only | `3645e544f8fcfbc8dfa36fef2aaf8f31048417d104636e88c2e7f0d1ff8f1e5a` | BAD_ROM |
| M0004-000953 | Kick Master (U) [b1].nes | Bad dump only | `6ca71bc4f4779f26f2b519937c8723f7084472bda5a3b2e5a6f3afa281bdf649` | BAD_ROM |
| M0004-000967 | King Kong 2 - Ikari no Megaton Punch (J) [hM04][b2].nes | Bad dump only | `007d4f2ddca1f52b427c3bea553959a1ca14766bf504fe6c98d14dff71d61354` | BAD_ROM |
| M0004-000986 | Kirby's Adventure (U) (PRG0) [b6].nes | Bad dump only | `f5119c7913215a0352b5419363fa3dd09cd3ea1b1786a024ab04cdd5617f3858` | BAD_ROM |
| M0004-000987 | Kirby's Adventure (U) (PRG0) [b7].nes | Bad dump only | `9e0926e9ebfbe66b44ddff58c869dae62348027e136bcc607212d2c8d96e9af6` | BAD_ROM |
| M0004-000988 | Kirby's Adventure (U) (PRG0) [b8].nes | Bad dump only | `7018b6e09138390a62e60e90a0e104c74ab0c13d9efd30485352d37dd232ce66` | BAD_ROM |
| M0004-001018 | Krusty's Fun House (U) [b2].nes | Bad dump only | `ee87295808beabc6a69c25a1fbf2ddbd58c4606f74f2cc1a204344dc0df3117f` | BAD_ROM |
| M0004-001031 | Kyouto Zaiteku Satsujin Jiken (J) [hM04][b1].nes | Bad dump only | `512a58dc7c1875e007a1c5dc5c3a0792921d9b1ef1e1d77b7ba21ffb611907d9` | BAD_ROM |
| M0004-001034 | Kyuukyoku Harikiri Stadium (J) [hM04][b1].nes | Bad dump only | `54beecd22efb0312adc9a0db119cfdb41aaa96a40717cf4eb70e87ec184b8a5f` | BAD_ROM |
| M0004-001041 | Last Armageddon (J) [h1].nes | No bad/overdump label | `fc72bc311e9ea9161fc293911e4ec8f01949515482caa3f86a24b1ad9b5a83cc` | BAD_ROM |
| M0004-001107 | Mafat Conspiracy - Golgo 13 (U) [b1].nes | Bad dump only | `362e15de0a20bedb1fe8026f2941c9479d0b1a133044ff8fd241d662dd291848` | BAD_ROM |
| M0004-001110 | Mafat Conspiracy - Golgo 13 (U) [b4].nes | Bad dump only | `c42bd17be070e0e153502ae847f6cdf824f3320064544f4bc360490be6e197cf` | BAD_ROM |
| M0004-001141 | Mario Family 10-in-1 [p1].nes | No bad/overdump label | `e2be32b26d306e1e8f72e87b7b66e3108cfe1a53a05c12a4531a05ed7bfc0ee0` | BAD_ROM |
| M0004-001153 | Masuzoe Youichi - Icchou Made Famicom (J) [b2].nes | Bad dump only | `da178207f6b4543b57ae004b7cdf74f62882010c5046245aa7df7f307e173719` | BAD_ROM |
| M0004-001199 | Mega Man 5 (U) [b2].nes | Bad dump only | `68ae6977fa49c0ba1bb74d3c8cb5071c2df0f98b9bde036b868509f9bb990f30` | BAD_ROM |
| M0004-001200 | Mega Man 5 (U) [b3].nes | Bad dump only | `c9fec214baf98115c6ffd6c2ea3bada043d11e55cc6346c49e50f186774c388a` | BAD_ROM |
| M0004-001204 | Mega Man 5 (U) [b7].nes | Bad dump only | `fa2c0b44ac2c93c6adf2567ad3d2034dbfe3c1d08fb9bb7ef79f1006306db9ab` | BAD_ROM |
| M0004-001225 | Mega Man 6 (U) [b4].nes | Bad dump only | `f6dc5f4ef5cf3a52d766d9a534a5bdcc55cf19ac6a221e846ddfb2a1dbc50e19` | BAD_ROM |
| M0004-001227 | Mega Man 6 (U) [b6].nes | Bad dump only | `e7a25c5004219610271863bf0f13786e9fede7095b19eb546d129b4aac3d7ec0` | BAD_ROM |
| M0004-001229 | Mega Man 6 (U) [b8].nes | Bad dump only | `9858c1049cc1916fe6d3efaed370582ab9fdca6eb2f7cf4bb1445ad1ca4baa2e` | BAD_ROM |
| M0004-001243 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [b1].nes | Bad dump only | `870347f6205438f5ab41ce1a962ed0ac64dd9d3fc6cba928804d9859752d073a` | BAD_ROM |
| M0004-001244 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [b2].nes | Bad dump only | `0a3b6221b9463a528b199ee63c8efbdb0e2e72c897a5154f0286b9ed43dfd6f6` | BAD_ROM |
| M0004-001245 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [h1].nes | No bad/overdump label | `4436c07af7f72fe475479b917c0a52906bb15de9945c045b96159ed0f895a561` | BAD_ROM |
| M0004-001288 | Mighty Final Fight (U) [b2].nes | Bad dump only | `02006e2dfd1ce4bc791c80a1d000f1357944b13537fea59edadf0b55d537b133` | BAD_ROM |
| M0004-001293 | Minelvaton Saga (J) [hM04][b1].nes | Bad dump only | `07df1aac326c85bd2d2e4257c0f9bb45d588b548021b1897cc38ad6a74888dfc` | BAD_ROM |
| M0004-001345 | Nakajima Satoru - F-1 Hero (J) [b1].nes | Bad dump only | `107ea0f362f19ef3e123bd81dec9334892303c07c3bec8bf99e33340435f88b4` | BAD_ROM |
| M0004-001346 | Nakajima Satoru - F-1 Hero (J) [b2].nes | Bad dump only | `b934c4883d93c4e947a02807d1304f3ccaf1e41b33ab97e43c35c67c24c27a69` | BAD_ROM |
| M0004-001352 | Namcot Mahjong 3 - Mahjong Tengoku (J) [hM04][b1].nes | Bad dump only | `38f2cafb2f46e66335c6eef9877500e56957c126cad24d8d7e9d41f72b3aa154` | BAD_ROM |
| M0004-001378 | Nightshade (U) [b2].nes | Bad dump only | `87bf151d14a9738889e022b4727c29d0234988fb5c0af06334912e5f42f75e07` | BAD_ROM |
| M0004-001391 | Ningen Heiki - Dead Fox (J) [b1].nes | Bad dump only | `3462466b72d6ec8ff59cec55e23fef9b07ae2f90ec089d3ee318855165d0685f` | BAD_ROM |
| M0004-001439 | Nintendo World Cup (U) [b2].nes | Bad dump only | `d3519a9e3c63bd80cc71cece11ee38c5b86bcd95ec42c90373725fad27f16e36` | BAD_ROM |
| M0004-001440 | Nintendo World Cup (U) [b3].nes | Bad dump only | `636e091eac3018e4470e3ad21861c0f4dea281796058d12b9fe79ff736ab3fec` | BAD_ROM |
| M0004-001449 | Noah's Ark (E) [b1].nes | Bad dump only | `eb65c82cf173547c51e82bcb5f0481a051865db52389b5cd73cc9c4a5796e372` | BAD_ROM |
| M0004-001450 | Noah's Ark (E) [b2].nes | Bad dump only | `37cd9c02abbcb25ec53572165b92fbbe67a1a96bd6e9b9c675c324e3e9f325c4` | BAD_ROM |
| M0004-001454 | North & South (U) [b1].nes | Bad dump only | `a53f8ca265a600e6db188710764669afcf65a93619fb71148ca95c3ea65e50ee` | BAD_ROM |
| M0004-001455 | North & South (U) [b2].nes | Bad dump only | `4b028f1238bbfa03860ad5e25dea34dbd53cc8931d0328f3fb1774309f2d5afb` | BAD_ROM |
| M0004-001457 | North & South (U) [b4].nes | Bad dump only | `2592af48867a4127da05d8d62a9be91fbf464268d34965ff64f4393820994670` | BAD_ROM |
| M0004-001513 | Power Blade (U) [b3].nes | Bad dump only | `eff6a4f0e1d1c76d8b332d4634bcaab2780fcc223a22c025fa0e57f86c3f59ed` | BAD_ROM |
| M0004-001526 | Pro Yakyuu - Family Stadium '88 (J) [b1].nes | Bad dump only | `177e497ceb0ae47bef2e5dc103fd5c42f43ade699ef290120549c85561c9be3d` | BAD_ROM |
| M0004-001527 | Pro Yakyuu - Family Stadium '88 (J) [b2].nes | Bad dump only | `18b4cf49bb580be51b55143b9e810dac1e8d275bfa1910e7246091e37ac2faad` | BAD_ROM |
| M0004-001531 | Probotector II - Return of the Evil Forces (E) [b1].nes | Bad dump only | `b8a484456970328e897b28675ab82051245e8dd5a74e785fa5784ecb7f6dc9b6` | BAD_ROM |
| M0004-001534 | Proto Man (Mega Man 5 Hack) [b1].nes | Bad dump only | `dcb630b6cc8a28e3de07f81775b3b2a2fd73c90ea811328ef05d7206ca4b760e` | BAD_ROM |
| M0004-001574 | R.B.I. Baseball 2 (U) [b9].nes | Bad dump only | `ec26fd6e02bd2ecd3455b574f3f8e46aa31c21a266ae7f8e8536d1ee2cd48af7` | BAD_ROM |
| M0004-001576 | R.B.I. Baseball 2 (U) [bb].nes | Bad dump only | `21d4de6707ade1964c07c703b371db7b45ad3a3bdf28e3f9d6791e2530f144cd` | BAD_ROM |
| M0004-001626 | Riddler's Escape From Arkham (Mega Man 3 Hack) [b2].nes | Bad dump only | `6b754046753b0b079dae461cc98ed184af26ce3a798afdc218a3844d43f0f1d9` | BAD_ROM |
| M0004-001649 | Road Runner (U) [b3].nes | Bad dump only | `0734b833bc837a2c04812e690ddd6075d8664d7d990e6ab1140439baa471892c` | BAD_ROM |
| M0004-001666 | Robocop Vs The Terminator (U) (Prototype) [a1].nes | No bad/overdump label | `abdd21a3042e7d279fe74aeaee316e3f24b94c4b9f180a8569257ac9143ff399` | BAD_ROM |
| M0004-001686 | Rockman 3 - Dr. Wily no Saigo! (J) [p1][b2].nes | Bad dump only | `b34aeaf6e366e69538f01d390ddbc9d0cc932b77b0083be1cd6694de1fe6be55` | BAD_ROM |
| M0004-001687 | Rockman 3 - Dr. Wily no Saigo! (J) [p1][b3].nes | Bad dump only | `97d2444b18b96d8d73196198a4cd325cd7e08c9754acee66cfe3b9c84e87985b` | BAD_ROM |
| M0004-001695 | Rockman 4 - Aratanaru Yabou!! (J) [b4].nes | Bad dump only | `23080e359705ee2a6593a1977b389dc9d395a14c4c6e136fd26213c9d847d65c` | BAD_ROM |
| M0004-001719 | Rollergames (U) [b2].nes | Bad dump only | `c3ae16fe65410c25623ba8c4813ec85f9550b198d27d89ae98c58140b4f3e3e4` | BAD_ROM |
| M0004-001725 | Roundball - 2-on-2 Challenge (U) [b1].nes | Bad dump only | `597960ef474422a5de47ceaf8ffaa84fbd9cc3883ae3f23f5baf5b3286cbe499` | BAD_ROM |
| M0004-001726 | Roundball - 2-on-2 Challenge (U) [b2].nes | Bad dump only | `7b1ede52978cc4def0df059ddfa04ed6d41d0e7fe0dd541473414cc8fc7b6295` | BAD_ROM |
| M0004-001727 | Roundball - 2-on-2 Challenge (U) [b3].nes | Bad dump only | `063ad99786f78a2a75f40b472181953692b65fc15e16196fba7a21dcd74e1a3b` | BAD_ROM |
| M0004-001763 | Sansaara Naaga (J) [b2].nes | Bad dump only | `00d5b333ff1319a3f1a16313302ab8afad0e33aac78306ba3761cc9d453dce66` | BAD_ROM |
| M0004-001816 | Simpsons, The - Bartman Meets Radioactive Man (U) [b2].nes | Bad dump only | `671b5527cf45159a9982739ef761d90fcbc34add25513e6e9c2e5fee6473a9df` | BAD_ROM |
| M0004-001875 | Star Wars - The Empire Strikes Back (U) [b4].nes | Bad dump only | `ac870b31ed4eedc34bf2b7881b96eb108d26134a79194f5f56ea2ce59fbee1e1` | BAD_ROM |
| M0004-001895 | Strange Mario Bros 2 (V06-12-2000) (SMB2 Hack).nes | No bad/overdump label | `fd2b3dcb010eaf81f891173a27d39f6f9696bb238f0d2bc7c38ec4d1db26a983` | BAD_ROM |
| M0004-001904 | Street Fighter 2010 (U) [b4].nes | Bad dump only | `9ca7e926f35a66c760d4e19a24a23ee0dd1f2e0354179768d64c58869250ba4f` | BAD_ROM |
| M0004-001917 | Sugoro Quest - Dice no Senshitachi (J) [b3].nes | Bad dump only | `0e763c88fdd5edbbab3551827211a06e8abadbb140e3608326af3f392f014d32` | BAD_ROM |
| M0004-001970 | Super Donkey Kong 2 [p1][a1][b2].nes | Bad dump only | `1cead2029e72bd3f115929f13be3e2117ec0d8fc147db2e91479b693978dc600` | BAD_ROM |
| M0004-001971 | Super Donkey Kong 2 [p1][b1].nes | Bad dump only | `f9a0bbc57cdff5192ba5f473781570021ccf8c0e126eeaa050c58439ceb86227` | BAD_ROM |
| M0004-002006 | Super Mario Bros. 2 (J) [b1].nes | Bad dump only | `4f6325cce85c3e22a92b78196c1ee8184b4e708eeb31d93272fc8e1c05c64d84` | BAD_ROM |
| M0004-002024 | Super Mario Bros. 2 (U) (PRG0) [b1][T+Gre].nes | Bad dump only | `a9886f224efc588a342871f7df253c33e1c42cc9907e1a8ad9f4d8a397042ef4` | BAD_ROM |
| M0004-002032 | Super Mario Bros. 2 (U) (PRG0) [b7].nes | Bad dump only | `9ad8919600dc880cb141139d90696a3f105a325c33af7fe0bf49eae141258f38` | BAD_ROM |
| M0004-002035 | Super Mario Bros. 2 (U) (PRG0) [o1][T+Gre1.0_Giama][b1].nes | Both labels | `565698b116894cca865bf36274cd7918aacda0dac77aaf3729eb1a847394d0c9` | BAD_ROM |
| M0004-002069 | Super Mario Bros. 3 (U) (PRG0) [b1].nes | Bad dump only | `a0ae8d5fd1899c5ad1e530900137eebc5b1e42d53f6746871e3a370e0cca862d` | BAD_ROM |
| M0004-002070 | Super Mario Bros. 3 (U) (PRG0) [b2].nes | Bad dump only | `1d03702b88885f20c39c9b743228d92d51343e1e725c1c3d4cb7bc856fe1cdf3` | BAD_ROM |
| M0004-002180 | Takeshi no Sengoku Fuuunji (J) [hM04][b1].nes | Bad dump only | `60d3c9bd1e33e5629097890da590ea7972ed7d55d19280f60ef59367634eb16f` | BAD_ROM |
| M0004-002184 | Tecmo NBA Basketball (U) [b2].nes | Bad dump only | `20f99fce8e087c09f3760d9ff74f4ce7a27ef35c0e7798664cdfd5e85755fd30` | BAD_ROM |
| M0004-002185 | Tecmo NBA Basketball (U) [b3].nes | Bad dump only | `87799d2acab765d6625e8d3e16d25c2a13d33aaf5bfb2fdb8cf16f13f03d19ab` | BAD_ROM |
| M0004-002241 | Teenage Mutant Ninja Turtles (J) [b1].nes | Bad dump only | `7e1653119e71cb44301e291e612bcc16c00c8fcf744d08a6d74681490859aa17` | BAD_ROM |
| M0004-002257 | Teenage Mutant Ninja Turtles II - The Arcade Game (U) [b2].nes | Bad dump only | `1fe95dc83fb7231486e4318cd30ed93e9f4901eb8ac9af8d873826fe3c4f0f47` | BAD_ROM |
| M0004-002267 | Teenage Mutant Ninja Turtles III - The Manhattan Project (U) [b2].nes | Bad dump only | `5d4f607a479c1946aab81ae67a2523ad9fff9119369ec1cf7dd2799b2541f490` | BAD_ROM |
| M0004-002305 | Terminator 2 - Judgment Day (U) [b2].nes | Bad dump only | `f6e082837f1815aadb6657cb1d9db6f67e3e988e39b2d4fc0c4bf2b6eeaab99d` | BAD_ROM |
| M0004-002306 | Terminator 2 - Judgment Day (U) [b3].nes | Bad dump only | `e6b5fee1563885419029236e898a246f3fa52284518728c2143d9f94e8034d99` | BAD_ROM |
| M0004-002324 | Tetris Flash (J) [b1].nes | Bad dump only | `a6f92052d5225bb4ab28a4cf2db10458b9cd617c61c850730e9897809228fbf6` | BAD_ROM |
| M0004-002330 | Tie Fighter 2 (SMB2 Hack) [a1].nes | No bad/overdump label | `8e03e12c3765ff17116e139237a1482693525eb484628fd15885716aa634b8fa` | BAD_ROM |
| M0004-002345 | Tiny Toon Adventures (U) [h1].nes | No bad/overdump label | `69ac604bb670605dba8d3b098a3c7ab0c9c1eb39f138fb8f8386af8e04462cdc` | BAD_ROM |
| M0004-002372 | Tom & Jerry and Tuffy (U) [b1].nes | Bad dump only | `00cf78ed84c67da3544fe30428aacde90c10a6a48bfa01262bb16b53ff3507c5` | BAD_ROM |
| M0004-002463 | WWF Steel Cage Challenge (U) [b3].nes | Bad dump only | `de62edc3d569bf10a844e6f5f56e87b009dc80add6ed243ca33badd5db3ece21` | BAD_ROM |
| M0004-002487 | Wario's Woods (U) [b3].nes | Bad dump only | `6cf555027929b0a54e54ee712ea6aa94d600edd9672910c9383bc924d3cc163c` | BAD_ROM |
| M0004-002495 | Werewolf - The Last Warrior (U) [b2].nes | Bad dump only | `461d4e537de6d7b63786523b08b5329ed7a4e96e0475c7e974912a766fe7d835` | BAD_ROM |
| M0004-002501 | Where in Time is Carmen Sandiego (U) [b1].nes | Bad dump only | `0c58bd256237c604e77a7c7cdde977e85f4c43add7f56a88774f387bcd269d0a` | BAD_ROM |
| M0004-002502 | Where in Time is Carmen Sandiego (U) [b2].nes | Bad dump only | `f8bacdd08d0d801f311cc5f6f8f9d151491a945aa457a5c2090bd2ad4d6d4d3e` | BAD_ROM |
| M0004-002503 | Where in Time is Carmen Sandiego (U) [b3].nes | Bad dump only | `590f247251bd3548f79b64e43acd18900332ea24ffadbc937fd1bb6213e12d76` | BAD_ROM |
| M0004-002508 | Where's Waldo (U) [b3].nes | Bad dump only | `0694dedaf3e4d4bf2ea08fd1890028822dea6e8f8589fd9986ba45c11641403e` | BAD_ROM |
| M0004-002524 | Wizardry - Legacy of Llylgamyn (J) [b2].nes | Bad dump only | `3abbcc6e0cd1d1d4c2782e6f40e93e4b495c1e50651a7f354e3cf6eab8743d16` | BAD_ROM |
| M0004-002573 | Yume Penguin Monogatari (J) [b1].nes | Bad dump only | `ba15af8b450c17b37616abc66c67a8c7258210834fef741f23ed73e8b991a424` | BAD_ROM |
| M0004-002579 | Yume Penguin Monogatari (J) [p1][b1].nes | Bad dump only | `2c3a26ab1e1ac672a839c673adc4c8bbe2d81d7d46321da66594ab8866a4ec9e` | BAD_ROM |
| M0004-002593 | Zombie Nation (U) [b2].nes | Bad dump only | `ad1de3e0590494abe470b72ff8ea98bdb97ee0a8c74108815001c0fa3a99306d` | BAD_ROM |
| M0004-002594 | Zombie Nation (U) [b3].nes | Bad dump only | `675f3b0845ef28e1d9696db9297eb77b19bd0b1fa03c2a068b9b8f8d784ca752` | BAD_ROM |
| M0004-002595 | Zombie Nation (U) [b4].nes | Bad dump only | `b7640930d1eee531a104838375f4486b44c9631c6b3d84813fd06073090b696c` | BAD_ROM |
| M0005-000004 | Bandit Kings of Ancient China (U) [b1].nes | Bad dump only | `ea2d7e8a3017d68f76d4ccb9f1f9fc5b8fcaef3d4d889e324a86100f72f308a4` | BAD_ROM |
| M0005-000019 | Castlevania III - Dracula's Curse (U) [b2].nes | Bad dump only | `c840595e98a2f90f080815632a53c4e703770fbb4849e03e09f99a92ac0c9da2` | BAD_ROM |
| M0005-000020 | Castlevania III - Dracula's Curse (U) [b3].nes | Bad dump only | `92474d0d52d1f0a9fed1150e5008d04772ca4f89ef29e5653247be16f5b1e496` | BAD_ROM |
| M0005-000032 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [p1].nes | No bad/overdump label | `7d8e4085d6cfc542d8b1f23c553d019c37d6ce555dbe98ffda97a425c993270d` | BAD_ROM |
| M0005-000063 | Romance of the Three Kingdoms II (U) [b1].nes | Bad dump only | `c3cd6ddb0fe0e06c3ed3131d79cde8be70f85132785c40cf856a6ab16846e9c0` | BAD_ROM |
| M0005-000067 | Romance of the Three Kingdoms II (U) [h1].nes | No bad/overdump label | `e7560e8608a1747b629f56f9379054491c1ac20bff101cae6402f1a5f4da9544` | BAD_ROM |
| M0006-000005 | Arabian Dream Sharazaado (J) [hFFE][b1].nes | Bad dump only | `84e29fae84ff2c9aeff9d543edac530250683ad9e28427a20aa86576e4ac893e` | BAD_ROM |
| M0006-000012 | Booby Kids (J) [b4].nes | Bad dump only | `040824baf6851ad8704d084436633c06f116892bcfa588f53c371a1a1b51abf6` | BAD_ROM |
| M0006-000019 | Dokuganryuu Masamune (J) [hFFE][b1].nes | Bad dump only | `9da98da9aff1e27ee289c4fef00b30ef3b2de092014f8ffd087b53b72142dfea` | BAD_ROM |
| M0006-000025 | Dragon Scroll - Yomigaerishi Maryuu (J) [hFFE][b1].nes | Bad dump only | `742eb37ceb66816065904135bdf5fed41bcc55f6f417a7dd03ac0d2ed7259066` | BAD_ROM |
| M0006-000033 | Ganbare Goemon! - Karakuri Douchuu (J) [hFFE][b1].nes | Bad dump only | `7af7fd4756bca3e5a9e145b09b737745ce4d9dbb6d0f36e9bfb247c125b7d4bd` | BAD_ROM |
| M0006-000036 | Ganbare Goemon! - Karakuri Douchuu (J) [hFFE][b4].nes | Bad dump only | `e2ff28d198ceaeedd10f7c33f837369dba0574ab628d5a81ada75f3a1be1f361` | BAD_ROM |
| M0006-000040 | Gegege no Kitarou 2 - Youkai Gundan no Chousen (J) [hFFE][b1].nes | Bad dump only | `6ec407a25762f3ae7e1431cf21016f0d0fa1877e0febbe384a29945ef3d933b9` | BAD_ROM |
| M0006-000063 | Kamen Rider Club (J) [hFFE][b1].nes | Bad dump only | `e7d4fa2718a955ec6932fd4872ab62b829e81c68df7675d1b4a0fa79375bc192` | BAD_ROM |
| M0006-000067 | Mito Koumon (J) [hFFE][b1].nes | Bad dump only | `1b876cdc0c7f1ca7b2605659df787d0c6a403a55822f2a6ade07f631e68b58ed` | BAD_ROM |
| M0006-000078 | North & South (U) [b5].nes | Bad dump only | `8a32b4f421af225ef8ed4427bd07717906128006cfd5883c3340af79fedcef5d` | BAD_ROM |
| M0006-000082 | Saint Seiya - Ougon Densetsu (J) [hFFE][b1].nes | Bad dump only | `0cb54d654f50104eb632fa0c6a166c0022a5a2732311c1e84d774dbf5c9f9197` | BAD_ROM |
| M0006-000101 | Wai Wai World (J) [hFFE][T-Eng][b1].nes | Bad dump only | `523da52f4f64fac8887cdf9105451f3cb11af31fd9e9d9c66748506da3bea495` | BAD_ROM |
| M0006-000103 | Wai Wai World (J) [hFFE][b1].nes | Bad dump only | `31dd565042726e9ff48192d3dd720827d8ed0d17a4f3f3389c290ed186095bca` | BAD_ROM |
| M0006-000104 | Wai Wai World (J) [hFFE][b2].nes | Bad dump only | `92fe7dc10a65d97f1d61676b275d915147760bdbdfef8ce15801e61d4b3687a0` | BAD_ROM |
| M0007-000020 | Cabal (U) [b1].nes | Bad dump only | `f4cdd6bb275a169df24b03678c8afeee28ad50b9525ed34ecf8969130ad82bec` | BAD_ROM |
| M0007-000021 | Cabal (U) [b2].nes | Bad dump only | `03c7dba32622533459a7660cdc1d28d296be7b16a04ccfecc2bc06d00bbc226a` | BAD_ROM |
| M0007-000033 | Cobra Triangle (U) [b1].nes | Bad dump only | `2a5a4987a1b07da540a9cb9b0bd40858c6d65e38ab087a2153cb5c4a68592f9d` | BAD_ROM |
| M0007-000034 | Cobra Triangle (U) [b2].nes | Bad dump only | `6f30d9acaafa4ab9f5fb5f5ad7c2ccc8385db5a8cacb26a30510b5868a430574` | BAD_ROM |
| M0007-000038 | Commando (U) [hM07][b1].nes | Bad dump only | `40b36483b555ba393a2eb15dc3b5186f39fb680e53a168ec567c8ab3b37025e2` | BAD_ROM |
| M0007-000039 | Commando (U) [hM07][b2].nes | Bad dump only | `8e23c4cab0b4fbdf56e9d4e151763088faa64e668a8dd4c2e4d15fa50e5e4f51` | BAD_ROM |
| M0007-000042 | Commando (U) [hM07][p1][b1].nes | Bad dump only | `1370860c1a1a112ec258e9c7b0c4e4f276d42a611c02988502dd26e5ea2c7bdf` | BAD_ROM |
| M0007-000046 | Deadly Towers (U) [b1].nes | Bad dump only | `ca4a3ff90aaa4bfd82037bcfe707afe20f7cfbeac9a293c99ca5fef3e010f2d9` | BAD_ROM |
| M0007-000048 | Digger - The Legend of the Lost City (U) [b1].nes | Bad dump only | `07f1dc16b94a70980d81658363e46b7fc590c109eb11e9701e3ef645d17d43e0` | BAD_ROM |
| M0007-000049 | Digger - The Legend of the Lost City (U) [b2].nes | Bad dump only | `365659a6204041cf0c9afea7152d5e9a7f6fd2d7b90057fbdba8afcc397fb8c9` | BAD_ROM |
| M0007-000119 | WWF Wrestlemania Challenge (U) [hM07][b2].nes | Bad dump only | `9e4c4cd70773f03ecc860a96385c83611e01a6862089c20da0ebafc73e40a8f4` | BAD_ROM |
| M0007-000122 | Wheel of Fortune (U) (PRG0) [b2].nes | Bad dump only | `8ea1b7c94f66a6aab6f2d54dce3b9030eabd5731840c33bbb66ccfcb439affbe` | BAD_ROM |
| M0007-000131 | Wheel of Fortune Family Edition (U) [b1].nes | Bad dump only | `98fdc1d2d2653e7fb1bb64c3941634196c8b8a79257e8c4f565ff5e041ca1cdc` | BAD_ROM |
| M0007-000143 | Wizards & Warriors 3 (U) [b1].nes | Bad dump only | `c9ebc2119423486d26930a4effba2d50ad16e6cb42fbfa9ee5299876eb2f82ea` | BAD_ROM |
| M0007-000144 | Wizards & Warriors 3 (U) [b2].nes | Bad dump only | `ab32767b086371c99082ebfbcd0ef5affaa77605ab278fbece98b9c949a3512c` | BAD_ROM |
| M0009-000006 | Mike Tyson's Punch-Out!! (U) (PRG0) [b1].nes | Bad dump only | `dafed8da805f34eb057bd8fb11a2349d182f7edd3c189a53984b1667cb3acd82` | BAD_ROM |
| M0010-000010 | Fire Emblem (J) [b1].nes | Bad dump only | `696030a9b98081c7b5553b1143cfb6f29890bad09c4deaec071056961b1f13e7` | BAD_ROM |
| M0010-000019 | Mortal Kombat 4 [p1][b1].nes | Bad dump only | `f0b7879e67dc7611e11a9e75303e2f1c4bee96ebad1934bbe06d0b0f85820d80` | BAD_ROM |
| M0011-000028 | Chiller (U) [b5].nes | Bad dump only | `bcbbe4095568cd1b625fec3a32431472e7079a85ec571fb92390030d1101cf60` | BAD_ROM |
| M0011-000052 | Joshua (U) (V6.0) [b2].nes | Bad dump only | `8e35da8880f5afbf20499c99553f27c0767833fc4d5586db66afea2511cb3b5d` | BAD_ROM |
| M0011-000089 | Robodemons (U) [b1].nes | Bad dump only | `14dfeb85c6c25e95ea4a62c3d5638ad409393d35fa55e61e958ccf25e4d14111` | BAD_ROM |
| M0015-000007 | 100-in-1 Contra Function 16 [p1][b6].nes | Bad dump only | `a5b98a4e4710f7c1fc4ac81d0b9ef0645d525fdcf28440bc42bb004cdd745e93` | BAD_ROM |
| M0015-000009 | 1100-in-1 [p1][b1].nes | Bad dump only | `6bdcb702bb90b961755365b6b41119ddd01837ca975054bed784619564c75bd5` | BAD_ROM |
| M0015-000010 | 1100-in-1 [p1][b2].nes | Bad dump only | `382c94a4e4c859366597a1294fd0a4c77485e3fdadbb5d57a859c1ff9f3fec11` | BAD_ROM |
| M0015-000018 | Crazy Climber (J) [hM15][b2].nes | Bad dump only | `1a50f16356849173bad1a2ebb0569b55a56759de7ecbd19dfea090846564ad05` | BAD_ROM |
| M0015-000019 | Crazy Climber (J) [hM15][b3].nes | Bad dump only | `46a4a98730db69de0418fe036fbad7bd2fc1413494681b128206b9867eca32af` | BAD_ROM |
| M0015-000028 | Dragon Ball - Shen Long no Nazo (J) [hM15][b3].nes | Bad dump only | `fce4dc2c1d36f4ed899a62db99d84d98c1638bb4f3a20870a1c61d4fd3777097` | BAD_ROM |
| M0015-000029 | Dragon Ball - Shen Long no Nazo (J) [hM15][b4].nes | Bad dump only | `da0d078d201a8b312ac1fac377fe1b973d516721a2de0d0c5af044fad99eac9d` | BAD_ROM |
| M0016-000023 | Dragon Ball - Shen Long no Nazo (J) [hM16][b2].nes | Bad dump only | `4ab776d088cb49a77fff405915476d376dd9a0e7898e38dd0521ceee47047162` | BAD_ROM |
| M0017-000004 | Battle Fleet (J) [hFFE][b2].nes | Bad dump only | `ccaeb1a90d918d7a082f56e131bfc80c9895d419c73840c987d744a616176ea9` | BAD_ROM |
| M0017-000005 | Crawlin (PD) [b1].nes | Bad dump only | `3d2b711b83e50c4e54b3ca14d23e11e55f3d8296f5675c4310f5a67fb48dec71` | BAD_ROM |
| M0017-000007 | Digital Devil Monogatari - Megami Tensei II (J) [hFFE][b1].nes | Bad dump only | `7601c9fb449a38879a19a5777486c4f4a409a6c71d541d37abd1a90348015bf4` | BAD_ROM |
| M0017-000010 | Dragon Ball Z II - Gekishin Freeza!! (J) [hFFE][p1][b1].nes | Bad dump only | `e1451d1e791ad80ee104add64d907ced09eee78252a3a0bf0b5af5586f3f9172` | BAD_ROM |
| M0017-000021 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE][b1].nes | Bad dump only | `f344e692291ec597a2ef91caa3642728e47fc605216ab7802b732fc9682b7453` | BAD_ROM |
| M0017-000024 | Jovial Race (Sachen) [b3].nes | Bad dump only | `1da88b542cce65aa48de8de9972e49daf37265af6e2a9f6bcd5b29fc17d54e4c` | BAD_ROM |
| M0017-000026 | Juvei Quest (J) [hFFE][b1].nes | Bad dump only | `12e0e7b2f2a600c5673a5ceb269c70f115a34c19e8f877fe12a9a82af6b4735d` | BAD_ROM |
| M0017-000035 | Parodius da! (J) [hFFE][p1][b1].nes | Bad dump only | `47df969dd76e605d0c9b63259c64e637f7adafb9db18dc1c0a78792d1ca89fd1` | BAD_ROM |
| M0017-000037 | Parodius da! (J) [hFFE][p1][b3].nes | Bad dump only | `f529d671fd4258d2485fab0fdde1b811cca0a507475c7069e3f8aad518ab80fa` | BAD_ROM |
| M0017-000041 | Sangokushi 2 - Haou no Tairiku (J) [hFFE][p1][b1].nes | Bad dump only | `19088f0f57d3167e62f3cfa26e31c682a208b7a9b0684783fc63b7eb4b19b269` | BAD_ROM |
| M0017-000047 | Street Fighter 2010 (J) [hFFE][p1][b1].nes | Bad dump only | `2f8b74d6f28743e28fa90a30d595ed309971e74a8bd153cf9bfa902f38cdfc63` | BAD_ROM |
| M0017-000049 | Top Gun - Dual Fighters (J) [hFFE][p1][b1].nes | Bad dump only | `df81df665123656974cea9b7899ca5535e6c83720e582182a085efc9e60748cc` | BAD_ROM |
| M0018-000006 | Magic John (J) [b2].nes | Bad dump only | `2abcdd20e9c657614da123c6d3bb1cc123ff4e022ad94d1bb8ae5698a8c8a6e4` | BAD_ROM |
| M0018-000010 | Moe Pro! '90 - Kandou Hen (J) [b1].nes | Bad dump only | `2ca6d20f457e794d4e56643918ab513b3c17a115e17fb8d3b1d2021fdc893f01` | BAD_ROM |
| M0018-000011 | Moe Pro! '90 - Kandou Hen (J) [b2].nes | Bad dump only | `b6c6f22c1171e3937e76a4708d1d9fdf1a768691ff568c331fed2d02dcbe85ab` | BAD_ROM |
| M0018-000020 | Ninja Jajamaru - Ginga Daisakusen (J) [b2].nes | Bad dump only | `f0728dd336b2af7698f92c33e484a006c2c775af0defcc6c32414a20acb27848` | BAD_ROM |
| M0019-000037 | Heisei Tensai Bakabon (J) [b1].nes | Bad dump only | `0af80aacb7841f03538436cbaf6d14b41752d699463e9b6f0faf87b01ee74eb4` | BAD_ROM |
| M0019-000049 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19NESTicle].nes | No bad/overdump label | `7d8476bb23d25bf622c59732d56615bce2bf09645d5b6fb1802aff265153ba92` | BAD_ROM |
| M0019-000050 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19].nes | No bad/overdump label | `03460c35786af8bbf9ff3bba82dbf356e1439ab3b15b2a04b38b3f20c111c5fb` | BAD_ROM |
| M0019-000051 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19][T+Por].nes | No bad/overdump label | `0ce992b0d932cf30bd6fcad3a3239c8cf81c17a435608e9c4948a8a78ac5a65a` | BAD_ROM |
| M0019-000055 | Mindseeker (J) [a1].nes | No bad/overdump label | `5ab8b0d332f9e96d0c02e254629082fa9f92fc3f4d3e6dd800b7d0399d9946a8` | BAD_ROM |
| M0019-000056 | Mindseeker (J) [b1].nes | Bad dump only | `13be917a26f3de33e398cef068e7d020b953d409eeec73aec55158d9da451f97` | BAD_ROM |
| M0019-000071 | Sangokushi 2 - Haou no Tairiku (J) [b1].nes | Bad dump only | `5a2322e24a348f60b1fe1a6f18a69cbdaf359fd06d3971f9c3086ea4c8837db7` | BAD_ROM |
| M0019-000087 | Wagyan Land 2 (J) [b1].nes | Bad dump only | `2e855b5477c060f8fcb5ea0c7392215b062ce7af2ad7bdceef23fa2cc9b0194b` | BAD_ROM |
| M0019-000090 | Wagyan Land 3 (J) [b2].nes | Bad dump only | `28c4b895be4e074c5977816468b2116ffc16f67d3c9251220434bef61a55549f` | BAD_ROM |
| M0019-000091 | Wagyan Land 3 (J) [b3].nes | Bad dump only | `32e0ac6ca3b91f6339054ff4ca3866b57e8fefac82327d936e1771cdf1c044d0` | BAD_ROM |
| M0019-000092 | Wagyan Land 3 (J) [b4].nes | Bad dump only | `4ce46ccb31ced918dfb04965d3d82ca9c2ec7a2d2440a6b185553fb049f222bb` | BAD_ROM |
| M0021-000003 | Ganbare Goemon Gaiden 2 - Tenka no Zaihou (J) [b2].nes | Bad dump only | `4a06cc7d27d0357acb1d1cea00cb9e0eca3431508fbf604c73bf0bbc3976c367` | BAD_ROM |
| M0021-000004 | Ganbare Goemon Gaiden 2 - Tenka no Zaihou (J) [b3].nes | Bad dump only | `c47c9595e64923fe4cf390432c0922706c18fd2d0c7550354886cd9cb4d316c1` | BAD_ROM |
| M0021-000009 | Wai Wai World 2 - SOS!! Paseri Jou (J) [T+Eng100%].nes | No bad/overdump label | `49771d5d5e9083c1baf584b3aac95d5e9eda943c51abdba22f0cd3ac5fa77b3b` | BAD_ROM |
| M0021-000011 | Wai Wai World 2 - SOS!! Paseri Jou (J) [a1].nes | No bad/overdump label | `81b5e50a4a7e1d66be8abf4242582982a8276cced0273028a87f0475ffe10291` | BAD_ROM |
| M0022-000001 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [b1].nes | Bad dump only | `6b9a5d54add634d7e46c6e18a5a09a194e1ef0917933aaf369c91dd1cd94eed4` | BAD_ROM |
| M0022-000005 | TwinBee 3 - Poko Poko Dai Maou (J) [T+Eng1.02_Demiforce][b1].nes | Bad dump only | `0768ab13b4836e992a19182918b2dc71ee6c397bbf01fa47e80c588a6f5a33a0` | BAD_ROM |
| M0022-000006 | TwinBee 3 - Poko Poko Dai Maou (J) [T+Eng1.02_Demiforce][b2].nes | Bad dump only | `562e84d73626c8ccc6dde56947b51e3b4deb7f5b6ef80de76406c1dbef5940af` | BAD_ROM |
| M0025-000008 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [b5].nes | Bad dump only | `3e44cee6eb73fd576b8ef3ca8b2f0ad2564fff9241b82aab3d914e364c19aaf7` | BAD_ROM |
| M0033-000007 | Bakushou!! Jinsei Gekijou (J) [b2].nes | Bad dump only | `7d0d3de329b4f4402ca2e969d0ec0d366887227b3f837f11087577d70cf97c23` | BAD_ROM |
| M0033-000009 | Bakushou!! Jinsei Gekijou (J) [b4].nes | Bad dump only | `7b895440ab6e4f1fb11d07060fa4696f2db4648b9e619c7b031f45b47b160459` | BAD_ROM |
| M0034-000012 | Dragon Ball - Shen Long no Nazo (J) [hM34][T-Eng].nes | No bad/overdump label | `8efe8273960935a521e2a676b2390e13c0db8404305f769edc3b29c03eb20262` | BAD_ROM |
| M0034-000016 | Dragon Ball - Shen Long no Nazo (J) [hM34][b4].nes | Bad dump only | `a217f716df736254c7adab7662dda217582f3e54b43c70eb8b0b3d0a148e523c` | BAD_ROM |
| M0034-000018 | Dragon Ball - Shen Long no Nazo (J) [hM34][b6].nes | Bad dump only | `321bb04fcd616d8a0b9f669740a92ca18160d71f850c1c5f9d02fb5f086521d7` | BAD_ROM |
| M0034-000019 | Dragon Ball - Shen Long no Nazo (J) [hM34][b7].nes | Bad dump only | `625f275c3e30f2c9d04e58d58ba9c327afc29d43f858756913b0a44e4c16e12a` | BAD_ROM |
| M0034-000030 | Mashou (J) [t1][b1].nes | Bad dump only | `180c144c2b47337e16aafe9dae5f531f7ccf8313350e1625e59ae100dbb83bee` | BAD_ROM |
| M0052-000002 | Mario 7-in-1 (Mapper 52) [p1][a1].nes | No bad/overdump label | `ce3587e21572a824c19af4c69363df58c79ed9546e0ad81b62c9b263745b4a17` | BAD_ROM |
| M0064-000001 | Castlevania II - Simon's Quest (U) [ba].nes | Bad dump only | `eba9fed810af35d17c487527343d5cbec1af7d2a70d27d7787e8e7459a52675b` | BAD_ROM |
| M0064-000002 | Darkwing Duck (U) [b2].nes | Bad dump only | `c2edcc379e40b6ff998805ffb0880cd9d284907145665af0a58db18f8ab30ed0` | BAD_ROM |
| M0064-000003 | Darkwing Duck (U) [b4].nes | Bad dump only | `c5639eb77d10318c7b71282854e8580d49844c90d641e1ea7c1de97248167c6e` | BAD_ROM |
| M0064-000010 | Mario Different Levels (SMB1 Hack) [a2].nes | No bad/overdump label | `2c23bac9c8f60c1a165788b3427c5370147e19f90d61962d41867d07dc534498` | BAD_ROM |
| M0064-000011 | Mario Different Levels (SMB1 Hack) [a3].nes | No bad/overdump label | `7ddcf6a75588ad5905c0d435de84d8c749665bf686599ad8d4ca88f930870ace` | BAD_ROM |
| M0064-000012 | Mario Different Levels (SMB1 Hack) [a4].nes | No bad/overdump label | `620958575ebfa10ca9273e8f6d921fc6e4d13145d5ac98643e96b3b90884e96f` | BAD_ROM |
| M0064-000013 | Mario Open Golf (J) [b2].nes | Bad dump only | `2e3bc70863c412214347313be047d6d335eece681a60ae0efa6859cf2ff7827f` | BAD_ROM |
| M0064-000015 | Ninja Hattori Kun (J) [b2].nes | Bad dump only | `b969b84e8cf843eb8bbfd393c331bab1a9e101b8dd0a0ac13c2dc2c535f8c162` | BAD_ROM |
| M0064-000021 | Shinobi (U) [b3].nes | Bad dump only | `aa965938d7671e22a935a646b211d242c71275da22a987c017e98fc13ffc7dc9` | BAD_ROM |
| M0064-000027 | Volguard II (J) [b1].nes | Bad dump only | `7782daadd65ca04e7b6d4a5b76938fbb7f6381464519cff6540d63aa941745d8` | BAD_ROM |
| M0064-000028 | Volleyball (U) [b1].nes | Bad dump only | `3132a40970303651a21747e3d4ae6ab019c4a0d5e7e68ceb60cbbe501a9a7a02` | BAD_ROM |
| M0065-000022 | Skate or Die 2 - The Search for Double Trouble (U) [b5].nes | Bad dump only | `92bb938e5d5a11d7c2d19c2063a8ee34295e3ceb82380c65d9a9294cfc3e2e6e` | BAD_ROM |
| M0065-000028 | Track & Field 2 (U) [b2].nes | Bad dump only | `842d3bfdcc95d966c0e9af62004d7f0571f04bd29d01c0433323453469a791af` | BAD_ROM |
| M0065-000029 | Warpman (J) [b1].nes | Bad dump only | `f6ffa1a47ea5d2f8cf30ddc32d397280bd5b702b81cf56b60820e13a23dec7bd` | BAD_ROM |
| M0065-000031 | Zippy Race (J) [b1].nes | Bad dump only | `789df9c4224a7916e3ab8ced012d4dd3d664aec5a115c51d3675516124781509` | BAD_ROM |
| M0066-000015 | Dragon Ball - Shen Long no Nazo (J) [T+Eng].nes | No bad/overdump label | `b9d2d9fe1907097654d49b48edc57f08107ab72f5c63c5418afa0b762f3de34c` | BAD_ROM |
| M0066-000032 | Jajamaru no Daibouken (J) [b1].nes | Bad dump only | `5fafc5e81fe343ca72c777d829dd37490a8132e63cc009ae6581996a55a76a1b` | BAD_ROM |
| M0066-000035 | Loopz (U) [b1].nes | Bad dump only | `698741297a5904377b4eeef9dff04b20816ad51ba945a6f2840893584dfa61a6` | BAD_ROM |
| M0066-000036 | Majou Densetsu 2 - Daimashikyou Galious (J) [b2].nes | Bad dump only | `9b5fa3378f21e771cd5b2aa91fcd6fb9c05b700603505038a5bc0b4244713e22` | BAD_ROM |
| M0066-000045 | Paris-Dakar Rally Special (J) [b1].nes | Bad dump only | `cfa85425bb8d42a90ba66fb1d65b1ea0144319310334e5ed1c0e7565588e32ad` | BAD_ROM |
| M0066-000048 | Rockman (J) [b1].nes | Bad dump only | `333861a1bd076ade9593b3dc398f4b5009a1c601a4ef9234dd93dc85ecf499e3` | BAD_ROM |
| M0067-000008 | Urusei Yatsura - Lum no Wedding Bell (J) [hM03][b3].nes | Bad dump only | `44b2a0c7df02dae3501808b9a154dcef431f8c3477de0830ef4b88078a6a4b2f` | BAD_ROM |
| M0068-000018 | Vindicators (U) [b2].nes | Bad dump only | `13f9ebf143f38e45f942ca65e8c9589ce63790dffd4533e59998fa6e46bff70c` | BAD_ROM |
| M0070-000001 | Arkanoid 2 (J) [b1].nes | Bad dump only | `407ad7698e9631718e7df1a5a8724d5b30e510ccdc2b09d095dc5b43a75ded8a` | BAD_ROM |
| M0071-000013 | Fantastic Adventures of Dizzy, The (U) [b1].nes | Bad dump only | `8cff1552be849160d81a32be8d3c708cf072c960037995fd9553a5b668edb547` | BAD_ROM |
| M0071-000016 | Fantastic Adventures of Dizzy, The (UE) (Aladdin) [b1].nes | Bad dump only | `268e66d2bdb0eadbe8301dca44cb6ce95285bdb463f5b94bfa64b1ee9dc4ef13` | BAD_ROM |
| M0071-000021 | Linus Spacehead's Cosmic Crusade (Aladdin) (U) [b1].nes | Bad dump only | `8294c40be74a7f9891c665471bf291bbc788d108a5f8c5b4d906f8b9f00bfdc7` | BAD_ROM |
| M0075-000007 | Ganbare Goemon! - Karakuri Douchuu (J) [b1][T-Eng1.01_NeoDemiforce].nes | Bad dump only | `1bdfc38887a56eedf5b383e0e796a74ebc808dd3fda4d33ed431acecd4015107` | BAD_ROM |
| M0075-000008 | Ganbare Goemon! - Karakuri Douchuu (J) [b1][o1][T-Eng1.01_NeoDemiforce].nes | Both labels | `965f8ad7788387a2832e8eca12dfe23429caec309da1785b2b8a0ffd5ada7a43` | BAD_ROM |
| M0076-000002 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b3].nes | Bad dump only | `84f83f817ff24d229f8da25677796d0ab8296b7f90e6e4be30cd44d03b3fbc8b` | BAD_ROM |
| M0078-000004 | Uchuusen - Cosmo Carrier (J) [b1].nes | Bad dump only | `58c6c59fa5e1520bbbbc1b243c30b6eefe0ee77f63cd45a936e1efd87f1f98d0` | BAD_ROM |
| M0079-000038 | Ultimate League Soccer (U) [b1].nes | Bad dump only | `53bf99b3921403dfafd2af8f245dbf9232a0c0a7990c93b848a70b60789787b5` | BAD_ROM |
| M0088-000001 | Devil Man (J) [b1].nes | Bad dump only | `9439e85f638fb5f8b206c3b6f79ef65d538052e4622d714dd681150667af4e43` | BAD_ROM |
| M0088-000010 | Quinty (J) [b1].nes | Bad dump only | `8001462b7e98dd3f23301309c76c580661d7aba5dee9618e50e5298125ecf3cf` | BAD_ROM |
| M0090-000003 | Mortal Kombat 3 - Special 56 Peoples [p1][b2].nes | Bad dump only | `6f0f2336dfcbd62b1a3ef5f70a63602daa5426a0e68add2c05d0c6c16788de25` | BAD_ROM |
| M0090-000004 | Mortal Kombat 3 - Special 56 Peoples [p1][b3].nes | Bad dump only | `5f42638aaa411c1a48455da3dcd372a039d21a8b251a1c5c223d98a36bf8418b` | BAD_ROM |
| M0090-000010 | Shin Samurai Spirits 2 - Haoumaru Jigoku Hen [p1][b3].nes | Bad dump only | `6c4d196b0eb7b31c36e63ec901cad39d8f0abcad77724f5ffc8d5d62c77f994b` | BAD_ROM |
| M0091-000008 | Street Fighter 3 [p1][b4].nes | Bad dump only | `97b106767ef37ee779715483f17c94be7d2e6cf10a56f514530d02314fbbcb3e` | BAD_ROM |
| M0091-000009 | Street Fighter 3 [p1][b5].nes | Bad dump only | `3cbbd8f5e5de2be977b9287fc99612ac67702c2040f6e6721ba1a0d573d2dacc` | BAD_ROM |
| M0098-000001 | Final Fantasy II (J) [hM02][b3].nes | Bad dump only | `6ca2a17d91c68e947f57b509003a1c1fe206e6ddb5f4b2951b8896859fbb9ee5` | BAD_ROM |
| M0099-000006 | Baseball (VS) [!].nes | No bad/overdump label | `b95791e300e838dcc50104e0bdac492fd84c386da107cfd0c6f1d2b442bbc1ea` | BAD_ROM |
| M0099-000017 | Ice Climber (VS) (Player 1 Mode).nes | No bad/overdump label | `b0281b9df1ffd29d3c8d8548d722857bbfb4b578d6350f83774a77a79bc87612` | BAD_ROM |
| M0099-000032 | Tennis (VS) [!].nes | No bad/overdump label | `e2d3ddc1b7e737e119df24f2d06bc736510e2c48b17d612dfefadf54a9ff073f` | BAD_ROM |
| M0099-000040 | VS Super Mario Bros. (VS) [b2].nes | Bad dump only | `b020f7f8c31d8292bb9b5279f53ccbe8b0f4a80709128326b3f91f62f74387cb` | BAD_ROM |
| M0151-000004 | Gradius (VS) [b1].nes | Bad dump only | `12a5f59924b7a1452ecd0504df275328d6b63f2a1bac5deeaa783c8e5cb3fcf4` | BAD_ROM |
| M0182-000003 | Super Donkey Kong [p1][b1].nes | Bad dump only | `4d816705872504ca7f5e0de4c8ecc8a49d5b5a48e7ea342d19b18ffa7b033bbf` | BAD_ROM |
| M0184-000002 | Atlantis no Nazo (J) [hM03][b2].nes | Bad dump only | `6501016a73aa4e43d2afbb3893009e0b610bf3b7894fe2530cb70229b317c729` | BAD_ROM |
| M0185-000005 | Banana (J).nes | No bad/overdump label | `41449a160fc1d8af45ed804af8ba193fae9d9a9a24fa3a3c47c2652bfb0cd777` | BAD_ROM |
| M0193-000001 | Deep Dungeon 4 - Kuro no Youjutsushi (J) [T-Eng].nes | No bad/overdump label | `4fffd21c3798741ff72ef6253df6948acc782314bd92028dc2cce8600e4fde65` | BAD_ROM |
| M0193-000002 | Fighting Hero (Unl).nes | No bad/overdump label | `dc4f118ef1f1a920fb3abcebfff8916a11d6d254a87b3e2ab8292724fa788717` | BAD_ROM |
| M0225-000006 | Takahashi Meijin no Bouken Shima (J) [b5].nes | Bad dump only | `6b510eaf23d8016449f0c5ca118f3075c92e3fa2a4d7cbbecd9cf516a42cdd80` | BAD_ROM |
| M0228-000005 | Action 52 (U) [b1].nes | Bad dump only | `b58bc9d3f99b9e296c113f6b0a8ecb0fc7b7cffd8b4e693d56eb6433bba62407` | BAD_ROM |
| M0232-000004 | Quattro Arcade (U) [b1].nes | Bad dump only | `be6b2be5b686630dc04372199f7d5a3f68b3bd88d968ca1578fa6a1cc1cd7d60` | BAD_ROM |
| M0232-000009 | Quattro Sports (U) (V3 Plug-Thru Cart) [a1].nes | No bad/overdump label | `5017d8e7ac2534e55d8f24e10d6c8747785559f141d43a3b495cdf2d39435822` | BAD_ROM |
| M0245-000013 | Yong Zhe Dou E Long - Dragon Quest V (As) [b1].nes | Bad dump only | `e4095284b3554073f5707010cf246ceeeb5c0aa61d3816f2b05581809e2165d3` | BAD_ROM |
| M0252-000001 | San Guo Zhi (As) [b1].nes | Bad dump only | `d31f8871c458a15a5428967bb7950baeaed9f8f222a312d83ecb7ae9e0e97640` | BAD_ROM |
| SINVALID-000001 | Home Alone 2 - Lost in New York (U) [b3].nes | Bad dump only | `63a71155720ceaec2e4b549b6dd81f18086079e1c3a733dccd0a06137a2cb2b0` | BAD_ROM |

## INCONCLUSIVE (399)

| ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000377 | Demo Boy 2 [p1].nes | No bad/overdump label | `f8f74803bd714a39f87713d47a0524a34469f42fb5b506211dc1f6d392ba5b0e` | INCONCLUSIVE |
| M0000-000634 | Game Genie Decoder by Chris Covell (PD).nes | No bad/overdump label | `a9411f45ae1acf9bc6ca191f07088998a6d7f92c29c4df25b44d1e466de67696` | INCONCLUSIVE |
| M0000-000771 | Jajamaru Gekimaden - Maboroshi no Kinmajou (J) [hFFE].nes | No bad/overdump label | `4fbc91e2ca581752e2811891ab9d55acae8db0742fcf458d9dbb7945d4c0bcce` | INCONCLUSIVE |
| M0000-001290 | Pro Action Replay (E) [!].nes | No bad/overdump label | `2016ec641bee31ee2ab586ef60ae5034064111ce09ebbf117b2d2b7a9e03f333` | INCONCLUSIVE |
| M0000-001291 | Pro Action Replay (No Cart Present) (U) [!].nes | No bad/overdump label | `58435f44b3f550ef5b28399c529f0fe08a81390f5885ff10ce9333ac1314d5ad` | INCONCLUSIVE |
| M0000-001292 | Pro Action Replay (Rev B) (U) [!].nes | No bad/overdump label | `aab07891196a3875e384b843145f2212d49232545bca6bd14771defc6fd8e77a` | INCONCLUSIVE |
| M0000-001376 | Saiyuuki World 2 - Tenjoukai no Majin (J) [hFFE][p2].nes | No bad/overdump label | `3bc5c24011831db316122a2405b6f7e0dccfd511c39190754988cc31a14edd41` | INCONCLUSIVE |
| M0001-002136 | Scroll Demo (PD).nes | No bad/overdump label | `b64d32acfbb60015a3f9956392bf0ad6e64c8c891f662483eb981c81c5dc82c2` | INCONCLUSIVE |
| M0001-002280 | Sonic 3D Blast 6 [p1].nes | No bad/overdump label | `49c13548a2b62e62106112e45bd59b9c21d62f09b5f5e35bb9b3e47c3732b8a2` | INCONCLUSIVE |
| M0001-002331 | Super Chinese 2 - Dragon Kid (J) [hFFE].nes | No bad/overdump label | `4cc82f7741a7badb8af541a3dad436de066a3cec6aeb46388c94db8ec0e51d5e` | INCONCLUSIVE |
| M0004-000871 | Jewelry Multi Cart [p1].nes | No bad/overdump label | `24dadd7dd415e9d6ebc55c3701e1cea7aa8bc58f6e14cceec89f9dbddfc1195f` | INCONCLUSIVE |
| M0006-000050 | Gryzor (J) [hM06].nes | No bad/overdump label | `0cf0ffa761fbec1ba586d80b8bd0843fe62c77ed67fbad46742ab39dbde53095` | INCONCLUSIVE |
| M0008-000001 | Doraemon (J) [h2].nes | No bad/overdump label | `088f684b561169a6becf4120c8a8ab77a56ac15ec39f9f48c6f2aa6e535d59ae` | INCONCLUSIVE |
| M0015-000020 | Doraemon (J) [hM15].nes | No bad/overdump label | `334b37bef63acb53117c827e6b83ce2223fecfa085a0a4664efdc81ea7a3925d` | INCONCLUSIVE |
| M0015-000021 | Doraemon (J) [hM15][T+Eng1.1_Neokid].nes | No bad/overdump label | `28b7001b94844a9a8c39480625ff08c0d4cd8c42255d6c4f40964dda5e4afdeb` | INCONCLUSIVE |
| M0017-000019 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE].nes | No bad/overdump label | `a2c62654cb18bfcc999b82f88732f284f85914bda9a9e705d79c0b950b64847b` | INCONCLUSIVE |
| M0017-000020 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE][a1].nes | No bad/overdump label | `86a6ea4674c9a4ffbe6b5d852d3b0cf1a8457d5323f862ba36e8adf817029878` | INCONCLUSIVE |
| M0017-000023 | Gozonji - Yaji Kita Chin Douchuu (J) [hFFE].nes | No bad/overdump label | `fddbd7f317cb431bf453c067d14f30196290aedb4639f531679a4976ba686e01` | INCONCLUSIVE |
| M0074-000003 | Ji Jia Zhan Shi (As) [b1].nes | Bad dump only | `ddb564513c611b0c32c90ad9d842de59cb185c0103cb75b164089ea75400f348` | INCONCLUSIVE |
| M0090-000006 | Mortal Kombat 4 [p1][b2].nes | Bad dump only | `776232e6db32457190c81ea911d7c70ec10e8d8625be37572ee60983c06c44dd` | INCONCLUSIVE |
| M0187-000002 | Sonic 3D Blast 6 (Unl) [h1].nes | No bad/overdump label | `7c57cdf050755e8ba6e786ff0ef972241269795c8580862f9744b34dc7eaaa2a` | INCONCLUSIVE |
| M0245-000002 | Dong Fang de Chuan Shuo - The Hyrule Fantasy (As) [b1].nes | Bad dump only | `1477be63003a8c17d89cd3461618619cc9dc4086894da334d24562b53bee6cf8` | INCONCLUSIVE |
| M0245-000004 | Dragon Quest (Unl) [b1].nes | Bad dump only | `ef1901a1d05730033ac15d2321320c5cf9f7a3210c714103d2a290fac24d51f7` | INCONCLUSIVE |
| M0245-000014 | Yong Zhe Dou E Long - Dragon Quest V (As) [b2].nes | Bad dump only | `f13bc164e07f3bc9f6791f559c8ed8daea8d19d76028c310f86c7b1c289f7e5a` | INCONCLUSIVE |
| M0245-000016 | Yong Zhe Dou E Long - Dragon Quest VII (As) [b1].nes | Bad dump only | `e72ef2c1ac1302c626e620512cb05555e97c4fbfb769c4d895159e0063620ec7` | INCONCLUSIVE |
| M0249-000002 | Duo Bao Xiao Ying Hao - Guang Ming yu An Hei Chuan Shuo (As) [b1].nes | Bad dump only | `9494e80c7d76c062c8e1ecdd74ca4ac10aed3d0c4f8b7389689a6bd4640cab19` | INCONCLUSIVE |
| M0249-000007 | Shui Hu Zhuan (As) [a2].nes | No bad/overdump label | `210ae74863f9649b2059dd1f0e2240a7625deafae0e8dedd39b1274503f0435c` | INCONCLUSIVE |
| M0254-000002 | Pikachu Y2K (Unl) [b1].nes | Bad dump only | `d9c0a056c7ef24d1c94675e49be85b7e284cdf2c82d439bf161cafbc8f56cd7f` | INCONCLUSIVE |
| M0000-001883 | 10-in-1 Omake Game (FC Mobile) [b1].nes | Bad dump only | `92a284e6ded7abb2325afc9be3809f99f3b2769977e50de9274b1cbf3c3fa95a` | INCONCLUSIVE |
| M0000-001885 | 100-in-1 Arcade Action II (AT-103) (Unl) [b1].nes | Bad dump only | `69d21913cf3b2d9effaaca0445e22f970de7b6ca0f3065286c04372dce630d8f` | INCONCLUSIVE |
| M0000-001892 | 180-in-1 (15-in-1, 18-in-1, 30-in-1, 52-in-1, 58-in-1, 160-in-1, 288-in-1) (SJ-0027) [p1][b1].nes | Bad dump only | `db994ece85a541e14bd6b4b0a41612fe9776b18e555f8773eab10916ffd8658c` | INCONCLUSIVE |
| M0000-001897 | 1993 Super HIK 300-in-1 (Anim Splash, protected, no rev)[p1][!].menu.nes | No bad/overdump label | `f942a53f9f88f8a6eef2f8121ff4dc14d4b483d6c04180aaaca7225002de0305` | INCONCLUSIVE |
| M0000-001899 | 1994 Super HIK 6-in-1 (EK-601) [p1][b1].nes | Bad dump only | `093c1f4ef7dd4e47dd7b6f810ad5eade5d10c4d604fed690598753fb63831083` | INCONCLUSIVE |
| M0000-001900 | 1997-in-1 (Anim Splash, no rev)[p1][!].menu.nes | No bad/overdump label | `c00f0a7f3e9fcc3caebbff745242ee97beb7f499dcd22c6893c99c3a4737119d` | INCONCLUSIVE |
| M0000-001901 | 2-in-1 - Mortal Kombat VI + Mortal Kombat VII (NT-639) (Ch).nes | No bad/overdump label | `3d9cdf592e89a883e92dc992e6d8e629a23f92ca653fcf7d22cd2c022bcbe3a8` | INCONCLUSIVE |
| M0000-001902 | 2-in-1 - Sonic 5 + Earth Worm Jim 3 (Unl) [b1].nes | Bad dump only | `8c2e2a23648b820d6189ed1aeb98a7744ad7bcf0539f27b53ffefd03df508eae` | INCONCLUSIVE |
| M0000-001904 | 20-in-1 (Asder) [b1].nes | Bad dump only | `317f84780a84ff5d2a069f27ee40ab8ac9a334bf38f6c91e237e4b0bc7c889ff` | INCONCLUSIVE |
| M0000-001905 | 200-in-1 - Elfland (Unl) [b1].nes | Bad dump only | `b61d2d5d458b1ae2c6607b081d38217c27f3ebab39a1866950dfa0033e9a663d` | INCONCLUSIVE |
| M0000-001912 | 3-in-1 (N068) [p1][b1].nes | Bad dump only | `4b803394df0acb0a0a9bea5616cd8886f681f4cd7e308f8164b4a51b378b321f` | INCONCLUSIVE |
| M0000-001913 | 3-in-1 - Lion King 5, The (Unl) [b1].nes | Bad dump only | `8125bc3a3e02adb769d01484cb1e53f061d93f130ce1cfa8441278bcb6f0c8d8` | INCONCLUSIVE |
| M0000-001918 | 4-in-1 (411120-C) [p1][b1].nes | Bad dump only | `6ab732a77691c9c784b9bd5e76ccdbe0185296385c7134016f9250f6f7303096` | INCONCLUSIVE |
| M0000-001919 | 4-in-1 (D-010) [p1][b1].nes | Bad dump only | `fd819083bfbd9e04170b5112a757a11a1a98470141bd1a1a96614ba50d6da3b8` | INCONCLUSIVE |
| M0000-001920 | 4-in-1 (FK23C8078) (Ch) [p1][b1].nes | Bad dump only | `f51f2a74f1b4b5cb0e02d10417cf65770d8beeadacc7e6f447460369faa36f09` | INCONCLUSIVE |
| M0000-001921 | 4-in-1 (JY-066) [p1][b1].nes | Bad dump only | `96f899d02f4a2e93461368b6061c80b82b8a7ec1abc0df4d5415e2488025c9da` | INCONCLUSIVE |
| M0000-001922 | 4-in-1 1993 (CK-001) [b1].nes | Bad dump only | `3989e218dd0d3f8666fe8bf38c9bc5eccc6b886f3042ff7a6f8d39d5cfe745a0` | INCONCLUSIVE |
| M0000-001923 | 4-in-1 Bensheng (BS-7083) [b1].nes | Bad dump only | `c49bc87a6775a09d06569f2c46943eaacfd5b7178536ce39eb15574bd71fa97a` | INCONCLUSIVE |
| M0000-001924 | 4-in-1 Bensheng (BS-7090) [b1].nes | Bad dump only | `dafa0e7bab7efcfbb724bf073543a09a99c7f73da031a1b121c57656b8a335b8` | INCONCLUSIVE |
| M0000-001925 | 4-in-1 Bensheng (BS-7092) [b1].nes | Bad dump only | `9d2c583aaae3f2058c1aefa3508964389c8d16802d37c923fc0def7616265c4d` | INCONCLUSIVE |
| M0000-001926 | 4-in-1 Digital Adventure (Unl) [b1].nes | Bad dump only | `93b378e0ba766ef122f561f5a9bd5f7a0248061f6f268d57029f9069782449b5` | INCONCLUSIVE |
| M0000-001927 | 4-in-1 [p1][b1].nes | Bad dump only | `3806de246a1bd62ffb4008b035e7c5e17381bcd1ed476d82a7885d788fb193ab` | INCONCLUSIVE |
| M0000-001928 | 45-in-1 (JY-120A) (Unl) [b2].nes | Bad dump only | `7dd8d4a65394d52453dd7e2b364bfa589366ea46ef7ab67aebb6a913bf68209a` | INCONCLUSIVE |
| M0000-001933 | 6-in-1 (KY-6006) [p1][b1].nes | Bad dump only | `c7546c2185ecd732c4e4721136b7f321b83fc65bcc7cbcb4c3d17e64f0e569ee` | INCONCLUSIVE |
| M0000-001934 | 6-in-1 (KY-6009) [p1][b1].nes | Bad dump only | `8528e5b289008c00a3f207ca8e038632f6b224af26118f16facd63a16cd97291` | INCONCLUSIVE |
| M0000-001939 | 7-in-1 (M-022) [p1][b1].nes | Bad dump only | `e72359946e5a44657c5e5d475210f074b0203a94d9f1f36f80064cd947607e1e` | INCONCLUSIVE |
| M0000-001940 | 7-in-1 (NS03) [p1][b1].nes | Bad dump only | `ec23021d33966e82c9dc509a851d38b9af91be2d4caf66088dc3e902900343d3` | INCONCLUSIVE |
| M0000-001941 | 70-in-1 [p1][b1].nes | Bad dump only | `28d1866b6e64d104b595b0ec2952128792a6ce8d47669eb46369c09a71390471` | INCONCLUSIVE |
| M0000-001946 | 8-in-1 (A-020) [p1][b1].nes | Bad dump only | `bebb43bd1b42fbf3973b9a42e6ca7c2cdf4c16441737c4dba308014ec309dd8c` | INCONCLUSIVE |
| M0000-001947 | 8-in-1 Supergame (KY8002) [p1][b1].nes | Bad dump only | `21a43002445e70670a05587443cdea4c7d0f5304606a40eb1f13c8199357b44d` | INCONCLUSIVE |
| M0000-001948 | 800-in-1 [p1][b1].nes | Bad dump only | `e70a8841dd45e310a9bd2550ed039e8a479ea617b53aada2d00508ae2d76d837` | INCONCLUSIVE |
| M0000-001950 | 9-in-1 (KY-9005) [p1][b1].nes | Bad dump only | `34843c677f362fdfb3e74f15d2bc7697bf535a6350da778fa6719f4eff7e95eb` | INCONCLUSIVE |
| M0000-001957 | APU Clock Jitter Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `46fa69b26fe8c24dc1d0b5908f90ab0141972eeb607bd563d28f53d6f4543fe6` | INCONCLUSIVE |
| M0000-001958 | About 8 Eyes (R) (PD).nes | No bad/overdump label | `b20a0134fe5a53ccb2f39e902709f0461f0b568f701b3500924be028a8b2752e` | INCONCLUSIVE |
| M0000-001959 | About Advanced Dungeons & Dragons - Heroes of the Lance (R) (PD).nes | No bad/overdump label | `49a4cba970b77af0136e645cd5bc811a23434b27e44e39623509e8c412db4e9b` | INCONCLUSIVE |
| M0000-001960 | About Adventures in the Magic Kingdom (R) (PD).nes | No bad/overdump label | `2dd2303e8385ba3311e5991d0c99f4c30e0e9b63d0f54ef6cf5749dcfa6a4bfd` | INCONCLUSIVE |
| M0000-001961 | About Adventures of Bayou Billy, The (R) (PD).nes | No bad/overdump label | `dd50fea8119265d8aefb1ca56623cb3ae39e04ce63ebe0e23bb73321e82309ee` | INCONCLUSIVE |
| M0000-001962 | About Armadillo (R) (PD).nes | No bad/overdump label | `c051d31f451a38cd8ff3b5a06c8f0c920d86463bafd8bd7046167edb116fcb1b` | INCONCLUSIVE |
| M0000-001963 | About Batman (R) (PD).nes | No bad/overdump label | `f0729a83772e73ddf26621f23f95131d235130a6eb78502c44cbf9fb41f75473` | INCONCLUSIVE |
| M0000-001964 | About Bio Senshi Dan - Increaser Tono Tatakai (R) (PD).nes | No bad/overdump label | `096da7f2e58f9f769325af91dabf86020bbb64ebff95e883cd7a5a1ed8674e93` | INCONCLUSIVE |
| M0000-001965 | About Blaster Master (R) (PD).nes | No bad/overdump label | `61ba3e8abdd4f253c817d67e091ac67a3bd4551f4306fad31dc95115ccf3c728` | INCONCLUSIVE |
| M0000-001966 | About Boulder Dash (R) (PD).nes | No bad/overdump label | `9b8bff3d5a090b90250cb005d8d4e1ad28877479b6f98bb0fbdd87006a1f266d` | INCONCLUSIVE |
| M0000-001967 | About Cool World (R) (PD).nes | No bad/overdump label | `3d3e5f6e8c936e9cdfcee7de1d1ef239e4f826a08e908bf62a596ef22923902c` | INCONCLUSIVE |
| M0000-001968 | About Doraemon (R) (PD).nes | No bad/overdump label | `890494edbf148e2aaf2f6e7ead41426aee034ba277548a21d9751cb5ef46e3f0` | INCONCLUSIVE |
| M0000-001969 | About Doraemon - Giga Zombie no Gyakushuu (R) (PD).nes | No bad/overdump label | `affa1ba88081255f9f855d7326c4ea0e403d87ba65bd01e323bafcc6c12d91d8` | INCONCLUSIVE |
| M0000-001970 | About Fire 'n Ice (R) (PD).nes | No bad/overdump label | `1c116b25f1ca40868a67ed8b33a6f513c86a5a0479e9c99d3dcbf1f06809939a` | INCONCLUSIVE |
| M0000-001971 | About Fuzzical Fighter (R) (PD).nes | No bad/overdump label | `14552939b48004fa909c197b8e524035abfea1add0c9a38139f026886769b1ec` | INCONCLUSIVE |
| M0000-001972 | About Go! Dizzy Go! (R) (PD).nes | No bad/overdump label | `6e9c4b6712f1272e8f9f05b1afe72b0770a553af84c3d26bdade36dcf7f6a1aa` | INCONCLUSIVE |
| M0000-001973 | About Hunt for Red October, The (R) (PD).nes | No bad/overdump label | `a50bea55ac6d73f7d3f22bdd05592943641d3018272e940d780146aa690be48a` | INCONCLUSIVE |
| M0000-001974 | About Kawa no Nushi Tsuri (R) (PD).nes | No bad/overdump label | `192d843394377e679ca548deb888ccb503a6370e12be643a34a4913e9cca046e` | INCONCLUSIVE |
| M0000-001975 | About Kyatto Ninden Teyandee (R) (PD).nes | No bad/overdump label | `e862e6010fcaa2f99263a390436275a9d96455ef42b6db65458337e099fc4f86` | INCONCLUSIVE |
| M0000-001976 | About Mirai Senshi - Lios (R) (PD).nes | No bad/overdump label | `f8e6fdc7ed8588d8b432dcff8baa42fc6627504f9ab2e3d7c2d6a21c1d5d230d` | INCONCLUSIVE |
| M0000-001977 | About Zoids Mokushiroku (R) (PD).nes | No bad/overdump label | `96f79746c5466c07b306512d49b85aabd6dcf3e535ba2f383294022b5874743e` | INCONCLUSIVE |
| M0000-001992 | Background Music by Tony Young (PD).nes | No bad/overdump label | `1bd479ddf6d5603875b6a3f893abc34ed8b39f0531f26f608ddc4126b5a7fff2` | INCONCLUSIVE |
| M0000-002007 | Basic Length Counter Operation Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `e1e3a29ab5369ab84a6f5f2f426c64bde86b9a1d26a906739d43fbf624bb8829` | INCONCLUSIVE |
| M0000-002037 | Blanking Demo (PD).nes | No bad/overdump label | `c402ee17d5e638729789c09b4759a7b4d8bf0c8e00ddde8ae1e4c974551a4f25` | INCONCLUSIVE |
| M0000-002038 | Blanking3 - NTSC (PD).nes | No bad/overdump label | `61aac46c7e58cdcd383f2ee31d7dcf5640d82f6f566bb793bc82ec86536978ce` | INCONCLUSIVE |
| M0000-002039 | Blanking3 - PAL (PD).nes | No bad/overdump label | `5b69a82c3680d1f6ec3ad4bd222c712ecf00af1a070f6c43123dd51e41b21634` | INCONCLUSIVE |
| M0000-002040 | Blasted Cats 1k by Eric Wright (PD).nes | No bad/overdump label | `197e7ac76d953c46160ba29235c3f1616c6bbfdf525d91cfb6a8633cec0d26f5` | INCONCLUSIVE |
| M0000-002052 | C64Play Rambo Music Demo by Chris Covell (PD).nes | No bad/overdump label | `9dfe2d2ba277c3b49a8b093569d9e66ba490707c8f3de12660bff21ec2f7ccb7` | INCONCLUSIVE |
| M0000-002057 | CPUtime (PD).nes | No bad/overdump label | `8aa5cb8d8400e21b066786bf52422f1a8b9159d7d0f28894830e88d8b390e774` | INCONCLUSIVE |
| M0000-002069 | Chinese Character Demo (PD)_1.nes | No bad/overdump label | `5d53eb61cb09cd5d26c992acdb4dbb0d3c37b093758a982b6f9a8dad92e0c0f9` | INCONCLUSIVE |
| M0000-002087 | Circle Screen Saver Demo by KZ-S (PD).nes | No bad/overdump label | `cad7dd75af2975e458a55bff3abe376f10bd1777bbd46bd91ea56321733aaf32` | INCONCLUSIVE |
| M0000-002089 | Clarine Test Demo 2 by Zlash (PD).nes | No bad/overdump label | `c835104802d0cd8ece52d920d85cb7bfdb3bdbc7bbd533f620d2b602cfc3cee8` | INCONCLUSIVE |
| M0000-002090 | Clarine Test Demo by Zlash (PD).nes | No bad/overdump label | `86af85940eb4b3c7b7acfc0ee46594b131d81270e9abbe403c155ffaa80997e1` | INCONCLUSIVE |
| M0000-002091 | Clear VBL Flag Timing Test by Shay Green (15 Sep 2005) (PD).nes | No bad/overdump label | `1a1d3ae8062ce0d4f1f3eafa35bf3c3e5df94fe198e7630a09678a60b03b73a0` | INCONCLUSIVE |
| M0000-002110 | Colour Bars Mapper 0 V1.1 by Mark Knibbs (PD).nes | No bad/overdump label | `92fbbf918fd03669ba3a97dda07dc3e5511d748c6f7c407d340f117ff4ab801a` | INCONCLUSIVE |
| M0000-002115 | Controller Queue by Shay Green (PD).nes | No bad/overdump label | `c7c605b4894b2793b8489737adc8727ad14c95ca3c740d84d99d4c0496b8ce4c` | INCONCLUSIVE |
| M0000-002119 | Crap Demo Shooter by Jandar (PD)_1.nes | No bad/overdump label | `00ece4c9f25733890741890f067516893b09ffd2c4170a99043062bf98d43ccb` | INCONCLUSIVE |
| M0000-002121 | DMC Test Program v1.0 by Memblers (PD).nes | No bad/overdump label | `a1d60c7e6c71bc661f2c3b8281eb13ba030a1411c780e05f7ce516f213effc45` | INCONCLUSIVE |
| M0000-002122 | DPCM Demo by Damian Yerrick (PD).nes | No bad/overdump label | `54826704fd747f165da2daf346c81cf150464d0d31425b74766d72ba52aa65d6` | INCONCLUSIVE |
| M0000-002124 | DY Covers by Damian Yerrick (PD).nes | No bad/overdump label | `20b55a99a6cddc037feee1ce970783ed75e0bcd2d19ec15100bd7491af22a872` | INCONCLUSIVE |
| M0000-002127 | Demo 1 by zgh4000 (2006-03) (PD).nes | No bad/overdump label | `43439d887dc72f59e588501049f4c36e128ff0fb4fa8bd79a384769f5c1d0e9f` | INCONCLUSIVE |
| M0000-002130 | Demo Boy 2.nes | No bad/overdump label | `ec282d2b34b84e000f7ec6753a5e39e58b00a4b5d876816d9d43f9e9e424ce13` | INCONCLUSIVE |
| M0000-002165 | Dumbass (PD) [b1].nes | Bad dump only | `0b9b5c81a85604f4294d653d4f3d9b83b0d3287ff8a7744faf7311089f31d1d4` | INCONCLUSIVE |
| M0000-002172 | Emunespl Famicon1 Intro (PD).nes | No bad/overdump label | `b9784357812a37b48beaf57b0b01a62489c8f88eb4c8ff94d64bca5fe7e887fb` | INCONCLUSIVE |
| M0000-002173 | Escape From Pong R4 by Adam Gashlin (PD).nes | No bad/overdump label | `7e2c75791a51fc7abacbc57860ce6e94383eff60376c42e137824588446da333` | INCONCLUSIVE |
| M0000-002174 | Escape From Pong R4bw by Adam Gashlin (PD).nes | No bad/overdump label | `9081d4f38a2d8a0e46eb0e99325f5a47e43a4499d23c815d27e570f43ca88c3f` | INCONCLUSIVE |
| M0000-002200 | FamicomBox (J) (Menu Cart) [!].nes | No bad/overdump label | `39e92d423830667f5dbbf7bb886180654e9c4e4f77e716721c40cb6f68a8aaec` | INCONCLUSIVE |
| M0000-002201 | FamicomStation (J) (Menu Cart) [!].nes | No bad/overdump label | `7afa668bec61fab32aa9a6d6f20c099cfa2dc10c06b9fb7473a74d16a64f8a37` | INCONCLUSIVE |
| M0000-002208 | Final Fantasy X - Test 3 (PD).nes | No bad/overdump label | `3623e510493065a724e3f731e1ec668cc0aa1bd3cb9c055dd278b519f86242bf` | INCONCLUSIVE |
| M0000-002209 | Final Fantasy X - Test 4 (PD).nes | No bad/overdump label | `00c5d6eb9543afedf8737f13c6944281e70e0ce7417f4911497abdaaa49bb7e5` | INCONCLUSIVE |
| M0000-002210 | Final Fantasy X - Test 4a (PD).nes | No bad/overdump label | `dcfc7eb82d64392cc5cd2b9dbf71a3a546b2c588f143b9ffef61d2dfc806a472` | INCONCLUSIVE |
| M0000-002291 | IRQ Flag Operation Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `6f71c7e3de4b6c00da92c20a86c1c2095196a55dc201ee3286004ecf33a08c2f` | INCONCLUSIVE |
| M0000-002292 | IRQ Flag Timing Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `851c9698941d51da34b4bfbc9644aa08ee41b39c6c814cc9b8412c204ea68085` | INCONCLUSIVE |
| M0000-002293 | IRQ Handler Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `0a20a2b9ca9a8e78d65b500b161294c889399f0ff048edd104b07b15255946ca` | INCONCLUSIVE |
| M0000-002309 | Joystick Demo (PD).nes | No bad/overdump label | `144ab3922a015020f95881f7aac87101f265cb9dd1dd47dcc001d65c0686139a` | INCONCLUSIVE |
| M0000-002310 | Junk Demo by Tony Young (PD) [a2].nes | No bad/overdump label | `d7ddc2e4eeabe0e26c2def8544925741a437ff792fcfdd32bfc3e0f773ba5764` | INCONCLUSIVE |
| M0000-002315 | Kap3Del4 Tech Demo (PD).nes | No bad/overdump label | `3017f9ea8a3c8fe34516b38147a55eaf6bf281743676d8fb9f2cf4ef65fe95df` | INCONCLUSIVE |
| M0000-002334 | Length Counter Halt Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `cbdaa9a5cf9c19ba2360d3349a47922eec25a3e610374d963c422f2b67c57ac9` | INCONCLUSIVE |
| M0000-002335 | Length Counter Reload Timing Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `40e633285a4a8710780bfd80d346dee62406f4be161eb75615f469cd9e84e132` | INCONCLUSIVE |
| M0000-002336 | Length Table Entries Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `63cc6a57fae3da5e30df9520d02b723c5b93789e8a6eef6793f876345b245b51` | INCONCLUSIVE |
| M0000-002344 | Lucky's Cheap Demo (PD).nes | No bad/overdump label | `ba9a13ac5345d64241172b81b375a90d68b886fd40fbfd4ba1c537e0888f80cc` | INCONCLUSIVE |
| M0000-002371 | Make NES Music Demo (PD) [a1].nes | No bad/overdump label | `73f0ad94761e5ab3cea151d302e8753ddce9a960431931ae5037e86745575e80` | INCONCLUSIVE |
| M0000-002372 | Make NES Music Demo (PD).nes | No bad/overdump label | `58aa37b7aa2b46d86eafe6185fd772f210b822ff672b16a4aab20b8f391d4672` | INCONCLUSIVE |
| M0000-002382 | Mario Music by CMU NESdev Team (PD).nes | No bad/overdump label | `8b81cb28fcd557f8d5ac7ffe92cfab6cb1d64b5017e1d51712f5f9b2eea7f38c` | INCONCLUSIVE |
| M0000-002392 | Mode 0 Length Counter Timing Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `606802d6849ccfcf74e907a8512c03a50d443752d1f616e62a242a1fa7eca0ff` | INCONCLUSIVE |
| M0000-002393 | Mode 1 Length Counter Timing Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `0f34e26d56ad235d8d6d63565ed4728fbd0b9b8590a4fd4048eaf64283b429d4` | INCONCLUSIVE |
| M0000-002395 | Mortal Kombat 30 Peoples (DH1043) (Ch).nes | No bad/overdump label | `670c223a2ed8175bedbc2229adc0dd756670650fd121978f51803a123b2efca4` | INCONCLUSIVE |
| M0000-002401 | NES APU Sweep Cutoff Test by Blargg (PD).nes | No bad/overdump label | `651424d8afdbe04b3eef3af5d0676887388e2744c94ae9a91af3a9ee73b4dcc6` | INCONCLUSIVE |
| M0000-002402 | NES APU Sweep Subtract Test by Blargg (PD).nes | No bad/overdump label | `f16cf1965d4c9a563b069463fa0efdc08141ac27bb6429583d7f3158f83a39e7` | INCONCLUSIVE |
| M0000-002403 | NES Audio Tester V1.3 (PD).nes | No bad/overdump label | `39aed9b836ebdc65a851d43557cb7a18c97bfc58a385eea2fd0bc59c92f82879` | INCONCLUSIVE |
| M0000-002410 | NES Demo 2 (PD).nes | No bad/overdump label | `6b56725b74feb477560351e4dbd4631269bf8713c01305ce336b499cccb970e0` | INCONCLUSIVE |
| M0000-002412 | NES Multi Threads Demo - Cooperative Version by Blargg (PD).nes | No bad/overdump label | `9c8d4fff8767d75c445787a810716e4c789405da959878dc866a694794f712de` | INCONCLUSIVE |
| M0000-002413 | NES Multi Threads Demo - Pre-Emptive APU Version by Blargg (PD).nes | No bad/overdump label | `4de467c9f7b98583486233f521d9d6a269733ee7ed69db2b2ac12200d47d954a` | INCONCLUSIVE |
| M0000-002414 | NES Multi Threads Demo - Pre-Emptive DMC Version by Blargg (PD).nes | No bad/overdump label | `b0ed425b268f2c4b1ed0b58abbdcdba9d15ad6753087567e2868961c2a4d3687` | INCONCLUSIVE |
| M0000-002415 | NES Music Programming Language Example by Bob Rost (PD).nes | No bad/overdump label | `de93640be33c8122f95c6e519f84d5f2c64b6eb22fbf595b31f637f6851607e1` | INCONCLUSIVE |
| M0000-002433 | NES071910-1 (PD) [b1].nes | Bad dump only | `98e0c0dda2f358b11cc461892cebae8bce88d6f16ca58ff2ca229d62a1ec33e7` | INCONCLUSIVE |
| M0000-002434 | NES07210-1 (PD) [b1].nes | Bad dump only | `ab3b58d1af1e0aab718cd8f7d2576f5ff1af3e909a9d3dcad6dabfccd25fd591` | INCONCLUSIVE |
| M0000-002438 | NESMUSIC - Adventures in the Magic Kingdom (PD).nes | No bad/overdump label | `c7697d33c226263a7ec2964ea498a1a0235b5068abb9abef58fb290560bfb69f` | INCONCLUSIVE |
| M0000-002439 | NESMUSIC - Batman (PD).nes | No bad/overdump label | `e42d6132d792b21b127fdbc973348bb58566b1c061ed5e9c00a9ee26a9c7270e` | INCONCLUSIVE |
| M0000-002440 | NESMUSIC - Bionic Commando (PD).nes | No bad/overdump label | `414a5bf934a1f5a0a245914238b74a0e9ac4e7d63e3a253522c59162876d1073` | INCONCLUSIVE |
| M0000-002441 | NESMUSIC - Castlevania II (PD).nes | No bad/overdump label | `4d1942d6879f538afacf7a0aade7c34e9986637e72a2c66647976ffce2cad54b` | INCONCLUSIVE |
| M0000-002442 | NESMUSIC - Chip 'n Dale (PD).nes | No bad/overdump label | `b61338947d2c34a1a830025f2d4b4fa914838ffbe60c8253535ff3b5e661fbe7` | INCONCLUSIVE |
| M0000-002443 | NESMUSIC - Code Name Viper (PD).nes | No bad/overdump label | `54b4f24185deee2b6c37207d481023ad1bbb173fd1d383a2094754b03f3bdb6a` | INCONCLUSIVE |
| M0000-002444 | NESMUSIC - Crystalis (PD).nes | No bad/overdump label | `89ea49b185cbcb45d26a24983c17afba968fab71e26ad07c03b224a8d34b86fa` | INCONCLUSIVE |
| M0000-002445 | NESMUSIC - Duck Tales (PD) [a1].nes | No bad/overdump label | `251259544e4c765ca50c7e9a8db06c066fb3ce6c54178fa56a21463c75e856a2` | INCONCLUSIVE |
| M0000-002446 | NESMUSIC - Duck Tales (PD).nes | No bad/overdump label | `5384fbb54487deb10dd617bbe573305503ad204825d5224c774e5e6b4a8c92ab` | INCONCLUSIVE |
| M0000-002447 | NESMUSIC - Gargoyle's Quest II (PD).nes | No bad/overdump label | `b9e7986bf6e02403d0cdce22ef2d221d813a2dfaa407442ece71dd6dd1fbf997` | INCONCLUSIVE |
| M0000-002448 | NESMUSIC - Gun.Smoke (PD).nes | No bad/overdump label | `4cb7065c9be07d8b405c262a10b89aa9586e1d05ea05aef3add400b8a0c1fd4f` | INCONCLUSIVE |
| M0000-002449 | NESMUSIC - Journey to Silius (PD).nes | No bad/overdump label | `8fb0f0f1b589fd4ef6cf67bc21eb4ddf28bebd2e48a711bdee27fd586cb0457e` | INCONCLUSIVE |
| M0000-002450 | NESMUSIC - Little Nemo - The Dream Master (PD) [a1].nes | No bad/overdump label | `3c9705a8f8e165a2a6aa0bcca1092e173894b36021a11c5cc2a9300869e4c4be` | INCONCLUSIVE |
| M0000-002451 | NESMUSIC - Little Nemo - The Dream Master (PD).nes | No bad/overdump label | `45cfdfd7c06f2d36fe3657985bf07aeb0d3d87532d72af4e75135c27062cafed` | INCONCLUSIVE |
| M0000-002452 | NESMUSIC - Megaman (PD) [a1].nes | No bad/overdump label | `9120d84cf4c9e5fab6fc2f8bb85e75a4f7dfddde32f2cc956aee5e5cab16dd8f` | INCONCLUSIVE |
| M0000-002453 | NESMUSIC - Megaman (PD).nes | No bad/overdump label | `0c4f7ae0ad4e0fc8aff99d0c2b93e78d8697c48e52112560a7a06e02847f402e` | INCONCLUSIVE |
| M0000-002454 | NESMUSIC - Megaman II (PD) [a1].nes | No bad/overdump label | `9db4c4853fa54cd22cca276b1c6f6677c16f5a30b14ad1c90b59b92a6667d4ba` | INCONCLUSIVE |
| M0000-002455 | NESMUSIC - Megaman II (PD).nes | No bad/overdump label | `3c67e9b1052fcfc66a326c1a27bb577b96040803913ae10b763429fef0b17a6c` | INCONCLUSIVE |
| M0000-002456 | NESMUSIC - Megaman III (PD) [a1].nes | No bad/overdump label | `33ac0e9ac62288c6b04f75226fdf29d2aae8076fa75695a85f3c9f6419c52ca6` | INCONCLUSIVE |
| M0000-002457 | NESMUSIC - Megaman III (PD).nes | No bad/overdump label | `2291aebac6f8f5a0693d4db388ab06617bfb69af51d91e3e36ebb9de571f3512` | INCONCLUSIVE |
| M0000-002458 | NESMUSIC - Megaman IV (PD).nes | No bad/overdump label | `686bb72bc4f6f112e64979e198fbed58e0e04ab375cc66dc5db52b5647783e32` | INCONCLUSIVE |
| M0000-002459 | NESMUSIC - Megaman V (PD).nes | No bad/overdump label | `f1faeba24dcc054bd340218cfe2de9f45346d89d26641e98d0e955d3343699e1` | INCONCLUSIVE |
| M0000-002460 | NESMUSIC - Megaman VI (PD).nes | No bad/overdump label | `ed3408f20fa105880992f5cbf69ee4f7bec136ea7276cbcd7b9caff62016f767` | INCONCLUSIVE |
| M0000-002461 | NESMUSIC - Micro Machines (PD).nes | No bad/overdump label | `9d9747073aaff03835c1caeff8e38c32ba7bf4e4da5e38968a2c6a6a8a609b84` | INCONCLUSIVE |
| M0000-002462 | NESMUSIC - Snake's Revenge (PD).nes | No bad/overdump label | `985780177f8e1c62972b544496397a8ea06e33c2773cee54da8a682c1c45bd64` | INCONCLUSIVE |
| M0000-002463 | NESMUSIC - Solstice - The Quest for the Staff of Demnos (PD).nes | No bad/overdump label | `f10d940ed3f9ecc18c2e6220cc5758e43fec0551097a87f5bb500de2cd207e61` | INCONCLUSIVE |
| M0000-002464 | NESMUSIC - Somari (PD).nes | No bad/overdump label | `6e923db113300678026b6d5e46a2513478d0a06da10fdd3d0835a932cdecf208` | INCONCLUSIVE |
| M0000-002465 | NESMUSIC - Street Fighter 2010 (PD) [a1].nes | No bad/overdump label | `93b1ebcd0106516c4ea26dedcfe37b2a006db3c89cf562515a0ca7d283e9a776` | INCONCLUSIVE |
| M0000-002466 | NESMUSIC - Street Fighter 2010 (PD).nes | No bad/overdump label | `8de7380fa9ca2a518b3edc1a6adf0b82cc542fc17d0e824d7001d1c33c45fa6d` | INCONCLUSIVE |
| M0000-002467 | NESMUSIC - Strider (PD) [a1].nes | No bad/overdump label | `36f8b9370a0ef4243bdfb63eb34e3d6128b3450d8346ddf78c38b15ff8723154` | INCONCLUSIVE |
| M0000-002468 | NESMUSIC - Strider (PD).nes | No bad/overdump label | `82f29d13fd09e4bc15e9251ab89ab1647ae24d9cd766ddc03faedd2e9676588b` | INCONCLUSIVE |
| M0000-002469 | NESMUSIC - Super Mario Bros. 2 (PD).nes | No bad/overdump label | `cf2aca4793794612ffce1a071f21cedaad3601fcddd2fcc06ead7c8e7a9e4d67` | INCONCLUSIVE |
| M0000-002470 | NESMUSIC - Super Mario Bros. 3 (PD).nes | No bad/overdump label | `67b7761760f5acd6573b15366b4c91d6f3d220fba054133fac7ff82e2fcc4752` | INCONCLUSIVE |
| M0000-002471 | NESMUSIC - Ultimate Stuntman (PD).nes | No bad/overdump label | `21db638b191d7a4f95d045c21e11e466f33e0fddd8395566cbd99f3ef4954288` | INCONCLUSIVE |
| M0000-002472 | NESMUSIC - Willow (PD).nes | No bad/overdump label | `03546310526af322c2cc017f28905c4bd77210930063ea85789bda75304175ab` | INCONCLUSIVE |
| M0000-002473 | NESdev Anthem (PD).nes | No bad/overdump label | `745f4e0a94825900e89fe7594732bb867e9a7d089d6d601a0872f1b6005c03b3` | INCONCLUSIVE |
| M0000-002479 | NEStify V1 by HCS (PD).nes | No bad/overdump label | `472f3c81bdd371110c9ff69cf98d590dfec9d6f4c140f772b1e7eb39c6be332b` | INCONCLUSIVE |
| M0000-002480 | NEStify V2 by HCS (PD).nes | No bad/overdump label | `5e1fcf7281b8edbdd4f91f21333e3ad78dfba92735884bcfbb5cd02262bd3d29` | INCONCLUSIVE |
| M0000-002481 | NEStify V3 by HCS (PD).nes | No bad/overdump label | `873a7b71431919a452dd483db8cc4354e4bd96e1c5728a5aea07948b8e5972f7` | INCONCLUSIVE |
| M0000-002482 | NEStify V4 by HCS (PD).nes | No bad/overdump label | `93d97b999fd2d1a9d1f0a976180518e946483c5f738f0f4ee6800e8328c2ba08` | INCONCLUSIVE |
| M0000-002483 | NEStify V5 by HCS (PD).nes | No bad/overdump label | `8f395f945789f3d2931baaf78dc249ffba5639f2db079563650cb92af7c18db6` | INCONCLUSIVE |
| M0000-002484 | NEStify V6 by HCS (PD).nes | No bad/overdump label | `ad760a08cc9754a5d0a783d3d759341cea39d1e3c76a02d60cf4e3eb2839839f` | INCONCLUSIVE |
| M0000-002485 | NEStify V7 by HCS (PD).nes | No bad/overdump label | `6c00b14a2708e79e4a02f1ee3c65cfe9c9054e71be57fc4a31533ab8c02c1c51` | INCONCLUSIVE |
| M0000-002487 | NMI Music Test (PD).nes | No bad/overdump label | `f272ea5558d71662c1a5ef14f3bce6f321f37f4bd67249149af7257c0635187b` | INCONCLUSIVE |
| M0000-002511 | Nim-tendo by Erik Jakobsson 2004 (PD).nes | No bad/overdump label | `eb90d5b085fb68d595f21c3080e7397a5310b61c2bcfa557dbc250a5fc93833d` | INCONCLUSIVE |
| M0000-002525 | Nothing Demo (PD).nes | No bad/overdump label | `05dd4a42e8bc044fe0249abf525b785123923fb95da6adfb1df38f15cad23dae` | INCONCLUSIVE |
| M0000-002526 | Nullsleep - Kuribos Requiem (PD).nes | No bad/overdump label | `7f534f3b8d20cee0dcaa65946adf3717ac632284a900f686036426c3e3b6b5a0` | INCONCLUSIVE |
| M0000-002544 | PCM Demo (PD)_1.nes | No bad/overdump label | `bdee6951f0a1b08ca853710c8ec3e87e5eae538f56e1704b6e2ec8cbe962c4a9` | INCONCLUSIVE |
| M0000-002545 | PPU Palette RAM Access & Mirroring Test by Shay Green (15 Sep 2005) (PD).nes | No bad/overdump label | `11c1de16c67795b247169819a34b9d4dd46165478d6de19d7cd6e7311e906a80` | INCONCLUSIVE |
| M0000-002546 | PPU Timing V2 by Kevin Horton (PD).nes | No bad/overdump label | `4634e6fa555c98e6e933504c7da7b2b24aac5c8f4a418b570940070580454739` | INCONCLUSIVE |
| M0000-002559 | Particle by Julius Rieck (PD).nes | No bad/overdump label | `a3bdbcf83a6e460e534739c10a55b9b8d5d41de20deebc500015b07dd1798848` | INCONCLUSIVE |
| M0000-002566 | Physics V0.1 (PD).nes | No bad/overdump label | `c10a336a66a4703d41886902d6fc4343d0013fb98f5896c2fb74c7e5e198e664` | INCONCLUSIVE |
| M0000-002600 | Power Up Palette Table Contents Test by Shay Green (15 Sep 2005) (PD).nes | No bad/overdump label | `4a02958db36d1e1affb6e6b80d556e4a6840847cc42027d2c875fbe917db9f49` | INCONCLUSIVE |
| M0000-002602 | Powerpak NSF V1.20 (PD).nes | No bad/overdump label | `1aab5a8c762dcf0618c237eb8f86322b8beee7ae0e93e9fe7a8729d66a0428e1` | INCONCLUSIVE |
| M0000-002603 | Powerpak NSF V1.34 (PD).nes | No bad/overdump label | `cf1b63a910f684cd73757a74d72a9d78aff8941524785f58973373057fc3657f` | INCONCLUSIVE |
| M0000-002634 | Reflex Timer by Blargg (PD).nes | No bad/overdump label | `f720c66c56ff4d74aebc0ec9cada07f36c11a82ae22176338612dbb734226abd` | INCONCLUSIVE |
| M0000-002635 | Reset Timing Test by Shay Green (30 Jun 2005) (PD).nes | No bad/overdump label | `bb04f8328a51abb2d17e6e5362b8375f3cbfbf0641733d068b22f23e7dc588e6` | INCONCLUSIVE |
| M0000-002640 | Rotation by Bregalad (PD) [a1].nes | No bad/overdump label | `3e9b5966aed94ca4d9db6a8c694117e998cbcbcad167bde892e6414c7957c7bf` | INCONCLUSIVE |
| M0000-002647 | Sack of Flour - Forest Music by CMU NESdev Team (PD).nes | No bad/overdump label | `a71c952eed9ce0f5618843c6fc84b36e2b0c0693ff8c2c51f981e3d1d1fe22f3` | INCONCLUSIVE |
| M0000-002648 | Sack of Flour - Hills Music by CMU NESdev Team (PD).nes | No bad/overdump label | `e2f73f0748882665c01c86aef27d6a25aa1dc1bbb5aa4059862ca7b88fb671d5` | INCONCLUSIVE |
| M0000-002649 | Sack of Flour - Plains Music by CMU NESdev Team (PD).nes | No bad/overdump label | `76a762b6a0a61f42d2be7ae43f3a8bd80d33a85e31d7034b96fe0856ba83d681` | INCONCLUSIVE |
| M0000-002650 | Sack of Flour - Space Music by CMU NESdev Team (PD).nes | No bad/overdump label | `9530b718a0d23da2b427ad2a9f00c48a9d8b639e19bdaad7afed4a06dc477884` | INCONCLUSIVE |
| M0000-002651 | Saw Scale Demo (PD).nes | No bad/overdump label | `451b70614918439d76e1c2ed339d093c7420751c1ec7d6789ba09b37d1ffb31b` | INCONCLUSIVE |
| M0000-002652 | Saw Song Demo (PD).nes | No bad/overdump label | `49e58b1c6e91a5985a96e6c77968039bfdb6eccdfad59ff9e1e175cc52ef4d77` | INCONCLUSIVE |
| M0000-002655 | Screen Saver Demo by KZ-S (PD).nes | No bad/overdump label | `20c2aeb519ae503af3b4440da1ea207e5233ae1fc1c43fe907d27239a942d773` | INCONCLUSIVE |
| M0000-002665 | Sierpinski Curve Program by KZ-S (PD).nes | No bad/overdump label | `63e13d2c83940ee108a1019e0937a9337bfe91edb015f7819d1f4aa0ebae0ca1` | INCONCLUSIVE |
| M0000-002672 | Smooth Vibrato Demo by Blargg (PD).nes | No bad/overdump label | `48518a5462d1fbd628ef076e19c49b04646d28fb5485ab9469d1de702a21ca4f` | INCONCLUSIVE |
| M0000-002679 | Sounds (PD).nes | No bad/overdump label | `6793a7f85bad4082f9b61979a5d4a8b877d08b2509a1f4decc623b8bde0d78bb` | INCONCLUSIVE |
| M0000-002702 | Sprite Demo, A by Bob Rost (PD).nes | No bad/overdump label | `08d01ad7cf1a92ea4cbb9e71ed5764757bdaa7537daea9bd3527a04c1a874503` | INCONCLUSIVE |
| M0000-002705 | Sprite RAM Access Test by Shay Green (15 Sep 2005) (PD).nes | No bad/overdump label | `81275795ea64dfe22f05e35ef3316e6cf84eba40fc9538fc637a08bf263a3110` | INCONCLUSIVE |
| M0000-002711 | Square Box by Quietust (PD).nes | No bad/overdump label | `fbfb396f5652e39494a1a140be8171d7a58f500b5b5ee53e34f5601341b748ee` | INCONCLUSIVE |
| M0000-002712 | Square Scale Demo (PD).nes | No bad/overdump label | `b22261d2e0f08e44fe02fc6b40d85ec3894d192670d4dc4daa86705c7f1aa79a` | INCONCLUSIVE |
| M0000-002713 | Square Timer DIV2 Test by Shay Green (PD).nes | No bad/overdump label | `8a5aa5fc2d73d298e094f5d48bbe011a9433457ad5f17fdfdb7da11ddbe609cd` | INCONCLUSIVE |
| M0000-002715 | Stage7 - Modus Operandi Music (PD).nes | No bad/overdump label | `29de91e63dc7a8a2a7a35b4035c40dcfb18a03d965dd2917354ee9ff3fabd86c` | INCONCLUSIVE |
| M0000-002726 | Super 2-in-1 (Soccer Game & Crazy Dance) (Unl) [!].nes | No bad/overdump label | `9fd0e83692e5372e2c87978a3b5dbfc23a7f671081f3ff0c9c3e4625750eaedd` | INCONCLUSIVE |
| M0000-002728 | Super HIK 8-in-1 King Fighter (Unl) [b2].nes | Bad dump only | `23f88cdc164c252ce17df252183489684cd8032adf15f014686852f81d043364` | INCONCLUSIVE |
| M0000-002734 | Super Mario Land 2 Jackblack (PD).nes | No bad/overdump label | `1f2e41f9fc742af9000b965d73e09cdd73e95c15e46082a63e7c16bd292c5725` | INCONCLUSIVE |
| M0000-002749 | TapeDump by Chris Covell (NTSC-older) (PD).nes | No bad/overdump label | `421ec8957bbf00e6cc429306c93b2a57e821aef2b00e758ea8b4908ed6d9c7d9` | INCONCLUSIVE |
| M0000-002751 | TapeDump by Chris Covell (PAL-older) (PD).nes | No bad/overdump label | `31aa706a83bc1306bbd2d0006d14786c37794dc9a1be63f15c6cabd33f832019` | INCONCLUSIVE |
| M0000-002760 | Test1 by Goldmomo (PD).nes | No bad/overdump label | `3e9a3becfa8abd02156d7153560d95ff360d301f50d2a2c35a951a2f4db37d35` | INCONCLUSIVE |
| M0000-002761 | Testing 1 Buzzing Demo by Bitmaster (PD).nes | No bad/overdump label | `7932f966f6ddc8e69ead57af60cbbff71c655c20fdb40fe0f46e60c7b940181a` | INCONCLUSIVE |
| M0000-002762 | Testing 2 Buzzing Demo with Changable Pitch by Bitmaster (PD).nes | No bad/overdump label | `16885bda9b0815df799ad69f2bb7ac82bc4345519bba86e79f729bd2a03e5e56` | INCONCLUSIVE |
| M0000-002763 | Testing 3 Demo by Bitmaster (PD).nes | No bad/overdump label | `409579f84332b22a4e883fc85455215abcecab1cb815da88ada7bb4f8b100912` | INCONCLUSIVE |
| M0000-002781 | Tetris Family 12-in-1 (GS-2013) [b1].nes | Bad dump only | `2c6b445cc06d31113a1cb81d314c61b4dfb82f089c3f40f47669e63e673274f8` | INCONCLUSIVE |
| M0000-002791 | Tri Scale Demo (PD).nes | No bad/overdump label | `c1e94c0d9e75499a616af97ab02d43022676a4b04fecdaa6a8dde38c9c02ebfb` | INCONCLUSIVE |
| M0000-002803 | VRAM Access & Internal Read Buffer Operation Test by Shay Green (15 Sep 2005) (PD).nes | No bad/overdump label | `a0cde2a3c98d9f62afcba62d4e8f4f4228574ff96ce96fbfdc777e1393c16ee6` | INCONCLUSIVE |
| M0000-002809 | Venus Senki Russian Intro by Chief-Net.ru, Rex O'Connor, Guyver (PD).nes | No bad/overdump label | `a49e3fd162cebf43e34b9732d3e6857df10a9ebf60f39eddc3e83b19a8eedbda` | INCONCLUSIVE |
| M0000-002812 | Video Ravingz (PD).nes | No bad/overdump label | `6e2c2f24a73fbb07d9182d4a68b2f38f1acf902597e42c71310dee28f3e736a6` | INCONCLUSIVE |
| M0000-002838 | Xtreme Graphics NES Demo (PD).nes | No bad/overdump label | `4496303e2d45cd9f78d8bd00330c89fc8486962fba1ce391204ad58d9242f881` | INCONCLUSIVE |
| M0000-002842 | Zabucom - It Could Be a MOTHERSHIP (PD).nes | No bad/overdump label | `dc2efb65edd17eb56e13394119b3da9eece606ceceb5c0552565a6f2b002a5cd` | INCONCLUSIVE |
| M0000-002847 | Zapper Demo by Memblers (PD).nes | No bad/overdump label | `1dbceea68cfead2a2d7763e08e7836855bdbafa2d6fe85a85c0fe351a7515ef1` | INCONCLUSIVE |
| M0000-002848 | Zapper Demo by zgh4000 (2006-06-18) (PD).nes | No bad/overdump label | `745a25dc81a51e1da6cce0e45bd470d0a0a3bf02017ec64c19f7ca31abefcc4f` | INCONCLUSIVE |
| M0000-002849 | Zapper Demo v.2 by zgh4000 (2006-07-17) (PD).nes | No bad/overdump label | `77900b1d6e30fe17d87258b2b095359cb342e91d871ae33104006b12a5a84562` | INCONCLUSIVE |
| M0000-002850 | Zapper Demo v.3 zgh4000 (2006-07-17) (PD).nes | No bad/overdump label | `b60375e3a3515eece20cb2905d4172b968d6a7ebd359ba4a58882cde05f569cf` | INCONCLUSIVE |
| M0000-002857 | ambushed.nes | No bad/overdump label | `c4efb1e252e39dd957ecc76ff2a868159bb3a6dc66e07addfcdbf9e6660dfb62` | INCONCLUSIVE |
| M0000-002869 | gsm.nes | No bad/overdump label | `2ef0b643b4881edbfcc8c08cea14eb957229b717bc567e18418588f6aa235709` | INCONCLUSIVE |
| M0000-002894 | simonesays.nes | No bad/overdump label | `13b53dcc1e826b1bd983b90afb206c28e2bc65a206181cddee7c12f2470df62b` | INCONCLUSIVE |
| M0001-002877 | Bionic Commando (U) (Capcom Classics Mini Mix) [!].nes | No bad/overdump label | `5c38e24ae0c7ce8b0447ddd87dbd06590159148c382a754cbb0c06245967dd42` | INCONCLUSIVE |
| M0001-003119 | Greedy Snake Demo by Fogota (v2008-12-14) (PD).nes | No bad/overdump label | `19bd7ebfddd669e9684368783b62bf54e1da1004c21de20a48b0cfcab1bfccba` | INCONCLUSIVE |
| M0001-003342 | Nightman vs Justice Incarnate Demo (r1_11.12.09) (PD).nes | No bad/overdump label | `9e69688a6678931eec266391aec89b472877ed6a79d8d4ece45690481510426f` | INCONCLUSIVE |
| M0001-003343 | Nightman vs Justice Incarnate Demo (r2_12.16.09) (PD).nes | No bad/overdump label | `984a3899e55d6222782a860005c0b21612aeef1b04e3a6c494cef3d8aeab15a6` | INCONCLUSIVE |
| M0001-003356 | Nobunaga's Ambition (USA).nes | No bad/overdump label | `fa2ceb4df19338823f32f66440399c5b6b46e6602c4b9dc968f2f6b091ec842a` | INCONCLUSIVE |
| M0001-003392 | PolyNES 3D (PD) [a1].nes | No bad/overdump label | `9aee4ef95f381efc1be2632455ac7aef87dd9621ea1ff188323ead9480de7ef3` | INCONCLUSIVE |
| M0001-003393 | PolyNES 3D (PD) [a2].nes | No bad/overdump label | `f6f8bafd9dcf99fce845899eba9ce96654cf4f73ad21b30f5550dfa2c9f7ebf6` | INCONCLUSIVE |
| M0001-003394 | PolyNES 3D (PD) [a3].nes | No bad/overdump label | `943f76234ccc7faa2e1f0fa2309b4cbf0535d9bc98bbe494f2fb61f9f71c48e3` | INCONCLUSIVE |
| M0001-003395 | PolyNES 3D (PD).nes | No bad/overdump label | `a5e52ddd424a4ef791a1e97af98d025ff0f8b48cc7989e0e233801514a8db157` | INCONCLUSIVE |
| M0001-003407 | Pulsar Synth Demo 1 by Neil Baldwin (PD)pulsar.nes | No bad/overdump label | `c981a307a00bf06df27c24bbaa51461e2b42b74bca20aa02f8eac7a144642591` | INCONCLUSIVE |
| M0001-003467 | Satsui no Kaisou - Soft House Renzoku Satsujin Jiken (J) [!].nes | No bad/overdump label | `534570d41c9b9a705848bf6b4e62f8e96f66a8934f859b98501269ed6685b2a9` | INCONCLUSIVE |
| M0001-003469 | Scroll Demo by HollowOne11 (PD).nes | No bad/overdump label | `079d75530111f1bc54fea9fca62296aede30520e5e923965a34a9c35ce5b0cd5` | INCONCLUSIVE |
| M0001-003531 | Strider (U) (Capcom Classics Mini Mix) [!].nes | No bad/overdump label | `63bc32fcf4d36c5732edbcdf727b6aa31be8fbed8d8804b84a1fb16213c8de3f` | INCONCLUSIVE |
| M0001-003601 | Time Conquest V2x by _Demo_ and EFX (PD).nes | No bad/overdump label | `0cca5358530f8824c01d0e6dae40139198e209ad04372d82e74e5fd5dc56fc84` | INCONCLUSIVE |
| M0001-003602 | Time Conquest Vx by _Demo_ and EFX (PD).nes | No bad/overdump label | `ad9753eff18ccc5a70dc5fddb82a5153d952d69abf79b077ef8d50d916772d0d` | INCONCLUSIVE |
| M0001-003623 | Unfinished Demo by Loopy (PD).nes | No bad/overdump label | `69ddd8ee9f7dbba86f068a2468a965af781edd37958d669f5751b3c3024788db` | INCONCLUSIVE |
| M0002-001097 | Adventures of Dr. Franken, The (U) (Proto) [b1].nes | Bad dump only | `ecd2a8abc932ee9c33f3d71233c9a4c8b481aa3716a6f7023c006446b9358adf` | INCONCLUSIVE |
| M0002-001140 | C64Play Parallax Music Demo by Chris Covell (PD).nes | No bad/overdump label | `8f1b5e5423b9f0730556039838ff34b5e54d0304f1cd27a7c4b62e563180cdd1` | INCONCLUSIVE |
| M0002-001223 | Forever Country (PD).nes | No bad/overdump label | `436d576d64b019f4aaf7e98af93c53d8b6ed2d360db55322297057e39a004db4` | INCONCLUSIVE |
| M0002-001310 | Master Fighter 2.nes | No bad/overdump label | `c42a6cd5dd88b4be9f76bcd222d5a31276211f480e02d71cf4cf6db9f1a2c974` | INCONCLUSIVE |
| M0002-001330 | Music (PD).nes | No bad/overdump label | `a21878c6c7a79d74151e2e256cc0c520e807fecce58bc60c3c4e714dced68bb3` | INCONCLUSIVE |
| M0002-001340 | PCM Demo (PD) [a1].nes | No bad/overdump label | `a40a300c16c497253229f67e02929baf2a31a0d44692f00ecf8694f75cde4c53` | INCONCLUSIVE |
| M0002-001349 | Powerpak Boot Loader V1.00 (PD).nes | No bad/overdump label | `43c3ac97a5f2be373750550b850140bb7d3a0f3c11590b5fb8cf0d93f72efe7c` | INCONCLUSIVE |
| M0002-001350 | Powerpak Boot Loader V1.10 (PD).nes | No bad/overdump label | `c89b80861654d4020bf33deac4a8bd3211fc9d091fc7c351a1ba800054a49842` | INCONCLUSIVE |
| M0002-001351 | Powerpak Boot Loader V1.11 (PD).nes | No bad/overdump label | `ed0b6625a077feaeb919c4cc1a9d78aaf6fd14fffe87fbf641b66a3eb3a90a66` | INCONCLUSIVE |
| M0002-001466 | V PCM Demo (PD).nes | No bad/overdump label | `7ac5c52aa9dd07a272102a9f35c8468449e838d62b325a7bdb7cce7cdfae1a8a` | INCONCLUSIVE |
| M0002-001481 | Yin She MV (PD).nes | No bad/overdump label | `4d09163e0728ccb65057fa9465af6c21073ef607e21dfd02640ddbf8539cb7a0` | INCONCLUSIVE |
| M0003-000931 | Wavetable5 Demo by Blargg (PD).nes | No bad/overdump label | `b8f9df1d6450adf7ef26c04f149dd1447cc921f22d1857ccef20d8328406b38e` | INCONCLUSIVE |
| M0004-002605 | 2-in-1 - Aladdin + Lion King, The (Unl) [p1][!].nes | No bad/overdump label | `11a17895f2443a7b654d8f0d188d635db234e25716c5193bb041a282c8ebfb7b` | INCONCLUSIVE |
| M0004-002606 | 2-in-1 - Boogerman + Flintstones, The (Unl) [p1][!].nes | No bad/overdump label | `c09eebf0bb48eeb086d86eb6436964bca5091d964c21550a80737020b72fb87f` | INCONCLUSIVE |
| M0004-002607 | 2-in-1 - Mortal Kombat V Turbo 30 + Super Aladdin (Unl) [p1][!].nes | No bad/overdump label | `0b0081fe3945e49600a9b30dafd911c4a8b66fa30961404afd4eac271caa55ce` | INCONCLUSIVE |
| M0004-002625 | AIR Demo (PD) [b1].nes | Bad dump only | `f96b24016e23b3667306ae8e1f0e0e20d7e5efd48080da1a5584966d03f7a2f5` | INCONCLUSIVE |
| M0004-002626 | AIR Demo 00 by NES Hack Factory (PD).nes | No bad/overdump label | `5e2ae9c45d92d3230c0238879f848dcd2d8a8d80cd71031c05959cece22db30d` | INCONCLUSIVE |
| M0004-002627 | AIR Demo 01 by NES Hack Factory (PD).nes | No bad/overdump label | `c777645047bcbbdad3e7a8b60318e7aed9ff9361306498ff3e14cc336546787f` | INCONCLUSIVE |
| M0004-002628 | AIR Demo 02 by NES Hack Factory (PD).nes | No bad/overdump label | `b47ece6c15edbd3ad7700f8a17e3f8af35715399ec856a28410a1b5cfde48f3f` | INCONCLUSIVE |
| M0004-002629 | AIR Demo 03 by NES Hack Factory (PD).nes | No bad/overdump label | `553a36f19807780915239a98119d46d5f0411d3d3f16e4fd6e164c8178faf500` | INCONCLUSIVE |
| M0004-002630 | AIR Demo 04 by NES Hack Factory (PD).nes | No bad/overdump label | `c2cdc65d5b2f6ffae5c568b3bda21b689bb9dbaaa5686b4d875e9d52f505d11d` | INCONCLUSIVE |
| M0004-002631 | AIR Demo 05 by NES Hack Factory (PD).nes | No bad/overdump label | `65b9637e39460a926094716b027067ec2824b9fba6badb104faaf80b03847854` | INCONCLUSIVE |
| M0004-002632 | AIR Demo 06 by NES Hack Factory (PD).nes | No bad/overdump label | `4a61af2e53f208610c1e9ca5d5af07436fa55327d627307a071e593076784bf9` | INCONCLUSIVE |
| M0004-002633 | AIR Demo 07 by NES Hack Factory (PD).nes | No bad/overdump label | `1473bb50f249ad131b3ce305e06cfa036b9c59cd9c6071138800e6211a68f657` | INCONCLUSIVE |
| M0004-002634 | AIR Demo 08 by NES Hack Factory (PD).nes | No bad/overdump label | `c9a35bba3f658d771e8fda73e8c363ed49b64aada08fb582e2fd14afbaf6945b` | INCONCLUSIVE |
| M0004-002635 | AIR Demo 09 by NES Hack Factory (PD).nes | No bad/overdump label | `6102b53efb06773c11106b109d2972ee7d51e64aa3660fd27003d3f17d1b136a` | INCONCLUSIVE |
| M0004-002636 | AIR Demo 10 by NES Hack Factory (PD).nes | No bad/overdump label | `2edf9bfb464c8570f953c88fbc54ea6c7848137f2d7cf877cea666bed292c045` | INCONCLUSIVE |
| M0004-002638 | AIR MV Demo (PD).nes | No bad/overdump label | `e6bdbd64f3e1c03bc71c8e7f90e55ba40fc12a6d01079a07b59a836628b43cf5` | INCONCLUSIVE |
| M0004-002651 | Adventures of Lex & Grim, The (PD).nes | No bad/overdump label | `685015e2e2c3f7592782b6a2c65bac93f47b670debebc7ef0c90253f0825e905` | INCONCLUSIVE |
| M0004-002658 | Adventures of Tomley Kleene by Bob Rost (PD).nes | No bad/overdump label | `5397bfebb1b35492ffb73fde36b6673ee839b6d320e9f6f7183efc1b2d28b6de` | INCONCLUSIVE |
| M0004-002664 | Alternate Party 2007 Demo by wAMMA (PAL) (PD).nes | No bad/overdump label | `3e5ce14dfa9679a1470c49f567f19d91a5fb7012e43257242636ca96a963db01` | INCONCLUSIVE |
| M0004-002727 | Blueflamen Tupari Demo by wAMMA (PAL) (PD).nes | No bad/overdump label | `111214b787dff2549a25eecda93d8e474722b4f731855889f31bc22657196a84` | INCONCLUSIVE |
| M0004-002737 | Bugs Bunny - Birthday Bash (U) (Beta) [b1].nes | Bad dump only | `5a2f7a7ac4010a5526a0ba80d579d459f92d4f0fc26f4c5e9b56e0b7b2f03d40` | INCONCLUSIVE |
| M0004-002747 | CHR Shrink (PD).nes | No bad/overdump label | `147af531a77b1fa20ce26d0f632a2cf4083d92c853a2a0d0188f835708d2c2a9` | INCONCLUSIVE |
| M0004-002749 | Capcom Music 30-in-1 [p1][b1].nes | Bad dump only | `b764e23e9d9e7ec6ed6c8864e0b2b506f6867406732b9bc9197f380b3be93a33` | INCONCLUSIVE |
| M0004-002750 | Capcom OSTs (PD) [b1].nes | Bad dump only | `df0365c056dd340ade119c0e050c605a297a47c6965957b22b9c56c222a0f3ce` | INCONCLUSIVE |
| M0004-002751 | Capcom OSTs (PD).nes | No bad/overdump label | `a36669dd1abd09766ef6bb54d4676456b7aa45771163e617aa1d83fae4f2c2fb` | INCONCLUSIVE |
| M0004-002791 | Colorful by strfr (2007) (PD).nes | No bad/overdump label | `921f49a96e904c0d120d102524e5000533546bebc7d7bf1f040a3bd0663979ad` | INCONCLUSIVE |
| M0004-002893 | Fullscreen Madness by wamma (PD).nes | No bad/overdump label | `3eb259ce6c36d31edadab0ea6d470d0042323570546156f35505448d9d39f0bb` | INCONCLUSIVE |
| M0004-002944 | High Hopes by aspekt (PD) [a1].nes | No bad/overdump label | `c4ce89b820971ffdc65e7f605d1cd27471fb6351106a997abdc7da04a0f9edb6` | INCONCLUSIVE |
| M0004-002945 | High Hopes by aspekt (PD).nes | No bad/overdump label | `99f369c753c142366f695e8ecf85486bf1774596ac27f02a8a8c22c6d6c1fa4a` | INCONCLUSIVE |
| M0004-002982 | Jigoku Gokuraku Maru (J) [!].nes | No bad/overdump label | `ca55ef449fd9cbc0ae969c4ee4428161a5aff6ef96c022033e48cdb86d83b5aa` | INCONCLUSIVE |
| M0004-003003 | Kabuki - Quantum Fighter (E) [!].nes | No bad/overdump label | `866351cfab3d17c3ed0a500f822d55b7b9739a6bfd8d58231cc30bceed3b68b9` | INCONCLUSIVE |
| M0004-003004 | Kabuki - Quantum Fighter (USA).nes | No bad/overdump label | `4a2dc8b1c166aa309fda6ee1058c0699ab3039446fd48861508a90f290f88b15` | INCONCLUSIVE |
| M0004-003070 | MMC3 IRQ Demo by Allan Blomquist (PD).nes | No bad/overdump label | `e35ddec4457da43c617f3ddaf10fd07055730e9f68b6b23f27da8cf640fb5913` | INCONCLUSIVE |
| M0004-003072 | Mafat Conspiracy, The (USA).nes | No bad/overdump label | `7381624f5a5cdb3486fde69ab08e01ed0b47cc79a4d8ec8e176b494d0cdca071` | INCONCLUSIVE |
| M0004-003149 | Mighty Final Fight (U) (Capcom Classics Mini Mix) [!].nes | No bad/overdump label | `9434bc1353a42e34582af71987e07d0b497e5b7ef68bfa97f1b24ae76726df7a` | INCONCLUSIVE |
| M0004-003169 | Mustard Demo (PD).nes | No bad/overdump label | `215d11462d6bb514db7a0eba42bb3834f40e830dab4bf5afdd39eaba4d74977f` | INCONCLUSIVE |
| M0004-003171 | MyFirstSample 2008-09-28 Test (PD).nes | No bad/overdump label | `5e7b4ee4a317c622f195ddfa4f2a78696a76834913d4a1c63fd4bb841c785875` | INCONCLUSIVE |
| M0004-003174 | NESMUSIC - Kirby's Adventure (PD).nes | No bad/overdump label | `a19a2c74011401e3bac60b68a6b2b33cff0b5fa6c889e64cb9f13d86aa5b91ad` | INCONCLUSIVE |
| M0004-003234 | Pattern Table Pixel-Flickering Demo Flicky by strfr (2007) (PD).nes | No bad/overdump label | `d2e76d4742d423685dc81913cf84e3c2b6f9dbaed579b0c91f859319dd4bc758` | INCONCLUSIVE |
| M0004-003235 | Pattern Table Pixel-Flickering Demo Flicky2 by strfr (2007) (PD).nes | No bad/overdump label | `9f67a7befe70e8e26e4126eafc2c100c2a63ae1c9dd04ba976e3047301051966` | INCONCLUSIVE |
| M0004-003250 | Pulsewave Invite (2008-03-29) (PD).nes | No bad/overdump label | `b46092e7819045cd8859e5226619904888cbc123a9dbd204660beae053322c3e` | INCONCLUSIVE |
| M0004-003252 | Pulsewave Invite (2008-08-xx) (PD).nes | No bad/overdump label | `91cef393e06d05a1fd9e54700de17d8f97a9f851a62f2ee3c07b9034b5f0f560` | INCONCLUSIVE |
| M0004-003253 | Pulsewave Invite (2009-01-xx) (PD).nes | No bad/overdump label | `caf3a2a535a3f86dabad29415f5bcd3710de2ec635e5c3165e01d6983ac06da5` | INCONCLUSIVE |
| M0004-003254 | Pulsewave Invite (2009-03-xx) (PD).nes | No bad/overdump label | `286c5093e77c426cf7814dbd2f4d17d932ff6213a89b8792c2653689038f4734` | INCONCLUSIVE |
| M0004-003255 | Pulsewave Invite (2009-05-xx) (PD).nes | No bad/overdump label | `61ffdc86b400022169af49a96b70ddb38d4a5c0aab122fce27648b0504e4f9b9` | INCONCLUSIVE |
| M0004-003271 | Return to Camelot by Castle Masters (PD) [a1].nes | No bad/overdump label | `b31ed547cf99ffbfce66f4d34153cc6a1f24e3015763069e9f5b37b7ae950fb3` | INCONCLUSIVE |
| M0004-003272 | Return to Camelot by Castle Masters (PD).nes | No bad/overdump label | `4fb50cfb28121ab789fccf02d762150822ba8ea43535d8b6669cd5f6a265925b` | INCONCLUSIVE |
| M0004-003292 | Rockman 4 - Minus Infinity [p1] (MMC3).nes | No bad/overdump label | `46f22baf0211d197ab243faea58debd8766366823a8945d80a27cbc94bad5560` | INCONCLUSIVE |
| M0004-003322 | Serial by strfr (2007) (PD).nes | No bad/overdump label | `8fc1846ea76e6380b12c8c498e20ac8cf3910bdcf1421fa39bacc37643af80bd` | INCONCLUSIVE |
| M0004-003425 | Super Snake by FC Rookie School (20091024) (PD).nes | No bad/overdump label | `803e4493baad65dc26faa4d3bf781cf890ae518ad0c88a72a2ec7b90e73760a0` | INCONCLUSIVE |
| M0004-003494 | Test HBlank (PD).nes | No bad/overdump label | `8fc6749dc7593d282cc739b831cd46fa48515de44861e7e9a85a86c0fd6f44c4` | INCONCLUSIVE |
| M0004-003529 | Turpasauna 2006 Invitation by wAMMA (PD) (PAL).nes | No bad/overdump label | `22fb55a6192ce8bb4ff896314a5d58dd828e79afe3d3c9ec7a67b24ca03f0143` | INCONCLUSIVE |
| M0004-003558 | WAV2NES Sample (PD).nes | No bad/overdump label | `bfd6593e983192deb5c100b9b6f66e4ad8a34415d298294167e3274437ec2935` | INCONCLUSIVE |
| M0005-000080 | 2-Frame Flicker Palette Demo (br-gr) by strfr (2007) (PD).nes | No bad/overdump label | `ba94288653b6237c06d20f7a2e6a5e7020a722e9aa19c44825c206391ef8870d` | INCONCLUSIVE |
| M0005-000081 | 2-Frame Flicker Palette Demo (gm-by) by strfr (2007) (PD).nes | No bad/overdump label | `73c6523c60f36b6346eda07b628b25699594fe0dc870b711f4e180431ab79981` | INCONCLUSIVE |
| M0005-000082 | 2-Frame Flicker Palette Demo (rb-gb) by strfr (2007) (PD).nes | No bad/overdump label | `a7cef88f58420efb6ab53528bd8e36c63df5701a5f66512e300ace69345eb456` | INCONCLUSIVE |
| M0005-000083 | 2-Frame Flicker Palette Demo (rb-gk) by strfr (2007) (PD).nes | No bad/overdump label | `9678e038d866c9de1c42071d8365b717b4b6b0aac2cf968bceb2b434e69d50b4` | INCONCLUSIVE |
| M0005-000084 | 2-Frame Flicker Palette Demo (rc-by) by strfr (2007) (PD).nes | No bad/overdump label | `fdb87d87dd5a536fae4d78a313c55bc0fc0666530645903bc0abf294b6b5cba2` | INCONCLUSIVE |
| M0005-000085 | 2-Frame Flicker Palette Demo (rc-gm) by strfr (2007) (PD).nes | No bad/overdump label | `3709912a4f834bbf446ac98bf62df0b8aff656aac194b77b1e7deed775561557` | INCONCLUSIVE |
| M0005-000086 | 2-Frame Flicker Palette Demo (rg-bg) by strfr (2007) (PD).nes | No bad/overdump label | `f57ec7ed04400ebe2d94a522233e537258305fda94fee90c46ad7060afca40b6` | INCONCLUSIVE |
| M0005-000087 | 2-Frame Flicker Palette Demo (rg-bk) by strfr (2007) (PD).nes | No bad/overdump label | `5fa2046ae2f5da0895165f1cc2813bb5ed2f4ffb6d5ceb9bd14f6cbbc2f0624a` | INCONCLUSIVE |
| M0005-000088 | 2-Frame Flicker Palette Demo (rk-bg) by strfr (2007) (PD).nes | No bad/overdump label | `3a7e4118745a660c58f0d44856733c2a8647c43bad31cf41dcf548bf366213e7` | INCONCLUSIVE |
| M0005-000089 | AIR Demo for MMC5 by KZ-S (20050625) (PD).nes | No bad/overdump label | `d2434298c8bf67450ae6b00b075b0fb8ef9da852b50884b30179f345c8e658f1` | INCONCLUSIVE |
| M0005-000090 | AIR Demo for MMC5 by KZ-S (20050718) (PD).nes | No bad/overdump label | `6b5366c94aa5b39b3720a1d8e130da822dc1dccc320afb28fa5034b836c76da1` | INCONCLUSIVE |
| M0005-000091 | AIR Demo for MMC5 by KZ-S (20050719) (PD).nes | No bad/overdump label | `f39b4c28d493ac0d73f1ea08a96f534d1d4119b110c9e20068344c2c7bc88295` | INCONCLUSIVE |
| M0005-000092 | AIR Demo for MMC5 by KZ-S (20050918) (PD).nes | No bad/overdump label | `80da111f85e731f90307eb8326f4212c60f67f649d870ad18e70f934688cbe3b` | INCONCLUSIVE |
| M0005-000093 | AIR Demo for MMC5 by KZ-S (20051123) (PD).nes | No bad/overdump label | `e18cea60ea8eea12219749b4a4eadd0209e40f119486e13ebb65ff92aeaf52bd` | INCONCLUSIVE |
| M0005-000094 | AIR Opening for MMC5 by KZ-S (20060225) (PD).nes | No bad/overdump label | `e3ffb25b71b2cd42fe20a5be4496d446a32303974b38ec1c04f327d4e7b648f4` | INCONCLUSIVE |
| M0005-000096 | BAPSACRSTRKCGTF (Demo Phase 1) (AKA B00daw's Folly) (PD)_1.nes | No bad/overdump label | `3cafbade1dcd14f328bc79df273089bc72b64532fdf132b6c317e9bdd5a68484` | INCONCLUSIVE |
| M0005-000097 | BAPSACRSTRKCGTF (Demo Phase 2) (AKA B00daw's Folly) (PD)_1.nes | No bad/overdump label | `763fa92c21741b39a24330b536c9edcf1b5364f4961a94c91877f76b65031120` | INCONCLUSIVE |
| M0005-000108 | Demo3 for Mapper 5 (PD).nes | No bad/overdump label | `4af0390ba8ab94f5e491fe7965f764d937d414952344d3e61594b16685bf9c6e` | INCONCLUSIVE |
| M0006-000112 | Unknown Multi Cart w-10-Yard Fight [p1][hFFE][b1].nes | Bad dump only | `80979a000bf052520a474c09929d0b171feb85871f3cb03228cdec9a950505c7` | INCONCLUSIVE |
| M0006-000114 | Unknown Multi Cart w-Gremlins 2 [p1][hFFE][b1].nes | Bad dump only | `7bcb09b92a284e1af9f547eeb60f500481c0c028fd52ad328a6b48326d4a44ed` | INCONCLUSIVE |
| M0006-000115 | Unknown Multi Cart w-Pac-Mania+TMNT [p1][hFFE][b1].nes | Bad dump only | `2105183cfddd0715e499723b332f49a93977f2bd4daf28f2778bdf0b3cfacaa1` | INCONCLUSIVE |
| M0007-000188 | Pegasus 5-in-1 (Golden Five) (Unl) [o1].nes | Overdump only | `cc70020546b6a7aef07121ef0895b4b554a76262edb9316dc539a233a7e49606` | INCONCLUSIVE |
| M0007-000189 | Pegasus 5-in-1 (Golden Five) (Unl).nes | No bad/overdump label | `ddba78d511e893d3020dca853597d118838c52ea7829243d5115966c5b0a000f` | INCONCLUSIVE |
| M0011-000120 | 1y by Trilobit (PAL) (PD).nes | No bad/overdump label | `54ef4062625a20d062174e573ca2d6f06a49d88b39d0654905eaf76b6ca24d91` | INCONCLUSIVE |
| M0011-000123 | Bator Demo (PD).nes | No bad/overdump label | `8d12bd0fbe0b3039ad3d7a68a73fe54428e20de398fe624a33acca41d68dccfd` | INCONCLUSIVE |
| M0013-000003 | Glider Expansion - Mad House (PD).nes | No bad/overdump label | `752a05aeca46bd20340ad4b9f2e65380645276b83ebf9acf6a65e317f3551ec2` | INCONCLUSIVE |
| M0013-000004 | Glider Expansion - Plato's Bath House (PD).nes | No bad/overdump label | `c745f4213a71d2822c230619b0d4bdad0fa639d14411e7e534062f08d1a37a70` | INCONCLUSIVE |
| M0013-000005 | Glider Expansion - The House (PD).nes | No bad/overdump label | `d56bb5e83179a381410419fd28b716a834a5e6e591a80f2febf44d8e28cf8892` | INCONCLUSIVE |
| M0015-000053 | Doraemon (J) (V1.0) [hM15].nes | No bad/overdump label | `022f8849cb9d909f5e94ed8688cb0a12d88cd4ff77b24d08c157302c2f18a7f2` | INCONCLUSIVE |
| M0015-000054 | Ice Climber (FDS Hack) (J).nes | No bad/overdump label | `62c20a044ab0e2fc7fce6756da5feee4f970e5ab577864595bf6eab052ee170e` | INCONCLUSIVE |
| M0019-000102 | AIR - NES Visual Novel System V20040617 by NES Hack Factory (PD).nes | No bad/overdump label | `aa133021cb59e16e3d486f0916367cf58d8a134dd3f9c7726710e1f448e74d0a` | INCONCLUSIVE |
| M0019-000103 | AIR - NES Visual Novel System V20040628 by NES Hack Factory (PD).nes | No bad/overdump label | `021b92fdbe555d368c348f30ec21b3d913ebd4361c4d6a77716359f668a70804` | INCONCLUSIVE |
| M0019-000104 | Air.x Demo by KZ-S (PD).nes | No bad/overdump label | `0d407dd46bb0fa3386af0508409b9e64d5a20df0408e2ea709554028f8ec94b3` | INCONCLUSIVE |
| M0019-000118 | Gradius Stage1 (PD) [b1].nes | Bad dump only | `38b760bdc42d87889b84f95cec72737bcf7cff9d8d2ce1466cdf8686ff3235ab` | INCONCLUSIVE |
| M0019-000124 | Kaiketsu Yancha Maru 3 - Taiketsu! Zouringen (J) [hM19].nes | No bad/overdump label | `eea1d0b213a83b3e92c117f7d62b3f572023020ed4f690db370b5c2e51fa62d9` | INCONCLUSIVE |
| M0019-000142 | Yoshinoya PCM Anime Demo by KZ-S (PD).nes | No bad/overdump label | `36aa733c9b6eb978ea307bb81eaa616fcf5819ed1026f2338f4e027244104cb4` | INCONCLUSIVE |
| M0023-000052 | 2-in-1 - Yuu Yuu + Dragon Ball Z [p1][!].nes | No bad/overdump label | `1549fa74e3cee85e6db76c99c2ea728397c5d4f23a0e0090fb0f13d2dc4dbce7` | INCONCLUSIVE |
| M0023-000053 | Akumajou Special - Boku Dracula Kun (J) [h1].nes | No bad/overdump label | `d158f2df2ba2606564fc9d5c89d477ed3efbbc32218efcbff87aca46055ee6b6` | INCONCLUSIVE |
| M0023-000071 | Kid Dracula (UE) (Castlevania Anniversary Collection) [f1].nes | No bad/overdump label | `6f3f483effe8f13ea496701e5fa88e46cf00284289b89130b48a74d4696dba99` | INCONCLUSIVE |
| M0023-000072 | Kid Dracula (World) (Castlevania Anniversary Collection).nes | No bad/overdump label | `da3981562721db98dbb306ccb9d22b49ce5f3be75f6a9be629298ef23f29df37` | INCONCLUSIVE |
| M0024-000020 | Melanchony of Existance Chapter 0 Demo by denine (2011) (PD).nes | No bad/overdump label | `3d01c2ced884cad9042701414b771974b9c82a7dac84434f60a0301574299e91` | INCONCLUSIVE |
| M0024-000021 | Mind Control Trilogy Preview by bilotrip (PD).nes | No bad/overdump label | `f811fc0acc37000292bcdef9ae4de258819692cfe7a571c78fd942ca60bec04d` | INCONCLUSIVE |
| M0024-000022 | Pulsewave Invite (2009-08-xx) (PD).nes | No bad/overdump label | `c5476c2b1661965bb40300771e7d3a8e4cd702e9bc20ff4de8c475071f2b3ed8` | INCONCLUSIVE |
| M0024-000031 | VRC6 Sound Demo by Siudym (PD) (PAL).nes | No bad/overdump label | `5ae7426805b75484f640026ef59339051cf3e1eb32e99bb4b814309fa62e962b` | INCONCLUSIVE |
| M0025-000030 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) (V1.1) (VC) [!].nes | No bad/overdump label | `0f40e32f44976a6075b6e18859ed250f100df09ee2edb5801fe7d1d3d10180bd` | INCONCLUSIVE |
| M0034-000042 | Dragon Ball - Shen Long no Nazo (J) [hM34]_1.nes | No bad/overdump label | `b448b799320007331fddac48e5de9615595fa92910f5d4ce384b49c947f8d818` | INCONCLUSIVE |
| M0068-000021 | Nantettatte!! Baseball (J) (Beta-1989.12.22) [!].nes | No bad/overdump label | `75aa4fdf91d14f29a3e8aee22cc26dc31cd51eb161ceabfa97a2e15ac1edf42d` | INCONCLUSIVE |
| M0068-000022 | Nantettatte!! Baseball (J) [!].nes | No bad/overdump label | `6ccf1215cc91bc78b3b174a2cd4da411cfde86378cb3a03795518f02efbaab29` | INCONCLUSIVE |
| M0068-000023 | Nantettatte!! Baseball + Nantettatte!! Baseball - Ko-Game Cassette - '91 Kaimaku Hen (J) [!].nes | No bad/overdump label | `280ef7ef79eb30ce9c259e91c441c43244daf5f76d42d24669ac5c8937d67b91` | INCONCLUSIVE |
| M0068-000024 | Nantettatte!! Baseball + Nantettatte!! Baseball - Ko-Game Cassette - OB All Star Hen (J) [!].nes | No bad/overdump label | `afbf83ba8d57dab24c47bbac639e70062b3d5ac391b7ceb812838b2f5d3a356b` | INCONCLUSIVE |
| M0069-000035 | Ufouria - The Saga (U) (Proto-1) [b1].nes | Bad dump only | `48d132ccdb66890731717da42309b9b24a8336142004e7f6ced77488fd295296` | INCONCLUSIVE |
| M0082-000011 | Kyuukyoku Harikiri Koushien (J) [!].nes | No bad/overdump label | `4b044adb00d0a0635d1fd26ff9d0374d9e323b1eee417734ef21e8a20242b9f3` | INCONCLUSIVE |
| M0090-000021 | 1997 Super HIK 4-in-1 (JY-052) [p1][!].nes | No bad/overdump label | `2e7a7a0ce8aaac8a1f147c58553ad47d18cf5a10cc6da092be52adc6cd3ac2e8` | INCONCLUSIVE |
| M0099-000044 | VS Super Mario Bros (VS) [a1].nes | No bad/overdump label | `3707175f2ad8cefb4d4f941d99d0ea67eb404e9f9866d54f38a6a533469aa206` | INCONCLUSIVE |
| M0118-000021 | RPG Jinsei Game (J) [!].nes | No bad/overdump label | `7a44f1e658900a3530122ed69be3cc160f9982696d80664bdbec3eef8a04260c` | INCONCLUSIVE |
| M0150-000002 | Olympic I.Q. (Asia) (Ja) (PAL) (Unl).nes | No bad/overdump label | `556d4b8996088289986d03a577dd7e19f5eea8d638f92c832c0b8e70dcc9f3fd` | INCONCLUSIVE |
| M0162-000001 | Zelda Chuanshuo - San Shen Zhili (China) (Aftermarket) (Pirate).nes | No bad/overdump label | `d2780010a53dc6901ec28d113429b1d3d319b9d80cde9fafccf7450c88e3718f` | INCONCLUSIVE |
| M0163-000002 | Chong Wu Gao Da Zhan Ji (NJ088) (Ch).nes | No bad/overdump label | `22ecb680bc70288dceef0bda36cb617acbee2d836c359760652c3c4d77ff2af5` | INCONCLUSIVE |
| M0204-000003 | 255-in-1 (Mapper 204) [p1].nes | No bad/overdump label | `490fb86e4597d8181600e8a0cd062b5fbe9da9b605bb369170ef108afaa4b44c` | INCONCLUSIVE |
| M0205-000003 | 4-in-1 (K-3131GS, GN-45) [p1][!].nes | No bad/overdump label | `6f79dcc1a53c99d733d0cc5f0f95d2b403cf5259430f97c3a8341eac5f7f2f2e` | INCONCLUSIVE |
| M0205-000004 | 4-in-1 (K-3131SS, GN-45) [p1][!].nes | No bad/overdump label | `ca5ee49755e0bce413ca81b5473b6a14bb0c431b973c45e4293010678a79aa13` | INCONCLUSIVE |
| M0251-000002 | Super 8-in-1 Fighting.nes | No bad/overdump label | `bde6bba6f1f937d12493b55226a7b07e38e283dbd382e5a3cbc84900193df949` | INCONCLUSIVE |
| SFDS-000018 | Apple Town Monogatari - Little Computer People (JP).fds | No bad/overdump label | `de2d85e94e11dd5df0f6bc8e7eea925667a40ce8e689d10c12ce9f609d9462e2` | INCONCLUSIVE |
| SFDS-000019 | Apple Town Monogatari - Little Computer People (Japan).fds | No bad/overdump label | `99dc425b21606c3f65d8bc6e0a5d5a61e1b260038ed17335d2d4bb14d0275b04` | INCONCLUSIVE |
| SFDS-000141 | Famicom Mukashibanashi - Shin Onigashima - Kouhen (JP).fds | No bad/overdump label | `832f5a0277a6033198f49fbf59a6327f110e4a9cdacb55e1a8cd0c5e3e6384f1` | INCONCLUSIVE |
| SFDS-000143 | Famicom Mukashibanashi - Yuuyuuki - Kouhen (JP).fds | No bad/overdump label | `24d2e9b41185f3486bd264b13d794ee43bf52d17f6a862813d5ddf9e8a7a718b` | INCONCLUSIVE |
| SFDS-000145 | Famicom Tantei Club - Kieta Koukeisha - Kouhen (JP).fds | No bad/overdump label | `43bcd22f13e10b1e5b04030c1d08dadc2bb2471db30e38fb2804216c5550629b` | INCONCLUSIVE |
| SFDS-000147 | Famicom Tantei Club Part II - Ushiro ni Tatsu Shoujo - Kouhen (JP, Rev 4).fds | No bad/overdump label | `0e217fb9794ea7ffb1a75525856a8599dd0611e2a1248d339b3cc51878929c37` | INCONCLUSIVE |
| SFDS-000175 | Fruits Mahjong 1 (Disk 2 - Dai H Taikai - JP).fds | No bad/overdump label | `767c1f92a440024063e8c2336b503c9b386e02a7077bb9cc7a0b087d929b3651` | INCONCLUSIVE |
| SFDS-000177 | Fruits Mahjong 2 (Disk 1 - Tokimeki Gals - JP).fds | No bad/overdump label | `08a8c4ad86914f0b287522c8be4e2c2d74f01033217f5e5d84d3cc1148698a14` | INCONCLUSIVE |
| SFDS-000178 | Fruits Mahjong 2 (Disk 2 - Yonin to Dai H Taikai - JP).fds | No bad/overdump label | `b35b61335f432790cc4f8af836fc1b301794ab7bf599f5a9b36e36d92eeb38ec` | INCONCLUSIVE |
| SFDS-000179 | Fruits Mahjong 3 (Disk 1 - Yonin no Tenshi Tachi - JP).fds | No bad/overdump label | `79ca74e4c3c210beaccc6193c1df4b711acd9fd08fcb38e953645dcdf1a59b49` | INCONCLUSIVE |
| SFDS-000180 | Fruits Mahjong 3 (Disk 2 - Tottemo H na Gogo - JP).fds | No bad/overdump label | `2060f2896851ede4213d9ed4d6b42a233f61b87074441a9e315cf29407abe5f6` | INCONCLUSIVE |
| SFDS-000183 | Fruits Mahjong 4 (Disk 1 - Bishoujo Connection - JP).fds | No bad/overdump label | `fbfcc2b5774eefb6e5138cee0d54245c903ea1d18d9cbabeae5f5cf40a234b21` | INCONCLUSIVE |
| SFDS-000184 | Fruits Mahjong 4 (Disk 2 - Daitan H na Hirusagari - JP).fds | No bad/overdump label | `ea3fbc5ffabe992d92d9a6be0c1a489f41628b385b14c69dd7c8466e30d2d6f8` | INCONCLUSIVE |
| SFDS-000211 | Graphic Editor Hokusai - Version 1.2 (JP).fds | No bad/overdump label | `3a219d015a47867da8ddb652b5a8579e4d1060064ee78ba2bdbd01474746a871` | INCONCLUSIVE |
| SFDS-000241 | Jingorou (JP).fds | No bad/overdump label | `a74aca3728aa696ff0b900cddd3821f6c63e8e13745e5c5e8511a1abac95795f` | INCONCLUSIVE |
| SFDS-000264 | Kind Gal's (Disk 2 - JP).fds | No bad/overdump label | `a0d678d159a0cc28e06702031a7daff41ef9a97be52c81c1095a0c16e578b47b` | INCONCLUSIVE |
| SFDS-000336 | Nomura no Famicom Trade (Prototype).fds | No bad/overdump label | `70950cc9a3386f6c9e5bc91b0f7786f7b8c15c0442e531367bdfc832d0818afb` | INCONCLUSIVE |
| SFDS-000361 | Quick Hunter - Parameter Disk Vol. 1 (JP).fds | No bad/overdump label | `0797ee1741948b4830067c2861d4ef994230bc136392a02f409c99e2b4e8298b` | INCONCLUSIVE |
| SFDS-000403 | Souseiki Fammy - ROM-QD for 256K+64K (JP).fds | No bad/overdump label | `12d7ba32361b7476da84710ca2f986e2f94c48826246f94a91a21c262c11bba8` | INCONCLUSIVE |
| SFDS-000418 | Tantei Jinguuji Saburou - Kiken na Futari - Kouhen (JP).fds | No bad/overdump label | `0a5cd39002b7f02eb796d1167cdfac481f8c3984cc8a94280bc7ccd1a271b425` | INCONCLUSIVE |
| SFDS-000429 | Tenshitachi no Houkago (Disk 2 - JP).fds | No bad/overdump label | `02bcd5dc755ca6a785bdec92abf398c64d1cd49d43bc02f253c6895d9026bb4c` | INCONCLUSIVE |
| SFDS-000435 | Time Twist - Rekishi no Katasumi de... - Kouhen (JP).fds | No bad/overdump label | `f030af49810e996df4417c6677d3e8bdca8a852bb8316094b2ef012a4c6f0443` | INCONCLUSIVE |

[STARTUP021 exact-original evidence](PROBLEM_SWEEP_STARTUP021.md)

[STARTUP022 exact-original evidence](PROBLEM_SWEEP_STARTUP022.md)

[STARTUP023 exact-original evidence](PROBLEM_SWEEP_STARTUP023.md)

[STARTUP024 exact-original evidence](PROBLEM_SWEEP_STARTUP024.md)

[STARTUP025 exact-original evidence](PROBLEM_SWEEP_STARTUP025.md)

[STARTUP026 exact-original evidence](PROBLEM_SWEEP_STARTUP026.md)

[STARTUP027 exact-original evidence](PROBLEM_SWEEP_STARTUP027.md)

[STARTUP028 exact-original evidence](PROBLEM_SWEEP_STARTUP028.md)

[STARTUP029 exact-original evidence](PROBLEM_SWEEP_STARTUP029.md)

[STARTUP030 exact-original evidence](PROBLEM_SWEEP_STARTUP030.md)

[STARTUP031 exact-original evidence](PROBLEM_SWEEP_STARTUP031.md)

[STARTUP032 exact-original evidence](PROBLEM_SWEEP_STARTUP032.md)

[STARTUP033 exact-original evidence](PROBLEM_SWEEP_STARTUP033.md)

[STARTUP034 exact-original evidence](PROBLEM_SWEEP_STARTUP034.md)

[STARTUP035 exact-original evidence](PROBLEM_SWEEP_STARTUP035.md)

[STARTUP036 exact-original evidence](PROBLEM_SWEEP_STARTUP036.md)

[STARTUP037 exact-original evidence](PROBLEM_SWEEP_STARTUP037.md)

[STARTUP038 exact-original evidence](PROBLEM_SWEEP_STARTUP038.md)

[STARTUP039 exact-original evidence](PROBLEM_SWEEP_STARTUP039.md)

[STARTUP040 exact-original evidence](PROBLEM_SWEEP_STARTUP040.md)

[STARTUP041 exact-original evidence](PROBLEM_SWEEP_STARTUP041.md)

[STARTUP042 exact-original evidence](PROBLEM_SWEEP_STARTUP042.md)

[STARTUP043 exact-original evidence](PROBLEM_SWEEP_STARTUP043.md)

[STARTUP044 exact-original evidence](PROBLEM_SWEEP_STARTUP044.md)

[STARTUP045 exact-original evidence](PROBLEM_SWEEP_STARTUP045.md)

[STARTUP046 exact-original evidence](PROBLEM_SWEEP_STARTUP046.md)

[STARTUP047 exact-original evidence](PROBLEM_SWEEP_STARTUP047.md)

[STARTUP048 exact-original evidence](PROBLEM_SWEEP_STARTUP048.md)

[STARTUP049 exact-original evidence](PROBLEM_SWEEP_STARTUP049.md)

[STARTUP050 exact-original evidence](PROBLEM_SWEEP_STARTUP050.md)

[STARTUP051 exact-original evidence](PROBLEM_SWEEP_STARTUP051.md)

[STARTUP052 exact-original evidence](PROBLEM_SWEEP_STARTUP052.md)

[STARTUP053 exact-original evidence](PROBLEM_SWEEP_STARTUP053.md)

[STARTUP054 exact-original evidence](PROBLEM_SWEEP_STARTUP054.md)

[STARTUP055 exact-original evidence](PROBLEM_SWEEP_STARTUP055.md)

[STARTUP056 exact-original evidence](PROBLEM_SWEEP_STARTUP056.md)

[STARTUP057 exact-original evidence](PROBLEM_SWEEP_STARTUP057.md)

[STARTUP058 exact-original evidence](PROBLEM_SWEEP_STARTUP058.md)

[STARTUP059 exact-original evidence](PROBLEM_SWEEP_STARTUP059.md)

[STARTUP060 exact-original evidence](PROBLEM_SWEEP_STARTUP060.md)

[STARTUP061 exact-original evidence](PROBLEM_SWEEP_STARTUP061.md)

[STARTUP062 exact-original evidence](PROBLEM_SWEEP_STARTUP062.md)

[STARTUP063 exact-original evidence](PROBLEM_SWEEP_STARTUP063.md)

[STARTUP064 exact-original evidence](PROBLEM_SWEEP_STARTUP064.md)

### User-deferred specialized devices

Demo Boy II [p1] is verified original kiosk firmware, not a defective ROM. See the [device deferral register](COMMERCIAL_DEVICE_DEFERRALS.csv): the external Game Boy display link is not a regular NES cartridge component and is outside the active sweep. Revisit as a separate project after CipherGB_GBC accuracy improves.

[STARTUP065 exact-original evidence](PROBLEM_SWEEP_STARTUP065.md)

[STARTUP066 exact-original evidence](PROBLEM_SWEEP_STARTUP066.md)

[STARTUP067 exact-original evidence](PROBLEM_SWEEP_STARTUP067.md)

[STARTUP068 exact-original evidence](PROBLEM_SWEEP_STARTUP068.md)

[STARTUP069 exact-original evidence](PROBLEM_SWEEP_STARTUP069.md)

[STARTUP070 exact-original evidence](PROBLEM_SWEEP_STARTUP070.md)

[STARTUP071 exact-original evidence](PROBLEM_SWEEP_STARTUP071.md)

[STARTUP072 exact-original evidence](PROBLEM_SWEEP_STARTUP072.md)

[STARTUP073 exact-original evidence](PROBLEM_SWEEP_STARTUP073.md)

[STARTUP074 exact-original evidence](PROBLEM_SWEEP_STARTUP074.md)

[STARTUP075 exact-original evidence](PROBLEM_SWEEP_STARTUP075.md)

[STARTUP076 exact-original evidence](PROBLEM_SWEEP_STARTUP076.md)

## HARDWARE_INCOMPATIBLE (18)

| ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000488 | Duel, The by Bokudono (PD).nes | No bad/overdump label | `ffd2c28639c9c9ec9e5be75fa8a016a1a037e86f1743f5d657e69ee30638e2ec` | HARDWARE_INCOMPATIBLE |
| M0000-000789 | Jumpy Demo (PD).nes | No bad/overdump label | `caefffc990a2786e68943d091065108fe0b5972cfce8700601d56ff90755105b` | HARDWARE_INCOMPATIBLE |
| M0000-001490 | Stars SE Demo (PD).nes | No bad/overdump label | `8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0` | HARDWARE_INCOMPATIBLE |
| M0000-001870 | Zero Pong V3.0 by Zero-Soul (PD).nes | No bad/overdump label | `5768edd28da11bf6b61d1f2f9025db4f6e2a7a17d97bfdb1882414f7c8d0d738` | HARDWARE_INCOMPATIBLE |
| M0001-001305 | Hitler no Fukkatsu - Top Secret (J) [T+Chi].nes | No bad/overdump label | `39d25922328d33e322eb3c606914daee70863ee313270d97acd47d1243393db0` | HARDWARE_INCOMPATIBLE |
| M0001-001306 | Hitler no Fukkatsu - Top Secret (J) [T+Chi][a1].nes | No bad/overdump label | `590b632e14eac39f425771a5055739b5ff8d033074f80d828012cde62d5fe665` | HARDWARE_INCOMPATIBLE |
| M0004-000319 | Colour 2001 Streetfighter II (Unl) [!].nes | No bad/overdump label | `0592e242609df48f025af9e591c015cac0f77a9f12be6ff1e05e7d86a44aa2c2` | HARDWARE_INCOMPATIBLE |
| M0004-000968 | King of Fighters 99 [p1].nes | No bad/overdump label | `83f4720296265365e7d8229b25a321119f96028fed0c28d194f90bd2130fd884` | HARDWARE_INCOMPATIBLE |
| M0005-000002 | BAPSACRSTRKCGTF (Demo Phase 1) (AKA B00daw's Folly) (PD).nes | No bad/overdump label | `2e9330b75d623666cc69d809f4eb3c5f2a883b1cce61a2b8dd1c8bcc5d6426b0` | HARDWARE_INCOMPATIBLE |
| M0005-000003 | BAPSACRSTRKCGTF (Demo Phase 2) (AKA B00daw's Folly) (PD).nes | No bad/overdump label | `8bce750ce434dd172ac76a7c30aaaec39823d6d661b19166ad2e3571710d2c81` | HARDWARE_INCOMPATIBLE |
| M0015-000014 | Chinese Odyssey, A (AKA Da Hua Xi You) (Unl) [h1].nes | No bad/overdump label | `5b53b17ac042319597bad53dcc09021336cab807f3e28c593967c7504288e76b` | HARDWARE_INCOMPATIBLE |
| M0015-000015 | Chinese Odyssey, A (AKA Da Hua Xi You) (Unl).nes | No bad/overdump label | `19e0d37ad013d8bc7942970497a30338c82929a50140367a75b34d6afbcf489a` | HARDWARE_INCOMPATIBLE |
| M0015-000038 | Pokemon Gold (Mars) [p1][!].nes | No bad/overdump label | `3293a57ee11089c8e3acf82cee6e184fa977385a65f6e437984b85e46b8e033e` | HARDWARE_INCOMPATIBLE |
| M0015-000042 | SuporV20 (Unl).nes | No bad/overdump label | `cbf799de012ea596bd0e7955151fe28dd3b19ca5da70fbe3f36828aab14f4202` | HARDWARE_INCOMPATIBLE |
| M0016-000004 | Chess v0.0 by Matrixz (PD).nes | No bad/overdump label | `716f4ed5ffdb48621c06b64c4c5f0bdf6ac3ec2a93282d05f015ab3cebfbbe44` | HARDWARE_INCOMPATIBLE |
| M0016-000021 | Dragon Ball - Shen Long no Nazo (J) [hM16].nes | No bad/overdump label | `dfbe3985897881eed2f0fe8fda5125fa8e145af90b34e3b8c368d5c98dbd8109` | HARDWARE_INCOMPATIBLE |
| M0016-000022 | Dragon Ball - Shen Long no Nazo (J) [hM16][b1].nes | Bad dump only | `4521db550afe394a4fd1fb10fd5b15b9cac6e864952a243f79464c18723ca745` | HARDWARE_INCOMPATIBLE |
| M0034-000003 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM34].nes | No bad/overdump label | `27bdd982d99250f7ec8f46f66b6912368239cfcae8413e5bcb14b594124c7887` | HARDWARE_INCOMPATIBLE |

[STARTUP077 exact-original evidence](PROBLEM_SWEEP_STARTUP077.md)

Hardware-incompatible originals: 18. These are neither strict startup passes nor damaged dumps. They remain in the overall denominator but are not active emulator failures. See the [per-image hardware evidence and workaround status](HARDWARE_INCOMPATIBLE.csv).

[STARTUP079 exact-original evidence](PROBLEM_SWEEP_STARTUP079.md)

[STARTUP080 exact-original evidence](PROBLEM_SWEEP_STARTUP080.md)

[STARTUP081 exact-original evidence](PROBLEM_SWEEP_STARTUP081.md)

[STARTUP083 exact-original evidence](PROBLEM_SWEEP_STARTUP083.md)

[STARTUP084 exact-original evidence](PROBLEM_SWEEP_STARTUP084.md)

[STARTUP085 exact-original evidence](PROBLEM_SWEEP_STARTUP085.md)

[STARTUP086 exact-original evidence](PROBLEM_SWEEP_STARTUP086.md)

[STARTUP087 exact-original evidence](PROBLEM_SWEEP_STARTUP087.md)

[STARTUP088 exact-original evidence](PROBLEM_SWEEP_STARTUP088.md)

[STARTUP089 exact-original evidence](PROBLEM_SWEEP_STARTUP089.md)

[STARTUP090 exact-original evidence](PROBLEM_SWEEP_STARTUP090.md)

[STARTUP091 exact-original evidence](PROBLEM_SWEEP_STARTUP091.md)

[STARTUP094 exact-original evidence](PROBLEM_SWEEP_STARTUP094.md)

[STARTUP095 exact-original evidence](PROBLEM_SWEEP_STARTUP095.md)

[STARTUP096 exact-original evidence](PROBLEM_SWEEP_STARTUP096.md)

[STARTUP097 exact-original evidence](PROBLEM_SWEEP_STARTUP097.md)

[STARTUP098 exact-original evidence](PROBLEM_SWEEP_STARTUP098.md)

[STARTUP099 exact-original evidence](PROBLEM_SWEEP_STARTUP099.md)

[STARTUP100 exact-original evidence](PROBLEM_SWEEP_STARTUP100.md)

[STARTUP101 exact-original evidence](PROBLEM_SWEEP_STARTUP101.md)
