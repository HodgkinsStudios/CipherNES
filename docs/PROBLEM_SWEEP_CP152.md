<a id="cp152--mapper-184-archival-chr-layout-recovery"></a>
# Mapper 184 archival CHR layout recovery

Restored CP151 SHA-256 `405e929ef0a7cbd79ddca278880e97a3c7884462708701e8b90fe6b8d6d091f1` against the recorded checksum. The investigation focused on GRAPHICS_FAIL cases. Reused mapper 3 and 6 archives and downloaded mapper 19, 99 and 184 archives from the non-distributed test collection. Selected 14 currently failing originals and five passing controls; all 19 independently matched their registered SHA-256. Used 600-frame fresh isolated headless replays with controller pulses via `tests/cp142_targeted_probe.cpp`; sampled frames 60, 119, 180, 300, 420, 600. 38 complete baseline/final runs, 228 frame SHA-256s. Superseded intermediate runs were excluded. No collection-wide resweep.

## Corrected originals

- M0184-000001 (Atlantis no Nazo [b1]): exact 32 KiB PRG match to M0184-000003; all four 4 KiB CHR banks present, pair-swapped. Bank order 1,0,3,2 reconstructs exactly the complete passing image, including identical header. Six of six final frames match the passing sibling, and differ from all six corrupted baseline frames.
- M0184-000006 (Wing of Madoola [b1]): exact 32 KiB PRG match to M0184-000008; 128 KiB stored CHR comprises eight distinct 4 KiB banks duplicated four times in interleaved order. Selecting banks 0,2,4,6,1,9,17,25 yields exactly the passing 32 KiB CHR and its corrected 16-byte header. Six of six final frames match the passing sibling, and differ from all six corrupted baseline frames.

Both passing reference runs have recognizable titles and initial gameplay. The fixed images are pixel-identical to those controls at all six sampled frames. Exact size/header/SHA-256 guards select only these original archive layouts in the existing in-memory embedded-profile loader. No file writes, external ROM data, graphics reconstruction, game execution traps or normal mapper changes. Mapper 184 state loading now rejects mismatched geometry and different serialized CHR ROM data (old incorrectly mapped cartridge states are incompatible); positive new cartridge-state roundtrip and old-layout rejection passed for both. Original profile and header/payload/length mutation checks passed. 17 unaffected originals/controls match all 102 baseline/final frame samples.

## Remaining observations

Back to the Future [b1] and Super Fighter Demo [b1] have only the first CHR bank of complete passing sibling payloads; Back to the Future [b3] also differs in four bytes of its stored CHR. Header CHR counts differ and missing graphics have not been reconstructed. Keep GRAPHICS_FAIL rather than relaxing the earlier conservative damage proof rule. Hottaaman, Wagyan Land 2 and Heisei Tensai Bakabon have incomplete exact-bank matches against the passing reference, not proven complete reorderings. The other twelve targeted failures retain GRAPHICS_FAIL. Do not infer a graphics PASS from runtime completion alone.

[Layout evidence](CP152_LAYOUT_EVIDENCE.csv) · [Replays](CP152_REPLAY_RESULTS.csv) · [Frame hashes](CP152_REPLAY_EVIDENCE.csv) · [Verdicts](PROBLEM_SWEEP_CP152.csv).

Current: 9,784 PASS, 85 GRAPHICS_FAIL, 115 LOAD_FAIL, 644 INCONCLUSIVE, 155 BAD_ROM; total 10,783, active unresolved 844. 90.74% overall, 92.06% excluding damaged. v0.3.3, core API 24, save-state format 28 unchanged. No GitHub operations. No full-game/physical hardware verification.

## Verification

Incremental native non-LTO headless core compilation/link passed: cartridge.cpp rebuilt at -O1, unchanged CP151 core objects reused. Fresh hash-verified AccuracyCoin 6000-frame probe reproduces exact 147/147 framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. Assertions-enabled embedded_profile_test, discrete_board_test and cartridge_payload_test pass; both original-image profile mutation checks and cartridge-state migration probes pass. Documentary/source-hygiene validator passed. Full desktop relink and remaining 100 ROM-free regression tests not rerun; prior 103/103 is historical, not claimed as fresh. Save-state checks were at cartridge level, not a general transactional full-machine migration guarantee.
