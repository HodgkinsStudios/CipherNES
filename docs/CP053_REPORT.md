# CP053 — Inconclusive paired startup verification

Parent CP052 SHA-256 6c7c30434b1615ffbef904eb2c78ba7c8cc505a419e8f81ef04b94932b877e70; 51 internal manifest entries verified. Fresh non-LTO Linux build SHA-256 a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8 matches CP052. Twenty previously untested queue pairs chosen; original/control full SHA-256 and declared prefix verified before each run; NTSC repeated Start, isolated working directories. 530 matching sampled frame pairs across 31 paired runs. Mapper archive extracted 2,601 members; flattening filenames produced 2,597 distinct files, so this pass does not claim a full archive identity verification. Every tested original/control hash matched.

## Verified startup milestones

| Original | Frame | Milestone |
|---|---:|---|
| Krion Conquest, The (U) [o1].nes | 600 | The Krion Conquest title and START |
| Krusty's Fun House (U) [o1].nes | 1500 | Krusty's Fun House initial gameplay and pause HUD |
| Legends of the Diamond (U) [o1].nes | 1500 | Legends of the Diamond player selection and Continue menu |
| Low G Man (U) [o1].nes | 600 | Low G Man initial gameplay and HUD |
| M.C. Kids (U) [o1].nes | 540 | M.C. Kids title and 1UP/2UP selection |
| Magical Doropie (J) [o1].nes | 420 | Magical Doropie title and START |
| Mario is Missing! (U) [o1].nes | 1140 | Mario is Missing recognizable animated game title screen; gameplay not established |
| Mario's Time Machine! (U) [o1].nes | 960 | Mario's Time Machine title and Start/Game Mode selection |
| Masuzoe Youichi - Icchou Made Famicom (J) [o1].nes | 540 | Masuzoe Youichi title and NEW/CONTINUE selection |
| Mega Man 5 (U) [o1].nes | 600 | Mega Man V title and PRESS START/PASSWORD |
| Might and Magic (J) [o1].nes | 540 | Might and Magic Japanese title and Continue/New game menu |
| Might and Magic (U) [o1].nes | 600 | Might and Magic US title and Continue/New Game menu |
| Mighty Final Fight (J) [o1][T+Chi].nes | 1320 | Chinese Mighty Final Fight initial combat stage and HUD |
| Mighty Final Fight (U) [o1].nes | 1320 | Mighty Final Fight SELECT PLAYER menu; initial gameplay later |
| Nekketsu Kakutou Densetsu (J) [p1][o1].nes | 600 | Nekketsu Kakutou Densetsu mode and player count selection |
| Nightshade (U) [o1].nes | 1500 | Nightshade initial gameplay and inventory/status HUD |
| North & South (U) [o2].nes | 1320 | North & South player configuration menu; strategy map later |

17 INCONCLUSIVE to PASS; no other status or identity field changes. 43 remaining queue entries, including 5 tested ambiguous. Earlier seven CP035 ambiguous pairs untouched. No new production changes or BAD_ROM classifications. Fresh 6,000-frame AccuracyCoin exact reference match; 60/60 freshly compiled assertion-enabled regression tests passed. No full gameplay, physical hardware, GUI or LTO verification.

Reproduce with `CIPHERNES_LTO=0 bash build_ubuntu.sh`; link `tests/startup_probe.cpp` with `build/ubuntu/obj/core/*.o` and `-I CipherNES_Core -pthread -ldl`; run original and control separately with `startup_probe ROM FRAMES PREFIX --start-pulses`. [Evidence](CP053_PAIRED_STARTUP.csv), [remaining queue](CP053_REMAINING_PAIR_QUEUE.csv), and CP053_PROBE_RESULTS_ALL.jsonl. Raw frames and ROMs not packaged.

Current register: 9,200 PASS (85.32%), 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 1,186 INCONCLUSIVE; 1,514 active unresolved, 1,583 non-PASS; 10,783 total.
