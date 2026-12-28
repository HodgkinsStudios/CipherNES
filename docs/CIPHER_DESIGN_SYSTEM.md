# Cipher Design System 1.0

Official shared product palette for the HodgkinsStudios Cipher series, established for the CipherNES v0.4 desktop. The brand accent is **Cipher Red `#D63B40`**. Dark is the reference appearance. The light and high-contrast variants preserve the red brand identity with context-appropriate contrast. Use these semantic tokens consistently across Cipher desktop interfaces.

## Colour tokens

| Role | Dark | Light | High contrast |
|---|---|---|---|
| surface | `#15171B` | `#F5F5F5` | `#000000` |
| panel | `#202329` | `#FFFFFF` | `#0C0C0C` |
| field | `#2A2E35` | `#FAFAFA` | `#141414` |
| border | `#3D414A` | `#D1D3D6` | `#919191` |
| text | `#F0F1F3` | `#252525` | `#FFFFFF` |
| secondary | `#AEB5C1` | `#555A60` | `#E6E6E6` |
| disabled | `#8C94A1` | `#73767A` | `#AFAFAF` |
| accent | `#D63B40` | `#B82D34` | `#E84D54` |
| selected | `#452B31` | `#F9E3E5` | `#57151D` |
| hover | `#30343C` | `#E9EDF2` | `#313131` |
| success | `#76B88B` | `#227046` | `#84FF97` |
| danger | `#FF7E80` | `#A52F2F` | `#FF8C8C` |
| warning | `#EBBB74` | `#8B5C19` | `#FFDD6F` |

The machine-readable source is [CIPHER_PALETTE.json](CIPHER_PALETTE.json). CipherNES implements these values in `CipherNES_Ubuntu/ui/DesktopStyle.h`. A palette verification test compares every role to the implementation. The console's own video colours, raw screenshots, box art and brand logo are not recoloured.

## Usage

- Use surface for the application background; panel for the sidebar, cards and dialogs; field for input and neutral buttons.
- Text is for primary content, secondary for supporting information, disabled for unavailable commands.
- Accent denotes the current selection, primary action and favourited state. Selected is a restrained tinted background. Hover never replaces explicit selection.
- Success, danger and warning are semantic, not decorative. Include a human-readable label or other state indicator, not colour alone.
- Use the light accent on light surfaces; use high-contrast tokens when the user enables that setting.
- Keep game artwork in its original aspect ratio and give controls predictable positions.

See [interface guidelines](CIPHER_UI_GUIDELINES.md) and [components](CIPHER_UI_COMPONENTS.md).
