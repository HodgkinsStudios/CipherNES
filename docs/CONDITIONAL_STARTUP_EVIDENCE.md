# Conditional startup evidence

These original identities remain in the unresolved register. A successful isolated hardware-state trial is not a strict startup qualification, and an unspecified cold register or SRAM pattern is not proof that an actual physical cartridge cannot work. No optional legacy startup state is installed for the rows below. The strict default and current verdicts are unchanged.

## Namco 163 conversion

M0019-000124 · SHA-256 `eea1d0b213a83b3e92c117f7d62b3f572023020ed4f690db370b5c2e51fa62d9`. Kaiketsu Yancha Maru 3 - Taiketsu! Zouringen (J) [hM19]. In the exact original program, the switched $C000 window is never initialized before its code is used. The original's Irem H3001 source has a fixed second-last PRG bank in this window; N163 does not guarantee an initial selectable bank value. An isolated deterministic historical model (Nestopia Board::Reset sets first and last 16 KiB PRG windows, sequential CHR, header mirroring) runs the actual original illustrated introduction and gameplay. The established strict model jams at startup. This is conditional startup only, not a physical incompatibility or a complete test. See recorded qualification and -long receipts. Reference implementation: https://github.com/0ldsk00l/nestopia/blob/master/source/core/board/NstBoard.cpp and https://github.com/0ldsk00l/nestopia/blob/master/source/core/board/NstBoardNamcot163.cpp ; physical board: https://www.nesdev.org/wiki/INES_Mapper_019 .

## MMC3 homebrew demos

All three exact images below render actual intended demo output when an isolated conventional initial-register selection matches FCEUmm's published MMC3 reset implementation: R0..R7 = 0,2,4,5,6,7,0,1. This is not a guaranteed physical initialization condition. The actual default strict candidate remains unchanged. In Mesen issue #124, the maintainer independently identified Fullscreen Madness and Turpasauna as relying on undefined startup mapping and explained why a flash cart cannot establish the physical mapper's reset state. https://github.com/SourMesen/Mesen/issues/124 . Physical MMC3 register start state: https://www.nesdev.org/wiki/MMC3 . Reference source: https://github.com/libretro/libretro-fceumm/blob/master/src/boards/mmc3.c .

| ID | Original | Exact complete SHA-256 | Isolated actual observation |
|---|---|---|---|
| M0004-002664 | Alternate Party 2007 Demo by wAMMA (PAL) | `3e5ce14dfa9679a1470c49f567f19d91a5fb7012e43257242636ca96a963db01` | Clear Alternative Party 2007 logo and starfield, independent reference complete invitation. |
| M0004-002727 | Blueflamen Tupari Demo by wAMMA (PAL) | `111214b787dff2549a25eecda93d8e474722b4f731855889f31bc22657196a84` | Clear Blueflamen Tuparit 2007 title and animated scrolling. |
| M0004-003529 | Turpasauna 2006 Invitation by wAMMA (PAL) | `22fb55a6192ce8bb4ff896314a5d58dd828e79afe3d3c9ec7a67b24ca03f0143` | Actual illustrated countdown and animated invitation graphics. |

Strict traces remain blank before these conditional outcomes. M0004-002893 Fullscreen Madness (SHA `3eb259ce6c36d31edadab0ea6d470d0042323570546156f35505448d9d39f0bb`) still fails to reach the intended full-screen scroll under the isolated same initialization. All evidence retained under qualification 033-mmc3-init and qualification 033-wamma-trace. The original NES hardware applicability of these precise uninitialized startup choices remains unverified. Reference-only, no audio data export.

## Historical CPU SRAM initialization diagnostic (qualification 034)

Twelve exact originals were run in an isolated model filling only CPU internal RAM with FF, the independently documented default of pinned FCEUmm. No production RAM behavior was changed. Startup route is 3,600 frames with ordinary Start/Right inputs and genuine rendered captures. These observations are **not canonical compatibility qualifications**; no physical cold SRAM pattern guaranteed, no missing media constructed. Original bytes independently verified before/after.

| ID | Complete SHA-256 | Observation |
|---|---|---|
| M0000-002172 | `b9784357812a37b48beaf57b0b01a62489c8f88eb4c8ff94d64bca5fe7e887fb` | Actual readable Polish FamiCON #1 title/introduction appears under reference historical all-FF internal CPU RAM convention; exact physical power-up state is not established. |
| M0001-003356 | `fa2ceb4df19338823f32f66440399c5b6b46e6602c4b9dc968f2f6b091ec842a` | Actual Nobunaga’s Ambition name and New game (Y/N) menu under historical FF CPU RAM, consistent with earlier zero diagnostic; no canonical HWI or strict PASS. |
| M0000-002812 | `6e2c2f24a73fbb07d9182d4a68b2f38f1acf902597e42c71310dee28f3e736a6` | Animated color-bar/checker-like geometry under historical FF model, not enough author outcome/phase evidence for intended diagnostic. |
| M0000-002315 | `3017f9ea8a3c8fe34516b38147a55eaf6bf281743676d8fb9f2cf4ef65fe95df` | Two small distinct moving sprites on a uniform field, intended code and reference continuity still not corroborated. |
| M0001-003623 | `69ddd8ee9f7dbba86f068a2468a965af781edd37958d669f5751b3c3024788db` | Small moving colored pixels without known intended demonstration, no verdict. |
| M0015-000053 | `022f8849cb9d909f5e94ed8688cb0a12d88cd4ff77b24d08c157302c2f18a7f2` | Doraemon remains garbled even FF trial, separate earlier conditional evidence not upgraded. |
| M0024-000021 | `f811fc0acc37000292bcdef9ae4de258819692cfe7a571c78fd942ca60bec04d` | Mind Control remains garbled; documented undefined startup mapper-state issue. |
| M0000-002110 | `92fbbf918fd03669ba3a97dda07dc3e5511d748c6f7c407d340f117ff4ab801a` | Uniform field, no intended color bars. |
| M0000-002119 | `00ece4c9f25733890741890f067516893b09ffd2c4170a99043062bf98d43ccb` | Uniform field, no visible player. |
| M0000-002655 | `20c2aeb519ae503af3b4440da1ea207e5233ae1fc1c43fe907d27239a942d773` | Uniform field, no saver. |
| M0000-002665 | `63e13d2c83940ee108a1019e0937a9337bfe91edb015f7819d1f4aa0ebae0ca1` | Uniform field, no fractal. |
| M0004-002651 | `685015e2e2c3f7592782b6a2c65bac93f47b670debebc7ef0c90253f0825e905` | Uniform green field; no title. |


<a id="pulsewave-invitation-originals--cp002"></a>
## Pulsewave invitation originals

The author Don Miller (NO CARRIER) publishes dated silent title/interface reference screenshots at [Pulsewave ROMs](https://no-carrier.com/nes-pulsewave.html). Actual original NTSC strict execution remains incomplete. Five MMC3 programs depend on the historical reference’s deterministic cold bank mapping; actual first bank transfer for several programs enters the wrong PRG bank under the established strict model. One VRC6 original renders readable correspondence only under an isolated sequential CHR latch hypothesis. Physical cold mapper register values are not guaranteed. No production source or standard default changed; no verdict promoted.

| Original | Exact SHA-256 | Actual isolated result (two exact cold path/image runs, 10 frame samples) | Author visual |
|---|---|---|---|
| M0004-003250 | `b46092e7819045cd8859e5226619904888cbc123a9dbd204660beae053322c3e` | Historical FCEUmm MMC3 deterministic reset registers 0,2,4,5,6,7,0,1; reference zero geometry frames [60, 180, 360, 600, 900, 1080, 1200, 1500, 1800, 3600]; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2008_03.png) |
| M0004-003252 | `91cef393e06d05a1fd9e54700de17d8f97a9f851a62f2ee3c07b9034b5f0f560` | Historical FCEUmm MMC3 deterministic reset registers 0,2,4,5,6,7,0,1; reference zero geometry frames none; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2008_08.png) |
| M0004-003253 | `caf3a2a535a3f86dabad29415f5bcd3710de2ec635e5c3165e01d6983ac06da5` | Historical FCEUmm MMC3 deterministic reset registers 0,2,4,5,6,7,0,1; reference zero geometry frames [60, 180]; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2009_01.png) |
| M0004-003254 | `286c5093e77c426cf7814dbd2f4d17d932ff6213a89b8792c2653689038f4734` | Historical FCEUmm MMC3 deterministic reset registers 0,2,4,5,6,7,0,1; reference zero geometry frames [60, 180, 360, 600]; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2009_03.png) |
| M0004-003255 | `61ffdc86b400022169af49a96b70ddb38d4a5c0aab122fce27648b0504e4f9b9` | Historical FCEUmm MMC3 deterministic reset registers 0,2,4,5,6,7,0,1; reference zero geometry frames [60, 180, 360, 600, 900, 1080, 1200, 1500, 1800, 3600]; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2009_05.png) |
| M0024-000022 | `c5476c2b1661965bb40300771e7d3a8e4cd702e9bc20ff4de8c475071f2b3ed8` | Sequential VRC6 CHR latch hypothesis (not the independent FCEUmm reset state); reference zero geometry frames none; intended invitation view observed | [dated screenshot](https://no-carrier.com/pw_2009_08.png) |

<a id="return-to-camelot--cp003"></a>
## Return to Camelot

The [competition archive](https://demozoo.org/productions/67732/) dates the two supplied Castle Masters variants to a Finnish competition; PAL was investigated, not documented specifically by the author. Native strict PAL remained blank. The isolated historical FCEUmm MMC3 reset registers 0,2,4,5,6,7,0,1 render the castle tower, clouds/grass, and readable demon narrative with two exact cold path/image runs across ten samples. Physical power initialization is unspecified; no canonical verdict promoted. Geometry differences remain.

| Original | SHA-256 | Palette-remapped reference geometry residual |
|---|---|---|
| M0004-003271 | `b31ed547cf99ffbfce66f4d34153cc6a1f24e3015763069e9f5b37b7ae950fb3` | {'f1080': 176, 'f1200': 176, 'f1500': 176, 'f180': 176, 'f1800': 176, 'f360': 176, 'f3600': 3732, 'f60': 176, 'f600': 176, 'f900': 176} |
| M0004-003272 | `4fb50cfb28121ab789fccf02d762150822ba8ea43535d8b6669cd5f6a265925b` | {'f1080': 176, 'f1200': 176, 'f1500': 176, 'f180': 176, 'f1800': 176, 'f360': 176, 'f3600': 176, 'f60': 176, 'f600': 176, 'f900': 176} |

<a id="additional-mmc3-conditional-observations--cp004"></a>
## Additional MMC3 conditional observations

- Adventures of Lex & Grim (M0004-002651; exact SHA-256 `685015e2e2c3f7592782b6a2c65bac93f47b670debebc7ef0c90253f0825e905`): primary [class archive](https://bobrost.com/nes/games.php) identifies authors and release, and links to their authored manual. Historical reference-reset bank latches produce genuine readable guest title on exact paired cold runs, while strict remains blank. Independent title geometry residual 1604/61440 at frame180. A historical hardware failure claim does not identify exact revision or establish physical cold register values. Remains conditional only.
- Serial (M0004-003322): historical MMC3 cold initialization gives four-color patterned band near independent geometry (4/61440); strict remains three-color. The expected author-specific serial interface/output remains unestablished, no canonical verdict promotion.
