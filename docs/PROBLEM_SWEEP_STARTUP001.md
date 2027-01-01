<a id="ciphernes-startup001--exact-mario-2001-truncation"></a>
# Exact Mario 2001 truncation

Baseline is the verified DIAG020 source archive with SHA-256 `435c8300f0480de2947dac96cbf6b44c6fa48bd38d019fbe4c8f27760b468acd`. Commercial and archival title-screen eligibility is separate from the diagnostic test-ROM register. Production emulator source is unchanged.

## Final disposition

`M0000-000962` (Mario 2001 (SMB1 Hack).nes, SHA-256 `f87e97ef2f0a19a070163ac51ef370db10986f1c92c2d8c5c6fe989d740bd99f`) changes from **LOAD_FAIL** to **BAD_ROM**. The original and alternate `M0000-000961` are separately hash-verified; the latter is a comparative control, not a replacement or an assumption of identical artwork. All other rows retain their prior verdicts.

- The original has 40,976 bytes; the loader independently reports an effective requirement of 41,488 and diagnostic 4, with load-probe exit 3. The raw header declares a 512-byte trainer, 32 KiB PRG, and 8 KiB CHR. There are 7,680 bytes actually stored in that final CHR region.
- The front 512 bytes contain a linked program addressed in the trainer window. The reset vector, credible reset sequence, and alternate PRG corroborate layout independently: after the trainer, 32,740 of all 32,768 PRG bytes align against the passing alternate. Only 445 align if the trainer is treated as PRG at offset 16. The exact trainer cannot be discarded to make the file length fit.
- Private sensitivity controls kept every original byte fixed and differed **only** in the hypothetical absent 512 CHR bytes. The 60/120/180/300 frames preceded Start and showed differences of 9,153, 9,153, 9,150 and 9,153 native pixels. Later samples agreed after Start when the observed scene no longer selected the affected patterns. This establishes that the absence affects rendered startup, not just an arbitrary file-length check. Neither synthetic fill is the intended data, neither is a pass, and neither is bundled. See [numeric witness](STARTUP001_MARIO2001_DAMAGE.json).

Totals: **10,039 PASS**, **351 BAD_ROM**, **393 unresolved** (14 graphics failures, 8 load failures, 371 inconclusive), 10,783 total. No filename or ROM data were changed.
