<a id="cp156--continued-extended-passive-startup-sweep"></a>
# Continued extended passive startup sweep

Parent CP155 SHA-256 `50f9adfcbddd6305dd78f8733ade3eed82231d315a7e602f39cbb212be51683d` matched the recorded checksum; ZIP CRC verified. All 502 pending original hashes were found in locally available mapper archives, including reassembled MMC1/MMC3 parts. Source core byte-for-byte identical (207 files). Native headless probe rebuilt GNU C++17 `-O3 -DNDEBUG -march=native -fomit-frame-pointer` (probe SHA-256 `84d2b40f6a1ccf5071dc418104c9844ff73a5ae8f8d830ae7d24658bb766e626`). Four workers, unchanged no-input probe and CP155 resumable runner, `--all`.

## Completed evidence

121 full runs, 2057 valid sampled framebuffer hashes, 95 identical uniform, 0 changing uniform, 26 nonuniform. One new PASS, Flying Warriors (U) [b1], reproduced all 17 sampled framebuffers of passing M0001-001146, including late logo frames; all other completed results remain INCONCLUSIVE: partial/ambiguous scenes, unsupported prerequisites or unverified demo intent do not prove a working startup. No completed run crashed, timed out or was rejected. 4 incomplete runs deliberately stopped and 377 not started; neither counts toward the sweep. Sweep window 288.00 seconds (launch to stop; excludes build/extraction and final review). Individual completed run wall seconds min/median/max: 5.859/8.035/19.676. Throughput is environment-dependent; native build is local only. One new startup PASS; no emulator changes. 263/644 tested (40.84%); 381 remaining. Existing compatibility totals remain 9,785 PASS, 85 GRAPHICS_FAIL, 115 LOAD_FAIL, 643 INCONCLUSIVE, 155 BAD_ROM; 10,783 total. AccuracyCoin 147/147 carried forward, not rerun. Full regression and desktop build not rerun; resume-tool regression passed.

[Per-ROM evidence](INCONCLUSIVE_SWEEP_CP156.csv) · [Frame hashes](CP156_PASSIVE_FRAME_HASHES.csv) · [Target manifest](CP156_PASSIVE_TARGETS.csv) · [Flying Warriors reference comparison](CP156_REFERENCE_COMPARISON.csv).

No original ROMs, firmware, raw frames or build objects are packaged. Continue only untested hashes; use the existing runner with a newly created output directory, `--all` or a bounded `--count`. An incomplete run is retried from boot.
