# Native-rate playback, rewind and compiler optimization

Historical qualification of the lossless state and frontend pacing changes retained in v0.4.0, following core performance optimization and the redesigned desktop. No mapper-specific workaround or new commercial compatibility verdict is implied.

## Host-only improvements

- Native forward and reverse playback advance on the absolute console-rate
  deadline; every completed native-speed game frame is submitted for
  presentation. Ordinary host scheduling jitter preserves the deadline debt
  rather than imposing an extra idle frame. A long host interruption rebases
  the wall-clock schedule, not the emulated console clock. Explicit
  accelerated playback retains its existing bounded presentation batches.
- Rewind recognizes exact equal video frames using a deterministic comparison,
  emits the same all-zero XOR packet stream, and skips redundant decode/XOR
  during reverse. Continually changing screens follow the ordinary lossless
  path. One packet encoder body avoids unnecessary duplicated hot loops.
- State snapshots of at least 64 KiB share immutable compressed pages with the
  immediately preceding entry after byte-for-byte comparison. Each page is
  decoded from the original bounded literal/zero-run format; small snapshots
  keep the ordinary full packet. Raw comparison storage and uniquely allocated
  pages count toward the configured history budget. Shrinking history never
  evicts the selected cursor. Save-state files and serialized core bytes are
  unchanged. Existing 600-frame and memory limits remain in force.
- Optional GCC profile-guided compilation uses local generated training
  fixtures and the existing portable LTO defaults. No fast-math, CPU
  overclock, lower audio rate, altered timing, simplified PPU rendering or
  new runtime dependency is used. The normal non-profiled build remains
  supported.

## Evidence and scope

Three alternating runs of the actual headless executable on eleven diagnostic
workloads compared regular release LTO with a locally profiled build. All 33
paired output signatures matched (clocks, sample counts, peak/nonzero audio,
framebuffer CRC, and state round-trip where applicable). Per-frame exact
SHA-256 comparisons of the normal and profile-optimized core objects matched
1,500/1,500 rows across ten workloads: each row includes every pixel, streamed
PCM, clock/sample count and the full transient serialized state.

| Workload | Regular CPU seconds | Profiled CPU seconds | Median CPU reduction |
|---|---:|---:|---:|
| Neutral NTSC | 1.123 | 1.084 | 3.5% |
| Scroll NTSC | 2.133 | 1.725 | 19.1% |
| MMC3 | 1.681 | 1.491 | 11.3% |
| Raster | 1.897 | 1.661 | 12.4% |
| Sprite holdout | 2.147 | 1.788 | 16.7% |
| PAL | 2.657 | 2.173 | 18.2% |
| Dendy | 2.407 | 2.008 | 16.6% |
| Composite | 1.576 | 1.214 | 23.0% |
| Noise-audio holdout | 1.866 | 1.539 | 17.5% |
| Paddle holdout | 2.115 | 1.619 | 23.5% |
| Synthetic NSF | 1.216 | 0.940 | 22.7% |

Each cartridge ran 300 frames, except composite (180). CPU time includes
the process startup/termination. These are initial compiler-profile comparisons
of the unchanged emulation core, not a guarantee of the same benefit on every
host or for every mapper. The local profile can be recreated with
`build_profiled_ubuntu.sh`; optional training images are not included.

The validated history samples use original generated test images and existing
authorized diagnostic fixtures. Each reverse step is compared against a
frozen UI076 history, the expected audio fade/order, the exact recorded RGB
image, and a fresh core state load/resave. Synthetic state lengths and
constrained memory/branch operations supplement those real saved states.

With an original stationary MMC3 large-CHR fixture and a deliberately tight
1 MiB history limit, the reference retained 2 states (1,024,652 bytes), while
the new history retained 23 (1,037,934 bytes), within the same limit. Median
paired append/reverse CPU costs improved by approximately 83%/84% in this
stationary large-state case. Changing video and variable states show mixed
smaller benefits; no universal history throughput claim is made. The
full-state XOR and adaptive sparse-XOR trials were rejected because decoding
could be substantially slower on dense state transitions; a SIMD packet
scan also had mixed results and was not adopted. Those rejected experiments
did not change the delivered packet/state format.

## Realtime qualification boundary

The actual SDL loop (dummy video/audio in a shared virtual host) submitted
all 3,840/3,840 forward and backward presentations in eight 240-step cases.
Several ordinary and backward runs maintained essentially 100% average
native cadence; in runs affected by host scheduler interruptions, forward
and reverse cadence fell below target, with isolated audio queue recoveries.
Measured worst-case wall scheduling interruptions reached hundreds of
milliseconds despite small median reverse restore work. The final evaluation
distinguishes emulator-thread CPU cost from wall-clock presentation jitter.

This is **not physical hardware certification** or a claim that every target
machine will sustain smooth locked playback. Actual display/audio devices,
low-power processors, very large/complex cartridges and expansion/dual-system
workloads require further physical qualification. Core timing, accuracy,
state and PCM equivalence are acceptance gates, not adjustable tradeoffs.


## Final reproducible build and regression results

The documented profile helper was executed successfully from the completed
source. A fresh ordinary portable LTO build was also made. The hash-only
diagnostic in each actual executable matched **1,650/1,650** consecutive
frame rows across eleven workloads, including PAL, Dendy, composite,
controller diagnostics and an original large-CHR test. These are in addition
to the 1,500 scripted core-object comparisons above.

The final executable comparison (three alternating pairs per workload, 240
frames except 180 composite) produced the following CPU-time medians. All
36 paired ordinary/profiled execution signatures matched.

| Workload | Regular CPU seconds | Profiled CPU seconds | Median reduction |
|---|---:|---:|---:|
| Neutral | 0.764 | 0.604 | 20.9% |
| Scroll | 1.493 | 1.233 | 17.4% |
| MMC3 | 0.988 | 0.925 | 6.4% |
| Raster | 1.257 | 1.005 | 20.0% |
| Sprite holdout | 1.285 | 1.007 | 21.6% |
| PAL | 1.461 | 1.216 | 16.8% |
| Dendy | 1.399 | 1.226 | 12.4% |
| Composite | 1.141 | 0.961 | 15.8% |
| Noise audio | 1.201 | 0.971 | 19.2% |
| Paddle | 1.356 | 1.023 | 24.6% |
| Synthetic NSF | 0.720 | 0.546 | 24.2% |
| Large CHR | 1.503 | 1.137 | 24.4% |

All twelve medians improved. These measurements are host CPU seconds, not a
promise of the same physical speed-up on all machines.

A second, quieter paced matrix submitted **6,480/6,480** native-speed game
frames in the actual normal and profiled SDL loops (3,240 each, forward and
rewind, across nine workload/region/display combinations). Ordinary average
cadence ranged 99.886–100.042% of nominal; profiled cadence ranged
99.967–100.010%. Both also presented **480/480 backward frames** on the
large stationary CHR fixture at approximately 99.99% native average cadence
in 7.98 seconds, for 960 additional reverse submissions. The retained
history occupied 9,230,164 accounted bytes; the frozen UI076 reference
could not retain 480 frames under the same 64 MiB limit. For the 480-frame
profiled reverse run, median restore thread CPU time was 0.185 ms
(p99 3.395 ms), median renderer thread CPU time was 2.034 ms
(p99 39.446 ms), and wall interval p99 was 55.289 ms. Both sustained runs
recorded two host audio queue recoveries. These outliers remain explicit:
average native speed is not a guarantee of perfectly smooth delivery.

Fresh acceptance gates:
- Native ROM-free regressions: **141/141 configured cases**, 7 excluded
  exact-original or out-of-scope cases, no failures.
- AccuracyCoin: **147/147**, zero skipped, both strict and enabled-unlisted,
  in ordinary and profiled core gate builds. Exact RAM SHA-256
  `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`;
  exact native framebuffer SHA-256
  `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`.
- Five isolated APU PCM diagnostic hashes (aligned 360-frame schedules) and
  four original Vaus/paddle routes exactly matched ordinary vs profiled.
- Ordinary and final profiled actual workspace SDL suites passed, including
  172/172 workspace, 24/24 desktop, 25/25 arcade, 37/37 extended input,
  16/16 Power Pad, 29/29 Family BASIC, controller, TAS branch, runtime
  storage, and artwork pack checks. The ordinary standalone library
  regression passed 30/30 game and 11/11 NSF library checks. Optional
  firmware-dependent check remains excluded.
- Existing release-documentation validator passed unchanged compatibility
  totals. The older startup-register checker expects a detailed README
  table that was already absent from the exact UI076 README; its
  Markdown-format assertion is a preexisting documentation-script
  mismatch, not a compatibility verdict change. ROM registers and
  emulated CPU/PPU/APU/mapper source are unchanged from UI076.
