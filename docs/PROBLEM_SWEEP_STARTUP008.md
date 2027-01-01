<a id="ciphernes-startup008-verified-startup-presentations-with-a-post-title-mapper-caveat"></a>
# Verified startup presentations, with a post-title mapper caveat

The 147/147 AccuracyCoin and 118/118 ROM-free suites remain prior independently verified results for the byte-identical STARTUP003 production engine and test sources. No full-suite rerun or new system change is claimed.

**10,052 PASS, 403 BAD_ROM, 328 unresolved** (10 graphics, 1 load, 317 inconclusive), of 10,783 exact original identities.

## Fire Emblem: genuine title verified for two original conversion images

The MMC3 conversion and its separately stored [b1] graphics variant each reach the genuine Japanese Fire Emblem title and sword. Exact native captures were cross-checked against the independently passing MMC4 retail ROM. Four sustained title frames differ from retail by only 307 of 61,440 pixels per frame, mostly in subordinate artwork; three subsequent distinctly nonblank knight-information attract frames are byte-identical at every native pixel. The complete PRG bytes of the two conversions are identical; their CHR differs in 51 bytes.

The PASS here stops at the genuine title and attract presentation. It does not say the menu is operational. With the exact first conversion, a late Start attempt returns to the introductory sequence rather than to the retail game's functional menu. The CPU trace shows the guest writing through mirrored MMC3 registers at $8002/$8003, replacing its currently executing PRG page, then reading the new page's data as instructions. The resulting accidental jump to $2A24 proceeds to BRK at $2A26 and the reset routine at $C075. The old and new page bytes are independently reconstructed from the same original ROM; the correct mapper behaviors should not be suppressed to make this conversion play. A late Start route for [b1] was not independently executed. [Exact title and post-title evidence](STARTUP008_FIRE_EMBLEM_TITLE.json).

## Two authored graphics demos, not unfinished gameplay

NESdev names Bill World as a level-background demo and Megaman X Sprite as a sprite display. The exact Bill World produces its coherent landscape, and independent tiles, attributes, palette and authored left-edge clipping recreate all 184,320 sampled native pixels with zero errors. The MMX demo renders its recognizable stationary figure in identical ordinary-input and neutral samples, consistent with the released display-only scope. A static sprite model still differs at 102 output pixels; only the presence and stability of the intended sprite are verified, not perfect sprite rendering. Both original images also pass a native save-state round trip. [Bill World proof](STARTUP008_BILL_WORLD_BACKGROUND.json), [MMX proof and caveat](STARTUP008_MMX_DISPLAY.json).

## Still open

Crawlin remains the documented audio-demo board-capacity hold from STARTUP007. Authentic authored software with a source/board mismatch is not labeled BAD without evidence of a defective original input. Current startup sweep progress is separate from proof-backed verdicts. [Numeric journal](STARTUP008_REPLAY_PROGRESS.json).
