# CP060 — paired and extended inconclusive investigation (local v1.2.3)

Strictly restored verified CP059. No GitHub writes, no production core/frontend changes, no version/API/state changes. 15 verification-only gains: 9,501 → 9,516/10,783 (88.25%); 128 graphics failures, 200 load failures, 69 BAD_ROM, 870 inconclusive. Unflagged 5,512/5,853 (94.17%).

36 exact original targets (17 mapper 0, 19 mapper 2), 7 passing controls, 77,400 emulated frames, 1,290 sampled native framebuffer hashes, all 43 exit 0; 64,800 target frames, 1,080 target hashes. Same CP059 input profile and exact probe SHA b735efb9036f1070a15641fb71ffe678dde3afc241c3466ede8e25016486e484; default NTSC, isolated HOME/XDG. Mapper 2 archive hash 984fd5692a1914fec77117121b96d7d0be4eaab3f53da3ab7554b767c5c22570. No individual CP057 sample matched a previously accepted CP057 milestone. Across 3,666 registered originals in mapper 0/2/3 archives, eight declared iNES payload matches to passing originals found (three identical headers); six full 30/30 sampled matches, Gyrodine 0/30 and Side Pocket 1/30. Those two remain inconclusive; inspect mirroring/legacy metadata and reference behavior before changing verdict. No runtime fixes justified yet.

## New startup passes

- M0000-000806 King Koopa (Mario Bros Hack).nes: frame 1440, Donkey Kong-style hack menu and first level; 30/30 passing control samples match; unusual hack text retained.
- M0000-001731 Tetris (J) [o2].nes: frame 1800, Tetris selectable stage/round and music menu.
- M0002-000284 Dragon Quest III (J) [hM02][o1].nes: frame 1800, Adventure log selection followed by responsive Japanese name entry; 30/30 passing control samples match.
- M0002-000285 Dragon Quest III (J) [hM02][o2].nes: frame 1800, Adventure log selection followed by responsive Japanese name entry; 30/30 passing control samples match.
- M0002-000372 Flight of the Intruder (U) [b1].nes: frame 600, Recognizable Flight of the Intruder title; later flight deck.
- M0002-000373 Flight of the Intruder (U) [o1].nes: frame 600, Recognizable Flight of the Intruder title; later flight deck; 30/30 passing control samples match.
- M0002-000470 Hiryuu no Ken - Ougi no Shou (J) [a1].nes: frame 600, Japanese difficulty/password selection and high score, followed by narrative progression.
- M0002-000472 Hiryuu no Ken - Ougi no Shou (J).nes: frame 600, Japanese difficulty/password selection and high score, followed by narrative progression; 30/30 passing control samples match.
- M0002-000562 Klash Ball (U) [b1].nes: frame 1440, Klash Ball selectable game menu.
- M0002-000563 Klash Ball (U) [b2].nes: frame 1440, Klash Ball selectable game menu.
- M0002-000941 Super Momotarou Dentetsu (J) [p1][hM02].nes: frame 1800, Illustrated introductory dialogue and player-count selection menu.
- M0002-000960 Taiyou no Shinden - Asteka 2 (J) [hM02].nes: frame 960, New Game/Continue/Password selection followed by responsive Japanese name entry.
- M0002-000961 Taiyou no Shinden - Asteka 2 (J) [hM02][b1].nes: frame 960, New Game/Continue/Password selection followed by responsive Japanese name entry.
- M0002-000999 Top Gun (J) [b1].nes: frame 960, Recognizable Top Gun title and later cockpit takeoff.
- M0002-001037 VS Castlevania (VS) [o1].nes: frame 1440, VS Castlevania ROM OK and recognizable title/credit display; 30/30 passing control samples match; palette fidelity and coin interaction not established.

FDS conversions show disk errors; do not confuse with confirmed broken originals. Pro Action Replay repeated digits and unusual demos need documented intended behavior. PCM demo needs audio assessment. No region override, VS coin/service interaction, physical GUI acceptance, independent reference emulator, or save-state migration verification this batch. VS Castlevania title verified with matching passing control; palette accuracy remains unverified. No new failure or BAD_ROM verdict.

AccuracyCoin 147/147 and ROM-free 60/60 inherited from CP059 fresh exact reference run; core/frontend and packaged non-LTO binary byte-identical (SHA a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8). Evidence: [startup](CP060_STARTUP.csv), [queue](CP060_INVESTIGATION_QUEUE.csv), [pairs](CP060_PAIR_RESULTS.jsonl), extended and control JSONL.
