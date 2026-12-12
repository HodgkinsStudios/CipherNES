# CP051 — Inconclusive exact-image paired startup verification

Parent CP050: local outer size 8,629,873 and SHA-256 `8d2cc474ce5b4daf1f9dcbe8d4f898147f85ede13c88ec7edf8a6d079b861dab` match Drive; all 38 manifest entries verified. User changed priority to INCONCLUSIVE. Version 1.2.3, no GitHub edits.

Reassembled original mapper 4 archive and checked all 2,601 extracted file hashes against parent register. All 98 queued exact-image matches from CP035 were located. Selected 20 recognizable titles; for each, the declared image prefix is byte-identical between the actual original and passing control, and both exact full hashes match the register. No ROM alteration. Ran both in separate runtime working directories using freshly compiled `tests/startup_probe.cpp`, NTSC, 600 frames and repeated Start pulses; nine pairs extended to 1,800 frames. Every sampled framebuffer matched (200 initial and 270 extended paired samples, 470 total). Visual inspection established the following title/menu/initial gameplay milestones; not a full gameplay guarantee.

| Original | Frame | Milestone |
|---|---:|---|
| Contra Force (U) [p1][o2].nes | 420 | Recognizable Contra Force player selection; title at 180 |
| Cosmic Epsilon (J) [o1].nes | 1800 | Cosmic Epsilon active shooter gameplay and score HUD; pause at 900 |
| Crystalis (U) [o1].nes | 420 | Crystalis title and START/CONTINUE |
| Cyberball (U) [o1].nes | 600 | Cyberball title and player/level selection menu |
| Dirty Harry (U) [o2].nes | 600 | Recognizable Dirty Harry title screen |
| Double Dragon III - The Rosetta Stone (J) [o1].nes | 1080 | Double Dragon III mode selection; complete title at 720 |
| Days of Thunder (U) [o1].nes | 1560 | Days of Thunder title and PRESS START TO PLAY |
| Gun Nac (U) [o1].nes | 600 | Gun Nac recognizable title and high score |
| Jurassic Park (U) [o1].nes | 600 | Jurassic Park recognizable title screen |
| Mega Man 4 (U) [o1].nes | 600 | Mega Man IV title and start/password menu |
| Mega Man 5 (U) [b6].nes | 600 | Mega Man V title and start/password menu |
| Mega Man 6 (U) [o1].nes | 600 | Mega Man VI title and start/password menu |
| Mighty Final Fight (J) [o1].nes | 1500 | Mighty Final Fight round 1 gameplay HUD; character select at 1080 |
| Monster In My Pocket (U) [o1].nes | 1080 | Monster In My Pocket title and 1/2 player menu |
| North & South (U) [o1].nes | 1200 | North & South player/level selection; game map at 1800 |
| Star Wars (U) [o1].nes | 1800 | Star Wars initial gameplay and health HUD |
| Teenage Mutant Ninja Turtles - Tournament Fighters (U) [o1].nes | 420 | Tournament Fighters title and mode selection |
| Terminator 2 - Judgment Day (U) [o1].nes | 1800 | Terminator 2 gameplay screen with health HUD |
| Totally Rad (U) [o1].nes | 420 | Totally Rad recognizable title screen |
| Vice - Project Doom (U) [o1].nes | 1800 | Vice Project Doom stage 1-1 gameplay road and score/time HUD |

All 20 INCONCLUSIVE → PASS; 19 overdump-labeled and one bad-dump-labeled original. No other status changes or non-status metadata changes. The original CP035 queue remains historical; 78 untested queued pairs are in the new remaining list. The seven CP035 tested-but-ambiguous cases and all other inconclusive entries remain unresolved. No BAD_ROM additions, loader repairs or production emulator changes.

Fresh non-LTO build identical to CP050 binary SHA-256 `a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8`. All 60 assertion-enabled ROM-free regression tests compiled and passed. Exact 6,000-frame AccuracyCoin final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. Separate diagnostic registers unchanged. No LTO, GUI, physical hardware, full library or full-game retest.

Reproduction: `CIPHERNES_LTO=0 bash build_ubuntu.sh`; link `tests/startup_probe.cpp` with `build/ubuntu/obj/core/*.o` and `-I CipherNES_Core -pthread -ldl`. Run `startup_probe ORIGINAL 600 PREFIX --start-pulses` and the identical command for the control in separate writable directories. For evidence rows with frames=1800, repeat both from startup for 1800 frames. Verify input ROM SHA-256, declared-prefix SHA-256 and all raw framebuffer hashes against the evidence; visually inspect the documented milestone. Raw frames/ROMs/BIOS excluded from checkpoint. See [paired evidence](CP051_PAIRED_STARTUP.csv), [remaining queue](CP051_REMAINING_PAIR_QUEUE.csv), [regressions](CP051_REGRESSIONS.csv), and CP051_PROBE_RESULTS.jsonl. Continue inconclusive verification in small batches from verified CP051.

Current register: 9,165 PASS (84.99%), 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 1,221 INCONCLUSIVE; 1,549 active unresolved, 1,618 non-PASS; 10,783 total.
