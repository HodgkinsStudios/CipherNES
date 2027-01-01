# Startup compatibility evidence

Current v0.4.1 source qualification: [528 verified follow-up outcomes](COMPATIBILITY_FOLLOWUP_RESULTS.csv), [139 exact optional profiles](COMPATIBILITY_PROFILES.csv), [remaining evidence](REMAINING_REMEDIATION_EVIDENCE.csv), and [current verification](V041_QUALIFICATION.md). The initial sweep and historical verification entries below are retained as dated evidence, not the current count.

Detailed compatibility evidence retained from the project README (v0.3.8). See the [main README](../README.md) for the summary.

### Dump-label breakdown

Filename labels are independent of actual startup status, not proof of corruption. Both-label images are counted once.

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | BAD_ROM | INCONCLUSIVE | HARDWARE_INCOMPATIBLE | PASS share |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,713 | 5 | 0 | 98 | 20 | 17 | 97.61% |
| Bad dump only | 2,579 | 2,050 | 0 | 0 | 520 | 8 | 1 | 79.49% |
| Overdump only | 2,297 | 2,287 | 0 | 0 | 10 | 0 | 0 | 99.56% |
| Both labels | 54 | 49 | 0 | 0 | 5 | 0 | 0 | 90.74% |
| **All ROMs** | 10,783 | 10,099 | 5 | 0 | 633 | 28 | 18 | 93.66% |

The table above describes the evaluated 10,783-identity baseline. The expanded [compatibility register](COMPATIBILITY.md) also tracks 5,120 subsequent identities, of which 7 currently lack a canonical verdict. See [follow-up observations](INVENTORY_SWEEP_PROGRESS.csv).

A PASS indicates a recognizable title, menu or equivalent startup milestone, not complete gameplay. The historical baseline had 33 unresolved entries (29 active and 4 deferred): 28 inconclusive, 5 graphics failures and 0 load failures. All 633 independently proven defective originals remain in the headline denominator; excluding them gives 10,099 / 10,150 (99.50%). The v1.3.1 resweep covered all 1,158 previously non-passing originals. Previously passing entries are carried forward; the entire collection was not freshly retested for this version.

## Expanded inventory sweep (December 29, 2026)

The December 29, 2026 sweep tested 5,113 of the 5,120 newly cataloged originals on the unchanged v0.4.0 release. It recorded 4,448 startup passes (86.99% of those tested): 3,855 through passive release execution, 561 through independently matched controller routes, 29 through corroborated normal FDS side changes, and three through keyboard routes. Of the 665 remaining tested cases, 371 are inconclusive, 262 were rejected by the loader, and 32 show material graphics failures. Seven oversized UNIF originals could not be transferred for testing and remain UNVERIFIED. No previously recorded verdict was changed. Consult the [verification method](INVENTORY_SWEEP_METHOD.md), [per-image results](INVENTORY_SWEEP_PROGRESS.csv) and [unresolved observations](INVENTORY_FOLLOWUP_RESULTS.csv).

<details>
<summary>Historical compatibility verification</summary>

Mechanized Attack startup verification: verified Mechanized Attack [b5] title and normal Start transition, with minor pixel differences explicitly retained. [Evidence](PROBLEM_SWEEP_STARTUP004.md).

German Popeye reset-path damage: two translated images with malformed reset code and one confirmed truncated program dump. [Evidence](PROBLEM_SWEEP_STARTUP003.md).

Wagyan Land 3 program-ROM deficit: two verified startup-equivalent menus and one proved truncated program dump. [Evidence](PROBLEM_SWEEP_STARTUP002.md).

Exact Mario 2001 truncation: one loader failure reclassified as confirmed source damage. [Evidence](PROBLEM_SWEEP_STARTUP001.md).

Startup recovery and source integrity: 2 new verified startup passes and 6 independently supported damaged originals. [Evidence](PROBLEM_SWEEP_CP185.md).

Historical cartridge verification, record 184: 11 new verified startup passes and 5 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 183: 18 new verified startup passes and 6 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 181: 2 new verified startup passes and 6 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 180: 4 new verified startup passes and 6 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 179: 3 new verified startup passes and 4 independently supported damaged originals, and 1 other scoped verdict change(s). ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 178: 5 new verified startup passes and 19 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 177: 9 new verified startup passes and 1 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 176: 7 new verified startup passes and 8 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 168: 5 new verified startup passes and 5 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 174: 2 new verified startup passes and 6 independently supported damaged originals, and 1 other scoped verdict change(s). ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 173: 4 new verified startup passes and 1 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 172: 8 new verified startup passes and 7 independently supported damaged originals, and 1 other scoped verdict change(s). ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 171: 13 new verified startup passes and 10 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 170: 12 new verified startup passes and 13 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 169: 6 new verified startup passes and 10 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 168: 5 new verified startup passes and 5 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 167: 14 new verified startup passes and 5 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 166: 7 new verified startup passes and 11 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Historical cartridge verification, record 165: 6 new verified startup passes and 2 independently supported damaged originals. ([verification summary](PROBLEM_SWEEP_CP185.md)).

Extended startups and exact board/archival profiles: 26 startup recoveries (15 exact metadata/archival profiles and 11 extended interactive starts), one demonstrated graphics failure; inconclusive 554 → 527. [Evidence](PROBLEM_SWEEP_CP164.md).

Inconclusive startup recovery: 56 startup recoveries (33 exact archival bank views and 23 input-driven startups) and 18 independently supported damaged originals; inconclusive 628 → 554. [Evidence](PROBLEM_SWEEP_CP163.md).

Interrupted graphics pass recovered and verified: recovered one archival CHR layout and classified six independently proven damaged originals; graphics failures 36 → 29. [Evidence](PROBLEM_SWEEP_CP162.md).

Copier metadata, long-intro verification and CHR damage isolation: one FFE copier-board startup recovery, one long-intro false positive resolved, 17 proven defective originals (including one faulty software conversion); two partially improved copier cases remain open. [Evidence](PROBLEM_SWEEP_CP161.md).

Whole-cartridge graphics recovery and verified missing data: all 77 prior graphics failures freshly replayed; six exact-image bank/socket-order recoveries and 16 independently proven damaged originals. [Evidence](PROBLEM_SWEEP_CP160.md).

Cold-start profile verification: one additional gameplay-equivalent PASS via an exact-image zero-RAM profile; residual title-logo corruption is documented. [Exact-image cold-start profile investigation](PROBLEM_SWEEP_CP131.md).

Historical MMC3 conversion verification: eight additional historical MMC3 conversions pass using exact-image mapper-100 profiles, including six trainerless layouts. [Targeted historical MMC3 conversion recovery](PROBLEM_SWEEP_CP134.md).

Loader failure audit: all 187 loader failures hash-verified and replayed; new structured loader diagnostics, 184 size-short, 64 exact passing-prefix matches, no verdict changes. [Structured cartridge load diagnostics and complete failure audit](LOAD_DIAGNOSTICS_CP133.md).

Legacy MMC3 startup verification: two further legacy MMC3 conversions reach startup via exact-image mapper-100 profiles. [MMC1/MMC3 archival conversion development](PROBLEM_SWEEP_CP132.md).

Confirmed truncation review: 64 confirmed truncations removed from the active worklist, with no new startup passes. [Focused graphics investigation and proven truncation triage](PROBLEM_SWEEP_CP135.md).

Targeted UxROM/CNROM conversions: four additional startup passes, including two exact-image TwinBee mirroring corrections, a mapper-240 Super Chinese conversion and interactive Hot Seat Harry. [Evidence](PROBLEM_SWEEP_CP136.md).

Targeted homebrew startup and CNROM investigation: two mislabeled homebrew images verified at actual startup/gameplay; no emulator hardware changes. [Evidence](PROBLEM_SWEEP_CP137.md).

Bandai EEPROM open-drain acknowledgment: corrected Bandai EEPROM resolved-bus ACK handling; three new startup passes. [Evidence](PROBLEM_SWEEP_CP138.md).

Bandai board metadata, long-intro verification and mapper 163: two additional startup passes, one exact-image mapper-159 correction; new explicit mapper-163 FC-001 implementation with synthetic board verification. [Evidence](PROBLEM_SWEEP_CP139.md).

Targeted copier and Namco board investigations: one verified Magic Card 4M mapper-12.1 startup correction. [Evidence](PROBLEM_SWEEP_CP140.md).

Legacy Vs. VRC1 arcade configuration: four verified Vs. VRC1 arcade configuration corrections. [Evidence](PROBLEM_SWEEP_CP141.md).

Resumable targeted triage: resumable startup batch tooling and targeted triage; no verdict changes. [Evidence](PROBLEM_SWEEP_CP142.md).

Legacy Vs. console metadata corrections: three exact-image Vs. console/RGB metadata corrections verified at startup and gameplay. [Evidence](PROBLEM_SWEEP_CP143.md).

Exact duplicated mapper-245 PRG geometry correction: one verified original mapper-245 CHR-RAM geometry correction; archival Dragon Quest II label actually contains exact doubled Dragon Quest V PRG. [Evidence](PROBLEM_SWEEP_CP144.md).

FFE trainer and 2M PRG geometry corrections: two verified FFE conversion corrections: mapper 17.1 trainer address and mapper 6.1 PRG geometry. [Evidence](PROBLEM_SWEEP_CP145.md).

FFE inverted UNROM initial latch configuration: one verified FFE inverted UNROM reset-latch configuration (mapper 6.3); original title and gameplay restored. [Evidence](PROBLEM_SWEEP_CP146.md).

Bank-aligned LOAD_FAIL investigation: one verified MMC3 PRG geometry correction (Super Spike V'Ball) and six proven missing-data images; 39 original loader failures freshly compared. [Evidence](PROBLEM_SWEEP_CP147.md).

Loader discrepancy verification: one proven 512-byte truncation; no new startup passes. [Evidence](PROBLEM_SWEEP_CP151.md).

Mapper 184 archival CHR layout recovery: two mapper-184 graphics failures restored by exact original CHR bank-layout selection. [Evidence](PROBLEM_SWEEP_CP152.md).

Passive startup sweep, batch 1: 30 original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. 614 of the original 644 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP153.md).

Passive startup sweep, batch 2: 100 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. Cumulative 130/644 tested; 514 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP154.md).

Partial full-list passive startup sweep: 12 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. All 514 pending identities were retrieved and hash-matched, but local execution throughput prevented completing the full batch. Cumulative 142/644 tested; 502 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP155.md).

Extended passive startup sweep, first continuation: 121 additional original inconclusive ROMs completed the 30-second passive startup sweep; one new PASS (Flying Warriors (U) [b1], matching known-good reference). Cumulative 263/644 tested; 381 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP156.md).

Extended passive startup sweep, second continuation: 146 additional original inconclusive ROMs completed the 30-second passive startup sweep; nine new PASS (two each of Ultima - Exodus, Batman 3, Batman Returns and Bram Stoker’s Dracula, plus Hissatsu Shigoto Nin; all 17/17 exact reference frames). Cumulative 409/644 tested; 235 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP157.md).

Graphics failure recovery and confirmed original corruption: five graphics recoveries from exact archival CHR bank layouts and three confirmed damaged files. [Evidence](PROBLEM_SWEEP_CP159.md).

Completed extended passive startup sweep: 235 additional original inconclusive ROMs completed the 30-second passive startup sweep; 6 new PASS. Cumulative 644/644 tested; 0 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP158.md).

</details>

Current v0.4.0 retains the verified F003 correction and extended peripheral support. [Remaining startup cases](REMAINING_STARTUP.md) documents 29 active cold-start identities and four deferred accessory/kiosk cases. No full-playthrough or 100% accuracy certification is claimed.

[Complete compatibility register](COMPATIBILITY.md) · [Problem-ROM worklist](PROBLEM_ROMS.md) · [Resweep results](STARTUP_RESWEEP.csv)


## Additional checkpoint evidence and optional profiles

[Proven standalone cartridge defect](PROBLEM_SWEEP_STARTUP021.md)

[Two verified Super Magic Card starts](PROBLEM_SWEEP_STARTUP022.md)

[Verified commercial checkpoint](PROBLEM_SWEEP_STARTUP023.md)

[Exact commercial startup recovery](PROBLEM_SWEEP_STARTUP024.md)

[Archived-image faults distinguished from emulator behavior](PROBLEM_SWEEP_STARTUP025.md)

[Exact TV utility startup](PROBLEM_SWEEP_STARTUP026.md)

[Physical program chip verification](PROBLEM_SWEEP_STARTUP027.md)

[Physical mapper-57 reset and archive layout](PROBLEM_SWEEP_STARTUP028.md)

[Independent archived program/graphics layout](PROBLEM_SWEEP_STARTUP029.md)

[Exact board population and immutable sprite-zero defects](PROBLEM_SWEEP_STARTUP030.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP031.md)

[Serial MMC1 archival profile and exact program defects](PROBLEM_SWEEP_STARTUP032.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP033.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP034.md)

[Verified physical UxROM mapping and exact translated archive fault](PROBLEM_SWEEP_STARTUP035.md)

[Three exact program-dump failures](PROBLEM_SWEEP_STARTUP036.md)

[Exact Magic Card profile and text-mode archive defect](PROBLEM_SWEEP_STARTUP037.md)

[Three exact startup defects](PROBLEM_SWEEP_STARTUP038.md)

[Four exact native program-data defects](PROBLEM_SWEEP_STARTUP039.md)

[Two proven program faults and one startup-only pass](PROBLEM_SWEEP_STARTUP040.md)

[Six direct proofs of displaced cartridge program data](PROBLEM_SWEEP_STARTUP041.md)

[Four proved disk-firmware images lacking their required cartridge hardware](PROBLEM_SWEEP_STARTUP042.md)

[Fire Emblem Gaiden’s exact original opening scene verified by matched controller replay](PROBLEM_SWEEP_STARTUP043.md)

[Qualified PPU closed-latch VRAM writes and three individually proven archive defects](PROBLEM_SWEEP_STARTUP044.md)

[Four proven cartridge archive defects; established engine unchanged](PROBLEM_SWEEP_STARTUP045.md)

[Two exact zero-geometry cartridge archives proven defective](PROBLEM_SWEEP_STARTUP046.md)

[Fire Hawk and Nobunaga II recovered; two other exact defective builds proven](PROBLEM_SWEEP_STARTUP047.md)

[Nine exact archive defects with native reset or reciprocal proof](PROBLEM_SWEEP_STARTUP048.md)

[Three physically attested archive defects; exact commercial replay complete for the earlier cohort](PROBLEM_SWEEP_STARTUP049.md)

[Four exact cartridge defects isolated from the emulator through same-board or physical controls](PROBLEM_SWEEP_STARTUP050.md)

[8 ordinary cartridge or archive defects proved with independent hardware-layout evidence](PROBLEM_SWEEP_STARTUP051.md)

[Four exact archive defects proved against real startup controls](PROBLEM_SWEEP_STARTUP052.md)

[Three cartridge defects proved with native reset/JAM and independent startup references](PROBLEM_SWEEP_STARTUP053.md)

[Five ordinary archive defects proved through independent program and board controls](PROBLEM_SWEEP_STARTUP054.md)

[Archived NESmas and Swedish Rush’n Attack defects isolated against genuine releases](PROBLEM_SWEEP_STARTUP055.md)

[Seven exact archive defects isolated in fixed program windows, missing startup setup and lost graphics data](PROBLEM_SWEEP_STARTUP056.md)

[Two exact defects: malformed Sky Shark archive envelope and erased MMC3 startup vectors](PROBLEM_SWEEP_STARTUP057.md)

[Archived Dezaemon startup failure isolated to lost APU IRQ initialization in two independent cores](PROBLEM_SWEEP_STARTUP058.md)

[Exact Pikachu v0.2 startup defect isolated behind two unrelated fault paths; warm-reset and graphics evidence preserved](PROBLEM_SWEEP_STARTUP059.md)

[Stronger ordinary-hardware comparison for Magic Jewelry, Gryzor and Top Secret; remaining verdicts unchanged](PROBLEM_SWEEP_STARTUP060.md)

[Measured display preconditions for MMC5 demos and Simpsons title; isolated Yoda tail and Nintendo test provenance](PROBLEM_SWEEP_STARTUP061.md)

[Verified Simpsons title graphics/program defect; confirmed Demo Boy II is external kiosk firmware](PROBLEM_SWEEP_STARTUP062.md)

[Physically authenticated Vs. Castlevania archive has a stuck data line](PROBLEM_SWEEP_STARTUP063.md)

[Documented user-deferred Demo Boy II and proved the broken Mahjong compilation archive receipt](PROBLEM_SWEEP_STARTUP064.md)

[Titanic authentic title and playable opening recovered; two omitted-trainer archives proved defective](PROBLEM_SWEEP_STARTUP065.md)

[Proved mismatched North & South archive; isolated the Doraemon power-on dependency](PROBLEM_SWEEP_STARTUP066.md)

[Proved the complete Jovial Race archive has an incompatible declared startup envelope](PROBLEM_SWEEP_STARTUP067.md)

[Recovered the authentic Pyramid startup from a verified complete archival wrapper](PROBLEM_SWEEP_STARTUP068.md)

[Qualified exact cataloged Pac-Mania and Crazy Climber archive startups](PROBLEM_SWEEP_STARTUP069.md)

[Verified the compact Crazy Climber variant by exact repeated-bank reconstruction](PROBLEM_SWEEP_STARTUP070.md)

[Verified the authored one-shot audio-only demo startup](PROBLEM_SWEEP_STARTUP071.md)

[Verified the Mouser alternate’s intentional musical startup](PROBLEM_SWEEP_STARTUP072.md)

[Verified the exact archive’s ordinary Back to the Future title screen](PROBLEM_SWEEP_STARTUP073.md)

[Pinned two exact startup graphics failures and reconciled the compatibility summaries](PROBLEM_SWEEP_STARTUP074.md)

[Qualified two real startup outcomes and identified two reproducible graphics failures](PROBLEM_SWEEP_STARTUP075.md)

[Identified two truncated unrelated games, a missing cartridge bootstrap and two startup graphics failures](PROBLEM_SWEEP_STARTUP076.md)

[Distinguish two original-hardware-incompatible demos without changing strict emulation](PROBLEM_SWEEP_STARTUP077.md)

Hardware-incompatible originals: 18. These are neither strict startup passes nor damaged dumps. They remain in the overall denominator but are not active emulator failures. See the [per-image hardware evidence and workaround status](HARDWARE_INCOMPATIBLE.csv).

### Optional compatibility mode

Preferences → Compatibility Mode is OFF by default. The list immediately below the toggle names each supported image and what changes. Sixteen exact images have optional workarounds: Stars SE inhibits the initial APU frame IRQ; B00daw’s Folly phases 1 and 2 get a line-zero MMC5 IRQ and separate background CHR banks in 8×8 mode; Matrixz Chess v0.0 gets a separate CPU video-write address, initially linear CHR banks and clean sprite RAM on startup/reset. Jumpy Demo uses only a linear video-write port during rendering. The two expanded Top Secret Chinese translations can use logical program bank 17 in the fixed MMC1 mode-3 slot. The Bio Senshi Dan mapper-34 conversion can combine BNROM PRG selection and wide NINA graphics latches. The Subor III educational mapper-15 conversion can use 8 KiB of work RAM and graphics RAM writable in all bank modes. Colour 2001 Streetfighter II and King of Fighters 99 are two King of Fighters 97 conversions that can start with the initial APU frame IRQ inhibited. The two A Chinese Odyssey conversions opt into CPU work RAM and graphics writes in all bank modes. Pocket Monsters Gold (Mars) enables graphics writes only. The on-screen list can be paged with the arrow buttons or N/P on smaller windows. The two Dragon Ball: Shen Long no Nazo conversions get only their supplied helper RAM and two bank latches, with no input changes. All sixteen strict verdicts remain HARDWARE_INCOMPATIBLE. The original ROM bytes never change. Matrixz Chess, Jumpy Demo, both Top Secret translations, the Bio Senshi Dan conversion, the Subor III conversion and both King of Fighters conversions are not profiled in cartridge-passthrough sessions. Zero Pong 3.0 has no workaround. [User guide](USER_GUIDE.md).

[Identify a complete mislabeled Dragon Buster II dump without changing emulation](PROBLEM_SWEEP_STARTUP079.md)

[B00daw’s Folly, phases 1 and 2](PROBLEM_SWEEP_STARTUP080.md)

[The Duel and Matrixz Chess 0.0](PROBLEM_SWEEP_STARTUP081.md)

[Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

[Time Conquest graphics failure and three controlled leads](PROBLEM_SWEEP_STARTUP083.md)

[Darkseed reaches its opening scene](PROBLEM_SWEEP_STARTUP084.md)

[Two verified titles and two damaged archives](PROBLEM_SWEEP_STARTUP085.md)

[Master Fighter II: lossless archival layout](PROBLEM_SWEEP_STARTUP086.md)

[Peach's Nightmare beta: fixed-bank NROM identification](PROBLEM_SWEEP_STARTUP087.md)

[Jumpy Demo: default-off display workaround](PROBLEM_SWEEP_STARTUP088.md)

[Two expanded Top Secret Chinese translations: optional final program bank](PROBLEM_SWEEP_STARTUP089.md)

[Three Bung Game Doctor disks recovered losslessly](PROBLEM_SWEEP_STARTUP090.md)

[Documented mapper-34 mismatch: Bio Senshi Dan archival conversion](PROBLEM_SWEEP_STARTUP091.md)

[Capcom music player on PAL timing](PROBLEM_SWEEP_STARTUP094.md)

[Mixed Booby Kids archive](PROBLEM_SWEEP_STARTUP095.md)

[Subor III: historical educational cartridge conversion](PROBLEM_SWEEP_STARTUP096.md)

[Two MMC3 King of Fighters conversions: cold-start APU IRQ](PROBLEM_SWEEP_STARTUP097.md)

[Composite Nintendo Test Cart archive](PROBLEM_SWEEP_STARTUP098.md)

[Three legacy mapper-15 conversions: cartridge RAM wiring](PROBLEM_SWEEP_STARTUP099.md)

[Chinese story-selection menu on Dendy timing](PROBLEM_SWEEP_STARTUP100.md)

[Two Dragon Ball conversions: verified bank-latch and helper-RAM requirement](PROBLEM_SWEEP_STARTUP101.md)

[verified homebrew graphics failure; startup pass total unchanged](PROBLEM_SWEEP_STARTUP103.md)

[exact L146 archival cartridge type corrected; title verdict unchanged](PROBLEM_SWEEP_STARTUP104.md).
