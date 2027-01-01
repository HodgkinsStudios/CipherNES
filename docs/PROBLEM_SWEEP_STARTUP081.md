<a id="startup081-the-duel-and-matrixz-chess-00"></a>
# The Duel and Matrixz Chess 0.0

These two exact originals are now **hardware-incompatible**, not damaged dumps or strict passes. The [NESWorld survey](https://www.nesworld.com/article.php?data=neshomebrew&system=nes) marks both named releases as not playing on a real NES. It does not publish hashes of its test copies; the conclusions additionally depend on exact-image program behavior, not the labels alone. We did not run these ROMs on a physical NES ourselves.

- **The Duel:** Both players respond independently, but the scenery is corrupted. The exact program performs its 448 nametable transfers while rendering. A private alternate rendering experiment restores a brick platform but it does not align with the players. The author documents choosing the floor location on NESticle. No workaround shipped.
- **Matrixz Chess 0.0:** The program overruns blanking while clearing its background and expects scrolling and the CPU’s video-memory address to remain independent. A private experiment varying horizontal and vertical scroll separately, with and without altered data-port handling and with and without controller input, restored the readable title. The strict result remains scrambled. A subsequent position is not verified as playable. No workaround shipped.

The optional compatibility profiles available to the user have not changed. All executable sources are identical to STARTUP080. There are 10,089 strict passes, 629 proved defective, six hardware-incompatible, and 59 unresolved: 58 actionable plus one deferred Game Boy kiosk. Four graphics cases and 55 inconclusive cases remain. [Full evidence and limits](STARTUP081_PROOF.json).
