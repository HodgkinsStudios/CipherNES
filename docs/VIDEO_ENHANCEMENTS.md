# Video enhancements

## Custom RGB palette

Open **Preferences → Palette** (immediately after Video). Choose **Import palette (.pal)** and select a raw binary palette; the imported colors appear in a 64-swatch base-bank preview. **Use custom RGB palette** switches between the imported and built-in palette. Import automatically selects the custom palette. Settings persist locally in `CipherNES.cfg` and the installed `CustomPalette.pal`; the source file is no longer needed. An invalid file or canceled chooser leaves the installed palette unchanged.

| Format | Layout |
|---|---|
| 192 bytes | 64 contiguous R,G,B triplets, indices 0–63. The core's integer emphasis attenuation generates the other banks. |
| 1536 bytes | Eight contiguous 64-color RGB banks, emphasis bits 0–7 (R, G, B). Exact triplets are used. |

No header, alpha channel or text syntax is accepted. Grayscale masks the color index at the original output stage; PAL/Dendy retain their emphasis-pin mapping and PAL black border. Composite output, Vs. hardware palettes, VT03, the Game Genie menu and NSF playback retain their existing behavior. The separate paired Vs. interface is unchanged. A new custom presentation appears after the next complete frame; reset/state restore may temporarily show the canonical frame. Switching back is immediate on the normal live display; saved thumbnails and previously captured rewind images retain their recorded appearance.

The default canonical RGB framebuffer, PPU state, hardware timing, palette RAM, Zapper luminance and raw screenshots are unchanged. Display screenshots and normal video capture use the selected presentation. No ROM, state or TAS format changes are required. Additive core functions `ciphernes_set_custom_palette` and `ciphernes_get_rgb_presentation_framebuffer` expose the presentation; existing API signatures and the canonical `ciphernes_get_framebuffer` remain unchanged.
