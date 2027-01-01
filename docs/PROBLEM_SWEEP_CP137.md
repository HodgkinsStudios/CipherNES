<a id="cp137--targeted-homebrew-startup-and-cnrom-investigation"></a>
# Targeted homebrew startup and CNROM investigation

Restored CP136 SHA-256 `2774dc46580316e57cbf4ab8db5d21a290ee58cb4534b12bed3cf29ecc052002`. Extracted only 16 NROM and six CNROM problem originals from cached mapper archives. No new ROM downloads or collection-wide hashing. Reused registered filename and size; independently checked two hashes only because their apparent contents disagree with their filenames. Both matched the register. Original bytes unchanged. No runtime hardware or profile changes.

- Battletank 2000 (PD): actual stored image displays JOUST title, menu and gameplay. Idle retains title; Start advances into gameplay. Filename mismatch explicitly retained in register; PASS denotes actual image startup, not confirmation of its archival name.
- Maze Demo (PD): actual stored image displays a Pong-style game, not a conventional maze. Directional input produces clear paddle movement relative to idle; same initial capture. PASS denotes interactive gameplay-equivalent startup, not confirmation of archival name.
- Other 14 NROM images retain INCONCLUSIVE. Visual changes alone do not prove meaningful startup. Several show ambiguous or corrupted demo output. Six CNROM graphics failures remain: default, opposite-mirroring temporary header and zero-RAM tests did not produce clean verified startup. No speculative fixes.

16 standard 600-frame runs, 24 controlled 360-frame runs (eight originals in idle/input/zero modes) and 18 CNROM 360-frame runs (six originals in default/mirror/zero modes). An initial invalid zero-profile enum caused three early argument rejections; fixed the probe and reran those three successfully. All 58 final runs completed; 330 framebuffer samples recorded (96 + 144 + 90). The new ROM-free source probe is `tests/homebrew_startup_probe.cpp`; standard and CNROM probes are existing interactive and resweep probes. Visual inspection plus control comparison supports both passes. See [verdict ledger](PROBLEM_SWEEP_CP137.csv), [replay results](CP137_REPLAY_RESULTS.csv) and [sample hashes](CP137_REPLAY_EVIDENCE.csv). Captures and original images not packaged.

Native non-LTO Linux desktop build and both probe links passed. No core changes: 147/147 AccuracyCoin and 101/101 regression baselines carried forward from CP136, not freshly executed here. No full-game, whole-collection or physical desktop certification. Version 1.3.2 unchanged.

Current totals: 9764 PASS, 89 GRAPHICS_FAIL, 123 LOAD_FAIL, 659 INCONCLUSIVE, 148 BAD_ROM; 871 active unresolved, total 10783. Startup 90.55%; excluding confirmed damaged 91.81%.
