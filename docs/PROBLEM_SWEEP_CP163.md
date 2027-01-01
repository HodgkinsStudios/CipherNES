<a id="cp163--inconclusive-startup-recovery"></a>
# Inconclusive startup recovery

Completed December 17, 2026; original emulator runs performed December 16–17. Local development only, after published v0.3.4.

Of the 628 previously inconclusive original SHA-256 identities, 56 now pass the scoped startup milestone, 18 have independently supported missing/damaged data, and 554 remain inconclusive. The headline is 9,870 / 10,783 (91.53%), or 9,870 / 10,568 (93.40%) excluding 215 independently proven defective originals. Existing graphics (29) and load (115) failures are unchanged.

## Recovery methods and evidence

- [74 verdict changes](PROBLEM_SWEEP_CP163.csv), with original SHA-256 and reason.
- [144 interactive runs](CP163_INTERACTIVE_RUNS.csv) and [sampled frame hashes](CP163_INTERACTIVE_FRAME_HASHES.csv): 1,800 frames (about 30 NTSC seconds; not 30 seconds of wall clock), timed Start/A/Select/right/B inputs, and cabinet coin inputs for Vs. Titles, menus and coherent gameplay were visually reviewed; 23 exact-identity variants were promoted only after paired reference comparison. [Direct comparison](CP163_DIRECT_REPLAY_HASHES.csv): 12 sampled frames per original, with actual pixel difference for each. Some intro frames differ; a PASS is not whole-game verification.
- [33 archival bank-layout profiles](CP163_PROFILE_EVIDENCE.csv): exact original SHA-256 and size, complete byte-for-byte mapped image equal to reference SHA-256. All distinct stored/reference banks are preserved; repeated banks can be mapped to repeated slots. Wrong header, payload/last-byte mutation, and truncation probes rejected. No copyrighted reference bytes or game behavior hacks embedded. [Playback](CP163_PROFILE_REPLAY_HASHES.csv): all 396 paired frames pixel-identical; recognized startup/gameplay.
- [18 damage proofs](CP163_DAMAGE_EVIDENCE.csv): five exact subsets missing distinct nontrivial banks; thirteen independent displaced anchors and missing reference windows. [Window evidence](CP163_DAMAGE_WINDOWS.csv), [anchor evidence](CP163_DAMAGE_ANCHORS.csv), and [paired replay](CP163_DAMAGE_REPLAY_HASHES.csv). Original blank and reference recognizable under matched 900-frame input alone is not the proof: independent structural data loss is required. Filename labels alone are not proof.
- [435 uniform-screen probes](CP163_UNIFORM_PROBE_RUNS.csv) and [frame/CPU samples](CP163_UNIFORM_FRAME_HASHES.csv): 600-frame controller replay, 11 sparse samples per image; seven became nonuniform. Not automatically classified. Sparse PC samples do not prove a CPU lock or damaged ROM. The remaining inconclusive identities still require investigation.

Reproduction: public probe source in [interactive](../tests/accuracy/cp163_interactive_probe.cpp) and [uniform](../tests/accuracy/cp163_uniform_probe.cpp); build with the headless core. The uniform probe includes the implementation translation unit for read-only CPU/peek diagnostics (exclude the separately compiled core translation unit when linking). Original private ROMs and framebuffer pixel data are excluded.

## Regression verification

- [103 assertion-enabled regression results](CP163_REGRESSION_RESULTS.csv); all PASS.
- AccuracyCoin 6,000 frames: 147/147, exact framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`.
- [192 unchanged control frames](CP163_CONTROL_FRAME_HASHES.csv), exact pixel equality.
- Representative Venice Beach Volleyball profile save/load: 120-frame rolling hashes matched, VIDEO 42286cb6bf190fb1 AUDIO 5f07e9244245c6c7.
