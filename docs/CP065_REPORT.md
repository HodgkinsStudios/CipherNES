# CP065 — Diagnostic failure audit and functional pass

Parent CP064 archive SHA-256 `6e9267c23791ddd30c6c4b1bb2a403078a75972d6dee379db02b36febbb9052c`; ZIP, outer checksums and source manifest independently verified. Fresh Linux non-LTO build; production sources unchanged. New executable SHA-256 `79d44f2e869613518389ce9950f824ef319e72b54b67348008aa1dc910f5904f` differs from parent packaged executable; this is a fresh build, not byte-identical binary reproduction. All 60 assertion-enabled ROM-free regressions pass, including expanded synthetic Mapper 28 last/first bank marker and no-bus-conflict checks. Fresh AccuracyCoin 6,000-frame exact reference `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147). No production code change or GitHub modification.

## New original diagnostic PASS

LINUSMUS.NES (ID 184, SHA-256 `604f62f39f4212e4719cd12d1ea9e5a3be802e879070a0806e3b0d55a6ff0d4f`) was still LOAD_FAIL in the primary register. CP038 already implemented an exact header/size/full-image/payload CRC guarded one-byte signature normalization. Fresh original runs load successfully, without editing ROM bytes. LINUS.ASM documents disabled screen, NMI music playback and START changing track. Original binary initializes song counter $0101 to 1 (the supplied source listing instead uses 12), then increments at START and wraps at 43. Read-only probe confirms song 1, 2 and 3 after two presses, playback enabled at $0100, sustained nonzero varying bipolar PCM during each 300-frame segment. No track fidelity comparison. This is a new **register** pass, not a new emulator repair. [Probe](../tests/accuracy/linus_music_probe.cpp), [log](CP065_LINUSMUS_INTERACTION.txt).

## Failure investigations

- Three original MMC3-family files pass explicitly selected alternate IRQ profile; revision B control passes default and fails alternate. These results were previously known. No default verdict promotion or filename-driven profile selection.
- Mapper 28 original test28.nes fails #2. Trace at $0429/$042C: reads $BFF8=$1E after writing FF to outer register, then legacy BEQ skips failure only on zero. Author's current test documentation describes FF selecting the last 32 KiB bank, zero selecting first: https://github.com/pinobatch/little-things-nes/tree/master/test28. The private diagnostic copy swaps two branch conditions at file offsets 0x7c03c (F0->D0) and 0x7c055 (D0->F0), guarded by exact original SHA and opcode sequence. SHA `95acbbc9b7ad9d826da8699d903127dc2bd881877aa9e5c4e159b5926668b3fa`. It reaches the interactive behavior-test menu (600 frames, also visible after 2,105-frame Start trial). Not an original ROM PASS or comprehensive automated test. Original kept FAIL. Neither variant bundled. [Trace](CP065_MAPPER28_TRACE.txt).
- PAL NMI sync frame 96 reference left edges x83/x85, middle x82. Retain FAIL; no unsupported timing shift.
- NEStress trace reproduces stale sprite-hit/dependent OAM setup. Hardware community report describes similar scores but exact ROM/hardware equivalence unproven. Retain FAIL.
- LINUS.NSF: all 45 tracks silent after 120 frames each, as previously observed; existing incorrect PLAY address evidence remains. No NSF header workaround.
- Stars SE and both TV files executed again for 600 frames; prior IRQ/analog-output failures retained; no fresh full criterion test or claim of new repair.

## Current registers

Primary: 228 PASS, 9 FAIL, 0 LOAD_FAIL, 55 UNVERIFIED (292). PAL: 11 PASS, 1 FAIL, 4 UNVERIFIED (16). FDS 2 PASS inherited, not rerun. Commercial/startup register unchanged: 9,525/10,783 (88.33%). No full diagnostic sweep, no GUI or hardware reference verification. [Retests](CP065_DIAGNOSTIC_RETESTS.csv), [regressions](CP065_REGRESSIONS.csv). Next: investigate PAL NMI timing with independent cycle/phase reference, then genuine unresolved NEStress behavior. Preserve strict and profile-specific outcomes, no game-specific timing hacks.
