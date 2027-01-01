<a id="cp140--targeted-copier-and-namco-board-investigations"></a>
# Targeted copier and Namco board investigations

Verified parent CP139 SHA-256 `f37f79a64949b2c5ccd5e373b1d8cd8a963a03e9da94e0e52dd1f111f1c24b82`. Version 1.3.2, API 24, state 28 unchanged. Eighteen unresolved originals selected from cached mapper-10/17/19 archives using the existing register filenames and sizes; no new ROM downloads or collection-wide rehash. Prior registered hashes identify original images, not the temporary header experiments. Runtime SHA validation remains mandatory for all automatic profiles.

- M0017-000022 (Ganbare Goemon Gaiden — Kieta Ougon Kiseru [hM17]) reaches recognizable title, menu and game scene with the existing Magic Card 4M mapper 12 submapper 1 implementation. The archival mapper-17 header is corrected in memory for this exact SHA-256 and size only. The explicit NES 2.0 test header and untouched production original produce six identical framebuffer hashes. Original payload bytes are unchanged. Board reference: [NESdev mapper 12](https://www.nesdev.org/wiki/INES_Mapper_012).
- Seventeen other candidates retain their previous verdicts. Alternate mapper 6/12.1, NROM, MMC3 and N163 RAM experiments did not yield additional recognizable startup milestones. Experimental fixed vertical Namco nametables on three Kaiketsu Yanchamaru 3 hacks also failed; no experimental code retained. Baseline CPU traces were gathered with the CP137 trace executable (relevant mapper code unchanged). No assumption that failed candidates are defective dumps.

35 completed replays and 210 framebuffer samples, six per replay. Input as in `tests/interactive_probe.cpp` (600-frame replay). [Verdict ledger](PROBLEM_SWEEP_CP140.csv) · [Replay results](CP140_REPLAY_RESULTS.csv) · [Framebuffer hashes](CP140_REPLAY_EVIDENCE.csv). Native build passed. Fresh regression and AccuracyCoin results recorded in verification history and regression ledger. Full gameplay, real cartridge and physical UI certification remain outstanding.

Current totals: 9,770 PASS, 89 GRAPHICS_FAIL, 123 LOAD_FAIL, 653 INCONCLUSIVE, 148 BAD_ROM; 865 active unresolved; 90.61% overall, 91.87% excluding damaged.
