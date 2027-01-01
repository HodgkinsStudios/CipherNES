# CipherNES v0.4.2 development — Demo Boy II performance qualification

**Development source; no v0.4.2 pre-release has been published.**

Qualified Linux x86-64 executable SHA-256: `8808b10c74447facdde614e9a0e050eabdd856f0146fdfab2bb7d388b2c10662`.

The experimental Demo Boy II kiosk has a lower-overhead exact rational
clock handoff, a consolidated observed-step assembly bridge and a stable
windowed desktop chrome cache. The vendor MiloGB 0.1.0 core, header and
all its assembler objects are byte-identical to the preceding qualified
build. A measured core ASM trial was withdrawn after mixed/slower results.
Ordinary NES bus, CPU, PPU, APU and mapper source and objects remain unchanged.
No ROM compatibility verdict changed. See [performance and methodology](DEMO_BOY_II_PERFORMANCE.md).

The isolated observed-step path achieved median 1.027× / 1.047× paired
speedup on two workloads. The actual desktop lowered renderer CPU median
in five of six matched tests (median ratio 0.652); overall paced throughput
was faster in three of six (median ratio 1.09). All 1,800 guest frames
were presented, no repeats or skips. Shared-host timing variation was
substantial; no 60 FPS or gap-free audio guarantee.

## Fresh qualification

| Gate | Result |
|---|---|
| Both original firmware identities and changing-pattern DMG | 23,040/23,040 actual native TV crop pixels, four shades; identical disconnected-capture negative; 172 genuine GB vblanks in 180 TV frames |
| Exact paired execution | 720/720 complete sequential TV-boundary digest records across two firmware wrappers and two workloads, including GB T cycles, TV dots, firmware PC, reset/bank, TV RGB, GB shades and PCM |
| Integration bridge | 2,097,152 exact original/fused instruction observations, 2,048 complete normalized read-only diagnostic context and PCM comparisons across eight workloads |
| Rational clock | 10,000,000 identical one-dot compares against generic rational reference |
| Paired battery, reset and audio | 32 KiB ERAM preserved on reset; exact 8 KiB battery and A000 signature; 75,586 varying PCM samples at 48 kHz; real one-minute expiry frame 3695 |
| Actual desktop both firmware wrappers | 84/84 each; twelve exact full SDL images per wrapper, nine reuse hits, hover/mute rebuilds, pause/toast/perf/target fallback and ordinary rewind refusal |
| Firmware, import, GB workspace, archive, artwork | Both original wrappers as independent ordinary Mapper 0 NES sessions before/after kiosk; actual NES/GB/NSF routes, invalid/missing/removed firmware and transactional selection; actual index 17/17 and import/migration 15/15 |
| Independent configured native regressions | 193/193 fresh |
| Independent AccuracyCoin | 147/147 strict and 147/147 enabled-unlisted, zero skips, canonical RAM/RGB exact |
| Independent supplied FM2 | 6,056/6,056 exact both origins, victory boundary 3,456 |
| Actual TAS Studio desktop | 38/38 |
| Actual realtime SDL Studio and per-row PCM | 48/48 exact full renderer, state and PCM comparisons; 48 actual target-cache passes |
| Studio session, cache and neighboring states | 385 session checks, sparse/hot disk cache, corruption fallback and 212 exact neighbor comparisons |
| Ordinary workspace, desktop, NSF, accessories | 172/172 workspace, 35/35 desktop, 33/33 NES and 11/11 NSF library, full legacy workspace suite |
| Controller hardware, clock and swap | 36/36 each controller route, 68/68 clock, 13/13 virtual replacement |
| Source, provenance and compatibility | Exact upstream assembly/header/object hashes and integration manifest; unchanged canonical register; static embedded executable |

The separate correctness harnesses used a single relocatable object built
from the same promoted native core/assembler objects. The Studio test
frontend was compiled without optimization; unchanged test/helper objects
were reused for exact cache/neighbor qualification. This is a correctness
gate, not a claim about Studio performance. The dummy SDL test imports
one-shot native chooser responses only in its explicit isolated test path;
native GTK dialog appearance and physical audio/display latency were not
independently measured.

## Remaining scope

The paired configuration remains experimental NTSC Legacy RGB DMG.
Paired save states, NES rewind/TAS/cheats and unqualified peripherals remain
unavailable during kiosk mode. A safe independent pointer-free transactional
paired state format has not been qualified; no raw upstream state import
is exposed. Ordinary NES-only backend and Game Genie routing are unchanged;
the existing no-MiloGB build was qualified in the previous pass, and no
verified local Game Genie firmware was available for a firmware-specific
fresh test. Physical electrical capture/IRQ timing, alternate hardware,
PAL, analog audio quality and universal cartridge compatibility are not
certified. Actual intended-host testing is required before claiming
realtime performance.

No firmware, game ROM, protected diagnostic binary, private test material
or recorded audio is included. The original MiloGB 0.1.0 remains statically
linked and attributed to its exact supplied archive and pinned commit.
See [component notice](../vendor/MiloGB/NOTICE.md) and [device documentation](DEMO_BOY_II.md).
