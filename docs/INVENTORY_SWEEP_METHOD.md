# Startup verification for the expanded inventory

A startup pass answers one question: **does this exact original reach an identifiable title, operating menu, gameplay scene or equivalent program interface in CipherNES?** It does not verify that a game can be completed, a diagnostic passes every assertion, music is accurate, or an original accessory works. A diagnostic can start correctly and then report a failed subtest. Its rendered result belongs in the observation, not in a stronger compatibility claim.

## Population and identity

The import added 5,120 distinct identities to a prior register of 10,783: 4,522 NES cartridge files, 113 UNIF files and 485 disk files. An additional 1,520 filenames map to already registered hashes and do not represent additional unique tests. Each test uses the complete original-file SHA-256, including any header. The file's size and SHA-256 are checked against the register before testing and checked again afterward. Images are not patched, reheadered or silently replaced. A folder or filename is not evidence of the mapper, board, region support or dump quality.

## Completed accessible sweep

The December 29, 2026 sweep tested 5,113 of the 5,120 newly cataloged originals on the unchanged v0.4.0 release. It recorded 4,448 startup passes (86.99% of those tested): 3,855 through passive release execution, 561 through independently matched controller routes, 29 through corroborated normal FDS side changes, and three through keyboard routes. Of the 665 remaining tested cases, 371 are inconclusive, 262 were rejected by the loader, and 32 show material graphics failures. Seven oversized UNIF originals could not be transferred for testing and remain UNVERIFIED. No previously recorded verdict was changed.

The 2,356 longer observations included the 262 independently repeated loader rejections. Of these loader errors, 167 identify unsupported board or ROM size, 87 unsupported mapper, four invalid header and four incomplete payload. These messages do not prove a bad original. The 19,003 sampled frames and 13,079 per-image distinct decoded screenshots were checked by exact SHA-256. Both source and executable were unchanged; any later remediation is separate.

## Frozen baseline and primary observation

- All original startup tests use the same v0.4.0 Linux executable, SHA-256 `3695edaf29ae961874dbb171aaeeea2d365164b309410143a201af18700ddb63`. No core fixes, cheats or per-ROM workarounds are applied during the inventory sweep.
- Run a cold launch in an isolated data directory with compatibility mode off, standard RGB output, no initial controller input and no previous save state. Capture the actual frontend at emulated frame 180 for a cartridge or 1,080 for a disk. Disk boot uses an owner-supplied 8 KiB FDS BIOS, not included in the project.
- Choose an applicable timing region from explicit NES 2.0, UNIF or legacy header data. When the header does not decide the region, use an unambiguous catalog designation, otherwise default to NTSC. Retain a separate capture when correcting a region inferred from a legacy name. Only the region-qualified observation supports the verdict.
- Record the original hash, region, frame, exit status, exact RGB hash and observed screen. A one-color screen is recorded as such, not as an emulator failure. An exact full-image match can transfer a title observation only between independently booted variants of the same title family. A similar filename, perceptual similarity, sound activity or advancing clock is insufficient.

## Later observations

If the early frame is insufficient, use a uniform longer run, not a one-off fix. Sample passive frames through 1,080 and then ordinary controller inputs: two Start pulses and Right+A. Record the route and later frames. The supplemental fixture uses the same core object files as the primary executable and requires exact equality against the production RGB at the early anchor; an unconfirmed match is not evidence for a verdict. Recapture a newly recognized passive title through the stock executable at its exact frame. Keep supplemental after-input and frontend-confirmed observations distinguishable.

A publisher logo, prerendered opening scene, ongoing disk load, device request or blank early sample is not a verified title. Record reproducible observed loader/graphics failures with their actual type. When the evidence cannot establish the cause, use **INCONCLUSIVE** rather than diagnosing hardware or labeling an original defective. Only independent affirmative evidence supports either **BAD_ROM** or **HARDWARE_INCOMPATIBLE**. Any subsequent remediation is separate from this frozen baseline.

## Records

- [Full SHA-256 register](ROM_STATUS.csv) and [compatibility tables](COMPATIBILITY.md)
- [Per-image observations](INVENTORY_SWEEP_PROGRESS.csv), including the visual milestone or remaining question
- [Unverified queue](ROM_UNVERIFIED.csv), [filename aliases](ROM_FILENAME_ALIASES.csv) and [problem register](ROM_PROBLEMS.csv)

ROMs, firmware, private storage details and downloaded artwork are not distributed with these records.

### How title evidence is qualified

A passive sample is taken by the unmodified release executable. If a title requires controller input, it is recorded separately: the release executable’s early framebuffer must match exactly, and two test programs using the same unchanged emulator core must reproduce the complete later framebuffer with normal controller inputs. A normal FDS side change is recorded only after the original shows the side request; two cold runs must agree on the complete set of sampled frames including the identified title. These controller and disk results establish a core startup milestone, not desktop interaction or physical gameplay. The per-original evidence specifies the route; one original contributes at most one pass.

[Follow-up observations](INVENTORY_FOLLOWUP_RESULTS.csv) list the observed symptom, exact original hash, timing region and remaining evidence needed. They do not establish defective dumps or hardware incompatibility. [Controller-dependent observations](INVENTORY_CONTROLLER_OBSERVATIONS.csv) document independently reproduced ordinary input routes. The canonical register counts each original once.

A separately labeled Family BASIC keyboard route uses the core’s ordinary expansion-keyboard interface. Only after the released executable’s initial full frame matches and two isolated cold runs agree on every sampled image can the interactive startup dialogue qualify. The operator entering a name and receiving an on-screen acknowledgement is evidence of the startup interface, not execution of that text as a BASIC program or a cassette test.

For introductions longer than the standard window, a no-input sequence samples the unchanged core through the release’s own test program. An identified title must then be independently reproduced at the same frame and region by the release executable before it is counted as a passive start.
