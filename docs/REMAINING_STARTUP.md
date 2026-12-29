# Remaining startup compatibility cases

Current source: v0.4.0. Historical startup records through STARTUP107 and the December 29, 2026 inventory sweep. The records below are cumulative title/menu or equivalent-startup evidence, not completed playthroughs. Exact original identity is the full SHA-256 in [the CSV](REMAINING_STARTUP.csv).

| Status | Images |
|---|---:|
| Verified regional startup | 14,547 |
| Proven bad originals | 633 |
| Hardware-incompatible (not strict passes) | 18 |
| Inconclusive (four historically deferred) | 399 |
| Graphics failure | 37 |
| Loader rejection | 262 |
| Evaluated total | 15,896 |
| Newly cataloged, UNVERIFIED | 7 |
| Full inventory | 15,903 |

The historical baseline had 10,096 default-NTSC starts. The additional inventory is tested using region-qualified settings. Optional exact-image profiles are off by default and do not count as strict passes. The 29 historically active cold-start cases (including three with supported normal-reset title routes) need independent evidence: a documented original loader/board startup, hardware capture or authenticated matching revision. Repeated software observations do not establish missing facts. Demo Boy II is separately deferred until linked Game Boy display/capture hardware is supported. Three exact Pro Action Replay firmware revisions are also deferred as optional accessory support. The standalone Chris Covell Game Genie Decoder remains active/unresolved.

See [hardware-incompatible records](HARDWARE_INCOMPATIBLE.csv), [full register](ROM_STATUS.csv), and [exact unresolved worklist](REMAINING_STARTUP.csv).

The additional sweep tested all 5,113 transferable originals; the seven untested UNIF entries are tracked separately and not counted as unresolved tested cases.

## Current work queue

| Evidence/work status | Count |
|---|---:|
| Active cold-start unresolved, no qualified standard-reset route | 26 |
| Active cold-start unresolved, standard soft-reset title route verified | 3 |
| Deferred Pro Action Replay accessory revisions | 3 |
| Deferred Demo Boy II kiosk | 1 |
| Additional sweep cases pending resolution | 665 |
| Total unresolved | 698 |

## Historical outstanding originals

### M0000-000356 — Crap Demo Shooter by Jandar (PD).nes

**GRAPHICS_FAIL** — open

STARTUP103: The unmodified file and anonymous memory loads produce the same flat gray screen across two input routes, also observed on the SDL frontend. The original cartridge has a definite ship tile: an isolated legacy-rendering experiment displays its exact 26 colored pixels and proves the entire 52-pixel controller-driven movement difference between two positions. Normal startup does not display that player. The two video-enable writes occur only about 23 and 29 CPU clocks after reset, before a synchronized NTSC NES-001 accepts them; this cold-reset condition is not claimed for every console or warm reset. Not a bad ROM, a shipped workaround, or a physical-console test.

**Next evidence:** On an appropriate console distinguish CPU-only and simultaneous reset. Check for an actual movable ship, not background flecks. No working-cartridge or universally incompatible verdict without evidence.

### M0000-000377 — Demo Boy 2 [p1].nes

**INCONCLUSIVE** — deferred kiosk

STARTUP064 USER-DEFERRED_DEVICE: Valid, independently hash-matched Nintendo Demo Boy II kiosk firmware. Requires the specialized linked Game Boy video capture hardware; do not include in actionable CipherNES ROM fixes. Revisit separately after CipherGB_GBC accuracy improves and Jacob reopens it. Not a BAD ROM or a boot PASS.

**Next evidence:** Leave for later. Requires external Game Boy display/capture hardware; do not implement or mark bad.

### M0000-000634 — Game Genie Decoder by Chris Covell (PD).nes

**INCONCLUSIVE** — open

Both emulator cores show a green field, not a recognizable interface. A 2014 first-hand observer reported a green-screen startup on a PowerPak + NES; the tested hash/setup were not supplied.

**Next evidence:** A primary-source capture of the intended first display plus the exact binary checksum and whether the console, cartridge and reset setup match. Do not investigate any attached game or code input.

### M0000-000771 — Jajamaru Gekimaden - Maboroshi no Kinmajou (J) [hFFE].nes

**INCONCLUSIVE** — open

Unrelated archival bytes positively identified: 14/16 exact 8-KiB banks in a 128-KiB region from a separate Dragon Quest IV control. That does not show those bytes displaced required data.

**Next evidence:** Authenticated matching copier-format release and its matching startup helper/disk layout. A different catalog variant or footer witness cannot establish what bytes this release needs.

### M0000-001102 — Mouser (Beta 1.0) (PD).nes

**GRAPHICS_FAIL** — open

STARTUP075: The exact original program’s own video requests spell MOUSER BETA and TONY YOUNG when interpreted as a logical tile plane, but normal cartridge-file and anonymous-memory runs across both cold RAM profiles never display that recognizable result. Of 1,104 transfers, 895 occur on visible or prerender scanlines during rendering; the picture is not retried. The independent renderer also missed the title. This is a startup graphics mismatch, not proof of a bad dump or a reason for a game-specific fix.

**Next evidence:** Use exact-image original-console footage showing cold and warm reset, or author-supplied expected behavior. Active-render writes already quantified; do not relax the PPU globally or assume all reset conditions.

### M0000-001220 — PasoFami Demo 2 (TwinBee) (PD).nes

**GRAPHICS_FAIL** — open

STARTUP075: Sprites animate, but the exact TwinBee demonstration’s intended landscape is visibly scrambled in unmodified native execution. Ordinary file and anonymous-memory boot runs agree through 180 frames; 1,917 of 2,080 requested background writes occur during rendering. Across reviewed samples 762 of 960 nametable tiles and 57 of 64 attributes differ from the coherent offline interpretation of requested transfers. The latter is a diagnostic reference, not a successful boot or proof of defective bytes.

**Next evidence:** Use exact-image original-console footage showing cold and warm reset, or author-supplied expected behavior. Active-render writes already quantified; do not relax the PPU globally or assume all reset conditions.

### M0000-001290 — Pro Action Replay (E) [!].nes

**INCONCLUSIVE** — deferred accessory firmware

User-deferred optional accessory firmware. No implementation, testing, bad-dump finding, hardware-incompatibility classification or PASS claimed.

**Resume condition:** Optional Pro Action Replay accessory support is undertaken; then establish its original device/host setup and documented startup display. Not part of active cartridge startup work.

### M0000-001291 — Pro Action Replay (No Cart Present) (U) [!].nes

**INCONCLUSIVE** — deferred accessory firmware

User-deferred optional accessory firmware. No implementation, testing, bad-dump finding, hardware-incompatibility classification or PASS claimed.

**Resume condition:** Optional Pro Action Replay accessory support is undertaken; then establish its original device/host setup and documented startup display. Not part of active cartridge startup work.

### M0000-001292 — Pro Action Replay (Rev B) (U) [!].nes

**INCONCLUSIVE** — deferred accessory firmware

User-deferred optional accessory firmware. No implementation, testing, bad-dump finding, hardware-incompatibility classification or PASS claimed.

**Resume condition:** Optional Pro Action Replay accessory support is undertaken; then establish its original device/host setup and documented startup display. Not part of active cartridge startup work.

### M0000-001376 — Saiyuuki World 2 - Tenjoukai no Majin (J) [hFFE][p2].nes

**INCONCLUSIVE** — open

Unrelated archival bytes positively identified: 15/16 exact 8-KiB banks in a 128-KiB region from a separate Dragon Ball Z control. That does not show those bytes displaced required data.

**Next evidence:** Authenticated matching copier-format release and its matching startup helper/disk layout. A different catalog variant or footer witness cannot establish what bytes this release needs.

### M0000-001763 — Unknown Demo (PD).nes

**GRAPHICS_FAIL** — open

STARTUP074: A read-only interpretation of the supplied program’s exact intended video writes produces a coherent Mario-style DEMO / WORLD 1-1 / TIME overlay, clouds, bricks and foreground. The exact normal NTSC, PAL and Dendy executions instead have materially corrupted backgrounds; PAL becomes static, while Dendy continues corrupted movement and audio. Native traces count 11,924 of 14,036 requested data writes during active display. Various cold phases alter the corruption but never yield the actual expected startup. The reconstructed image is not an actual boot, a claim of original title ownership, a workaround, or proof of a bad dump.

**Next evidence:** Use exact-image original-console footage showing cold and warm reset, or author-supplied expected behavior. Active-render writes already quantified; do not relax the PPU globally or assume all reset conditions.

### M0001-002136 — Scroll Demo (PD).nes

**INCONCLUSIVE** — open

With all-zero CPU RAM, directional input changes matched 21/26 times in each core; setting only reference-equivalent initial nametable bytes made all 50 post-initialization captures match. Normal strict startup not promoted.

**Next evidence:** Documented or measured reset RAM for the intended device, or explicit policy to separately report conditional startup, not as a strict pass.

### M0001-002280 — Sonic 3D Blast 6 [p1].nes

**INCONCLUSIVE** — open

No terminal CPU state reported in the archived bounded normal test. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 1 and exact supplied 524304-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0001-002331 — Super Chinese 2 - Dragon Kid (J) [hFFE].nes

**INCONCLUSIVE** — open

Entire catalogued Bung L146 body matches. STARTUP104 selects documented 561.1 with no guest byte change; 16 sampled images through 3,000 frames stay solid on original and canonical file and normal memory routes.

**Next evidence:** Original documented/measured Bung loader handoff of audio-frame IRQ state for L146, with a recognizable title on stock hardware. FDS BIOS init in a different stage is not sufficient.

### M0001-002515 — Time Conquest (Hack).nes

**GRAPHICS_FAIL** — open

STARTUP083: Three independent strict startup routes reached 3,000 frames: normal automatic file loading with no input and repeated Start/A, and zero-RAM memory loading with repeated input. The authored opening text is invisible in all three; input eventually produces scrambled colored bands, not a readable menu. The unchanged guest contains the opening story and Start Quest text. Only an isolated alternate rendering-write test reproduced the authored opening words, confirming a graphics failure in strict emulation rather than a blank game. It is not proven defective or hardware-incompatible, and no workaround ships.

**Next evidence:** Use exact-image original-console footage showing cold and warm reset, or author-supplied expected behavior. Active-render writes already quantified; do not relax the PPU globally or assume all reset conditions.

### M0004-000871 — Jewelry Multi Cart [p1].nes

**INCONCLUSIVE** — open

Complete PRG and CHR match R192 component hashes and a separately recognized small game is present. The original wrapper/helper geometry is not established.

**Next evidence:** Trusted specimen or packaging/layout description for this exact wrapper, including where the helper resides. Do not substitute the small embedded game for the menu.

### M0006-000050 — Gryzor (J) [hM06].nes

**INCONCLUSIVE** — open

Prior diagnostic evidence preserved; this original is not a shipping profile, strict pass, BAD, or HWI verdict.

**Next evidence:** No repeat or reframing of the held verdict. Independent authenticated exact physical board/boot record would be new input.

### M0008-000001 — Doraemon (J) [h2].nes

**INCONCLUSIVE** — normal soft reset required (active cold-start case)

Exact image boots only under particular startup assumptions in CipherNES. A separate core reproduced mapper-8 zero-RAM output vs its retail comparison at all 26 samples. The two mapper-15 files did not reproduce that success in the reference core.

**Qualified standard-reset route:** wait 60–600 emulated frames and use Soft Reset (F2) with Compatibility Mode OFF and Automatic RAM. Exact title verified; ordinary cold boot remains unresolved. [STARTUP105 evidence](PROBLEM_SWEEP_STARTUP105.md).

**Next evidence:** Physical cold/warm capture on the stated board with ROM checksum, RAM initialization evidence, and actual title. Distinguish mapper-8 from each mapper-15 restatement; an archive footer is not proof the program is bad.

### M0015-000020 — Doraemon (J) [hM15].nes

**INCONCLUSIVE** — normal soft reset required (active cold-start case)

Exact image boots only under particular startup assumptions in CipherNES. A separate core reproduced mapper-8 zero-RAM output vs its retail comparison at all 26 samples. The two mapper-15 files did not reproduce that success in the reference core.

**Qualified standard-reset route:** wait 60–600 emulated frames and use Soft Reset (F2) with Compatibility Mode OFF and Automatic RAM. Exact title verified; ordinary cold boot remains unresolved. [STARTUP105 evidence](PROBLEM_SWEEP_STARTUP105.md).

**Next evidence:** Physical cold/warm capture on the stated board with ROM checksum, RAM initialization evidence, and actual title. Distinguish mapper-8 from each mapper-15 restatement; an archive footer is not proof the program is bad.

### M0015-000021 — Doraemon (J) [hM15][T+Eng1.1_Neokid].nes

**INCONCLUSIVE** — normal soft reset required (active cold-start case)

Exact image boots only under particular startup assumptions in CipherNES. A separate core reproduced mapper-8 zero-RAM output vs its retail comparison at all 26 samples. The two mapper-15 files did not reproduce that success in the reference core.

**Qualified standard-reset route:** wait 60–600 emulated frames and use Soft Reset (F2) with Compatibility Mode OFF and Automatic RAM. Exact title verified; ordinary cold boot remains unresolved. [STARTUP105 evidence](PROBLEM_SWEEP_STARTUP105.md).

**Next evidence:** Physical cold/warm capture on the stated board with ROM checksum, RAM initialization evidence, and actual title. Distinguish mapper-8 from each mapper-15 restatement; an archive footer is not proof the program is bad.

### M0017-000019 — Famicom Jump II - Saikyou no 7 Nin (J) [hFFE].nes

**INCONCLUSIVE** — open

Alternate archival layout plus nonzero/FF external WRAM reproduces four control frames exactly; normal header and zeroed WRAM do not. Two archives share the measured behavior.

**Next evidence:** Evidence of the actual SM8011 disk loader and original Super Magic Card 4M startup WRAM/carry-over for this exact payload.

### M0017-000020 — Famicom Jump II - Saikyou no 7 Nin (J) [hFFE][a1].nes

**INCONCLUSIVE** — open

Alternate archival layout plus nonzero/FF external WRAM reproduces four control frames exactly; normal header and zeroed WRAM do not. Two archives share the measured behavior.

**Next evidence:** Evidence of the actual SM8011 disk loader and original Super Magic Card 4M startup WRAM/carry-over for this exact payload.

### M0017-000023 — Gozonji - Yaji Kita Chin Douchuu (J) [hFFE].nes

**INCONCLUSIVE** — open

Experimental arrangement matches retail start sequence at all eight samples from frame 1050 through 3000. Strict boot is not that software experiment; intended title differs by 690 footer pixels.

**Next evidence:** Original device identification and loader entry convention for the exact noncatalogued helper. Known F6013 release has different helper/program; same CHR is insufficient.

### M0074-000003 — Ji Jia Zhan Shi (As) [b1].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 60. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 74 and exact supplied 786448-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0090-000006 — Mortal Kombat 4 [p1][b2].nes

**INCONCLUSIVE** — open

No terminal CPU state reported in the archived bounded normal test. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 90 and exact supplied 655376-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0187-000002 — Sonic 3D Blast 6 (Unl) [h1].nes

**INCONCLUSIVE** — open

No terminal CPU state reported in the archived bounded normal test. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 187 and exact supplied 524304-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0245-000002 — Dong Fang de Chuan Shuo - The Hyrule Fantasy (As) [b1].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 18. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 245 and exact supplied 131088-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0245-000004 — Dragon Quest (Unl) [b1].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 60. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 245 and exact supplied 262160-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0245-000014 — Yong Zhe Dou E Long - Dragon Quest V (As) [b2].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 18. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 245 and exact supplied 262160-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0245-000016 — Yong Zhe Dou E Long - Dragon Quest VII (As) [b1].nes

**INCONCLUSIVE** — open

No terminal CPU state reported in the archived bounded normal test. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 245 and exact supplied 1048592-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0249-000002 — Duo Bao Xiao Ying Hao - Guang Ming yu An Hei Chuan Shuo (As) [b1].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 18. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 249 and exact supplied 524304-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0249-000007 — Shui Hu Zhuan (As) [a2].nes

**INCONCLUSIVE** — open

No terminal CPU state reported in the archived bounded normal test. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 249 and exact supplied 524304-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

### M0254-000002 — Pikachu Y2K (Unl) [b1].nes

**INCONCLUSIVE** — open

Archived bounded normal test found a terminal CPU state in sampled frame 60. Neither outcome proves a dump defect or a successful title.

**Next evidence:** A provenance-verified same-revision donor dump or photographed PCB with independently established chip sizes/hashes and normal startup. Compare actual mapper 254 and exact supplied 262160-byte image; filename labels and silence do not establish a bad dump. No work on security mechanisms.

**STARTUP105:** Three Doraemon originals reach their title after a normal Soft Reset (F2), without a compatibility workaround. The strict cold-start ledger remains unchanged. [Exact tested reset route and evidence](PROBLEM_SWEEP_STARTUP105.md).

**STARTUP106 current scope:** 29 active cold-start unresolved (including 3 with verified normal Soft Reset routes), and 4 deferred device originals: 3 Pro Action Replay revisions and the Demo Boy II kiosk. All four remain INCONCLUSIVE. [Deferral evidence and counts](PROBLEM_SWEEP_STARTUP106.md).

**STARTUP107 research and validation:** Documented F003 board wiring corrected and validated with 20/20 exact strict regression identities, 147/147 both modes, 122/122 native and 40/40 desktop; no new strict passes or classifications. The 29 active cold-start cases and four explicit device deferrals remain unchanged. [Evidence and current limitations](PROBLEM_SWEEP_STARTUP107.md).


## Additional inventory observations

All 665 newly unresolved originals are identified by SHA-256 in [the exact outstanding worklist](REMAINING_STARTUP.csv), with the observed failure and what evidence would resolve it. This baseline sweep did not change the emulator or try game-specific fixes.
