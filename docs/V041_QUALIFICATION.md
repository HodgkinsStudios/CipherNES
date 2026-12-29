# v0.4.1 qualification

December 29, 2026 · Linux x86-64 source update. The standard v0.4.0 pre-release remains available; no new release or tag is created.

| Test | Result | Scope |
|---|---:|---|
| AccuracyCoin NTSC strict | 147/147 | Actual matching ROM, 6,000 frames |
| AccuracyCoin NTSC Compatibility Mode enabled, unlisted identity | 147/147 | Exact canonical final framebuffer, same original |
| Default portable-LTO AccuracyCoin | 147/147 in both modes | Fresh ordinary default `build_ubuntu.sh` configuration and actual 6,000-frame repeats |
| ROM-free native regressions | 176/176 | Ordinary non-LTO C++17 build; seven separately scoped/original-fixture tests excluded |
| Desktop workspace | 172/172 | SDL dummy video/audio |
| Desktop controls | 24/24 | SDL dummy video/audio |
| Arcade UI | 25/25 | Synthetic inputs |
| Extended-input UI | 37/37 | Synthetic inputs |
| Power Pad | 16/16 | Synthetic inputs |
| Family BASIC | 29/29 | Synthetic inputs |
| Game library | 33/33 | Includes exact loader-failure, HWI and unverified lookup tests |
| NSF library | 11/11 | Synthetic fixtures |

The workspace script also passed controller, NSF, TAS, VS input, SDL runtime, runtime storage and artwork checks. Game Genie firmware-dependent UI test was skipped. Native serialized state, mapper state and timeline checks are included in the 176-case suite. Physical monitor/controller/audio and specialized accessory acceptance remain distinct, and no new full ROM sweep or gameplay test is claimed.

- Original diagnostic SHA-256: `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.
- Actual strict and enabled-unlisted final native framebuffer SHA-256: `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f` (the exact previously qualified 147/147 result).
- Locally built non-LTO executable SHA-256: `a908e278e4300b9e4a18cb164aa748e0014ee9afcbbfb447a62a684c3f97b13b`. Default portable-LTO executable SHA-256: `14b0373641e769eb1968a5c25c966caead1f18cce1026b85adf819bcf9290bda`. These are verification identifiers, not distributed packages.
- [Native regression results](V041_NATIVE_REGRESSIONS.csv) · [AccuracyCoin results](V041_ACCURACY_RESULTS.json) · [Compatibility follow-up evidence](COMPATIBILITY_FOLLOWUP_RESULTS.csv).

## Reproduction

`CIPHERNES_LTO=0 ./build_ubuntu.sh`, `tests/build_all_regressions.sh`, `tests/run_workspace_ui_checks.sh`, `tests/run_library_checks.sh`. Supply only legitimately available original external diagnostic images for the [AccuracyCoin harness](../tests/accuracy/README.md). Re-run `scripts/verify_release_docs.py` and `scripts/verify_startup_register.py` to reconcile the documentation and identity tables.
