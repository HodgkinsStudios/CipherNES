# CP052 — Inconclusive paired startup verification

Parent CP051 SHA-256 651e13bbd366222fb95ca2bb990bb2fdd110d457cdf14887362774b4cbfd9121; all 44 manifest entries and nested ZIPs verified. Fresh non-LTO Linux build SHA-256 a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8 matches CP051. Mapper 4 archive reassembled and 2,601 original hashes matched the register. Selected first 20 queue entries; exact original and control full hashes and declared prefix verified before running both in isolated directories. NTSC, repeated Start, 600 frames initially and extended probes as recorded. 410 matching framebuffer samples across 27 paired runs.

## Verified startup milestones

| Original | Frame | Milestone |
|---|---:|---|
| Crystalis (U) [o2].nes | 420 | Crystalis title and START/CONTINUE |
| Dark Lord (J) [o1].nes | 600 | Dark Lord character-name entry menu |
| Double Dragon III - The Sacred Stones (U) [o1].nes | 1200 | Double Dragon III game mode selection, title at frame 1080 |
| Double Dragon III - The Sacred Stones (U) [o2].nes | 1200 | Double Dragon III game mode selection, title at frame 1080 |
| Double Moon Densetsu (J) [o1].nes | 600 | Double Moon Densetsu title and PRESS START BUTTON |
| Downtown - Nekketsu Koushin Kyoku - Soreyuke Daiundoukai (J) [o1].nes | 420 | Downtown sports game player selection and configuration menu |
| Downtown - Nekketsu Monogatari (J) [o1].nes | 180 | Downtown Nekketsu Monogatari 1P/2P play menu |
| Downtown Special - Kunio-kun no Jidaigeki Dayo Zenin Shuugou! (J) [o1].nes | 600 | Downtown Special player mode selection |
| Earthbound (U) (Prototype) [o1].nes | 420 | Earthbound recognizable title and copyright |
| Earthbound Zero (Demiforce v1.01 Hack-2) (U) [o1].nes | 420 | Earthbound Zero recognizable title and copyright |
| F-117A Stealth Fighter (U) [o1].nes | 1800 | F-117A initial runway scene, mission menu at 1440 |
| F-15 Strike Eagle (U) [o1].nes | 1200 | F-15 Strike Eagle player name entry menu |
| Hissatsu Shigoto Nin (J) [o1].nes | 1440 | Hissatsu Shigoto Nin title and selection menu |
| Hunt for Red October, The (U) [o1].nes | 600 | Hunt for Red October submarine view and instrument HUD |
| Infiltrator (U) [o3].nes | 600 | Infiltrator starting level selection |
| Jumpin' Kid - Jack to Mame no Ki Monogatari (J) [o1].nes | 600 | Jumpin Kid initial platform gameplay; title at 300 |
| Juuryoku Soukou Metal Storm (J) [o1].nes | 300 | Metal Storm title and START/PASSWORD |
| Kiwi Kraze (U) [o1].nes | 600 | Kiwi Kraze title and score display |

18 INCONCLUSIVE to PASS; no other status or identity field changes. 60 remaining CP051 pairs including 2 tested ambiguous; earlier seven CP035 ambiguous pairs untouched. No new code changes, no new BAD_ROM. Fresh AccuracyCoin 6000-frame exact reference match; 60/60 fresh assertion-enabled regressions compiled and passed; see [regression evidence](CP052_REGRESSIONS.csv). Not full gameplay, physical hardware, GUI or LTO verification.

Reproduce with `CIPHERNES_LTO=0 bash build_ubuntu.sh`; link `tests/startup_probe.cpp` with `build/ubuntu/obj/core/*.o` and `-I CipherNES_Core -pthread -ldl`; run original and control separately with `startup_probe ROM FRAMES PREFIX --start-pulses`. [Evidence](CP052_PAIRED_STARTUP.csv), [remaining queue](CP052_REMAINING_PAIR_QUEUE.csv), and CP052_PROBE_RESULTS_ALL.jsonl. Raw frames and ROMs not packaged.

Current register: 9,183 PASS (85.16%), 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 1,203 INCONCLUSIVE; 1,531 active unresolved, 1,600 non-PASS; 10,783 total.
