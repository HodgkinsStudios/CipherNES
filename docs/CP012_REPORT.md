# CipherNES CP012 — local post-release development

Restored CP011 only, SHA-256 `35f448ac51b84437eb2b665fd67119dca2689c38b974a27c2100210d943618d9`; archive integrity and clean extraction verified. Version 1.2.2 retained; no GitHub writes.

## Implementation

NROM explicit NES 2.0 volatile CHR RAM sizes (no CHR ROM/NVRAM): absent memory, physical aliases, fixed-aperture rejection above 8 KiB, save-state geometry normalization. Legacy iNES and CHR ROM paths remain. Old oversized states retain low prefix; conflicting alias values cannot be reconstructed. CHR NVRAM persistence and physical open-bus verification remain outside this change. References in ARCHITECTURE.md. New regression fails on CP011 (assertion, exit 134) and passes on candidate; eight geometries, absent memory, mirrors, ROM writes, legacy-state migration and oversized rejection covered.

## Verification

Clean baseline and candidate non-LTO Linux builds. All 56 candidate ROM-free regression executables built with assertions enabled and run in isolated directories. Both 6,000-frame AccuracyCoin native output hashes exactly match historical 147/147 reference: `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`; ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`. Mapper28 test28 #2 remains FAIL; 360-frame framebuffer hash `a121a059de70d26791d8468c87fb3c43f40d7c03ac387aaf1f467b5f439690d6` matches historical failure. All 310 external diagnostic verdicts unchanged; no full external resweep.

NROM input archive SHA-256 `2dccf8a2b33145fc4edd3e64a094368eca4b819111788c4830f94dd823cb3827`; all 119 original problem ROM SHA-256s independently matched. 143 attempts: 24 CP011 controls and 119 CP012, 142 exit zero and one reproduced truncated payload (Mario 2001). Each 720 frames, repeated Start pulses, explicit PAL for European/PAL labels, samples every 60 frames. All 24 paired hashes identical. CP011 probe SHA-256 `f8f46fc42879984763e1de976fca2d1702e2274ac2f9cf4610a3d3236fe17816`; candidate `a376a3da854fc2453dd4ef20cec466948c1550d6b6ebf830cff09bac674f7dea`. Three clear demo/test startup equivalents promoted: Blocks Demo by Abonetochew, Motion Demo, NES Test Cart (not full diagnostic certification). No demonstrated commercial hardware-caused fix; these are verification gains. Ambiguous demos, graphics failures, VS player 2 modes, copier conversions and mismatched titles retained; 116 unresolved NROM entries (105 inconclusive, 10 graphics, one load). No screenshots or ROMs distributed. No GUI, battery migration, full gameplay or physical hardware certification.

Primary 5375 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 410 INCONCLUSIVE = 5853 (91.83%); 478 unresolved primary. Excluded unchanged, 1447 unresolved. Next: MMC3 126 unresolved, long-intro Kabuki and King's Quest, Namco conversions, Hiryuu no Ken reference and test28 #2. No speculative overrides.
