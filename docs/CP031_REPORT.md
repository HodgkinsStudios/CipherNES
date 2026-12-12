# CP031 — MMC1 worklist and A9711 mapper identification

Restored CP030 only: archive SHA-256 `7ae250c6875642182f13762a2a50c558367ad9ef03fa2bad56982ae9ef8cd4cd`; all 12 manifest entries verified. No GitHub or version changes. Primary compatibility **5,483/5,853 (93.68%)**: 47 graphics failures, 18 load failures, 305 inconclusive, 370 unresolved. MMC1 archive group 1,230/1,258; 28 unresolved. All 4,930 excluded and 10,783 original identities retained.

## Confirmed correction

M0001-002279 Sonic 3D Blast 6 (Unl), SHA-256 `da537b8c67fbdfea59a3a769ebab8552a353299450b245d7e44c291358640fe9`, original 524304 bytes, legacy header `4e45531a102010000000000000000000`, payload CRC32 `318E5502`, image CRC32 `B76FBEC1`. NESdev [mapper 121](https://www.nesdev.org/wiki/INES_Mapper_121) documents this A9711 title and incorrectly assigned mapper 187 entries. Its mapper187 sibling M0187-000002 has identical 256 KiB CHR and all but three bytes of 256 KiB PRG (payload offsets 0x3e02e–0x3e030: A9 00 A0 vs 4C 52 E0). Private header-only trial of original payload with mapper 121 reaches title, start menu and initial stage; mapper187 trial is uniform green. The sibling itself remains green on both board assignments; its altered code is not repaired. Implemented exact header, size, payload CRC32 and full-image CRC32 guard in `LegacyMapperIdentity.h` and `cartridge.cpp`; no runtime game-specific override or ROM modifications. Original on final core matches 30/30 mapper121 trial frames. NES2 and unrelated images are not remapped. Old incorrect-mapper save states may be incompatible. Physical cartridge not inspected; CRC identity is not cryptographic authentication.

## Retest results

All 40 primary unresolved MMC1 entries executed with exact original SHA-256 validation, isolated runtime directories, 1800 NTSC frames and repeated Start pulses; 36 runs, four expected load rejections, 1080 baseline frame samples. Ten further extended/interactive runs (up to 5100 frames) and ten final-build paired probes; nine unaffected final outcomes exactly match prior samples (eight successful runs and one rejection). Eleven verification gains and one demonstrated loader correction. The existing MMC5 Ganbare pirate, MMC1 Garfield and mapper187 Sonic alternate remain unresolved. No CNROM or other MMC5 retest in this checkpoint except the Ganbare experiments. See [startup evidence](CP031_STARTUP_RETESTS.csv), [metadata experiments](CP031_METADATA_EXPERIMENTS.csv), [interaction](CP031_INTERACTION.csv).

| Stable ID | Original name | Verified milestone |
|---|---|---|
| M0001-000054 | Advanced Dungeons & Dragons - Dragons of Flame (J) [T+Eng1.03_DvD_Trans].nes | Title at frame 3000; load game/new game menu at 4200. |
| M0001-000980 | Elysion (J).nes | Start/Continue at frame 3600; name entry at 4200; character input changes name. |
| M0001-001137 | Final Fanzary V2.4 (FF1 Hack).nes | New/continue menu at 3600, class selection at 3900, name entry at 4500. |
| M0001-001736 | Mirai Senshi - Lios (J) [T+Eng1.00_AGTP].nes | English title at 3900, initial gameplay at 4200. |
| M0001-001740 | Mirai Senshi - Lios (J).nes | Japanese title at 3900, initial gameplay at 4200. |
| M0001-002279 | Sonic 3D Blast 6 (Unl).nes | Production exact-image mapper 121 recognition: clean title 180, menu 360, initial gameplay 1200; 30/30 frames match mapper 121 trial. |
| M0001-002359 | Super Momotarou Dentetsu (J).nes | Readable Japanese startup menu 3600 and new-game dialogue 3900. |
| M0001-002376 | Swamp Thing (U) [!].nes | Recognizable gameplay at frame 1200, pause at 1800. |
| M0001-002517 | Toad's Crazy Castle (Bugs Bunny Hack).nes | Game Start/Password at 3300 and Stage 01 gameplay at 3900; modified title logo absent, retained as caveat. |
| M0001-002586 | Ultra Easy Frogger (PD).nes | Minimal Frogger demo responds to directional input, END at 210; 7/9 sampled frames differ from no-input control, 9/9 replay matches on final build. |
| M0001-002627 | Willow (U) [T+Por1.0_TraduRoms].nes | Portuguese menu at 360 and initial gameplay at 1200. |
| M0001-002643 | Womanbusters II - Katie's Revenge (Hack).nes | Recognizable opening dialogue at 1200 and initial gameplay at 1800. |

## Remaining failures and experiments

All three MMC1 graphics failures reproduce: Predator hack, Return of Yoda and Simpsons 4. All four known incomplete payloads rejected. Remaining MMC1 inconclusives 21. Satsui reaches opening dialogue but further interaction/title not established; Scroll Demo output not established. Garfield [h1] declares 10 PRG banks/zero CHR; its complete 160 KiB payload is 193 bytes different from original 8 PRG/4 CHR bank sibling, correct-size trial still green. No metadata change. Ganbare Goemon Gaiden pirate [p1] has 164 PRG and 421 CHR differing bytes against original mapper25 sibling; published physical board listing ([NesCartDB](https://nescartdb.com/profile/view/3823/ganbare-goemon-gaiden-keita-ougon-kiseru)) describes original mapper25, but header-only mapper25 with three mirroring/battery flag variants yields uniform dark gray. Original sibling title/menu passes; pirate not proven same hardware. No unsupported speculative remapping, padding or IRQ hacks. Sonic [p1] has very different PRG/CHR data and remains inconclusive. Mapper archive membership is unchanged, not a count of effective hardware assignments.

## Verification and scope

Fresh O3 non-LTO Ubuntu build; 60/60 freshly compiled ROM-free regressions with assertions enabled, including 4,400 new rejected near-matches and unrelated MMC1 geometry fixture. Exact 6000-frame NTSC AccuracyCoin final SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (established 147/147 reference). AccuracyCoin ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`. No full resweep, hardware, manual GUI, LTO, sound or complete gameplay certification. All prior diagnostic statuses and excluded rows unchanged. No external ROMs, BIOS, trial images or raw frames packaged. [Regression evidence](CP031_REGRESSIONS.csv).
