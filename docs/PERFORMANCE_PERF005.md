# Performance and validation for v0.4.0

This report records the final accuracy-preserving performance work: the core optimizations, native-paced presentation policy, lossless rewind history, and optional GCC profile workflow retained in v0.4.0.

## Accepted: eliminate the redundant rewind state copy

The existing transient serializer already writes a complete state into a
reusable core buffer. A private, synchronous frontend-only state view now
borrows those bytes for immediate history encoding, avoiding a second
full-sized frontend buffer and memcpy. The view is not part of the public
C API and must never be retained across a subsequent core call. History
owns all compressed data when append returns. The state format, battery
persistence rule, public API, and emulated device state are unchanged.

Seven alternating trials, each 50 executed frames and 80 state captures per
frame, compared complete byte-equivalent captures on four workloads.
The serialization-specific CPU reduction is real, but its absolute cost is
small compared with a complete frame.

| Fixture | Serialized state bytes (typical) | Copy-cost reduction | Median time saved per capture |
|---|---:|---:|---:|
| Neutral with extended input | 24,267 | 17.6% | 0.50 μs |
| Scroll | 24,073 | 19.8% | 0.44 μs |
| MMC3 | 24,106 | 19.7% | 0.44 μs |
| Large stationary MMC3 | 278,058 | 44.6% | 5.79 μs |

The separate staging allocation is also removed, including its retained
capacity. This is a modest measured host/memory refinement, not a claim of a
comparable complete-frame speed-up.

## Evaluated and not adopted

- **CHR-RAM address arithmetic:** an exact modulo/mask alternative on
  ordinary NROM and MMC3 passed 8,285,696 mapping checks, including unusual
  RAM geometry, normal bank changes, and unchanged serialized mapper
  bytes. Exact per-frame sampled signatures were preserved. However, a
  quiet repeat of seven paired whole-core measurements had mixed
  target results (median paired changes +3.18% NROM CHR-RAM and −1.18%
  MMC3 CHR-RAM), with the MMC3 CHR-ROM control consistently slower
  (median −2.46%). The candidate was rejected and the original mapper
  implementations retained.
- **Byte-identical SDL texture-upload caching:** the isolated prototype
  elided 179/180 uploads on a static screen and 178/180 on the large static
  fixture, without changing the comparison criterion. The additional
  framebuffer shadow and comparisons did not yield a dependable
  improvement in the available software renderer; median complete
  neutral and large-static frontend costs increased. It was rejected.
  Physical GPU profiling is a better reason to revisit that idea than
  assuming an upload count reduction is a frame-time reduction.
- Existing MMC1 PRG and CHR window caches, per-dot PPU logic, irreversible
  CPU/APU timing edges, audio arithmetic and mapper callbacks were reviewed.
  They are already covered by PERF003/earlier work; no speculative
  emulation shortcut, skipped native game presentation, reduced fidelity,
  or new timing approximation was adopted.
- Profile-guided builds now also train ordinary paced gameplay, in addition
  to rewind, the headless workloads and unpaced frontend. The helper
  sanitizes its own diagnostic flags and uses an isolated dummy runtime.

## Actual executable accuracy diagnostic

For the exact previously qualified local AccuracyCoin image only, the
explicit `CIPHERNES_ACCURACYCOIN_GATE=strict` or
`CIPHERNES_ACCURACYCOIN_GATE=enabled-unlisted` diagnostic drives the same
normal Start-button test sequence for 6,000 NTSC frames. It accepts only
the recorded original SHA-256, requires an isolated runtime directory, and
reports the ordinary 147-test result and full RAM/RGB SHA-256 using the
existing serialized RAM layout. It does not modify the diagnostic image or
add any gameplay-specific emulation behavior. An arbitrary or modified
image cannot activate this gate. The independent core test remains the
reference.

## Final executable qualification and performance

The actual normal portable-LTO and profile-guided executables both pass
AccuracyCoin 147/147 in strict and enabled-unlisted modes, with exact
prior RAM/RGB SHA-256. All 3,450 per-frame clock, PCM, full RGB, and
serialized-state hashes match between builds and against PERF004,
including five isolated original diagnostic APU traces. The complete
configured native suite passed 142/142; seven original-fixture-dependent
or out-of-scope checks were explicitly skipped. Both builds passed the
172 workspace, 24 desktop, 25 arcade, 37 extended-input, 16 Power Pad
and 29 Family BASIC checks, plus controller, TAS, NSF, runtime storage
and artwork checks. Ordinary library checks passed 30+11. The earlier
Vaus trace results are preserved; emulated hardware device code is
unchanged.

Three alternating actual headless pairs per workload (240 frames, 180
for composite) on the same host returned 36/36 exact conventional
output signatures. The optional GCC profile-guided version reduced
median process CPU cost by **10.9–26.8%** across all twelve workloads,
including NTSC/PAL/Dendy, NROM/MMC3, composite, input/audio and synthetic
NSF. Observed median unpaced wall rates were about 186–466 FPS on this
host; these are not frontend presentation rates or universal hardware
speed guarantees. Example reduction: scrolling 1.539 to 1.290 seconds
(16.2%), mapper-4 1.007 to 0.806 seconds (20.0%), composite 1.130 to
0.955 seconds (15.5%). No timing approximation was made.

The final actual SDL native-speed runs presented **all 7,680 measured
forward/reverse frames**, over seven cases in both builds, with 240
steps per direction and 480 steps for the large stationary history.
The ordinary nominal cadence range was 99.943–100.008%; profiled
99.979–100.030%. The 480-step reverse lanes each took about eight
seconds with 9,230,164 bytes of history, inside the 64 MiB limit.
Profiled reverse-operation median thread CPU costs across these cases
were 0.122–0.503 ms and p99 0.956–3.965 ms. No reverse audio queue
recoveries occurred in either build; zero profiled forward and two
ordinary forward queue recoveries occurred.

## Remaining acceptance boundary

Hosted average cadence meets the native console rate with each completed
native-speed frame submitted. However, the available dummy/software
renderer and shared virtual CPU still exhibit occasional wall-time or
renderer CPU outliers: the profiled wall interval p99 ranges approximately
18.6–45.1 ms (the actual console intervals are about 16.64/20.00 ms).
No code-only change can honestly certify every physical GPU, audio
backend and low-power machine without testing them. Use the actual
target machine's display/audio device with the repeatable paced
diagnostics in the build guide, and only revisit a hot path if fresh
physical profiling establishes that it limits that target. Current
qualification uses original synthetic and authorized local diagnostic
images, not a newly run complete commercial game suite.

The preceding [core optimization report](PERFORMANCE_PERF003.md) and [pacing and rewind report](PERFORMANCE_PERF004.md) retain earlier measurements and the methodology. Existing compatibility and strict emulation results are unchanged.
