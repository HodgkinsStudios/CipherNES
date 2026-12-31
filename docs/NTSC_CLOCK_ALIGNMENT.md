# Optional NTSC CPU/PPU clock alignment

Legacy deterministic timing is the default. Four explicit measured positions are offered in **System → NTSC CPU/PPU clock alignment** while the cartridge is closed. Choose a position, then open a supported cartridge. The selected position is persisted in desktop preferences and reported as active only after a supported cold load. Close the ROM to change the selection. There is no automatic game-specific selection or silent fallback.

| Choice | PPU crystal subdot | Extra release-lead PPU dots (above six) | First CPU/APU bus half |
|---|---:|---:|---|
| Measured position 0 | 0 | 0 | PUT |
| Measured position 1 | 3 | 0 | PUT |
| Measured position 2 | 2 | 2 | GET |
| Measured position 3 | 1 | 1 | GET |

These presets represent the measured cold-reference positions used by the supplied phase diagnostics; they are not a claim of physical behavior for every NES board or all power-up states. They run real guest instructions and the same CPU/PPU/APU and cartridge components, with explicit event scheduling for sub-dot bus interactions. The initial OAM row-copy behavior is the measured trait used by those fixtures. Ordinary Legacy behavior is separate and remains the default.

## Support boundaries

Experimental mode supports strict NTSC home-console iNES/NES 2.0 ordinary NROM and CNROM (16/32 KiB PRG, supported standard geometry), with NES-001 standard or absent controller ports. Ineligible mappers/board metadata, trainers, four-screen memory, foreign/ambiguous regions/system types, other peripherals, compatibility profiles, Game Genie, NSF/FDS and VS. modes are rejected rather than loaded using a different timing model. The optional presentation-only extra-sprite setting must be disabled before choosing the desktop measured mode. These limitations describe verified support, not unsupported media being bad dumps.

Measured profiles are cold-only. Save states (including recovery), rewind, TAS movie playback/recording, hard/soft reset, virtual cartridge replacement, cheats and AVI recording are unavailable; no state format claims to represent the sub-dot scheduling internals. Close and reload the cartridge for a fresh measured boot or select Legacy while unloaded for these features. A forecast-versus-actual bus mismatch stops execution and reports a fault; it never continues by predicting a result or falling back to Legacy. Keyboard/gamepad polling and normal frame execution remain available for standard pads. The usual RGB and palette/composite presentation are separate from measured guest timing.

The command-line `--clock-alignment=legacy|0|1|2|3` explicitly selects the same cold profile. A conflicting region or hardware configuration fails rather than silently running the legacy profile. `--validate` can execute actual measured frames, but reports that save-state roundtrip is unavailable.

## Reference fixture API

The native API also supports an explicit `CIPHERNES_CLOCK_REFERENCE` cold configuration via `ciphernes_set_ntsc_clock_reference`, with a bounded independent subdot (0–3), extra release lead (0–2 dots), first GET (0/1), and the existing OAM row-copy trait (0/1). It reproduces an explicitly specified reference fixture, not another named physical board revision. The supplied switch-level evaluator marker diagnostic uses first PUT, calibrated whole-dot offsets and row-copy off, unlike the measured console matrix. The configuration API is deliberately separate from the desktop's four named measured positions. No cartridge hash, expected result or guest answer influences any event. Arbitrary parameter combinations have not been physically verified. `ciphernes_get_ntsc_clock_config` reports the selected exact tuple; `ciphernes_active_ntsc_clock_alignment` reports active status and `ciphernes_ntsc_clock_fault` reports the guard. The same media/lifecycle/conflict guards apply.

See the current [extended diagnostics follow-up](NEW_TEST_PROGRESS.md) for measured scopes, remaining physical/acoustic and alternate-revision limitations. The historical baseline is preserved separately.
