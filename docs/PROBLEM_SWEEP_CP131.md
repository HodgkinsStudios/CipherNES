<a id="cp131--exact-image-cold-start-profile-investigation"></a>
# Exact-image cold-start profile investigation

Starting source: supplied CipherNES v1.3.2, CP130 release preparation, source ZIP SHA-256 `1b88745a70ecae6bd1a3fd98a6f242f20adbc3845f77f686f2ef094bd2861f60`. This is local development only, not a new release.

## Verified new startup-equivalent PASS

`M0000-001851` YY-SMB2 B1 Vx.xx (SMB1 Hack) [a1].nes — original SHA-256 `ee86b4a12169661f9163dc1973cc91c857ed036a08a8adf2c3ee7df8a565dc55`, 40,976 bytes. Default Famicom-pattern CPU RAM stalls on the incomplete logo/menu; zero-filled power-on CPU RAM reaches World 1-1 and responds to controller movement and jump. The level scrolls, Mario moves, jumps and scores 400 points. The same sequence in passing reference M0000-001850 shows corresponding terrain and movement. The reference has a different timer and code/CHR bytes, so exact reference hashes are not expected. The original title logo remains partially corrupted under both profiles; this PASS rests on the interactive gameplay-equivalent milestone, not a repaired logo or complete playthrough.

The production change is restricted to the existing exact SHA-256 RAM profile table. No ROM bytes or emulated CPU/PPU behavior were patched. Explicit Famicom-pattern override still reproduces the stall; explicit zero remains available. Final auto matches five of five manual zero-RAM movement captures exactly; explicit pattern and passing sibling control each match five of five pre-change captures. Assertions-enabled identity checks reject one-byte changes, header changes and wrong lengths. The controller sequence is 180 neutral frames, 5 Start, 160 neutral, 90 Right, 20 Right+A, 40 Right; capture at 180/345/435/455/495. Raw images are private; [hash evidence](CP131_REPLAY_EVIDENCE.csv) and [verdict](PROBLEM_SWEEP_CP131.csv) are bundled.

## Broader investigation

- Tested mapper-0 archive: 1,878 original SHA-256 identities matched the register. 58 unresolved unlabelled SMB1 hacks and public-domain demos replayed for 1,200 frames with repeated Start and 60-frame captures. No other promotion justified.
- 28 of these SMB1 variants replayed for 600 frames with explicit zero RAM. Twenty had identical common samples; eight differed, but seven other cases still showed ambiguous or materially corrupted output. No broader RAM profile added.
- Two private header experiments: M0000-000962 clear a seemingly missing trainer flag; M0000-000811 reduce CHR declaration to 8 KiB. Both load, but the former remains blank and the latter renders heavily corrupted graphics. Passing siblings show distinct behavior. Originals retain LOAD_FAIL and no header repair added. No original file classified BAD_ROM in this pass.
- Extended 1,200-frame YY-SMB2 comparison against two passing siblings. No new title-logo fix; PRG and CHR differences are present in the archived variant. Exact cause of logo defect remains unproven.

## Verification and scope

Fresh baseline non-LTO desktop build PASS; final incremental cartridge build and desktop link PASS. Final AccuracyCoin original (SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`) reproduces exact 6,000-frame reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147). Targeted power-on identity regression PASS. No new full diagnostic, physical hardware, LTO or full-collection run. Historical 101/101 ROM-free regression baseline is carried forward, not newly certified here.

Current counts: 9,748 PASS, 96 GRAPHICS_FAIL, 187 LOAD_FAIL, 668 INCONCLUSIVE, 84 BAD_ROM, 951 active unresolved; 10,783 original identities; 90.40% headline, 91.11% excluding confirmed damage. Remaining to 91% overall: 65 new verified passes. API 24/state 28 and VERSION 1.3.2 unchanged. Restart old states for the newly profiled image.
