<a id="ciphernes-startup014-mapper-193-startup-and-nine-verified-cold-cpu-locks"></a>
# Mapper 193 startup and nine verified cold CPU locks

**10,054 PASS, 447 BAD_ROM, 282 unresolved** (10 graphics, 1 load, 271 inconclusive), of 10,783 exact originals.

## Mapper 193

An explicit NES 2.0 vertical name-table arrangement is now honored on Mapper 193 reset. Legacy inputs and the measured horizontal default are unchanged; guest mirrored latch writes still select either arrangement. State encoding retains the original byte layout. The changes apply to metadata and mapper behavior rather than a game or hash override.

The published Fighting Hero 1.1 file with correct header now displays its complete authentic title and advances to the first visible scene on ordinary Start, without a diagnostic write. Its native save/load round-trip passed. Twelve frames of the bad legacy input matched the old runtime exactly; it remains BAD because its container still has the independently demonstrated wrong mirroring. This does not add a false PASS for that input or claim full commercial playthrough.

The normal Ubuntu build and **119/119 assertion-enabled ROM-free cases** passed, as did a fresh exact **147/147 AccuracyCoin** sweep at all three final check frames. The new mapper test failed on the stock build as expected and passed on the candidate.

## Cold-lock cohort

Nine originals actually execute hardware-locking 6502 opcodes at cold boot on both tested RAM profiles: two Blaster Masters, Zhan Guo, Dragon Quest IV, Ultimate Stuntman, Jackie Chan, two RBI Baseball 2 variants, and Rockman 4. All have verified same-title controls with exact common informative PRG blocks and normal execution. A bad-input classification requires both the physical mechanism and evidence specific to the exact compared originals. Ikinari Musician is not adjudicated: its file locks, but the known Japanese comparator shares no sufficiently distinctive PRG blocks, so the claimed lineage was not established.

[Native and mapper evidence](ENGINE_VERIFICATION.json) · [Cold lock evidence](STARTUP014_JAM_PROOF.json)
