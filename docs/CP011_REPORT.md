# CipherNES CP011 — local post-release development

Restored CP010 source SHA-256 be9fa54cf4dd7ca15e3e34e5e94f8465db3dba81ee74382236594f515b035ac4. All fourteen checksummed files match. Clean baseline and clean candidate Linux builds. No GitHub changes; version retained 1.2.2.

## Implementation

Jaleco SS88006 mapper 18: optional PRG RAM geometry from explicit NES 2.0 header, smaller-chip mirrors and unmapped absent RAM, $9002 chip-enable/write-enable register, IRQ asserts on borrow rather than zero at all four counter widths. Legacy RAM allocation and power/reset accessibility retained until software writes $9002 (physical reset state not certified). Old state width byte was 0–3; tag bit 7 and bits 2–3 store the new RAM latch with no change to serialized length, old state restores enabled writable RAM. Older binaries cannot faithfully restore this new latch; no physical hardware or battery-file migration certification. Reference: https://www.nesdev.org/wiki/INES_Mapper_018 . ADPCM expansion sound remains unimplemented.

## Verification

Clean final 55/55 ROM-free regression executables (new mapper18 test: four explicit volatile RAM geometries, four protection states, register aliases, state roundtrip, legacy byte migration, four IRQ widths). Final 6,000-frame AccuracyCoin SHA-256 5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1 exactly matches 147/147 reference. Other external diagnostic entries unchanged; no full external resweep.

22 deferred MMC3 CP010 runs (all completed), 19 CP010/CP011 paired mapper18 images, three CP011 MMC3 controls. All 63 runs exited zero, 41 distinct exact-hash images, 21/22 paired samples matched in full, changed sampled output: Magic John (J).nes. Each previously inconclusive mapper18 image reaches expected title/stage in both builds; no commercial hardware-caused fix proven. Explicit PAL for European names; repeated Start pulses, 1800 frames MMC3, 1200 mapper18. All 15 previously passing mapper18 images retain recognizable milestones. All 19 counted primary mapper18 entries now PASS, not gameplay or audio certification. CP010 probe SHA-256 16c44282ca4dc9b5f8e64987bb5d7898f03924dacb68d87214bd626a53fb2496; CP011 probe f8f46fc42879984763e1de976fca2d1702e2274ac2f9cf4610a3d3236fe17816; mapper18 input archive SHA-256 0825d725c3bec11b55634cd39b07e0ead88fc948cd28018cbf911da8dbd151e8.

Primary 5372 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 413 INCONCLUSIVE = 5853 (91.78%); 481 unresolved primary. Excluded unchanged 1447 unresolved. 26 verification gains (22 MMC3, 4 mapper18). No game ROM, BIOS or raw commercial frames included. Documentation audit reconciles all 10783 commercial hashes and 310 diagnostic entries. No GUI, full gameplay or physical hardware acceptance.
