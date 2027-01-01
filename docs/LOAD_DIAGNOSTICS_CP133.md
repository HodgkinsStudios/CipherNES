<a id="cp133--structured-cartridge-load-diagnostics-and-complete-failure-audit"></a>
# Structured cartridge load diagnostics and complete failure audit

Parent CP132 SHA-256 `a6f052a191b0a6f1ff62b678702289e303c9a564f5cbf7aa28b40bb1bf08a2f1` verified against the recorded checksum. The audit was repeated from the verified CP132 baseline with reimplemented diagnostics and the available ROM archives. Version 1.3.2, API 24 (additive functions only), and save-state format 28 retained.

## Implementation

- `rom_load_diagnostic.h`: structured failure reason, effective mapper (unknown = 0xffffffff), actual effective image bytes, and required bytes when known. The reason concerns the last attempted **single-image** load, not the currently installed image.
- `ciphernes_get_last_rom_load_diagnostic` and `ciphernes_rom_load_code_text`: additive handle-local API for file and in-memory loads, including file/memory argument failures and invalid NSF loads. Success resets diagnostic; a failed replacement leaves the existing cart installed. No changes to accepted cartridge geometry, mapping or emulation logic. BIOS, board/geometry and unsupported mapper/combined-image failures are distinguished. Dedicated dual-system loader and ZIP preparation are outside this API's scope. Board/geometry is deliberately a broad fallback; exact console messages remain available. The byte counts describe the effective image after existing normalization, not always the original archive's length.
- Desktop file/in-memory error toast presents the core reason instead of only a generic failure. ZIP extraction errors retain their existing path. Physical UI not tested.
- `scripts/audit_load_failures.py`: read-only, SHA-256 matched raw iNES/NES2 size inspection and comparison to registered passing originals (exact header/prefix and complete stored payload). Does not use filename labels as evidence, repair files, or create new profiles. Raw-header geometry is not necessarily the effective normalized hardware geometry. Run on a privately extracted archive tree.
- `tests/load_diagnostic_probe.cpp`: replay exact original images against the core; `scripts/replay_load_diagnostics.py` maps the results to original stable IDs. `tests/cartridge_payload_test.cpp` adds diagnostic coverage without adding another regression executable.

## Evidence

10,008 distinct register identities found and verified in the available archives; all 187 current LOAD_FAIL entries were present. The audit compares against available PASS identities, not the full 10,783-image collection or an independent external cartridge database. No raw images are packaged.

| Core diagnostic | Count |
|---|---:|
| Truncated payload (code 3) | 140 |
| Trainer or payload exactly 512 bytes short (code 4) | 44 |
| Unsupported board/geometry (code 6) | 1 |
| Unsupported mapper (code 5) | 1 |
| Invalid header (code 2) | 1 |
| Total | 187 |

184/187 (98.40%) are size-short; 64 have an identical header and complete stored prefix matching at least one longer registered passing image. No exact full stored-payload match was found against available passing images. Prefix matches are strong truncation evidence, but not a licence to invent or transplant missing bytes, and are not automatically promoted to BAD_ROM; original identity/revision may not be established. All 187 were rejected by the actual final loader, with the exact hash and effective diagnostic recorded. No verdict changes; 9,750 PASS, 95 GRAPHICS_FAIL, 187 LOAD_FAIL, 667 INCONCLUSIVE, 84 BAD_ROM; 949 unresolved. No startup milestones newly established.

Three exceptions:

- `M0017-000005` Crawlin (PD) [b1]: header declares 64 PRG banks (1 MiB), mapper 17. The supported SMC PRG DRAM is 512 KiB. Original has 53 distinct 16 KiB banks of 64, and is not an exact repeated 16/32/64/128/256/512 KiB image. Do not just halve the size or implement invented 1 MiB hardware.
- `M0098-000002` Goonies, The (VS) [b2]: complete declared 64 KiB PRG + 64 KiB CHR, mapper 98 rejected; the available mapper-151 variants [b1], [o1], [o2] do not have identical stored payloads, and are INCONCLUSIVE. Investigate actual VS board evidence before a specific profile. No mapper-98 hardware claim.
- `SINVALID-000001` Home Alone 2 - Lost in New York (U) [b3]: 65,536-byte image with invalid iNES magic; four available passing mapper-4 counterparts have 262,160 or 262,288 bytes and no exact match of the candidate's bytes after offset 16. No safe repair inferred.

Future: independently verify exact families and missing-region evidence for 64 candidates, distinguish permanently damaged images from header anomalies, investigate remaining 120 size-short cases using additional metadata and alternate geometry, then return to known boot/graphics failures. No broad acceptance of malformed headers, automatic zero-padding, arbitrary trainer clearing or substitution of passing copies. The planned recovery database expansion is not complete; existing verified exact-image normalization remains in place.

## Verification

Fresh non-LTO native desktop build PASS; all 101 isolated ROM-free tests PASS with assertions enabled in test sources; extended structured diagnostic test PASS. AccuracyCoin fresh 6,000 NTSC frames, Start 301–305, audio drained; final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` matches the documented 147/147 reference exactly. Final release documentary consistency check performed. No full-collection emulation replay, full-game, LTO or physical desktop testing in CP133.

Evidence: [raw audit](CP133_LOAD_AUDIT.csv), [actual loader replay](CP133_LOADER_REPLAY.csv), [regressions](CP133_REGRESSION_RESULTS.csv).
