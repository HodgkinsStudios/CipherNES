# CP019 — focused remaining MMC3 startup investigation

Restored only CP018 outer SHA-256 `634c6c64b6422b7dbe0a2a3a8fbc9c3fd03be785149b191cf480a84006a39b77`, all eight internal checksums and ZIP integrity verified. Clean non-LTO Linux build passed. Reassembled mapper4 archive SHA-256 `66e9d61904a408eb68c13402e4972c715d8c6d8d2bb6aad92c68654da7f179ff`; all 53 primary unresolved ROM hashes matched. Six selected long-intro ROMs ran 12,000 frames each, zero exit on every run, 100 raw framebuffer samples per run (one every 120 frames). Used existing input_sequence_probe.cpp on CP018 core, NTSC. The exact input profile and all 600 sample hashes are in CP019_STARTUP_RETESTS.csv. Six visually confirmed promotions; no full resweep.

## Promoted ROMs
- M0004-000710: Golgo 13 - The Riddle of Icarus (J).nes, frame 5040: Clean Golgo 13: The Riddle of Icarus title with PUSH START.
- M0004-000913: Kabuki - Quantum Fighter (U) [T+Rus].nes, frame 12000: Clean Russian Kabuki translated title and copyright.
- M0004-001112: Mafat Conspiracy - Golgo 13 (U).nes, frame 8760: Clean Mafat Conspiracy: Golgo 13 title with PUSH START.
- M0004-001342: My Life My Love - Boku no Yume - Watashi no Negai (J).nes, frame 12000: Recognizable Japanese name-entry menu.
- M0004-001667: Robocop Vs The Terminator (U) (Prototype) [a2].nes, frame 1320: Clean RoboCop versus The Terminator title with Start/Password/Options.
- M0004-001669: Robocop Vs The Terminator (U) (Prototype).nes, frame 1320: Clean RoboCop versus The Terminator title with Start/Password/Options.

## Freedom Force investigation
The original legacy header (`4e45531a080840010000000000000000`) declares iNES mapper 4 and VS console. Exact ROM SHA-256 matches M0004-000627. All three 64 KiB payload sections match MAME vsfdf chip CRC32/SHA1: PRG2 `3bce8f0f` / `5a9b91bae4b28c1df54fb290efdec4805f4f217e`; PRG1 `c74499ce` / `14f50d4d11c363e761a6472a6e57a5e6dab9ce`; CHR `a2f88df0` / `10ef432d3132b01a1fcb38d8f521edd2a029ac5e`. MAME identifies Namco 108 with RP2C04-0001 and motherboard RAM mirrored every 2 KiB, not ordinary MMC3. Reference: https://raw.githubusercontent.com/mamedev/mame/master/src/mame/nintendo/vsnes.cpp ; https://www.nesdev.org/wiki/Vs._System ; https://www.nesdev.org/wiki/INES_Mapper_206 .

Experimental candidate scoped legacy recognition to exact whole-image CRC32 `e2683668`, VS flag, size and geometry, plus explicit compatible NES 2.0 mapper206 metadata. Used Namco108 registers decoded only at $8000-$9FFF, no IRQ/inversion, mirrored 2 KiB RAM and RGB palette. Initial PRG/CHR mapping followed MAME. Baseline snapshots at 120/600 and candidate at 120/600/1200, no input; candidate completed successfully but graphics remained corrupt. Candidate register trace for first 180 frames shows repeated even 2 KiB CHR bank writes $24/$26, 1 KiB banks $30–$33 and PRG banks $06/$07, $00/$01, $0A/$0B. No evidence to justify ignoring CHR alignment or globally altering MMC3. Candidate was completely reverted; no core or frontend modifications retained. Arcade Zapper, coin/service, cabinet inputs, and precise reset/board behavior remain uncertified. No new PASS or FAIL for this ROM. Existing Namco conversion problems remain unresolved; no speculative override.

Core/frontend byte comparison against restored CP018: 194 files, no differences. The 57/57 ROM-free regressions and 147/147 AccuracyCoin reference are inherited, not rerun, since the shipped core is unchanged. No GitHub changes, version 1.2.2, no ROMs/raw frame data included.

Primary 5454 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 331 INCONCLUSIVE = 5853 (93.18%); 399 unresolved. Mapper4 archive: 1359 PASS / 15 GRAPHICS_FAIL / 3 LOAD_FAIL / 29 INCONCLUSIVE = 1406 (96.66%); 47 unresolved. Excluded 1447 unresolved unchanged. Six verification gains, no demonstrated hardware-caused fix.
