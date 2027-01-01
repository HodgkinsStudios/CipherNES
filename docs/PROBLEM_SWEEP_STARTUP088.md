<a id="startup088-jumpy-demo-default-off-display-workaround"></a>
# Jumpy Demo: default-off display workaround

The original writes PPUMASK once, 37 CPU cycles into execution; on a documented warm-reset write-inhibit profile it never enables display again. When the initial write is accepted, its palette and nametable writes run across visible rendering and the intended caption and floor are scrambled. A nonstandard linear CPU video-write port restores the authored jumping-sprite display; it is opt-in only. This is a documented hardware incompatibility, not a bad dump, strict pass, or proof that an individual physical console was tested.

Exact original file length plus SHA-256 only. The mode writes no ROM bytes, changes no CHR banks, and does not reposition sprites. Turning it off power-cycles the profile and drops its nonstandard display-memory residue. Unlisted strict/optional captures are byte-identical. Strict regional counts stay unchanged.

Verified in normally loaded and renamed files, anonymous memory, the desktop loader, seven frame samples and matched unlisted OFF/ON controls. Settings, soft/hard reset, state isolation/replay, and the other four profiles were tested. No direct physical bench validation or full-game claim. [Per-image evidence](STARTUP088_PROOF.json).
