# Extended input qualification — v0.3.8

The following results describe the extended-input implementation; the existing historical game and test-ROM ledgers retain their original scope.

## Verified results

| Qualification | Result |
| --- | --- |
| Original AccuracyCoin (6,000 frames, Start 301–305), strict and compatibility enabled/unlisted | 147/147 in each; exact same result RAM and RGB framebuffer as earlier baseline |
| Previously qualified in-scope native tests | 123/123 |
| New extended serial, state/bus, original synthetic 6502 guest, PS/2 protocol and PS/2 bus/state tests | 5/5; total native 128/128 |
| Separate generic host MIDI monitor | PASS (channels, program, split, sustain and silence) |
| Extended desktop UI input tests | 34/34 |
| Existing desktop / arcade / Power Pad UI | 24/24, 25/25, 16/16 |
| Actual original Vaus-test routes (normal NES pad, NES Vaus, Famicom Vaus) and PaddleTest3 | All 4 numeric traces exact against prior |
| Previous APU-only diagnostic tone checks 005, 006, 007, 008, 307 | 5/5 PCM hashes exact against the previously qualified candidate; direct SHA-256 streaming, no audio files distributed |

Core protocol suite: 535 assertions, 13/13 original generated 6502 guest reads, three direct PS/2 wiring modes with 15,159 independent command/framing/state checks. Actual $4016 OUT0/OUT2 and $4017 D0 bus integration, legacy v28–31 and optional v32 state restoration, PIN coexistence, invalid extension refusal, and PAL/Dendy SNES serial reads pass. The SDL tests used the actual app and SDL virtual gamepad/headless driver, not physical controllers.

- AccuracyCoin exact supplied ROM SHA256: 76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622.
- Result RAM SHA256: 41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e.
- Native framebuffer SHA256: ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f.

## Release-source verification

A clean v0.3.8 build passed all 136 tests in the configured ROM-free release regression set, including the 128-test peripheral qualification scope, the monitor and seven additional ROM-free hardware checks. Four tests requiring exact original external cartridge fixtures and three previously excluded checks are outside this configured suite. Both startup-sweep resume harnesses, runtime data/storage and the full 99 SDL checks also passed.

## Acceptance boundary

Conventional input pathways listed in [Extended input devices](EXTENDED_INPUT.md) are implemented and modeled/tested. Hardware-specific game or original peripheral fixtures for Miracle, Party Tap, SNES/clone mice and Hori were not available in the available test collection, so no commercial gameplay or electrical-equivalence claim is made for them. The original Miracle sound ASIC/sample library, exact Hyper Click corrupt-read output, and unreleased prototype electrical details remain incomplete; external raw MIDI is supported, internal tone monitor is generic. UM6578 integrated PS/2 $42 requires the enhanced SoC's own mouse/keyboard/interrupt hardware and is not a conventional NES controller connector. Combined clone keyboard features are separate. Only two actual Vaus diagnostics and five authored APU signals were re-run beyond AccuracyCoin; no new ROM/test classification was recorded.
