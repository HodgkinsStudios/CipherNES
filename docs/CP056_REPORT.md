# CP056 — inconclusive ROM sweep

Parent CP055 SHA-256: 242f6aafdcc2683d5bab747d74b27cb390d4724f5448983533354dc851023f92. All 1,083 original target bytes available, identified by exact SHA-256; snapshot contains 661/1,083 completed independent 600-frame headless probe attempts, using unchanged CP053 probe and isolated per-ROM HOME/XDG directories. Original hashes checked before each run and again for completed records. Exit-code counts: {0: 661}; zero exit is successful execution, not proof of startup fidelity. Each run records sampled native-frame SHA-256 values and exit/log. The unchanged emulator binary and CP053 147/147 AccuracyCoin and 60/60 regression results are inherited, not fresh. No production hardware edits; no ROMs, BIOS, or raw framebuffer dumps included.

## Verified visual startup promotions

| Original | Frame | Visible milestone |
|---|---:|---|
| Bugs Bunny Crazy Castle, The (U) [b1].nes | 540 | Clear Bugs Bunny Crazy Castle title and Push Start prompt |
| Bugs Bunny Crazy Castle, The (U) [b2].nes | 540 | Clear Bugs Bunny Crazy Castle title and Push Start prompt |
| Bugs Bunny Fun House (U) (Prototype) [b1].nes | 540 | Clear Bugs Bunny Fun House title and Push Start prompt |
| Chip to Dale no Daisakusen 2 (J) [b1].nes | 600 | Chip n Dale 2 Japanese title and player selection |
| Desert Commander (U) [b1].nes | 600 | Desert Commander unit allocation menu |
| Desert Commander (U) [b2].nes | 600 | Desert Commander unit allocation menu |
| Game Party (J) [b1].nes | 360 | Game Party multi-game selection menu |
| Heavy Shreddin' (U) [b1].nes | 600 | Heavy Shreddin trail selection menu |
| Heavy Shreddin' (U) [b2].nes | 600 | Heavy Shreddin trail selection menu |
| Home Run Nighter - Pennant League!! (J) [b1].nes | 540 | Home Run Nighter title and one/two-player menu |
| Phantom Fighter (U) [b1].nes | 360 | Clear Phantom Fighter title and Push Start prompt |
| Phantom Fighter (U) [b2].nes | 360 | Clear Phantom Fighter title and Push Start prompt |

Only these 12 independently inspected original screens warrant new PASS. Other results remain INCONCLUSIVE, including blank/corrupt/static or input-dependent images.

Current register: 9,315 PASS (86.39%), 128 GRAPHICS_FAIL, 200 LOAD_FAIL, 69 BAD_ROM, 1,071 INCONCLUSIVE; 1,399 active unresolved, 1,468 non-PASS; 10,783 total.

The complete target queue tracks 1,083 original identities, 661 attempted, 422 not yet attempted, and distinguishes confirmed passes from unreviewed results. Continue untested targets then visual review; no silent status changes. This is startup, not full gameplay, hardware, GUI or LTO verification.
