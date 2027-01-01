<a id="ciphernes-startup020--commercial-workline-restored"></a>
# Commercial compatibility baseline verification

The commercial register remains **10,055 PASS, 482 proven defective, and 246 open** out of 10,783 exact originals. The 246 open comprise 236 inconclusive, nine graphics failures, and one load failure. This checkpoint does not claim any new test or ROM verdicts. The complete paused diagnostic work remains in DIAG042; its 17 unresolved conditions are not promoted.

## Reconciled core and verification

The six previously qualified DIAG041 core files and their nine changed companion tests were carried onto the verified STARTUP019 commercial source. All other core files, including earlier mapper 252, mapper 193 and JAM fixes, are exact. This does not include any experimental sprite or audio changes. The accepted DIAG041 source previously passed 124 assertion-enabled cases; the carried core now independently reproduced **147/147 AccuracyCoin**, no skips, with exactly matching result RAM and final frame hashes. The production native frontend also passed all 18 dummy SDL desktop checks and validated a known-good original through 420 frames.

Both source lineages executed the same native bounded route for 19 original files: nine independent PASS/damage controls, nine graphics cases, and one loader problem. 19/19 had identical exit and complete frame-hash sets; 187 sampled frames byte-matched. 12 additional exact qualified-build routes had completed when the package sealed; those receipts alone are not verdicts. See the timestamped evidence ZIP for named per-ROM receipts. The captured visuals from the graphics set were reviewed locally; patterned BIOS wait screens, garbled title assets or partial screens are not acceptable starts.

Duelito's genuine input route shows activity, but distorted backgrounds in the exact original prevent certifying a clean startup-equivalent; it remains inconclusive. Matching last-bank hashes confirm eight historical FDS-derived conversions share an intentionally modified BIOS scaffold. This reinforces the previously observed guest wait (zero delivered disk IRQs); it does not establish a valid adapter or prove damaged dumps. Another conversion family and Crawlin remain separate.

The next focus is finding exact controls with nearby PRG/CHR payloads, follow-up genuine input on readable titles, and hardware-sourced implementation changes where the trace establishes an actual missing board behavior. Retain inherited accurate non-regressions and do not call a ROM defective merely because it does not boot.
