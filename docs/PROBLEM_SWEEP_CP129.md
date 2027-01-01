<a id="cp129--legacy-jfgxrom-conversion-latch"></a>
# Legacy JF/GxROM conversion latch

Five original Bio Senshi Dan (J) mapper-66 archival variants M0066-000004 through M0066-000008 move from INCONCLUSIVE to PASS. Original bytes, hashes and dump labels are retained. Canonical mapper-140 original M0140-000001 is the reference, not a replacement image.

## Evidence and implementation

All five use a declared 128 KiB PRG and 128 KiB CHR, legacy iNES without trainer. Compared with the canonical PRG, the only differences are 24 store-address high bytes (60 to 80, preceding bytes 8d 00): offsets 0x7e1b, 0x7e33, 0x7e71, 0x7e78, 0x7eca and 0x7edf in each 32 KiB bank. Some writes to $6000 remain unchanged; a conflict-free four-CHR-bit-only experiment still stalled. A read-only bus trace found repeated $6000 writes in the failing conversion. The exact-identity archival profile accepts both $6000-$7fff and $8000-$ffff, four CHR latch bits, two PRG latch bits, no bus conflict. Standard GNROM retains its existing write range and two CHR bits. No new physical hardware certification is claimed. Three variants share full canonical declared CHR; two differ. The distinct trainer-bearing M0066-000003 is not included.

All five untouched originals reproduced 20/20 sampled framebuffer hashes (every 60 frames over 1,200 frames, repeated Start pulses) against the canonical reference, including recognizable title at frames 840/900 and initial gameplay at 1020. Three controls (canonical M0140-000001, Dragon Ball M0066-000021 and Jajamaru M0066-000034) matched their CP128 replays at all 20 samples. Baseline and intermediate experiments are recorded in [hashed replay evidence](CP129_REPLAY_EVIDENCE.csv); final verdicts are in [cohort ledger](PROBLEM_SWEEP_CP129.csv). No raw proprietary captures or ROMs included. This is startup verification, not full gameplay certification.

## Other exploratory work

173 NROM/Namco and 98 mapper 2/3/66 candidates were replayed with repeated Start pulses (600/360 frames respectively). No other promotion supported by those replays. Nineteen GxROM conflict-free-only experiments did not justify a broader profile. Championship Bowling overdumps exhibited corrupted graphics with reduced CHR geometry; no damage reclassification was made. Declared-payload sibling audit found AV Poker b2/b1 equality but did not establish a new startup verdict. Remaining failed and inconclusive entries retain their prior status.

## Verification

All 101 ROM-free regression executables passed with assertions enabled, including a new latch/reset/save-state regression. AccuracyCoin 6,000-frame output matches the exact 147/147 reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. API 24, state 28 unchanged; restart old saves for newly profiled images. No new PAL/FDS or complete gameplay testing. No broad retest of previously passing collection, no physical frontend interaction or LTO acceptance in this pass.

Updated counts: 9,747 PASS, 97 GRAPHICS_FAIL, 187 LOAD_FAIL, 668 INCONCLUSIVE, 84 BAD_ROM, 952 active unresolved; 10,783 original identities. Overall 90.39%, 91.10% excluding confirmed damaged. Exact 91% overall threshold: 9,813 PASS, 66 further verified passes required.
