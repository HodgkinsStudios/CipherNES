<a id="startup084-darkseed-reaches-its-opening-scene"></a>
# Darkseed reaches its opening scene

Darkseed (Unl), M0034-000004, now reaches the opening illustration, the avatar's bedroom and an interactive Chinese dialogue menu under normal emulation. Its legacy header says mapper 34, but [FCEUmm's independent cartridge table](https://github.com/libretro/libretro-fceumm/blob/master/src/ines-correct.h) identifies this exact complete program payload as mapper 241 (CRC32 `11611E89`). We identify the original file by full SHA-256 and use the existing board implementation. We do not patch the game, apply a title-specific timing exception, or assume this board applies to other Dark Seed editions.

The unchanged archive produced the same framebuffer and sound hashes as the canonical board control at 16 checkpoints across 3,000 frames, from both native file and memory loads. The desktop loader reproduced the same preview. A one-byte change, appended data, different header, or explicit NES 2.0 declaration does not trigger identification. Save-state replay and reset passed. AccuracyCoin scored **147/147** in strict and optional-unlisted modes; all 122 applicable native and 26 virtual desktop checks passed. This is a startup result, not a playthrough.

**10,090 strict passes, 629 proven defective, six hardware-incompatible; 53 inconclusive and five graphics failures** (57 actionable, one deferred). [Evidence](STARTUP084_PROOF.json).
