# CP075 — PAL window-family diagnostic verification

Parent: independently downloaded CP074 archive `CipherNES_CP074_CHECKPOINT.zip`, 12,059,819 bytes, SHA-256 `8b8918d9b814e029e39191ccf56445015556173fa30997897fcf3b4ee1661ad2`. Outer ZIP, both outer checksum manifests, all three inner ZIPs and all 772 source manifest entries passed. CP074 report, continuation and rules reviewed. Production core/frontend bytes identical to CP074. Version 1.2.3.1/API20/state23 retained. No GitHub writes.

## New scoped results

All three public original diagnostic ROMs were recovered by read-only repository content retrieval and exact SHA-256 checked against CP074. The raw bytes, traces and framebuffer dumps remain private and are not included. Headers are iNES mapper 0 (submapper not encoded); explicitly selected PAL phase 0, default RGB, neutral controllers.

Source: [window5/win_timing.asm](https://github.com/christopherpow/nes-test-roms/blob/master/window5/win_timing.asm) (`ColorTable`, `Effect`, PAL cycle delay, HBlank writes), [window5/colorwin.asm](https://github.com/christopherpow/nes-test-roms/blob/master/window5/colorwin.asm) (dummy textbox and PAL NMI setup). The 48-entry sequence skips 16 high-bit entries and writes 32 palette values; the terminating $FF restores $0F. CP070 established the same scoped NTSC criterion. Older variants contain the same color-table effect, but the later source is not an exact timing oracle for their revisions. The expected scanline base of window2 is inferred from the displayed textbox row and older variant execution rather than independently certified. No calibrated analog or pixel-edge claims.

| ID | Original | SHA-256 | Previous → new | Observed |
|---|---|---|---|---|
| 235 | window2_pal.nes | `933cb7ff699e7136f4ecc9983b12e92b5b2991c2e6874c6e39a4fed8278f9e77` | UNVERIFIED → scoped PASS | 32 color writes at sl80–123, initial sl79, restore sl128; visible colored textbox at matching height |
| 237 | window_old_pal.nes | `c4092bd7d3a2a2d7df0e929e2788016d64eacea5d38c2652c242f027e69eea33` | UNVERIFIED → scoped PASS | 32 writes at sl128–171, restore sl176; colored textbox |
| 306 | colorwin_pal.nes | `bdba02466efc8afbf84eb0de8cea418260cccb097f12dd19d8c3add394d8e233` | UNVERIFIED → scoped PASS | 32 writes at sl128–171, initial sl127, restore sl176; source-defined textbox and color sequence |

For each ROM, two cold 120-frame traced runs captured frames 60–63 and 117–120. All 768 color-table writes plus 16 initial and 24 restore writes (808 total) have the expected scanline/value order; all occur on dots 257–340. Independent uninstrumented public API runs twice capture frames 60 and 120: exact SHA-256 repeat equality and agreement with historical CP029 hashes. Visual review confirms both lines of text and the colored background on all six screenshots. Minor edge effects are not adjudicated. [Per-write aggregate](CP075_PAL_WINDOW_WRITES.csv), [frame hash log](CP075_PAL_WINDOW.log), [replay script](../tests/accuracy/cp075_pal_window_verify.py).

## Status and outstanding scope

Primary 237 PASS / 4 FAIL / 51 UNVERIFIED (98.34% scored); PAL 14 PASS / 1 FAIL / 1 UNVERIFIED; FDS 2 PASS inherited. Total remaining UNVERIFIED 52. Commercial 9,525 PASS / 116 GRAPHICS_FAIL / 191 LOAD_FAIL / 81 BAD_ROM / 870 INCONCLUSIVE unchanged, no fresh commercial sweep. The known primary failures and PAL NMI phase failure are unchanged. No hardware fixes claimed. Fresh non-LTO build and 65/65 assertion-enabled ROM-free regressions (individual exit codes recorded); CP074 AccuracyCoin, LTO comparisons, TAS and state compatibility evidence inherited, not freshly rerun. See [regression results](CP075_REGRESSIONS.csv) and [screenshot evidence](CP075_PAL_WINDOW_CONTACT.png). Original diagnostic corpus was absent from current Project attachments and not included in CP074; only the three exact public ROMs were recovered during this pass. Next: primary MMC5 rare trigger, Litewall earlier revisions, PaddleTest3 hardware expected reference, source-backed palette/raster demonstrations, remaining Retrocoders PAL demo. Do not score boot-only observations.
