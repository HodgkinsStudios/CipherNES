<a id="ciphernes-startup040--two-proven-program-faults-and-one-startup-only-pass"></a>
# Two proven program faults and one startup-only pass

**10,076 verified startup titles/equivalents, 548 proven defective, 159 unresolved** (156 inconclusive, 3 graphics, 0 loader).

No production change. STARTUP037 remains qualified at 147/147 AccuracyCoin (zero skips), 124 native assertion groups and 18 SDL frontend checks.

- **Blue Marlin, The (U) [b1].nes**: The exact archive reaches the HOT-B logo and presentation credit, but its background becomes a fixed corrupt raster and its stream never reaches the game’s named title on the tested route. The control’s “THE BLUE MARLIN” title appears at frame 600. Exchanging only the whole program (338 changed bytes; original graphics left intact) transfers the exact failure and restores the exact genuine title, all nine raster checkpoints in both cold profiles.
- **Hunt for Red October, The (U) [b1].nes**: The exact archive presents the genuine “THE HUNT FOR RED OCTOBER” title/credits and advances into its authored introduction, matching all six early native frames of an independently verified same-title copy on both power profiles. This is a startup-only pass. Its later raster becomes uniform gray rather than rendering the cockpit; reciprocal program-only checks transfer that later defect and restore gameplay on the comparison-only control. This does not qualify the exact archive as playable.
- **Tetris Flash (J) [b1].nes**: The exact archive remains black across all nine startup checkpoints on each cold profile. The control shows the genuine Tetris Flash title and 1PLAYER/1P VS menu at frame 300, the options at frame 360 and the opening playfield thereafter. With identical source/target graphics, swapping the affected program transfers the original black raster to the healthy control and restores all nine genuine control frames in the other direction. The original program has 208 differing bytes; the reciprocal controls keep both original headers unchanged.

All startup classifications are limited to original output and documented controls. The Red October exact archive’s separate post-title fault is retained above, not silently converted into a full-playability claim. The following shifted program and fixed-bank checks are ongoing and not included as verdicts. DIAG042 remains preserved and paused.

[Exact proof and evidence hashes](STARTUP040_PROOF.json)
