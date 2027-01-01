<a id="cp123--bandai-karaoke-studio-mapper-188"></a>
# Bandai Karaoke Studio mapper 188

Reference: [NESdev mapper 188](https://www.nesdev.org/wiki/INES_Mapper_188). No ROM-specific profiles, patches, or original ROM changes.

## Implementation

The existing mapper mapped fixed CHR RAM with the mixed-CHR flag; the cartridge loader actually allocates ordinary CHR RAM in the normal pattern backing. This discarded CHR writes and read zero. Map the fixed aperture directly. D0/D1 read active-low A/B, D2 reads host-supplied 1-bit ADC, D3–D7 retain CPU open bus; read-only peeks are non-mutating. The bank latch retains four address bits for a full 16-bank chip; known 128 KiB main / 256 KiB combined dumps retain eight-bank chip mirroring. Full 512 KiB geometry was exercised synthetically, not with original hardware; unusual intermediate sizes are not hardware-validated. Absent external ROM is open bus. Bus conflicts and mirroring remain wired. API 24 exposes presence and input, state v28 packs input in spare mapper-state bits and accepts v27. Legacy TAS is disabled because its format cannot store these lines.

The desktop provides virtual keys 7/8/9 only, not USB microphone capture or singing accuracy.

## Original ROM verification

Four SHA-256-verified original images previously showed solid blue; after the correction all display the title and readable song-selection menus. Baseline and final 1200-frame runs used the same controller sequence; repeated final 600-frame run matched all seven shared samples per image. The separate input probe compared idle and virtual-button runs of the original base image: frame 180 matched, frame 240 differed after A press. This demonstrates response, not complete singing/gameplay validation. Nine additional existing graphics failures remained unchanged (81/81 samples). See [ledger](PROBLEM_SWEEP_CP123.csv). No proprietary ROMs, BIOS or commercial framebuffer data included.
