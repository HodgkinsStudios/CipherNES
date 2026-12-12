# CP045 — confirmed broken ROM integrity classification

Parent CP044, exact archive SHA-256 `cf33b12c96932f6b06aeeca701478d186343efcea88f51ca7a6a1c9f5aa0282c`, 8,206,029 bytes; all 14 internal manifest entries verified. v1.2.3 unchanged; no GitHub actions or production source edits.

## Evidence and outcome

Extracted all mapper archives containing the 270 former LOAD_FAIL originals, including reassembled MMC1/MMC3 archives. Read-only SHA-256 comparison identified 10,210 exact collection identities and 6,553 complete passing iNES controls. All 270 rejected identities were examined. The strict audit requires a complete same-title/revision passing control (only bad-dump tag removed for matching), identical first ten header bytes, byte-identical available stored payload prefix, no trainer, a missing tail greater than 1 KiB with at least 16 distinct byte values, non-1-KiB-aligned payload end, exact historical short-length agreement, and no complete passing payload match using either possible trainer offset in the audited pool. The missing PRG/CHR lengths, control hashes and missing-tail SHA-256 are recorded. The original files are never modified. Each of the 29 qualifying originals independently reproduced the actual truncation rejection (exit 3) on a newly linked headless probe using the verified unchanged CP044 build objects. 51 additional same-header/same-family prefix cases did not meet this strict standard, including trainer-related discrepancies; no verdict change for those. No complete payload equivalence was found among the audited complete passing controls. This is strong file-level evidence, not hardware testing or a claim that every other rejected file is recoverable.

- 29 `LOAD_FAIL` → `BAD_ROM` (3,236,867 missing PRG/CHR bytes combined); 241 remain `LOAD_FAIL`, including FDS BIOS and unsupported mapper/geometry cases.
- No PASS promotions; 9,144 PASS (84.80%), 128 GRAPHICS_FAIL, 241 LOAD_FAIL, 29 BAD_ROM, 1,241 INCONCLUSIVE. Total 10,783, non-PASS 1,639, active unresolved 1,610, confirmed graphics/load investigation 369. Unflagged-only 5,490/5,853 (93.80%). All 29 are catalog bad-dump labeled, but labels were not used as the basis for the verdict.
- All identity and non-status metadata preserved. Historical CSV and reports retain their original verdicts. Current documentation and validation distinguish historical LOAD_FAIL from current BAD_ROM.
- No new core implementation, no full regression rebuild this pass; inherited verified CP044 60/60 and 147/147. Fresh 6,000-frame AccuracyCoin attempt reached frame 5,400 but hit the execution time limit; no new final framebuffer claim. Core/frontend source is byte-identical to CP044. Existing verified Linux binary reused, not rebuilt.

## Reproduction

Use verified original mapper archives and `python scripts/cp045_bad_rom_audit.py ROM_ROOT OUTPUT.csv` to reproduce the structural audit. The [audit CSV](CP045_BAD_ROM_AUDIT.csv) and [fresh rejection results](CP045_LOADER_REJECTIONS.csv) are included. The complete current [compatibility register](COMPATIBILITY.md) and [problem list](PROBLEM_ROMS.md) preserve all identities. No ROM bytes, BIOS, or raw framebuffer evidence are distributed.

## Next pass

Continue with the 241 remaining LOAD_FAIL originals, prioritizing ambiguous trainer geometry, header errors and unsupported hardware. Investigate valid payloads with metadata mistakes before considering further BAD_ROM classification. Preserve 128 GRAPHICS_FAIL and 1,241 INCONCLUSIVE without reclassification absent new evidence. Never pad, substitute or fabricate data. Revisit a BAD_ROM identity only if credible new evidence overturns the finding.
