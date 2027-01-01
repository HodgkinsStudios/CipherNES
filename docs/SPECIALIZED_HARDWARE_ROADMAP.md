# Specialized hardware and compatibility boundaries

Strict NES/Famicom emulation is distinct from specialized console platforms, external accessories and nonphysical emulator host contexts. An exact optional startup-equivalent is not a strict PASS. An incomplete device or missing authentic prerequisite is not a damaged original. The current register preserves the actual classifications and all open cases. No external firmware or ROM is distributed.

[Strict hardware evidence](HARDWARE_INCOMPATIBLE.csv) · [Exact optional profiles](COMPATIBILITY_PROFILES.csv) · [Remaining cases](REMAINING_REMEDIATION_EVIDENCE.csv).

## PowerPak CF/FPGA flash cartridge

Bootloader waits for a distinct card manager; NSF modules have empty reset vectors. No functional flash-cart mode, authentic CF loader/FPGA/NSF media or fake readiness. [Menu/loader documentation](https://www.nesdev.org/wiki/PowerPak_Menu).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0002-001349 · Powerpak Boot Loader V1.00 (PD).nes | `43c3ac97a5f2be373750550b850140bb7d3a0f3c11590b5fb8cf0d93f72efe7c` | HARDWARE_INCOMPATIBLE |
| M0002-001350 · Powerpak Boot Loader V1.10 (PD).nes | `c89b80861654d4020bf33deac4a8bd3211fc9d091fc7c351a1ba800054a49842` | HARDWARE_INCOMPATIBLE |
| M0002-001351 · Powerpak Boot Loader V1.11 (PD).nes | `ed0b6625a077feaeb919c4cc1a9d78aaf6fd14fffe87fbf641b66a3eb3a90a66` | HARDWARE_INCOMPATIBLE |
| M0000-002602 · Powerpak NSF V1.20 (PD).nes | `1aab5a8c762dcf0618c237eb8f86322b8beee7ae0e93e9fe7a8729d66a0428e1` | HARDWARE_INCOMPATIBLE |
| M0000-002603 · Powerpak NSF V1.34 (PD).nes | `cf1b63a910f684cd73757a74d72a9d78aff8941524785f58973373057fc3657f` | HARDWARE_INCOMPATIBLE |

## Hotel-console motherboard

FamicomBox/FamicomStation slot selection, discrete RAM, lockout, timing and required authentic CIC/slot/media remain unsupported. [Hardware](https://www.nesdev.org/wiki/FamicomBox).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0000-002200 · FamicomBox (J) (Menu Cart) [!].nes | `39e92d423830667f5dbbf7bb886180654e9c4e4f77e716721c40cb6f68a8aaec` | HARDWARE_INCOMPATIBLE |
| M0000-002201 · FamicomStation (J) (Menu Cart) [!].nes | `7afa668bec61fab32aa9a6d6f20c099cfa2dc10c06b9fb7473a74d16a64f8a37` | HARDWARE_INCOMPATIBLE |

## Separate VT02/VT03/OneBus

Twenty exact opt-in profiles reach actual startup; see [profile evidence](VT02_QUALIFIED_STARTUPS.csv). Dedicated 4bpp/EVA/CGRAM startup has been tested for DreamGEAR75 and Sports69, including the selected SHARK title; no complete analog color, extra APU, peripheral or selected-game certification. Nonpower-of-two Slim Station original has a meaningful unmatched tail; no trimming or fabricated absent bytes. [Mapper 256](https://www.nesdev.org/wiki/NES_2.0_Mapper_256).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| SUNIF_UNKNOWN-000067 · 888888-in-1 (8 bit Slim Station, NEWPXP-DVT22-A PCB) (Unl) [U][!].unf | `7848608f4e9403b3114286747092bbc6971b4e4f0e8bb053aee9bb83963cc730` | HARDWARE_INCOMPATIBLE |

## DripGame onboard FPGA

Distinct onboard attribute RAM, PCM FIFOs, banking and IRQ are required. Not implemented or validated in this source; all four remain unresolved. [Mapper 284](https://www.nesdev.org/wiki/NES_2.0_Mapper_284).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| SUNIF_UNKNOWN-000081 · Drip for NES Ported by quietust (2006-08-16) (PD) [U].unf | `9bf93a3602892b246ff9cac5a49f1b6503bc4f5bce12c20538a34ae7a4767655` | LOAD_FAIL |
| SUNIF_UNKNOWN-000082 · Drip for NES Ported by quietust (2006-10) (PD) [U].unf | `cae75fcad537bdaea33bd3165004d44dbf16c49dbdef9b0982c6e97db6cc6aa6` | LOAD_FAIL |
| SUNIF_UNKNOWN-000083 · Drip for NES Ported by quietust (2006-12) (PD) [U].unf | `f1247cee155cd0e4eefae783605855ac1ac35b470d850de1e5b9bd70cebbe00f` | LOAD_FAIL |
| SUNIF_UNKNOWN-000084 · Drip for NES Ported by quietust (PD) [U].unf | `6cd1791c0d6ed993edb2a9fd81ef685b5b28631483eb71c0419e45bba354c5f1` | LOAD_FAIL |

## Historical RAINBOW512

Verified original PAL local startup, exact historical mapper3870 banking and bounded disconnected protocol. No real networking, complete ESP firmware or online gameplay claimed. [Author reference](https://github.com/sgadrat/fceux).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M3870-000001 · Super Tilt Bro. (PAL) (Network) (Prototype 1) (PD).nes | `00c624d0644a4f192dbd784e380bef726d64b20090e99a87da087e8e88782ad8` | PASS |
| M3870-000002 · Super Tilt Bro. (PAL) (Network) (Prototype 2) (PD).nes | `34ecb7252f839729e47b75a5f34e24ec35d770d77979d45a3c7c629d1b444459` | PASS |
| M3870-000003 · Super Tilt Bro. (PAL) (Network) (Prototype 3) (PD).nes | `e49a493b1c5de84d1b21d4b751178e313ff0514c3970e22d039ba948584a1f9f` | PASS |

## StudyBox cassette

Verified empty-media STUDYBOX title; dedicated memory and no-cassette startup supported. Authentic cassette, MCU and lesson reading/audio fidelity remain unverified.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0186-000001 · Study Box (J) [!].nes | `a1ab96cba2efd69da352f56159c8ef9841a45b04c98f77fa2fe5f5462d30a5ec` | PASS |

## 8-bit XMAS 2017 LCD cartridge

Verified ordinary TV menu/startup; distinct LCD content and exact physical LCD/LED behavior unverified. Complete matching 4 MiB original LCD source is needed; no data reconstructed.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0400-000001 · 8-bit Xmas 2017 (PD).nes | `6f78adef84902d9d0adf476a7c67645e1464ee3e04e4bd05550e8c28938deae5` | PASS |

## Konami Q-Ta/VRC5

Verified original Q-Ta adapter startup selections for four provided complete adapter/cartridge images; no entire educational program, physical adapter or full timing claim.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0547-000001 · Idemitsu - Space College - Kikenbutsu no Yasashii Butsuri to Kagaku (J) [!].nes | `2eebb924af62409cd8eac1724f4777a55f6912101e9ea9faf5637480f1d0dae6` | PASS |
| M0547-000002 · NHK Gakuen - Space School - Sansu 5 Nen (Jou) (J) [!].nes | `46bdf8ba5192484dba764109f1a992d9cab3d48773a9ab76470ea76cc6253830` | PASS |
| M0547-000003 · NHK Gakuen - Space School - Sansu 6 Nen (Ge) (J).nes | `dccfe53e7d30c86c3263c9cf24f926e1ace59ce24cc34ba6832f7b61798f4c76` | PASS |
| M0547-000004 · NHK Gakuen - Space School - Sansu 6 Nen (Jou) (J).nes | `81e14e90ad0809699b653b101d5fffeb41fddb4e3b50ac7ffd29f9969424abb4` | PASS |

## Souseiki Fammy

Strict hardware prerequisite; exact opt-in actual empty-intermediary utility title and prompted disk eject/selection status. Dedicated SRAM/latch behavior modeled; external cartridge and transfer/dumping modes unverified. [Board](https://github.com/edorfaus/souseiki-fammy-kicad/blob/main/analysis.txt).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| SFDS-000403 · Souseiki Fammy - ROM-QD for 256K+64K (JP).fds | `12d7ba32361b7476da84710ca2f986e2f94c48826246f94a91a21c262c11bba8` | HARDWARE_INCOMPATIBLE |

## Demo Boy II / Demo Vision

Experimental v0.4.2 development provides a separate linked Game Boy capture machine. Both exact archival firmware wrappers executed with the embedded MiloGB core, firmware-controlled bank swaps and real PPU-rendered capture. See [Demo Boy II evidence and limitations](DEMO_BOY_II.md). Physical timing remains unqualified; the ordinary NROM strict verdicts below are not changed by the specialized configuration.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0000-000377 · Demo Boy 2 [p1].nes | `f8f74803bd714a39f87713d47a0524a34469f42fb5b506211dc1f6d392ba5b0e` | INCONCLUSIVE |
| M0000-002130 · Demo Boy 2.nes | `ec282d2b34b84e000f7ec6753a5e39e58b00a4b5d876816d9d43f9e9e424ce13` | INCONCLUSIVE |

## Compilation-specific VRC4

Self-initializing archival variant [f1] exact opt-in verified title under documented launcher RAM gate; other extraction requires matching original SRAM CRC ABA5001B, not supplied. [Hardware analysis](https://forums.nesdev.org/viewtopic.php?t=19677).

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0023-000071 · Kid Dracula (UE) (Castlevania Anniversary Collection) [f1].nes | `6f3f483effe8f13ea496701e5fa88e46cf00284289b89130b48a74d4696dba99` | HARDWARE_INCOMPATIBLE |
| M0023-000072 · Kid Dracula (World) (Castlevania Anniversary Collection).nes | `da3981562721db98dbb306ccb9d22b49ce5f3be75f6a9be629298ef23f29df37` | INCONCLUSIVE |

## Modified PocketNES / Virtual Console host

Three Mini Mix extracts are strict HWI with guest opcode divergence/JAM and documented modified host CPU; no authentic host runtime available. Exact Ganbare Goemon VC host opcode semantics remain unproven; unresolved, not a BAD/HWI verdict.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0001-002877 · Bionic Commando (U) (Capcom Classics Mini Mix) [!].nes | `5c38e24ae0c7ce8b0447ddd87dbd06590159148c382a754cbb0c06245967dd42` | HARDWARE_INCOMPATIBLE |
| M0001-003531 · Strider (U) (Capcom Classics Mini Mix) [!].nes | `63bc32fcf4d36c5732edbcdf727b6aa31be8fbed8d8804b84a1fb16213c8de3f` | HARDWARE_INCOMPATIBLE |
| M0004-003149 · Mighty Final Fight (U) (Capcom Classics Mini Mix) [!].nes | `9434bc1353a42e34582af71987e07d0b497e5b7ef68bfa97f1b24ae76726df7a` | HARDWARE_INCOMPATIBLE |
| M0025-000030 · Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) (V1.1) (VC) [!].nes | `0f40e32f44976a6075b6e18859ed250f100df09ee2edb5801fe7d1d3d10180bd` | INCONCLUSIVE |

## Nonphysical graphics host

Actual strict guest rejects the open latch at mirrored PPU register $3005 because host signature cannot be driven by standard PPU hardware. Genuine host API unknown. No fake signature or display of appended art.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| M0000-002838 · Xtreme Graphics NES Demo (PD).nes | `4496303e2d45cd9f78d8bd00330c89fc8486962fba1ce391204ad58d9242f881` | HARDWARE_INCOMPATIBLE |

## Famicom Network Adapter

Exact 39 glyph requests, 12-bit index and 256-bit read sequence, establish HVC-035 device prerequisite. Authentic Kanji font and packet/adapter firmware needed. No external device, networking or transaction simulation claimed.

| Original identity | Complete SHA-256 | Strict verdict |
|---|---|---|
| SFDS-000336 · Nomura no Famicom Trade (Prototype).fds | `70950cc9a3386f6c9e5bc91b0f7786f7b8c15c0442e531367bdfc832d0818afb` | HARDWARE_INCOMPATIBLE |
