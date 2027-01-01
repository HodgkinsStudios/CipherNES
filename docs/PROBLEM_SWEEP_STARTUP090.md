<a id="startup090-three-bung-game-doctor-disks-recovered-losslessly"></a>
# Three Bung Game Doctor disks recovered losslessly

The old mapper-0 containers placed a 640-byte RAM program ahead of the 384 KiB disk data. All original program/data and RAM program bytes were retained and the catalogued layout, board, and load/entry addresses restored at load time. An exact original header, length and complete-file SHA-256 is required. No guest byte, instruction or timing was changed. This is ordinary documented hardware, not opt-in Compatibility Mode.

Independent public NES 2.0 XML metadata: all three component PRG SHA-1 and initialized misc data SHA-1 match, as does the combined ROM SHA-1. The original program and RAM trainer of each disk are passed through without modification. Strict normal filenames and anonymous memory both match the canonical catalog layout at 16 points over 3,000 frames (video and PCM). Actual desktop loader screens match too. This is startup/play entry evidence, not full playthrough or physical bench.

- Fudou Myouou Den (J) [hFFE].nes: Taito presents, then PLAYER READY and the opening street gameplay with the health/lives HUD.
- Jarinko Chie - Bakudan Musume no Shiawase Sagashi (J) [hFFE].nes: Konami title with PRESS START and PASSWORD options after the storefront introduction.
- San Guo Zhi (As) [hFFE].nes: Namcot title and Japanese scenario menu; Start advances to the branching selection map.

[Per-image evidence](STARTUP090_PROOF.json).
