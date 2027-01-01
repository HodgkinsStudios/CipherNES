<a id="cp005-private-working-qualification"></a>
# Timed grayscale and controller startup qualification

The v0.4.1 development qualification covers 541/665 expanded-sweep follow-ups (393 strict startup PASS, 8 proven BAD, 140 strict HWI); 124 open (117 ordinary, seven specialized). Seven oversized originals remain UNVERIFIED. Full register 15,903: 14,940 PASS, 641 BAD, 158 HWI, 138 INCONCLUSIVE, 12 GRAPHICS_FAIL, 7 LOAD_FAIL, 7 UNVERIFIED. 143 exact default-off profiles and 243 mapper paths unchanged.

- CPUtime and PRG-identical PPU Timing V2: authentic authored timed-grayscale white box, dual exact strict cold runs. Independently calculated 23,724 real NMOS CPU instruction timings agree exactly: 59,563 cycles =178,689 dots per repeating two-frame loop, six dots longer than the physical rendered frame pair. Actual box drifts and wraps/clips, not a diagnostic accuracy pass. Independent FCEUmm cannot reproduce dot-level grayscale; 157 blank frames and four full-width stripes. No exact hardware revision or timing-fidelity claim.
- Bitmaster Testing1: six ordinary control routes, dual exact real cold strict path/image runs; A activates actual original pulse/enable writes and aggregate nonzero activity, neutral/directions zero. High strobe/undocumented NMOS NOP evidence and FCEUmm neutral input inconsistency documented; nonvisual buzzer startup-equivalent only, no audio fidelity or waveform export.
- Testing2 remains open pending exact optional interpretation for its separate directional intent. The stock NMOS $3A is NOP, hence both strobe writes high; original direction counters both change under A, neither under separate directions. No new profile qualified yet.
- Production core byte-for-byte unchanged since CP003, prior 178/178 native, actual dual 147/147 AccuracyCoin exact canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`, all 22 VT and ordinary cold/warm/hard controls retained. Only private documentation, register and generated frontend status index advance. No public push.

[Current follow-up register](COMPATIBILITY_FOLLOWUP_RESULTS.csv) · [Open evidence](REMAINING_REMEDIATION_EVIDENCE.csv)
