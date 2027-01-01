<a id="cp164--extended-startups-and-exact-boardarchival-profiles"></a>
# Extended startups and exact board/archival profiles

Completed December 17, 2026. Local development after published v0.3.4; 554 inconclusive originals reduced to 527 (26 scoped startup passes plus one demonstrated graphics failure). No additional BAD_ROM determinations. Overall 9,896 / 10,783 (91.77%); excluding 215 independently proven defective originals, 9,896 / 10,568 (93.64%).

## Exact image handling and hardware identification

- [15 profile records](CP164_PROFILE_EVIDENCE.csv): 11 complete contiguous payloads match a previously passing reference image; exact source SHA-256, size and header select the proper offset, geometry and metadata without substituting program or graphics bytes. One reference itself has a previously verified legacy geometry correction, which runs as usual after extracting its exact view. The removed tails include line-padded text, short archival catalogue labels, and redundant filler. The Mappy-Land wrapper contains 256 excess leading bytes; the entire unmodified reference payload is present at offset 272.
- Four images have independently documented electrical board identities: both Youkai Club originals match the [NesCartDB JF-11 physical cartridge](https://nescartdb.com/profile/view/3965/youkai-club) chip and combined CRC32 values (5A4026C8, E78F301D, 6BC65D7E), permitting mapper 140 and vertical mirroring instead of legacy mapper 66; both Fudou Myouou Den originals match the [physical Taito X1-005 cartridge](https://nescartdb.com/profile/view/1762/fudou-myouou-den) chip and combined CRC32 values (9832D15A, AAA9ACDD, 7678F1D5), permitting mapper 207 instead of mapper 80. No program modifications, game-specific behavior or generic mapper heuristics were added. The positive references for these four are header-only private trials using the same independently catalogued payload, not physical hardware captures.
- [180 post-correction paired frames](CP164_PROFILE_REPLAY_HASHES.csv) all pixel-identical under the 1,800-frame input protocol, with recognizable gameplay/menus; [180 baseline paired frames](CP164_PROFILE_BASELINE_HASHES.csv) include differences for every identity. All 15 profiles pass exact-view and deliberate header, payload, trailing byte and truncation negative tests.

## Longer startup and failure classification

- [14 extended input runs](CP164_EXTENDED_RUNS.csv), [218 sampled frame hashes](CP164_EXTENDED_FRAME_HASHES.csv): 3,600–9,000 emulated frames (roughly 60–150 NTSC seconds). New protocol begins with 1,200 neutral frames then sends repeated timed Start/A/B/direction inputs. 11 originals reach visually reviewed playable scenes, titles or responsive menus. Kabuki's long intro had prevented a title-screen result during earlier passive periods; original and passing reference are exact across 31 samples. Paaman and four Kyuukyoku Harikiri Koushien variants also match across all corresponding samples. [Paired comparisons](CP164_EXTENDED_PAIRED_HASHES.csv).
- Wheel of Fortune PRG0 trainer hack remains persistently unreadable while the ordinary passing PRG0 reaches title/setup, under matched 1,800-frame replay. [Comparison](CP164_GRAPHICS_FAIL_REPLAY.csv). Classified GRAPHICS_FAIL, not BAD_ROM; trainer behavior and distinct code need further investigation.
- Satsui no Kaisou variants show progressing text but remain inconclusive until a reliable functional milestone is established.

[All 27 original verdict changes](PROBLEM_SWEEP_CP164.csv). Startup PASS is not whole-game correctness. Probe source: [extended protocol](../tests/accuracy/cp164_extended_probe.cpp); previous [interactive protocol](../tests/accuracy/cp163_interactive_probe.cpp).

## Verification

- [103 assertion-enabled ROM-free regression tests](CP164_REGRESSION_RESULTS.csv) PASS.
- Exact 6,000-frame AccuracyCoin 147/147 framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`.
- [192 unchanged control frames](CP164_CONTROL_FRAME_HASHES.csv), exact equality.
- [4 representative save-state round trips](CP164_PROFILE_STATE_RESULTS.csv) matched post-restore framebuffer and resumed from serialized state, including both catalogued boards.
