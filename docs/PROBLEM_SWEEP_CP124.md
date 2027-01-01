<a id="cp124--chr-ram-and-legacy-mapper-34-conversions"></a>
# CHR RAM and legacy mapper 34 conversions

GTROM (mapper 111) uses two ordinary 8 KiB CHR RAM banks, with both register windows and open-bus read-triggered latching; debugger peeks do not mutate the latch. Mapper 160 and the JY 90/209/211 family now address ordinary CHR RAM for the no-CHR-ROM fallback. Mixed memory paths are unchanged. Synthetic tests exercise cartridge routing, register windows, banking, save states and CHR-ROM controls. GTROM flash programming and physical hardware checks remain outside this pass.

Legacy trainer-bearing mapper 34 conversions can expect the combined BNROM PRG register and NINA CHR registers historically implemented in some emulators. The Dragon Ball trainer writes $8000, $7FFE and $7FFF. The combined path is enabled only for 14 exact original SHA-256 identities with matching header/size; NES 2.0, UNIF and other iNES images retain normal board selection. This is historical software compatibility, not a claim of a newly verified physical PCB. The original bytes and dump labels are preserved. All 14 run for 1800 frames and match seven experimental framebuffer samples apiece. Title/menu evidence supports startup PASS, not complete gameplay.

38 problem originals replayed before and after. Unresolved images retain original classifications. Truncated payloads were not fabricated. One unknown multicart requires further bank-order and reset-hardware evidence. See [identity ledger](PROBLEM_SWEEP_CP124.csv).

Hardware references: [GTROM](https://www.nesdev.org/wiki/INES_Mapper_111), [mapper 34](https://www.nesdev.org/wiki/INES_Mapper_034), [mapper 160](https://www.nesdev.org/wiki/INES_Mapper_160), [JY](https://www.nesdev.org/wiki/INES_Mapper_090).
