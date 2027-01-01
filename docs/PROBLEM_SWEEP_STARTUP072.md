<a id="ciphernes-startup072--verified-the-mouser-alternates-intentional-musical-startup"></a>
# Verified the Mouser alternate’s intentional musical startup

**10,086 verified startup titles/equivalents, 625 proven defective, 72 unresolved** (70 inconclusive, 2 graphics, 0 loader). 71 actionable and 1 explicitly user-deferred.

No production change. STARTUP070 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **Mouser (Beta 1.0) (PD) [a1].nes**: Audio-only startup equivalent for this exact alternate, not its unmarked sibling. Its ordinary main program deliberately enters a self-jump once setup is complete. Interrupts drive a multichannel score; there are no rendering-enable requests, PPU graphics writes, or controller reads. The framebuffer is therefore intentionally blank, not a graphics bug. Real file and arbitrary-name memory opening on both cold RAM profiles match exactly through 1,200 frames, including 776,130 nonzero and 759,173 changing audio samples. The native frontend and independent Nestopia reproduce the audio-only presentation, and native save-state round-trip passes. Original input and engine are unchanged.

The unmarked Mouser program is independently observed doing background and sprite updates and more than 172,000 controller reads; its sparse grey tile field does not yet establish the intended visual presentation, so it remains open. The user-deferred Demo Boy II, other unresolved cases and paused DIAG042 keep earlier dispositions. Last qualified engine is unchanged at exact AccuracyCoin 147/147. No original ROMs, BIOS, raw audio/video, executable binaries, or GitHub modifications.

[Exact proof and evidence hashes](STARTUP072_PROOF.json)
