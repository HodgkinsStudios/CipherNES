# CipherNES v1.2.2 — CP005 compatibility checkpoint

Restored verified CP004 only; parent full-source SHA-256 `e3bdf5f37942beffab503d2a5a7309087fc53ee36dbe09eaf03c93c3fd618cd5`. All four parent checksums matched. Development local only; GitHub untouched.

## Implementation

FFE mapper 6/8 PRG memory now writable when protection is disabled. Protected writes clock the bank latch; unprotected writes use the same bank mapping as reads and do not clock the latch. Mutable PRG is stored after the existing 8 KiB WRAM in the mapper memory vector, initialized from the image on hard reset and preserved on soft reset. Older WRAM-only vectors are migrated with their WRAM contents retained; incompatible vector lengths are rejected. Existing image-sized bank geometry retained; this is not a complete physical copier-board implementation. Expanded FFE synthetic regression covers both aliases, protection and banking, memory separation, hard reset, roundtrip and legacy state migration. Soft reset preservation follows the reset implementation, not a separate dedicated test.

Optional startup-probe `--start-pulses` adds periodic five-frame Start presses and 60-frame samples; default behavior unchanged. Exact SHA-256 input matching and explicit input profiles retained. No ROM modifications.

## Evidence and results

186 distinct primary unresolved images targeted: NROM 25, MMC1 25, MMC3 100, MMC5 13, FFE6 9, FFE17 14. 225 completed executions: 69 initial CP004, 9 candidate FFE6, 108 final CP005, 3 confirmations, 36 repeated-input follow-ups. All 9 FFE6 candidate framebuffer sample sequences matched CP004; no demonstrated commercial fix from writable DRAM yet. One existing truncated MMC5 image load failure reproduced. All 60 promotions are from INCONCLUSIVE to PASS (13 MMC1, 47 MMC3); these are verification gains, not claims of newly repaired emulator defects. Recognizable expected title/menu/equivalent required; damaged conversions, generic or ambiguous screens remain unresolved. See exact hashes, verdicts and evidence in `CP005_STARTUP_RETESTS.csv`, `CP005_UNRESOLVED.csv` (archived privately) and private checkpoint `checkpoint_evidence/cp005*`.

| Primary verdict | CP004 | CP005 |
|---|---:|---:|
| PASS | 5233 | 5293 |
| GRAPHICS_FAIL | 50 | 50 |
| LOAD_FAIL | 18 | 18 |
| INCONCLUSIVE | 552 | 492 |
| Total | 5853 | 5853 |

Primary startup pass rate 90.4323%; 215 additional primary passes since initial baseline. Excluded register unchanged: 3483 PASS / 176 GRAPHICS_FAIL / 258 LOAD_FAIL / 1013 INCONCLUSIVE (4930). Remaining unresolved: 560 primary + 1447 excluded = 2007; 1881 were not retested this pass.

Clean Linux build succeeded. 52/52 internal regression executables passed; exact 6000-frame AccuracyCoin framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, matching 147/147 reference. External diagnostic register unchanged: full diagnostic ROM retest, GUI, gameplay and physical hardware certification not performed. Source and release package contain no ROMs/BIOS.

## Follow-on

Continue unresolved MMC3 (181), NROM (119), MMC1 (40), MMC5 (13), FFE6 (9), FFE17 (14), VS99 (15), and other mappers (169). Prioritize remaining confirmed graphics failures and independent reference comparisons; investigate FFE geometry/trainer/mode behavior and additional mapper groups. Preserve checkpoint rules and exact evidence.
