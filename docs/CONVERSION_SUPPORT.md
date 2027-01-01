<a id="cartridge-conversion-development--cp121-132-dev"></a>
# Cartridge conversion development (1.3.2-dev)

Restored exclusively from CP120 v1.3.1 source ZIP SHA-256 `3e7a77d74ad2ea1f1dd97f34b2e8e8d4d28e04b6ebfcc6f3db727d1e707dd975`.

## Implemented

- Mapper 40 (NTDEC 2722): fixed 8 KiB PRG windows, switchable $C000 page, CPU-clocked 4096-cycle IRQ, CHR mapping, reset and state. Submapper 1 not implemented. IRQ repeat/rearm details still require physical validation.
- Mapper 103: 128 KiB PRG, two independently addressable RAM windows with write-through even when ROM visible, bank-select and mirroring, soft-reset preservation, 16 KiB work RAM, CHR RAM, state.
- Mapper 108 variants 1–4: board-specific register ranges and PRG/CHR mapping, legacy submapper inference based on CHR size/type and mirroring, explicit NES 2.0 submapper precedence, state. Unsupported submapper/geometry rejected instead of silently mapping to another PCB.
- Loader reports exact 512-byte shortfall when trainer flag is set, without stripping the bit, inventing RAM bytes, or repairing incomplete images. Added fixture for exact shortfall and a one-byte shortfall negative test.
- Added `tests/fds_conversion_board_test.cpp`, and `tests/accuracy/conversion_cohort_audit.py` (read-only SHA-256 input validation, header geometry, missing-trainer evidence, same-title payload comparisons, optional BIOS comparison). All implementation work uses documented board behavior rather than title-based overrides.

References: [mapper 40](https://www.nesdev.org/wiki/INES_Mapper_040), [mapper 103](https://www.nesdev.org/wiki/INES_Mapper_103), [mapper 108](https://www.nesdev.org/wiki/INES_Mapper_108). Synthetic tests do not establish commercial ROM or physical-board compatibility.

## Exact-identity investigation

The filename labels `hM04` and `FDS Hack` select a diagnostic cohort only. There are 81 hM04 entries (28 PASS, 20 graphics failures, 16 inconclusive, 11 load failures, 6 BAD_ROM) and 11 FDS Hack entries (1 PASS, 5 graphics failures, 5 inconclusive). The two sets do not overlap. From the owner's original mapper 0/3/4 archives, 90/92 identities were located and hash checked. 84 non-BAD_ROM images were attempted for 600 frames with Start held on frames 301–305; 73 reached 600 frames, 11 were rejected, none crashed or timed out. Two identities (M0076-000002 and M0091-000001) require their own mapper archives. The six BAD_ROM images were not executed. No startup visual verdicts changed in this pass. See [cohort ledger](CONVERSION_COHORT_CP121.csv).

All 11 load rejections are exactly 512 bytes short of their trainer-bearing declarations. M0004-000717 (Gradius II) has PRG/CHR byte-identical to PASS M0004-000716, but the latter has an additional 512-byte trainer. The former has no extra bytes. Neither clearing a trainer flag nor copying a trainer from another ROM is an established fix. Preserve both files.

Nine unresolved FDS Hack images include a BIOS-like 8 KiB tail: eight have 8166/8192 matching bytes compared with the supplied disk BIOS; one has 7991/8192. Traces show repeated FDS disk-status polling, even though their headers advertise mapper 0 or 3. The tenth unresolved image, Super Mario Bros. 2, is distinct and vectors into the $6000 region. Do not assign undocumented conversion hardware based solely on filenames or BIOS similarity. Determine their actual loader format and disk/RAM payloads before adding any adapter. Native FDS emulation is not a substitute for a conversion cartridge.

The added mapper IDs are absent from the existing exact-identity register. Consequently the implementation expands supported hardware without establishing any additional PASS in that collection. Historical baseline: 9702/10783 PASS; 997 unresolved excluding 84 BAD_ROM.

## Reproduction

Run the new board test using the existing regression build script. For a local archive extraction organized as `<sha256>.nes`, run:

```sh
python3 tests/accuracy/conversion_cohort_audit.py --register docs/ROM_STATUS.csv --images /path/to/owner-extracted-images > conversion-audit.csv
```

Optional `--bios` takes an owner-supplied 8192-byte BIOS; `--runs` accepts the startup run TSV (identity, SHA-256, original verdict, exit code, sample count, filename). Output contains metadata only; never include ROM/BIOS bytes or raw captured commercial frames in source archives.

## Remaining priorities

1. Resolve original FDS hack container/loader semantics using observed I/O traces and authoritative format documentation; no speculative fake disk registers.
2. Investigate trainer-bearing hM04 conversions with complete payloads (including Namco-to-MMC3 conversions) using mapper register traces and passing original-board controls. Diagnose missing-trainer images separately.
3. Implement additional documented FDS conversion boards, verify originals where legitimately available, and retest before publishing any new commercial verdict.
4. Re-run full regression and AccuracyCoin gates after hardware changes; optimized LTO and physical hardware acceptance remain outstanding for this development pass.

<a id="cp122-development-v132-dev"></a>
## Cartridge conversion verification

- Added mapper 125 (LH32), 302 (KS7057), 305 (KS7031) and 306 (KS7016), including exact legacy UNIF board IDs, fixed and switchable PRG windows, CHR RAM, applicable work RAM, mirroring, reset and state. Geometry and UNIF-negative cases are covered by `kaiser_fds_conversion_test.cpp`. These new hardware mappers do not occur in the current commercial register; original converted game/PCB verification remains outstanding.
- Added historical software-emulator mapper 100 (independent PRG/CHR windows) for explicit trainer-bearing legacy iNES with CHR ROM. Unlike genuine MMC3, mode bits affect only an individual bank-data write. Automatic selection requires the exact SHA-256, image size and original header of 13 verified conversion images. No filename matching, no cartridge bytes changed; normal mapper 4 is untouched. Historical scanline IRQ timing is provisional, not a physical hardware claim. Earlier mapper-4 states for these 13 identities are incompatible with their new mapper identity; back up saves/states.
- Visually reviewed 18 completed experimental conversion trials and separately reran the interrupted nineteenth (Minelvaton Saga); only 13 conservative startup results selected. Each original was replayed under an unrelated filename with its automatic profile, 7/7 identical framebuffer samples (91/91 total), all 600 frames. See [exact verdict changes](CONVERSION_VERDICT_CHANGES_CP122.csv). 11 GRAPHICS_FAIL and two INCONCLUSIVE become PASS. Four of the 13 have bad-dump labels, retained independently. No full-game claim. Other candidates not promoted.
- Recovered the two previously unavailable original identities from mapper 76 and 91 archives and ran both 600 frames; no change to previous statuses. The [cohort ledger](CONVERSION_COHORT_CP122.csv) covers 92/92 verified identities and 86 non-BAD attempts cumulatively across CP121/122, not a new full-cohort sweep. The 11 non-BAD load failures are exactly 512 bytes short, but several have the exact complete trainer bytes of another same-title conversion; missing payload is therefore at least as plausible as missing trainer. Never clear the bit or invent missing content.
- Patched-BIOS FDS-hack subset: eight share the same 26 byte differences from the owner-supplied BIOS. Observed writes to $40FF and repeated $4032 polling point to a loader-specific protocol, not enough evidence for emulating it as a known physical conversion PCB. No speculative disk implementation. Super Mario Bros. 2 remains a separate case.
- CP122 cumulative compatibility 9715/10783 (90.10%); 984 active unresolved (102 graphics, 187 load, 695 inconclusive), 84 BAD_ROM. Historical 1.3.1 resweep preserved unchanged; CP122 changes separately recorded.
- Final non-LTO core/desktop relink and 95 regression executables passed; one MMC5 WRAM test initially failed when run in a reused directory with stale SRAM, then passed all eight groups in an isolated directory. Final AccuracyCoin 6000-frame exact reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. No fresh LTO, physical PCB, full commercial sweep or full gameplay acceptance.

References: [mapper 125](https://www.nesdev.org/wiki/INES_Mapper_125), [mapper 302](https://www.nesdev.org/wiki/NES_2.0_Mapper_302), [mapper 305](https://www.nesdev.org/wiki/NES_2.0_Mapper_305), [mapper 306](https://www.nesdev.org/wiki/NES_2.0_Mapper_306), [historical mapper 100](https://fileformats.org/code/firmware/nes/ines/mappers/).
