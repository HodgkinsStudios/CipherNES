<a id="cp002-private-working-qualification"></a>
# PAL and monochrome startup qualification

Published source baseline: v0.4.1 commit `640e648f95d6a174cdfb4b6eca548f7ed014b49a`. No public source/tag/release change.

- 531/665 expanded-sweep follow-ups qualified: 386 additional strict PASS, 8 proven BAD, 137 strict HWI; 134 open (including previously deferred device dependencies). Seven oversized untested originals remain UNVERIFIED. Total 14,933 startup passes, 641 BAD, 155 HWI, 148 INCONCLUSIVE,12 GRAPHICS_FAIL,7 LOAD_FAIL,7 UNVERIFIED.
- High Hopes [a1] and original: author specifies PAL; exact real strict title at frame600, two cold routes, independently matched visual geometry and current frontend exact. No NTSC or playthrough claim.
- Knibbs Colour Bars Mapper0 v1.1: physical grayscale bit always on in exact authored original; strict remains HWI, optional profile140 exact SHA-256 and 24,592-byte identity clears only monochrome output bit (bus value remains driven unchanged). Actual 9-color bars, exact paired replays, state isolation, toggle, changed-byte rejection. No physical fidelity claim; V1.2 is a distinct passing revision.
- 177/177 native checks, including new ROM-free monochrome isolation primitive. Actual AccuracyCoin 147/147 both strict and enabled-unlisted, exact canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`. All 20 prior VT menu signatures and two enhanced selected-title signatures exact. Existing synthetic workspace and desktop checks passed.
- Six dated Pulsewave original programs produce author-corroborated visual startup in isolated conditional cold register models, not strict passes or HWI. Physical initialization unproven, strict defaults untouched.

[Updated per-image qualifications](COMPATIBILITY_FOLLOWUP_RESULTS.csv) · [Exact optional profiles](COMPATIBILITY_PROFILES.csv) · [Conditional evidence](CONDITIONAL_STARTUP_EVIDENCE.md). Detailed actual capture hashes and independent source receipts are retained in the non-distributed validation records.
