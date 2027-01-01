<a id="cp153--30-second-passive-inconclusive-sweep-batch-1"></a>
# 30-second passive inconclusive sweep, batch 1

Parent CP152 source SHA-256 `94b78a2ef5f71ee4fdcd42e46888ed6cae5c046cac4398bf8df1ff83f9146880`; extracted core identical to prior verified CP152 build source. Native headless probe linked against CP152 core objects (no emulator core edits). The protocol selected 30 inconclusive originals per batch, with 30 emulated seconds per image and documented compatibility outcomes. Selection: 69 eligible originals available in previously extracted mapper archives; prioritize no bad/overdump label, then stable ID. 27 unflagged, 3 bad-dump-labelled; not a representative random sample. Each selected original was independently SHA-256 matched and checked again after execution.

## Method and timing

`tests/cp153_passive_probe.cpp`: fresh isolated runtime per original, default hardware/region, no controller/coin/service inputs, 30 seconds at core nominal frame rate rounded upward. All 30 ran NTSC 1,803 frames (30.000592 seconds each), 54,090 frames total, 17 samples per ROM (frame 60, every 120 frames, final 1803), 510 framebuffer SHA-256 records plus audio sample counts. Audio activity is not proof of correct audio or gameplay. Sampled frames are not continuous video. No paired-cabinet launch. Four parallel processes; measured batch wall time 264.896 seconds, per-ROM range 21.473–56.403 seconds, median 35.207 seconds. Time excludes ROM archive preparation, compilation, evidence review and archival processing.

## Results

30/30 completed; 0 crashes, timeouts, or loader rejections. 26 originals displayed one identical uniform screen across all samples, one changed between uniform screens, three had partial/suspicious graphical content. No clean title/menu/equivalent milestone established. No new PASS or other verdict changes. Retain all 30 as INCONCLUSIVE; runtime completion or uniform screen alone is not a definitive failure. Mi Hun Che shows an animated maze-like scene with suspicious tile patterns; Airwolf has incomplete lettering; Dragon Quest IV variant reaches an isolated IV logo but not a complete title. Arcade prerequisites and archived copier conversions require follow-up; longer runtime alone is insufficient for this cohort.

[Per-ROM results](INCONCLUSIVE_SWEEP_CP153.csv) · [Frame hashes and color counts](CP153_PASSIVE_FRAME_HASHES.csv). Raw copyrighted ROMs and framebuffer captures excluded from source checkpoint.

Current compatibility remains 9,784 PASS, 85 GRAPHICS_FAIL, 115 LOAD_FAIL, 644 INCONCLUSIVE, 155 BAD_ROM; 10,783 originals, 844 active unresolved; 90.74% overall, 92.06% excluding confirmed damaged. 30/644 initial inconclusive identities completed passive sweep; 614 not yet tested under this protocol.

## Remaining validation

Run 30 additional, unique currently inconclusive ROMs for 30 emulated seconds each under the recorded batch protocol. `tests/run_passive_startup_sweep.py` can select additional SHA-matched images, skipping completed prior passive sweep ledgers; it was syntax-checked but not used for CP153 itself (equivalent local harness did the actual runs). Prefer common home-console mapper groups with fewer specialized requirements to broaden coverage. Preserve historical STARTUP_RESWEEP.csv and INCONCLUSIVE_ROMS.csv. Only verified visual startup/equivalent earns PASS; never infer a verdict from process completion alone. No core modifications; prior accuracy/regression scores carried forward, not freshly rerun.
