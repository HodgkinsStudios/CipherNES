# Super Mario Bros.: 56.839-second TAS replay

CipherNES 0.4.1 development replayed the ratnes project’s **3,416-frame Super Mario Bros. movie** on the matching NTSC World cartridge image. The timed segment runs from the first Start input at boundary 40 to victory at boundary 3,456: **3,416 NTSC intervals, or 56.839 seconds**. This is not the length of the entire file: the FM2 contains 6,057 source rows, of which one neutral lead row is consumed and **6,056 intervals execute**. Counting from power-on, the first completed interval satisfying the run’s victory condition was **3,456** (RAM `$0770 = 2` and `$075F = 7`). The remaining input holds the ending long enough to inspect it.

![CipherNES TAS Studio displaying the actual closing message during the ratnes Super Mario Bros. replay](../assets/screenshots/tas-mario-3416-victory.png)

*Actual CipherNES display at executed boundary 6,056, after the first victory boundary. This image was captured from the supplied recording; it is not a ratnes screenshot.*

**Independent check.** With zero-initialized RAM, CipherNES matched the CPU RAM recorded by two locally built ratnes revisions, [`eaa6160`](https://github.com/mikolalysenko/ratnes/commit/eaa616006a6def7265db682e74feafd2327b9e65) and [`0fdd40b`](https://github.com/mikolalysenko/ratnes/commit/0fdd40b49479d6fecdf18e89c2561c63beebe817), byte for byte at all 6,056 executed boundaries: **12,402,688 bytes** (2,048 per interval). Ordinary power-on RAM reached victory at the same boundary but produced a different RAM stream. Agreement here concerns this cartridge, input file, startup profile and CPU RAM observation; it does not prove whole-machine equivalence, independent hardware timing or sync for other movies.

| Reproduction identity | SHA-256 |
|---|---|
| Complete loaded Super Mario Bros. (World) cartridge image | `0b3d9e1f01ed1668205bab34d6c82b0e281456e137352e4f36a9b2cfa3b66dea` |
| Supplied FM2 (`mario-3416.fm2`; 139,546 bytes) | `1bf7fefecce9ec603baccada5c25d371f4add1404445a85749592ff40ba11d4e` |
| CipherNES / ratnes zero-RAM trace | `6a4b8c13188ca20e723f52f4064ae88000c14b3b9f3c5bf4a834c50a78279d74` |
| CipherNES ordinary power-on RAM trace | `88abc52f811ac4c82827ef300bbd68d2dba0fc7ea0874db785175a61c646549a` |
| CipherNES closing-screen capture (1488×820 PNG) | `01f9d0a5a48bdb54698c226523125a741b80e1d6d8dadae488e2f169c7add49d` |

**Credits.** The FM2 author field names **ratnes**. The movie and reference emulator are from [Mikola Lysenko’s ratnes project](https://github.com/mikolalysenko/ratnes/tree/eaa616006a6def7265db682e74feafd2327b9e65); CipherNES independently replayed the input, it did not create the speedrun. [Upstream’s movie credits](https://github.com/mikolalysenko/ratnes/blob/eaa616006a6def7265db682e74feafd2327b9e65/README.md#tas-research-and-credits) recognize HappyLee’s World 1-1 bonus-room routing and MrWint’s `smb-opt` for the 1-2 mushroom search; upstream does not identify the contributor of the side-pipe-to-flag segment. The [pinned run notes](https://github.com/mikolalysenko/ratnes/blob/eaa616006a6def7265db682e74feafd2327b9e65/runs/README.md#1-super-mario-bros--mario-3416fm2-3416-frames-056839) describe its timing and route. This is the 3,416-frame movie, not the separate 3,389-frame result.

For reproduction commands, see [TAS Studio qualification](TAS_STUDIO_VALIDATION.md). The ROM, FM2 and raw RAM traces are not included.
