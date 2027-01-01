# Third-Party Notices

CipherNES-authored source and documentation are distributed under the MIT License in `LICENSE`. Separately attributed components are subject to their own notices; this license does not grant rights to the separately authored MiloGB component.

CipherNES was developed and validated using public NES hardware documentation plus independent test and reference projects. The public source repository deliberately includes no `TEST_ROMS/` directory, independent test-ROM binaries, third-party test runners or third-party diagnostic development tools; those remain outside release sources. The included ROM-free regression programs are project source, not bundled third-party ROMs. External ROM and diagnostic-tool licenses and redistribution rights have not been confirmed; they are not covered by the CipherNES MIT license. Review permissions before redistributing any external fixtures.

## AccuracyCoin / TriCNES

- AccuracyCoin, maintained by Chris "100th_Coin" Siebert, is used as an independent NES accuracy test suite.
- TriCNES, also by Chris Siebert, is MIT-licensed and was consulted as a timing reference for difficult PPU/APU/DMA behavior.
- Project: `https://github.com/100thCoin/AccuracyCoin`
- Reference emulator: `https://github.com/100thCoin/TriCNES`

## AprNes

AprNes was consulted as an additional behavioral reference while resolving DMC/DMA edge cases. Its repository is distributed under the WTFPL.

- Project: `https://github.com/erspicu/AprNes`

## NESdev

The NESdev Wiki and community documentation were used as hardware references for the Ricoh 2A03/2C02, cartridge mappers, Famicom Disk System, and related behavior, including NSF, NSF2, NSFe, expansion audio, PAL timing and Vaus protocols.

- Documentation: `https://www.nesdev.org/wiki/Nesdev_Wiki`

Third-party names and trademarks belong to their respective owners.

## Development test ROMs (optional developer fixtures)

For compatibility checks, the project used the independent NES test-ROM suite
maintained at https://github.com/christopherpow/nes-test-roms .
All ROM binaries, authorship and any licenses remain with their respective
authors. Possession of third-party test images is not an authorization to
redistribute them publicly. The normal ROM-free source and release ZIPs do
not bundle test ROMs or an FDS BIOS.

Legacy Bandai and Namco physical-board metadata: factual ROM payload CRC / PCB configuration records from nesrecomp-master/common/nes_known_dumps.inc, sourced there from Mesen2 MesenNesDB revision b9fa69ddc6d0. No emulator code imported.

Taito TC0690 factual board identity CRC records from the same NES 2.0 catalog; the independently catalogued 40C0AD47 geometry correction is documented at https://forums.nesdev.org/viewtopic.php?p=173262. Mapper implementation written in CipherNES; no external emulator code copied.

## CipherSMS desktop frontend

The native GTK chooser and desktop UI conventions were adapted from CipherSMS v0.4 source (MIT, Copyright © 2026 HodgkinsStudios).

## NSF playback verification

Game Music Emu was used as an independent playback comparison for the two multitrack NSF fixtures; no Game Music Emu library or code is bundled in CipherNES.

- Project: `https://github.com/libgme/game-music-emu`
- Format references: `https://www.nesdev.org/wiki/NSF`, `https://www.nesdev.org/wiki/NSF2`, `https://www.nesdev.org/wiki/NSFe`

## Optional desktop appearance runtime

The desktop frontend dynamically loads the host Cairo library for font rasterization and optionally host GIO to read the GNOME color-scheme setting. Neither library nor fonts are included in the CipherNES archives. The host system provides and licenses these components independently. CipherNES' desktop style and widget code is project source.

## v0.4.1 verification references

Independent comparison frames and behavior were obtained from [FCEUmm](https://github.com/libretro/libretro-fceumm) and publicly documented hardware references. No reference emulator binaries, source files, original ROMs, external firmware, recordings or captures are bundled. Historical RAINBOW cartridge documentation and source by [sgadrat](https://github.com/sgadrat/fceux) informed the independently implemented physical board and disconnected protocol. The VT02/VT03 address and palette model follows V.R. Technology data sheets and NESdev documentation; the fitted YUV phase/scale relation is credited to NewRisingSun and the [MAME VT PPU implementation](https://github.com/mamedev/mame/blob/master/src/devices/video/ppu2c0x_vt.cpp) (BSD-3-Clause source reference). Analog color is approximate; no MAME source file is distributed.

## Experimental MiloGB component (v0.4.2 development)

MiloGB 0.1.0 (DMG) by HodgkinsStudios, commit dc06867fc61a93c44d5c72746ca617fee6b82955, is embedded from the verified user-provided source. See [MiloGB](https://github.com/HodgkinsStudios/MiloGB) and [provenance](vendor/MiloGB/PROVENANCE.json). Copyright © HodgkinsStudios (Jacob Hodgkins). The copyright holder authorizes its inclusion in this public development repository. No project-wide upstream MiloGB license was supplied; the CipherNES MIT license does not separately license the vendored core. See the [component notice](vendor/MiloGB/NOTICE.md) for scope and additional redistribution terms.
