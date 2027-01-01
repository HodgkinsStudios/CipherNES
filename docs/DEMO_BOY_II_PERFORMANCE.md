# Demo Boy II performance

**CipherNES 0.4.2 development.** This pass targets the separate experimental
NTSC Legacy RGB handheld kiosk. The previously published source at
`18319a79733f31638d6d7c58eb3ce6b034847cc4` is the comparison baseline.
No ordinary NES CPU, PPU, APU, bus or mapper implementation is changed.

## Optimized path

- The exact rational NTSC-to-DMG clock uses a one-dot carry. At every
  original NES dot the same number of GB T cycles becomes due; an
  instruction is still executed only at the established boundary.
- A single CipherNES-owned assembly bridge executes the same upstream
  MiloGB instruction and validates the actual elapsed cycle count. It
  returns LY and the consumable VBlank flag without separate cross-ABI
  calls, without a locked event exchange on an exclusively owned instance,
  and without skipping any GB instruction or simulated hardware event.
- NES-side digital APU, IRQ, DMA and MMC5 timing remain active. The unused
  host PCM synthesis for the firmware NES is disabled: the existing kiosk
  output has always routed the GB PCM stream, and that stream is unchanged.
- Stable windowed kiosk gameplay uses an SDL target for unchanged opaque
  sidebar/status chrome. Each frame still uploads and presents the genuine
  2C02 TV framebuffer. Event-driven changes rebuild the target; pause,
  menus, transient toasts, performance overlay, screenshots and fullscreen
  fall back to the ordinary renderer. Unsupported target textures also fall
  back. No guest image is fabricated, repeated to hide lag, or omitted.
- A kiosk cannot enter ordinary NES rewind transport using its shortcut.

The embedded upstream [MiloGB 0.1.0](../vendor/MiloGB/PROVENANCE.json) ASM and
ABI header are **unchanged**. A trial of local ASM loop/STAT optimizations
matched read-only normalized diagnostic context and PCM fingerprints across
eight workloads, but was slower in four of six isolated timing comparisons.
It was withdrawn. The modified assembly bridge is original CipherNES
integration code outside the vendored directory, not a modified upstream
core release. See [component notice](../vendor/MiloGB/NOTICE.md).

## Measured scope

The baseline was profiled before modification with periodic process-CPU
instruction-pointer samples, actual paired TV/GB execution, and the native
SDL desktop. The hottest sampled routines were ordinary NES PPU rendering,
bus clock, sprite evaluation and PPU data-bus operations. For the authored
four-shade fixture a standalone GB run measured 108.5 CPU-equivalent FPS,
while a paired headless baseline run measured 24.6 CPU-equivalent FPS.
This does not establish a bottleneck on every host or every cartridge.

The two authorized original firmware wrappers were measured with the
authored changing-palette capture fixture and a privately supplied ordinary
DMG MBC1 cartridge (SHA-256
`d30da01c00e62b1d2a1af402a3b206c49ee55ac39acc0eab533465b72fa7effe`).
No cartridge or firmware bytes are included. Actual pair measurements use the
same source and unchanged production O3 core objects; a private O2 test
frontend invokes the actual Preferences import, sidebar Open GB ROM and
ordinary paced event/render/audio loop. The separate headless screening
uses O3 and the same CPU/PPU objects.

### Isolated bridge

Two simultaneously mounted independent DMG contexts received the same
input and instruction count. The baseline observer and new bridge
alternated order every 4,096 instructions, with 680 measured blocks per
workload. All cycles, event digests and audio sample counts matched.

| Workload | Baseline median ns/step | Fused median ns/step | Median per-block speedup |
|---|---:|---:|---:|
| Authored fixture | 458.34 | 444.85 | 1.027× |
| Ordinary DMG | 156.90 | 150.81 | 1.047× |

The 90-completed-TV-frame paired CPU-time screening used 60 warm-up frames.
The resulting CPU-equivalent FPS is a work-rate measure, not paced or
displayed FPS. The integration-only candidate was faster in four of six
comparisons (three of three on the ordinary workload).

| Pair | Firmware | Workload | Baseline → optimized CPU-equivalent FPS |
|---|---|---|---:|
| 1 | M0000-002130 | Authored | 32.62 → 35.74 |
| 1 | M0000-002130 | Ordinary | 42.60 → 47.60 |
| 2 | M0000-000377 | Authored | 49.28 → 39.64 |
| 2 | M0000-000377 | Ordinary | 31.10 → 43.47 |
| 3 | M0000-002130 | Authored | 38.41 → 37.41 |
| 3 | M0000-002130 | Ordinary | 42.79 → 48.98 |

### Actual paced desktop

150 completed/presented guest TV frames were measured in each run after
30 startup frames, reversing candidate order in the second pair. All
1,800 measured desktop presentations contained a newly completed TV
boundary; there were no repeated or skipped presentations.

| Pair | Workload | Render CPU median, ms | Actual TV FPS |
|---|---|---:|---:|
| 1 | Authored | 3.030 → 2.195 | 28.32 → 22.87 |
| 1 | Ordinary | 2.623 → 1.735 | 26.37 → 35.28 |
| 2 | Authored | 6.189 → 3.003 | 12.58 → 15.66 |
| 2 | Ordinary | 3.310 → 4.420 | 11.60 → 9.16 |
| 3 | Authored | 2.627 → 1.688 | 17.79 → 16.64 |
| 3 | Ordinary | 3.033 → 1.628 | 17.02 → 21.65 |

The optimized renderer's paired median CPU-cost ratio was 0.652
(about 35% lower), with five of six comparisons lower. End-to-end nominal
cadence was faster in three of six pairs, median paired ratio 1.09. CPU and
wall costs fluctuated greatly during this shared cloud qualification; no
real-time guarantee follows from these samples. The actual TV pace target
remains 60.0988 Hz. The authored input test changed real TV pixels on the
first measured guest frame after the mapped A press in each run; host time
from injected key state to changed pixels varied. Ordinary cartridge output
did not change at the selected input boundary, so no latency estimate was
made for that route. No physical keyboard-to-monitor latency was measured.

SDL dummy-device empty-queue observations remained frequent under the
slow-host conditions, with no emergency queue recoveries in the twelve
measured runs. The host audio queue is not a guest timing source. No
claim of gap-free audio or physical sound quality is made.

## Exact regression gates

The one-dot carry matched the original general rational implementation
for ten million consecutive dots. The original and fused instruction
observer produced 2,097,152 identical instruction/event observations, 2,048
normalized in-memory diagnostic-context and exact drained-PCM comparisons
over eight local test workloads. Diagnostic context copies were never loaded
or exposed as save states. 720 per-TV-boundary records (180 per firmware
and cartridge combination) reproduced identical TV/GB counts, master
dots, T cycles, firmware PC, capture bank, held reset, native framebuffer
hash, GB shade hash and PCM hash/count. Both original wrappers independently
reproduced the earlier 23,040/23,040 pixel crop and disconnected-capture
negative control.

The actual desktop exercises both original firmware imports, the dedicated
GB chooser, 12 exact complete SDL image comparisons per wrapper, cache
reuse, hover/mute invalidation, pause, toast, performance and unavailable
target fallbacks. See [current qualification](DEMO_BOY_II_QUALIFICATION.md)
for the full independent ordinary NES/Studio gates and hardware limitations.

## Reproduction

Build the static embedded backend, place only authorized original firmware
and cartridge files in a separate local directory, then run the provided
shell qualification and optional unpaced probe. The latter outputs only
timing statistics and optional per-boundary fingerprints, never guest pixels
or ROM data.

```sh
tests/run_demoboy_checks.sh /path/to/firmware-a.nes /path/to/firmware-b.nes
g++ -std=gnu++17 -O3 -DCIPHERNES_LAB_NTSC_CLOCK -DCIPHERNES_EMBED_MILOGB \
  tests/demoboy_performance_probe.cpp build/ubuntu/obj/core/*.o \
  build/ubuntu/obj/milogb/*.o -Wl,-z,noexecstack -ldl -pthread \
  -o /tmp/demoboy-performance
/tmp/demoboy-performance /path/to/firmware-a.nes /path/to/game.gb 180
/tmp/demoboy-performance /path/to/firmware-a.nes /path/to/game.gb 180 /tmp/trace.txt
```

Run in an isolated runtime and compare identical inputs and completed
boundaries, alternating baseline/candidate order. The trace mode performs
extra fingerprint work; use the no-trace mode for timing. For low-latency
physical playback qualification, measure on the intended Linux x86-64
desktop with its real display and audio device. No firmware, protected
cartridges, private traces or native executable are committed to GitHub.
