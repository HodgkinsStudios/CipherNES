# CP041 — Paired graphics interaction and full outstanding loader retest

Parent CP040 SHA-256 `521cd0f9863ffd0398a2fec87f80d1cd3b11077e5576f55d2569d28ad882c1c9` matches the previously verified Drive receipt; all ten parent manifest entries verified. Fresh source restoration. No GitHub or version change. Focus confirmed failures; preserve the 1,241 inconclusive verdicts and CP035 queues.

## Results

9,139/10,783 PASS (84.75%), 133 GRAPHICS_FAIL, 270 LOAD_FAIL, 1,241 INCONCLUSIVE; 1,644 unresolved (403 confirmed failures). Seven bad-dump-labeled graphics failures promoted through demonstrated startup/interactive milestones, not repairs to the core or files. All other historical verdicts preserved, including the unflagged 5,490/5,853 reference (93.80%).

| Exact original | Interactive evidence | Matched control samples |
|---|---|---:|
| M0001-000176 All-Pro Basketball [b5] | New game and team selection; damaged title text remains | 5/7 |
| M0001-000177 All-Pro Basketball [b6] | New game and team selection; damaged title text remains | 5/7 |
| M0001-000429 Boy and His Blob [b2] | Initial interactive street gameplay, jellybean count/selection; title background differs | 6/7 |
| M0001-001260 Haja no Fuuin [b1] | Title/menu and field/battle screens; patterned background also present in control | 7/7 |
| M0001-001562 Lipple Island [b1] | Initial dialogue and selectable action icons; initial vertical stripes also present in control | 7/7 |
| M0001-002159 Sesame Street Countdown [b1] | Hop/run selection and initial street gameplay | 7/7 |
| M0002-000448 Hello Kitty World [b1] | Title, instructions and initial balloon gameplay; early logo differs | 5/7 |

The seven PASS decisions apply to startup only. Some residual visual defects remain. The historical passing controls are not assumed flawless or fully playable; exact matches alone are insufficient to promote a visibly corrupted candidate. Eighteen other graphics entries retain their verdict, including Transformers and Salamander despite partial matched samples. NEStress displays a recognizable test menu but has corrupted top graphics and reports errors; retained GRAPHICS_FAIL, not a new diagnostic PASS. Three temporary Chess v0.0 beta header variants (NROM H/V, mapper 16 V) remained corrupt and are rejected; original program visibly writes mapper registers, so no unsupported board remapping is installed.

## Verification

Restored archive files and matched 10,245 register hashes; all selected originals independently checked before running. 25 exact graphics-failure originals plus 20 passing controls executed for 1,800 NTSC frames with repeated Start pulses, 30 sampled frame hashes per run (1,350 samples). Nineteen additional exact-hash input runs (10 originals and nine controls), seven captures each, using the recorded [input sequence](CP041_INPUT_SEQUENCE.txt); 42/49 interactive samples match across the seven promoted pairs. Evidence: [paired retests](CP041_STARTUP_RETESTS.csv), [startup probe hashes](CP041_STARTUP_PROBES.jsonl), [interaction hashes](CP041_INTERACTION_PROBES.jsonl), [rejected Chess trials](CP041_REJECTED_CHESS_TRIALS.jsonl). Original files not altered; temporary header trials outside checkpoint.

All 270 outstanding load failures exact-hash retested (fresh isolated HOME, one-frame probe): 266 declared-short payload rejections, one missing FDS BIOS prerequisite, one unsupported mapper 98, one invalid iNES header, one silent load rejection (Crawlin, prior CP040 1 MiB PRG geometry investigation). No loader passes added. [Load triage](CP041_LOAD_FAILURE_TRIAGE.csv) retains historical evidence and appends current actual diagnostics; two historical repaired rows are retained but not retested. Missing BIOS is an environment prerequisite rather than proof of damage; declared-short alone is not proof of corruption. No padding, reconstruction, or guessed BIOS.

Fresh Linux build without LTO, all 60 assertion-enabled ROM-free regression tests compiled and run in separate clean directories. AccuracyCoin exact ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; 6,000 NTSC frames, Start held 301–305; exact reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (historical 147/147). No production code changes. No new hardware or timing fixes, complete gameplay, independent hardware, GUI, save-state migration, PAL, or full collection resweep. No ROMs, BIOS, raw frames or PCM packaged.

README, unified compatibility register, problem list, dump-label index, current mapper and priority counts, CSVs, accuracy, changelog, documentation index and verification history synchronized. Validator now cross-checks current per-ROM evidence against the full register and all 270 loader rejects. Historical reports are preserved.
