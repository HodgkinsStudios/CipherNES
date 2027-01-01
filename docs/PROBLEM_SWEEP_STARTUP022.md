<a id="ciphernes-startup022--two-verified-super-magic-card-starts"></a>
# Two verified Super Magic Card starts

**Parodius da! [hFFE][p1][b2]** and **Wing of Madoola [hFFE][t1]** now boot as exact unmodified originals through the ordinary loader. The only core-source change is two exact archive-metadata entries, each requiring full original-file SHA-256, a matching 16-byte legacy header and a matching complete file size. Both select existing documented FFE configurations. No filename recognition or special game behavior was added.

The archival database identifies each exact unchanged reference sibling, not the two variants. Each exact variant nevertheless contains the same executable trainer and complete declared program as its independently documented sibling. The original mapper-17 interpretation enters $7000 and never gets proper startup. The documented mapper-6 configuration enters $7003, executes the original board register writes, and reaches the real visible interface. Opposite mapper-6 latch selectors and legacy mapper-17 controls do not get a valid screen. Variants differ from their canonical counterpart by one and eighteen bytes confined to the legacy-declared graphics segment; no payload or trainer byte was replaced.

- Parodius reaches the genuine title/player-selection screen and the power-meter and difficulty menus.
- Wing reaches the genuine title and status/weapon menu, then a populated Stage 1 forest with controlled movement.
- All nine frame hashes per title match across ordinary file and memory loaders, separately catalogued siblings and the controlled documentary envelope. The production front-end title at frame 300 also matches exactly. Forty exact-header near-match negatives, 124 native assertions, 18 desktop controls, actual state-route checks and fresh AccuracyCoin **147/147** pass.
- The changed metadata can make snapshots created in the old incorrect mapper mode incompatible. This is a startup milestone, not full-game acceptance.

**10,057 PASS, 483 proven defective, 243 open** (233 inconclusive, nine graphics, one loader). [Numeric evidence](STARTUP022_PROOF.json).
