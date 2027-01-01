<a id="ciphernes-startup017-authenticated-sprite-0-test-and-two-incomplete-cartridges"></a>
# Authenticated Sprite 0 Test and two incomplete cartridges

Production and test sources have not changed. The 147/147 AccuracyCoin and 119/119 native results are carried from STARTUP014 and were not rerun for this ledger-only pass.

**10,055 PASS, 469 BAD_ROM, 259 unresolved** (9 graphics, 1 load, 249 inconclusive), of 10,783 exact originals.

- **Sprite 0 Test by Damian Yerrick passes the scoped authored diagnostic.** A normal one-frame A press selects the next test tile. Independent CHR/nametable decoding predicts the new first overlap at pixel (128,130). Both RAM profiles report 35 PPU rises and 27 guest-observed branch/read and background-off/on sequences; neutral stays at zero. At the first witnessed frame, 681 pixels change through the sprite and authored strip. Four sampled positive frames where the guest did not take its mask path correctly lack the strip. The normal public API exactly matches 18 control/stimulus captures, and the native state check passes. This does not certify physical-console timing.
- **Magic Darts [b2] and Stealth ATF [b2] are defective original archives.** The independently matched USA mask ROM controls both declare 128 KiB PRG and boot to real title and input-driven menus. The target Magic Darts declares only 80 KiB PRG and lacks 27 distinct catalogued graphics pages at any offset; the target Stealth ATF declares 96 KiB PRG and lacks both full distinct PRG banks 3 and 4 while its entire CHR matches. Their nine stock startup frames each remain entirely flat.
- **NESmas remains held.** Three normal timing regions (five timing/power combinations) share the exact native cause of blank/silent startup: the original CLI admits an already asserted APU IRQ, and its original handler only returns. Hundreds of thousands of repeated IRQ returns occur before the first sound setup write; there are no NMI music calls. Do not patch around the authored state or label this authentic demo corrupt. Mouser, Jumpy, Zero Pong and GITS remain open without a verified intended scene.

[Independent decode, exact archive/chip identities, bus observations and visual hashes](STARTUP017_PROOF.json)
