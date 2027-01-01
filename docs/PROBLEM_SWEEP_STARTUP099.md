<a id="startup099-three-legacy-mapper-15-conversions-cartridge-ram-wiring"></a>
# Three legacy mapper-15 conversions: cartridge RAM wiring

On an ordinary K-1029/K-1030P mapper-15 circuit, CHR RAM is not writable in program modes 0 or 3, and no CPU work RAM is attached. The two supplied A Chinese Odyssey images require both work RAM and writes to otherwise locked graphics RAM; the supplied Mars Pocket Monsters Gold requires the graphics writes but not additional CPU RAM. These exact images start with those independently isolated properties, reaching the Chinese Odyssey selection screen and an explorable scene, or the Mars logo and introductory character dialogue, respectively. The published board description documents the historical incompatibility of mapper-15 conversions. This finding applies to the three files on documented K-1029 hardware, not the original titles on different boards, and is not a physical-console or full-playthrough claim.

Compatibility Mode remains off by default. Only a complete matching file length and SHA-256 can select one of three isolated and distinct save-state profiles. The two Odyssey variants get 8 KiB of volatile CPU work RAM plus writable CHR in all bank modes. The Mars game gets only writable CHR, never additional CPU RAM. Unrelated images and strict operation are unchanged. The preferences list shows each exception, with page navigation on smaller windows.

[Trace matrix, independent audiovisual hashes and controls](STARTUP099_PROOF.json).
