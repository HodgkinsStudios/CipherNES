# Video enhancements

## Custom RGB palette

Open **Preferences → Palette** (immediately after Video). Choose **Import palette (.pal)** and select a raw binary palette; the imported colors appear in a 64-swatch base-bank preview. **Use custom RGB palette** switches between the imported and built-in palette. Import automatically selects the custom palette. Settings persist locally in `CipherNES.cfg` and the installed `CustomPalette.pal`; the source file is no longer needed. An invalid file or canceled chooser leaves the installed palette unchanged.

| Format | Layout |
|---|---|
| 192 bytes | 64 contiguous R,G,B triplets, indices 0–63. The core's integer emphasis attenuation generates the other banks. |
| 1536 bytes | Eight contiguous 64-color RGB banks, emphasis bits 0–7 (R, G, B). Exact triplets are used. |

No header, alpha channel or text syntax is accepted. Grayscale masks the color index at the original output stage; PAL/Dendy retain their emphasis-pin mapping and PAL black border. Composite output, Vs. hardware palettes, VT03, the Game Genie menu and NSF playback retain their existing behavior. The separate paired Vs. interface is unchanged. A new custom presentation appears after the next complete frame; reset/state restore may temporarily show the canonical frame. Switching back is immediate on the normal live display; saved thumbnails and previously captured rewind images retain their recorded appearance.

The default canonical RGB framebuffer, PPU state, hardware timing, palette RAM, Zapper luminance and raw screenshots are unchanged. Display screenshots and normal video capture use the selected presentation. No ROM, state or TAS format changes are required. Additive core functions `ciphernes_set_custom_palette` and `ciphernes_get_rgb_presentation_framebuffer` expose the presentation; existing API signatures and the canonical `ciphernes_get_framebuffer` remain unchanged.

## Sprite-limit removal

Under **Preferences → Video**, immediately below the RGB/composite decoder controls, enable **Remove sprite limit (RGB)**. It is off by default, persists across sessions, and combines with custom RGB palettes. Turn it off for the original hardware appearance. The setting is suspended when composite or an unsupported loaded system is active; switching back to supported RGB restores the preference.

The physical NES can fetch eight sprites per scanline. Games that alternate which eight they submit may visibly flicker. CipherNES keeps all eight hardware lanes, their original evaluation and overflow/sprite-zero status, and all actual PPU bus accesses and mapper IRQ timing. The optional display path samples additional in-range OAM entries after the physical sprite fetch, reads their CHR through a passive mapping query, and draws up to 64 sprites in total. It respects OAM order, opaque hardware-sprite priority, sprite transparency, background priority, left-edge masking, right-edge clipping, 8×8/8×16 patterns, flips, grayscale/emphasis and the PAL border.

This is an RGB presentation approximation, not a different PPU or a universal flicker eliminator. Software that intentionally hides sprites, writes OAM/banks mid-scanline, or depends on abnormal evaluation or mapper-specific fetches may still flicker or display native results. The extra row is sampled at the end of the preceding sprite-fetch interval; the first visible line retains the native output. The enhancement skips abnormal hardware OAM latch ordering rather than inventing priority. Direct/generated CHR, fetch-dependent CHR, PPU read observers/latches (including MMC2/MMC4 and MMC5), VT03/OneBus, Vs., Game Genie menu, paired Vs. and NSF use native presentation. No additional electrical bus reads or latches occur.

Raw screenshots, the canonical framebuffer, light-gun luminance, compatibility classifications, native state formats and TAS inputs are unaffected. Display captures show the selected presentation, while saved or rewound images retain the appearance when captured. Enabling or restoring state requires a complete fresh frame before enhanced presentation is available. The additive core functions `ciphernes_enable_sprite_limit_removal` and `ciphernes_sprite_limit_removal_supported` control/query the optional RGB path.
