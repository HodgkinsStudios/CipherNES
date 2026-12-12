# CP077 — desktop UI redesign

Version 1.2.3.1; core API 20; state format 23. Parent: CP076, SHA-256 `6bff343b30fc6afc40d38d649780c49641d979585bc2c8a0e5dee79d89299fca`. Parent archive, nested checksums and 789 source entries verified before editing. No GitHub changes.

## Implemented

- Six top-level menus and all 77 previous menu commands; keyboard menu navigation and shortcut reference.
- Neutral compact desktop styling, optional status bar, simple idle Open ROM, title updates and preserved display modes.
- Shared optional Cairo antialiased system-font renderer with bounded texture cache; bitmap fallback; no mandatory new link dependencies or bundled fonts. System appearance is resolved at launch (environment or optional GNOME GIO preference); manual light/dark persists.
- Seven preference categories, keyboard selection, shared settings behavior. Preferences apply immediately; region/IRQ are session-only pre-load choices. Controller configuration retains save/discard behavior, both ports, special actions, mat and peripheral support.
- Six NSF tabs, cheat and Game Genie interfaces, Family BASIC, cassette and other specialist panels restyled. Existing commands, audio, input and recording backends retained.
- Shared desktop style and screen components extracted; Code::Blocks updated. Existing in-window panels retained instead of native secondary windows. Full decomposition of main_ubuntu.cpp remains future work.
- Preview capture moved before SDL presentation; improved last-page NSF test for short lists. New reproducible synthetic fixtures and desktop UI tests.

## Verification

- Fresh non-LTO and LTO Linux builds; final frontend compiled for both, with fresh core objects. Desktop tests 18/18 on both. All 77 previous menu commands reachable.
- 65/65 assertion-enabled ROM-free regression executables from CP075 rerun successfully (not newly compiled in this pass).
- AccuracyCoin: exact CP076 6000-frame final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` in both builds, preserving reference 147/147. No raw frames included.
- SDL runtime, virtual controller, TAS branch, mat 16/16, BASIC/recorder 29/29, Game Genie 21/21, NSF 77/77 original diagnostic and 80/80 synthetic 12-track fixture. See CP077_UI_TESTS.log. Tests use Xvfb and dummy audio; physical devices/audio not verified.
- 188/188 core files byte-identical; five status/worklist CSVs identical to CP076. No reclassification. Primary 237 PASS/5 FAIL/50 UNVERIFIED; PAL 14/1/1; FDS 2/0/0. Commercial 9525 PASS, 116 GRAPHICS_FAIL, 191 LOAD_FAIL, 81 BAD_ROM, 870 INCONCLUSIVE (10783; 88.33%, historical). Full commercial, 308 differential, FDS and cross-version suite not rerun here.
- Short identical nestest Xvfb/dummy audio pacing smoke: 6 samples per build, median parent 100.027%, CP077 100.017% at target 100%. Final CP077 sample 92.828% near forced timeout; not a robust CPU/load benchmark or proof of performance parity. See CP077_PACING.log.
- Actual rendered screenshots: 900x650 minimum, 1100x760, 1366x768 and 1920x1080 captures. Physical high-DPI/4K, screen reader/accessibility, multiple window managers, fullscreen physical monitor and real hardware acceptance remain outstanding. No claim of full native OS widget integration. Minimum size remains 900x650. Some specialist layout geometry remains inherited; full layout rework and module split not complete.

## Reproduction

Use docs/BUILDING.md, tests/desktop_ui_fixtures.py, and the existing command-line test switches. Run each test in a fresh CIPHERNES_RUNTIME_DIR, SDL_AUDIODRIVER=dummy, with xvfb-run -a on headless Linux. Use authorized exact original diagnostics (not bundled):

- nestest.nes `f67d55fd6b3cf0bad1cc85f1df0d739c65b53e79cecb7fea8f77ec0eadab0004`
- GENIE.NES `d83046ef64bce4aad9c31fd38e4f7925be7a8f6262f634ed07246822967656d9`
- dnsf2_enginetest3.nsf `6099d8ce63bb764c04bc191096fd6f60bed422ad9a01bfacc5c79eb2b14ec267`
- Synthetic basic.nes `166c493ce9cd66f4620804322cd5fd460365116f05ca5c925dea67766771c56c`
- Synthetic many.nsf `85b08a430039cd0cdcc8818261a235edcb0df17d850727ab0fcf50accc642909`

Run --desktop-ui-test, --sdl-runtime-test, --controller-test, --power-pad-test nestest.nes, --family-basic-test basic.nes, --tas-branch-test nestest.nes, --game-genie-test GENIE.NES, --nsf-ui-test on each NSF. For next checkpoint prioritize remaining frontend acceptance and incremental architecture cleanup; retain diagnostic queue for subsequent accuracy work. No ROM, BIOS or font payload in archive.
