<a id="ciphernes-startup077--distinguish-two-original-hardware-incompatible-demos-without-changing-strict-emulation"></a>
# Distinguish two original-hardware-incompatible demos without changing strict emulation

**10,089 verified startup titles/equivalents, 628 proven defective, 2 hardware-incompatible, 64 unresolved** (57 inconclusive, 7 graphics, 0 loader). 63 actionable and 1 explicitly user-deferred.

No production change. STARTUP075 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **Stars SE Demo (PD).nes**: Under standard cold power-on the 2A03 APU's frame IRQ is asserted before the program enables CPU interrupts. The exact original handler simply returns and never acknowledges or disables that IRQ, indefinitely reentering the interrupt before rendering begins. Author-distributed file matches byte-for-byte. 288,070 IRQ vectors, no NMI and no render enable in 130 stock frames. An isolated pre-start IRQ inhibit allowed the CMC’99 title, stars and music; not shipped and not a normal strict PASS. Independent diagnosis https://forums.nesdev.org/viewtopic.php?t=26618 . The author-tested FDS conversion is a different release. No hash-matched physical cartridge bench run.
- **Zero Pong V3.0 by Zero-Soul (PD).nes**: The exact original leaves the background disabled throughout observed normal NTSC initialization. It repeatedly enables sprites for only 522 PPU dots (roughly one and a half scanlines) and blanks the screen again, never presenting the court. All 80 display intervals in a passive 180-frame trace have that same measured length, matching the narrow output seen in independent cold/restart and real-controller-input tests. NESWorld names version 3.0 specifically as not playing on real NES. This catalog omits an exact hash, hardware configuration and recording. Another build displaying paddles is not evidence for this image. No successful workaround or physical retest claimed.

This new category records compatibility with standard hardware behavior, not a failed emulator, a corrupt file, a universal hardware certification, or a startup PASS. Both originals remain in the total denominator. Headline percentages are unchanged. Strict runtime did not change and no compatibility exception was implemented. The dedicated per-image hardware register includes cause, supporting evidence, limits and workaround status. Demo Boy II remains a separate user-deferred accessory, and DIAG042 remains paused.

[Exact proof and evidence hashes](STARTUP077_PROOF.json)
