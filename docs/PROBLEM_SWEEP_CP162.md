<a id="cp162--interrupted-graphics-pass-recovered-and-verified"></a>
# Interrupted graphics pass recovered and verified
Parent CP161 archive SHA-256 `d86894caa97fb3857179d8d22c65ad1dc00237b97e7e7c394c4a6f6b5154f0cc`. The execution interruption was recovered without changing the original source ROMs. This checkpoint closes the previous graphics-only pass before starting interactive inconclusive triage.

## Result
One original Predator hack recovered, six original images independently demonstrated defective. 29 graphics failures remain (77 at v0.3.4); 9,814 PASS, 197 BAD_ROM, 115 LOAD_FAIL, 628 INCONCLUSIVE; 10,783 total. Startup compatibility 91.01%, 92.71% excluding demonstrated defective files.

The Predator SHA-256 identity selects a 14-to-16 CHR bank layout with exact redundant trailer verification, retaining the hack's modified final bank. Original archive size is 248,992; 3,216 trailing bytes match a prefix of stored bank 10. No inherited or synthesized external ROM data. Exact normalization and mutation rejection passed. Ten 1800-frame sequence samples reproduced the private metadata-only trial; readable intro and moving gameplay were visually inspected. Capture and independent resume reproduced matching video and audio signatures.

Damage: Cheetah Men II missing 43 of 48 original banks (36 distinct absent); Cosmic Wars replaced odd CHR banks; Power Blade exact shifted/deleted spans; two 1943 originals lack consensus program windows; Wagyan Land 2 lacks consensus graphics windows with exact native PRG. The ledger records identities, supporting passing references and original-vs-reference samples; no modifications to defective original dumps are used by the emulator.

Exact 6,000-frame AccuracyCoin framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147); all 103 assertions-enabled ROM-free regression tests passed. All 192 control sample hashes matched the unchanged CP160 baseline. No public repository change, ROMs, firmware, raw frame captures, build output or private URLs included.

[Verdicts](PROBLEM_SWEEP_CP162.csv) | [Damage proof](CP162_DAMAGE_EVIDENCE.csv) | [Consensus windows](CP162_CONSENSUS_WINDOWS.csv) | [Damage replay](CP162_DAMAGE_REPLAY_HASHES.csv) | [Profile](CP162_PROFILE_EVIDENCE.csv) | [Profile replay](CP162_PROFILE_REPLAY_HASHES.csv)
