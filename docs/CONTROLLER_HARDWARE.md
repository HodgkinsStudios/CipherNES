# Home-console controller I/O

The System page offers three explicit controller connector models. Close the current ROM before selecting a different model. The selection is saved in the desktop configuration and applied to the next cold load. This is not a PPU revision selector or a promise to reproduce every analog characteristic of the console.

| Model | Controller I/O |
|---|---|
| NES-001 (default) | Retains the existing NES controller behavior and supported virtual expansion devices. |
| NES-101 (NTSC) | Top-loader connector behavior: $4016 D2 is undriven; $4017 D2 is grounded. |
| HVC-001 (NTSC) | Original Famicom hardwired pads; $4016 D3/D4 are undriven, D2 is the second pad's microphone, and controller 2 has no Start/Select buttons. |

The nondefault models are NTSC only. Region or accessory conflicts are rejected rather than silently disconnecting hardware. The original default remains unchanged for ordinary two-controller sessions.

## Four Score

Under **Input Configuration → Controllers**, choose **Connect Four Score (four pads)**. This represents one adapter spanning both physical controller connections, not two separate accessories. Choose Player 1, 2, 3 or 4 to remap that logical pad. Each can select its own host gamepad or keyboard. Auto assignment chooses available controllers without reusing one already assigned. A missing host device supplies neutral input; it does not simulate removing the guest adapter. Existing first- and second-player key bindings are retained, so assign distinct keys if using a single keyboard with multiple players.

Four Score is available with the supported NES models, with both standard ports connected and no incompatible accessories. It is not available with a hardwired Famicom. Use the Input Test page to inspect all four logical pads while gameplay is suspended. Disconnecting or reconnecting the adapter clears rewind history because the input topology has changed.

The guest reads a 24-bit serial packet from each port: first pad, extra pad, then the port signature (`$10` for port 1 and `$20` for port 2 in MSB-first representation). Reads after the packet return ones. The existing controller strobe and DMC-stealing clock behavior remain in use.

## Famicom microphone and unplugged ports

On HVC-001, select Controller 2 in Input Configuration. Map the **Microphone** contact to a keyboard key (default V); holding it asserts the digital microphone line and releasing it clears that line. It does not record or analyze sound from a physical microphone. On the supported NES models, choosing Disconnect produces a physically empty controller port rather than a connected controller with all buttons released. Unplugging a hardwired controller is unavailable.

## State and movie boundaries

Nondefault controller topology uses the controller-hardware state extension (v34) and retains the serial packets, the high-strobe latch state, logical extra-pad levels and microphone contact. Loading requires the same model and physical topology. The existing default state layouts are unchanged. Existing RAMBO-1 board state also remains represented in the nested body when used with the new controller extension.

TAS playback supports NES-001 standard or disconnected ports. Native projects and eligible imports distinguish an unplugged port from a connected neutral pad. Legacy CI does not specify topology. Recording and playback reject nondefault hardware instead of dropping extra inputs. Game Genie boot also requires default hardware. Four Score connection is unavailable during active movie recording/playback, AVI recording, or incompatible console sessions. These options model documented digital controller behavior; no physical host gamepad or audio hardware validation is implied.

See [New test progress](NEW_TEST_PROGRESS.md) for the exact supplied diagnostic identities and observed test results.
