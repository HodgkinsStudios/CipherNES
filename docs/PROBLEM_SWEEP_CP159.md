<a id="cp159--graphics-failure-recovery-and-confirmed-original-corruption"></a>
# Graphics failure recovery and confirmed original corruption

Restored CP158 source SHA-256 `9fa50b371ce12668f449501c9949d8eb28c4722793712ba8d619fb6f2acfa272` and accompanying documentation archive SHA-256 `6ed17b09e26f13f697b2784cf1894b9f007122453fc4729e5fb1ac2e0b778872`; both matched. The investigation resumed with GRAPHICS_FAIL entries. Acquired private mapper archives covering all 85 outstanding graphics failures; four split mapper-1/4 parts matched their recorded SHA-256 metadata before reassembly. All 85 original identities independently matched registered SHA-256; fresh 600-frame isolated headless runs with the CP142 input sequence completed, yielding 510 sampled frame hashes. 55 additional passing same-title references also completed 600-frame replays (330 frame hashes). No raw ROMs, BIOS, screenshots, or build outputs included.

## Verified recoveries

| Stable ID | Original | Bank size | Stored → logical banks | Reference | Result |
|---|---|---:|---:|---|---|
| M0001-000963 | Dynowarz [b4] | 8 KiB | 14 → 16 | M0001-000960 | Clean title and moving gameplay |
| M0001-001971 | Predator [b3] | 8 KiB | 14 → 16 | M0001-001975 | Readable intro narrative and graphics |
| M0001-002345 | Super Jeopardy! [b2] | 4 KiB | 64 → 32 | M0001-002347 | Correct title and player-name menu |
| M0004-000392 | Deja Vu (SW) [b1] | 8 KiB | 30 → 32 | M0004-000394 | Correct intro and initial room |
| M0010-000003 | Famicom Wars [b1] | 8 KiB | 9 → 16 | M0010-000006 | Correct menu and battlefield |

All five have identical full PRG to their chosen passing sibling plus every distinct reference CHR bank and no unmatched distinct original CHR bank. Reorder, repeat existing identical banks, or omit redundant copies to reproduce the entire reference image byte-for-byte, including corrected CHR count. For Dynowarz the chosen passing [b1] differs from the unlabelled sibling at one byte; retain that original byte rather than substitute anything from the other file. These are exact size/header/full SHA-256 loader profiles selecting existing bank bytes in memory, not general mapper behavior changes, game execution traps or asset reconstruction. Final original-image 1200-frame runs match all 40 reference samples while differing from 33 of 40 baseline samples. Original ROM bytes and identifiers are unchanged. Five references and five unaffected remaining/non-PASS controls matched 70/70 baseline/final samples. Old incorrect-geometry cartridge states are rejected; fresh cartridge roundtrips passed. The immutable CHR check is scoped to normalized archive layouts; it does not claim a new transactional guarantee for all full-machine states.

## Confirmed damage

- M0001-000104 Adventures of Lolo [bc]: complete stored file, including same original incorrect header, is an exact prefix of M0001-000097 (verified header-repaired passing image). Missing 147,456 bytes, 118,736 nonzero.
- M0001-001634 Mechanized Attack [b6]: entire file including header is an exact prefix of M0001-001632 (verified header-repaired passing image). Missing 65,536 bytes, 39,357 nonzero.
- M0004-000352 Crystalis prototype: exact identical header and 256 KiB PRG with passing prototype M0004-000350. Its 128 KiB CHR is precisely the reference CHR OR 0x01 at every byte, with 72,021 actual byte changes. The repeated vertical stripe corruption observed in fresh startup is consistent with the lost data bit, not a PPU error. No attempt made to reconstruct lost bits.

All three references were freshly replayed to a recognizable milestone. Original observed corruption and exact source-data relations support BAD_ROM, not PASS. No filename label alone determines status. No other damage inference was accepted without sufficient independent evidence.

## Results and evidence

5 GRAPHICS_FAIL → PASS; 3 GRAPHICS_FAIL → BAD_ROM; 77 retain GRAPHICS_FAIL. Current 9,805 PASS, 77 GRAPHICS_FAIL, 115 LOAD_FAIL, 628 INCONCLUSIVE, 158 BAD_ROM; 10,783 total. 90.93% overall, 92.28% excluding confirmed damaged; 820 active unresolved. Eight more passes needed for 91%. Original labels, historical ledgers, API 24, state format 28 and release version 0.3.3 retained.

[Verdict changes](PROBLEM_SWEEP_CP159.csv) · [85 original replay results](CP159_GRAPHICS_REPLAY.csv) · [Original frame hashes](CP159_GRAPHICS_FRAME_HASHES.csv) · [Reference frame hashes](CP159_REFERENCE_FRAME_HASHES.csv) · [Exact bank layouts](CP159_LAYOUT_EVIDENCE.csv) · [Recovery comparison](CP159_LAYOUT_REPLAY_HASHES.csv) · [Damage proof](CP159_DAMAGE_EVIDENCE.csv) · [Damage frame comparison](CP159_DAMAGE_REPLAY_HASHES.csv) · [Unchanged controls](CP159_CONTROL_FRAME_HASHES.csv).

## Verification

Fresh native headless core build with GNU C++17 -O2 (77 sources), assertion-enabled ROM-free regressions 103/103, five exact archival layout identity checks with header/PRG/CHR/length mutation rejection, five new-state roundtrips and pre-normalization state rejection. Fresh hash-verified AccuracyCoin 6000-frame result exactly matches verified 147/147 framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. [Regression ledger](CP159_REGRESSION_RESULTS.csv). No full-collection execution, desktop relink/UI checks or full-game/physical hardware validation. Focus next on unverified board conversions and remaining graphics-failure bank/payload comparisons; never treat startup execution alone as a PASS.
