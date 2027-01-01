<a id="startup080-b00daws-folly-phases-1-and-2"></a>
# B00daw’s Folly, phases 1 and 2

Both original demos have been moved to **hardware-incompatible**, not BAD and not strict PASS. Standard MMC5 does not generate the line-zero IRQ or use CHR set B exclusively for the background in 8×8 sprite mode as these demos expect. [NESWorld’s compatibility survey](https://www.nesworld.com/article.php?data=neshomebrew&system=nes) identifies both releases by name as not playing on real NES; it supplies neither file hashes nor a physical-test recording. The exact-image traces and independent emulator checks in STARTUP061 corroborate that diagnosis. No new physical-console test was performed.

The optional setting restores the demo’s intended opening image for each exact original: both the face and its caption appear, with luminance correlation of 0.99378 against the published image. The strict output remains scrambled. A working opening is not proof of complete demo playback.

Strict corpus: 10,089 original identities reached a title/equivalent, 629 proved defective, 4 hardware-incompatible. Of 61 unresolved (55 inconclusive, 6 graphics), 60 are actionable and one is the explicitly deferred Game Boy kiosk. No new strict passes.

Qualification: 147/147 AccuracyCoin in each mode with byte-identical result RAM and final framebuffer; 122/122 scoped ordinary regressions; 25/25 virtual desktop checks. Positive/negative exact-image, authentic mode parity, preference persistence, rename, reload/reset and state isolation all passed. The [evidence record](STARTUP080_PROOF.json) contains exact hashes, results and limitations.
