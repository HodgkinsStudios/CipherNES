# CipherNES documentation

**Current release: v1.2.2.1.** [Project home](../README.md) · [Downloads](https://github.com/HodgkinsStudios/CipherNES/releases/latest) · [Issue tracker](https://github.com/HodgkinsStudios/CipherNES/issues)

## Start here

| Guide | Contents |
| --- | --- |
| [User guide](USER_GUIDE.md) | Launching games and music, controls, menus, region settings, peripherals and data storage. |
| [Build and installation](BUILDING.md) | Dependencies, source builds, Code::Blocks, LTO and regression commands. |
| [Release notes](CHANGELOG.md) | Changes by release, including historical development notes. |
| [Game Genie](GAME_GENIE.md) | Optional firmware import, boot procedure, code handling and limitations. |

## Hardware and verification

| Reference | Contents |
| --- | --- |
| [Core architecture](ARCHITECTURE.md) | Native API, CPU/PPU/APU, cartridge boards, peripherals and accuracy boundaries. |
| [Accuracy](ACCURACY.md) | AccuracyCoin reference, external test-ROM outcomes and reproducibility. |
| [Compatibility](COMPATIBILITY.md) | 10,783 exact ROM identities, startup verdicts, mapper summaries and methodology. Use the raw view for the full table. |
| [Unresolved ROMs](PROBLEM_ROMS.md) | Primary and excluded problem entries; inconclusive is not a confirmed failure. |
| [Excluded dump-label index](DUMP_QUALITY.md) | Original hashes and verdicts for separately counted bad/overdump-labeled images. |
| [Peripheral acceptance](PERIPHERAL_ACCEPTANCE.md) | Scoped actual-cartridge tests and known limitations. |
| [Manual test checklist](MANUAL_TEST_CHECKLIST.md) | Historical manual acceptance procedure; not a certification of completion. |
| [Verification history](VERIFICATION_HISTORY.md) | Indexed checkpoint reports, exact-hash retests and control comparisons. |

## Machine-readable evidence

| Dataset | Coverage |
| --- | --- |
| [NTSC-focused diagnostic results](TEST_ROM_RESULTS.csv) | 292 entries |
| [PAL diagnostics](PAL_TEST_ROM_RESULTS.csv) | 16 entries, tested separately |
| [FDS diagnostics](FDS_TEST_ROM_RESULTS.csv) | 2 entries, BIOS required |
| [Load failure evidence](LOAD_FAILURE_EVIDENCE.tsv) | 18 primary load failures |
| [Game Genie firmware hashes](GAME_GENIE_FIRMWARE.csv) | Verified supported firmware identities |

Checkpoint report and CSV filenames remain stable for reproducibility. Historical counts refer to the version tested at that time; use the current accuracy and compatibility registers for release totals.

## Reading the results

AccuracyCoin (147/147) is an NTSC accuracy suite. ROM-free regression tests (60/60) exercise modeled hardware without external ROM files. Startup compatibility (5,460/5,853; 93.29%) establishes title/menu/equivalent behavior, not full gameplay. These measures are distinct. Results combine historical screening with targeted retests; excluded dump labels are not independent proof of corruption. See each reference for scope and limitations.

## Attribution

[MIT license](../LICENSE) · [Third-party notices](../THIRD_PARTY_NOTICES.md). The project does not distribute commercial ROMs or BIOS/firmware images.
