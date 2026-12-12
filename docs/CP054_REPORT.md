# CP054 — Inconclusive paired startup verification

Parent CP053 SHA-256 1294a6ba599b176c5a5fd29be5b6a6a56136de64a4cd93fef1956ec4bd1974e2; 57 internal manifest entries verified. Reused the unchanged CP053 startup probe and non-LTO Linux executable; 38 previously untested queue pairs chosen; original/control full SHA-256 and declared prefix verified before each run; NTSC repeated Start, isolated working directories. 650 matching sampled frame pairs across 47 paired runs. All selected originals and controls checked by exact full-file SHA-256. A separate archive scan indexed 7,553 exact register identities and identified 44 additional exact declared-image pairs (including previously ambiguous CP035 pairs). Structural matches are not verdicts; queue preserved.

## Verified startup milestones

| Original | Frame | Milestone |
|---|---:|---|
| Otaku no Seiza - An Adventure in the Otaku Galaxy (J) [o1].nes | 360 | Japanese name-entry menu |
| Parallel World (J) [o1].nes | 420 | Parallel World puzzle board and HUD |
| Power Punch 2 (U) [o1].nes | 600 | Power Punch II title |
| Quest of Ki, The (J) [o1].nes | 600 | Quest of Ki normal/continue start menu |
| Robocop Vs The Terminator (U) (Prototype) [o1].nes | 1320 | RoboCop vs Terminator title and Start/Password/Options |
| Rockman 4 - Aratanaru Yabou!! (J) [o1].nes | 480 | Rockman 4 stage select |
| Rockman 5 - Blues no Wana! (J) [o1].nes | 600 | Rockman 5 stage select |
| Rockman 6 - Shijou Saidai no Tatakai!! (J) [o1].nes | 600 | Rockman 6 stage select |
| Rockman 6 - Shijou Saidai no Tatakai!! (J) [o1][T+Chi].nes | 600 | Chinese Rockman 6 stage select |
| Rockman 7 (Rockman 6 Pirate) [p1][o1].nes | 600 | Rockman 7 pirate stage select |
| Roger Clemens MVP Baseball (U) [o2].nes | 540 | Roger Clemens MVP Baseball title and PRESS START |
| Rollerblade Racer (U) [o1].nes | 360 | Rollerblade Racer title |
| Satsujin Club (J) [o1].nes | 480 | Satsujin Club scene with action choices |
| Seiryaku Simulation - Inbou no Wakusei - Shancara (J) [o1].nes | 360 | Shancara title and Start/Replay menu |
| Simpsons, The - Bart Vs. the World (U) [o1].nes | 360 | Bart vs the World title |
| Simpsons, The - Bartman Meets Radioactive Man (U) [o1].nes | 960 | Bartman Meets Radioactive Man stage and HUD |
| Smash T.V. (U) [o1].nes | 480 | Smash TV title |
| Sore Ike! Anapanman - Minna de Hiking Game! (J) [o1].nes | 360 | Anpanman title and menu |
| Star Wars - The Empire Strikes Back (U) [o1].nes | 960 | Empire Strikes Back initial Hoth gameplay |
| Startropics (U) [o2].nes | 420 | Startropics name registration menu |
| Startropics (U) [o3].nes | 420 | Startropics name registration menu |
| Summer Carnival '92 - Recca (J) [o1].nes | 600 | Recca title and game mode menu |
| Taiyou no Yuusha Firebird (J) [o1].nes | 360 | Firebird player selection |
| Taiyou no Yuusha Firebird (J) [o1][T+Eng1.01_Dragoon-X].nes | 360 | Translated Firebird player selection |
| Teenage Mutant Ninja Turtles III - The Manhattan Project (U) [o2].nes | 480 | TMNT III title and player selection |
| Terminator, The (U) [o1].nes | 1140 | Terminator initial gameplay with HUD |
| Tiny Toon Adventures Cartoon Workshop (U) [o1].nes | 540 | Tiny Toon Cartoon Workshop title |
| Toxic Crusaders (U) [o1].nes | 540 | Toxic Crusaders title and Start/Continue |
| WWF King of the Ring (U) [o1].nes | 480 | WWF game options |
| Wayne's World (U) [o1].nes | 1320 | Waynes World initial gameplay |
| Whomp'Em (U) [o1].nes | 600 | Whomp Em initial stage |
| Wizardry - The Knight of Diamonds (U) [o1].nes | 600 | Wizardry title and Start game |
| Wolverine (U) [o1].nes | 780 | Wolverine initial gameplay with HUD |
| Young Indiana Jones Chronicles, The (U) [o1].nes | 540 | Young Indiana Jones title and game start |
| Zen Intergalactic Ninja (U) [o1].nes | 480 | Zen Intergalactic Ninja title and menu |
| Zombie Nation (U) [o1].nes | 780 | Zombie Nation round-selection menu |

36 INCONCLUSIVE to PASS; no other status or identity field changes. 7 remaining queue entries, including 7 tested ambiguous. Earlier seven CP035 ambiguous pairs untouched. No new production changes or BAD_ROM classifications. CP053 AccuracyCoin exact reference and 60/60 regression results inherited (no production or test changes); not rerun in this pass. No full gameplay, physical hardware, GUI or LTO verification.

Reproduce with `CIPHERNES_LTO=0 bash build_ubuntu.sh`; link `tests/startup_probe.cpp` with `build/ubuntu/obj/core/*.o` and `-I CipherNES_Core -pthread -ldl`; run original and control separately with `startup_probe ROM FRAMES PREFIX --start-pulses`. [Evidence](CP054_PAIRED_STARTUP.csv), [remaining queue](CP054_REMAINING_PAIR_QUEUE.csv), and CP054_PROBE_RESULTS_ALL.jsonl. Raw frames and ROMs not packaged.

Current register: 9,236 PASS (85.65%), 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 1,150 INCONCLUSIVE; 1,478 active unresolved, 1,547 non-PASS; 10,783 total.
