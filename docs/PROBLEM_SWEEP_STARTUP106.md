<a id="startup106--explicit-deferral-of-three-accessory-firmware-revisions"></a>
# Explicit deferral of three accessory firmware revisions

Support for the three Pro Action Replay accessory firmware revisions below is deferred. No accessory code was implemented or executed. The deferral changes work priority only. Their underlying ledger status remains INCONCLUSIVE; none is reclassified BAD, hardware-incompatible or PASS. The previously deferred Demo Boy II kiosk remains distinct. Chris Covell's standalone Game Genie Decoder stays active and unresolved. This is documentation-only; no emulator implementation changed.

| Identity | Original | SHA-256 |
|---|---|---|
| M0000-001290 | Pro Action Replay (E) [!].nes | `2016ec641bee31ee2ab586ef60ae5034064111ce09ebbf117b2d2b7a9e03f333` |
| M0000-001291 | Pro Action Replay (No Cart Present) (U) [!].nes | `58435f44b3f550ef5b28399c529f0fe08a81390f5885ff10ce9333ac1314d5ad` |
| M0000-001292 | Pro Action Replay (Rev B) (U) [!].nes | `aab07891196a3875e384b843145f2212d49232545bca6bd14771defc6fd8e77a` |

## Reconciled counts

- 10,099 region-aware startup passes, 10,096 default NTSC.
- 633 proven bad originals; 18 distinct hardware-incompatible originals.
- 33 unresolved in the cold/startup verdict register: 29 active, 4 deferred. The active 29 comprise 26 without a qualified standard-reset route and three Doraemon originals with genuine titles reached through existing Soft Reset (F2); retain the three as cold-start unresolved, not strict new passes.
- Deferred: three Pro Action Replay firmware revisions and one Demo Boy II kiosk. All are INCONCLUSIVE, not BAD or HWI.
- No gameplay certification or blanket compatibility claim.

The earlier STARTUP105 evidence, including fresh 147/147 strict and optional-unlisted AccuracyCoin, exact frame/RAM hashes and 122/122 in-scope native regressions, remains intact. No runtime code changed in this documentation-only pass, and no fresh machine tests were performed solely for this administrative deferral.).

The authoritative work queue is [REMAINING_STARTUP.csv](REMAINING_STARTUP.csv); full underlying [ROM_STATUS.csv](ROM_STATUS.csv) and [device deferrals](COMMERCIAL_DEVICE_DEFERRALS.csv) agree. Earlier historical reports retain their original scope at time of writing.
