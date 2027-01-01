<a id="cp003-private-working-qualification"></a>
# Interrupt startup and compatibility profile qualification

The v0.4.1 development qualification covers 534/665 expanded-sweep problems (386 additional strict startup PASS, 8 defective originals, 140 strict HWI); 131 remain open (124 ordinary, seven specialized). The seven oversized originals remain UNVERIFIED. Full register: 14,933 PASS, 641 BAD, 158 HWI, 145 INCONCLUSIVE, 12 GRAPHICS_FAIL, 7 LOAD_FAIL, 7 UNVERIFIED. 143 exact default-off profiles; 243 mapper factory paths unchanged.

- Screen Saver Demo and Sierpinski Curve Program (KZ-S) and Test1 (Goldmomo): original startup enables CPU IRQ handling while frame IRQ is asserted and never acknowledges the level. Actual interrupt storms and documented physical power-on behavior prove strict HWI; exact three optional initial frame-inhibit profiles permit their actual intended startup. Screen Saver visibly animates line segments, with 599/1800 nonuniform frames and blank drawing phases. Sierpinski shows 317/320 mathematically expected first-order curve pixels, with later raster residual; Goldmomo explicitly shows a readable author greeting. No full demo/rendering fidelity claim.
- Exact old-profile display state is cleared only when leaving/replacing/unloading the selected profile, preventing warm CIRAM leakage. Unlisted original cold, warm/soft and hard reset signatures match CP002 in strict and enabled mode. Same-mode state replays, cross-mode state rejection, toggle restores and changed-byte unlisted tests all exact.
- Actual 147/147 AccuracyCoin in strict and enabled-unlisted, canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`; 178/178 native checks. All 22 prior VT menu/selected-title signatures exact.
- Both Return to Camelot originals are conditional PAL plus historical MMC3 cold-bank initialization only; standard strict PAL remains blank, author-specific region and physical power-up register values unproven. No verdict promoted.
- No GitHub push, prerelease, tag, source ROM modification, game-specific strict hack or invented device behavior. Startup qualification is not completed gameplay.

[Current follow-up register](COMPATIBILITY_FOLLOWUP_RESULTS.csv) · [Exact profiles](COMPATIBILITY_PROFILES.csv) · [Conditional evidence](CONDITIONAL_STARTUP_EVIDENCE.md)
