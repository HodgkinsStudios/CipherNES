<a id="ciphernes-startup007-four-original-demo-presentations-and-six-fixed-vector-defects"></a>
# Four original demo presentations and six fixed-vector defects

Production core, frontend, and existing suite sources are unchanged from independently verified STARTUP003. The 147/147 AccuracyCoin and 118/118 ROM-free baseline carry forward; the complete suites were not re-executed here.

**10,048 PASS, 403 BAD_ROM, 332 unresolved** (10 graphics, 1 load, 321 inconclusive), out of 10,783 exact archived images.

## Authored startup equivalents

Our Demo drives a single static hardware sprite: the original program explicitly writes its Y, tile, attributes and X to OAM, then holds at its own self-jump. Its three later NEW revisions read the ordinary D-pad and move that sprite. The unchanged demo inputs were independently verified in the default supported cold profile, including a negative no-input run for each. Their held/steady frames matched independent composition of original pattern data and sprite descriptors at all 4,177,920 sampled endpoint pixels; native state round-trips also passed. Transition frames are intentionally not claimed as pixel-exact against an OAM snapshot taken after scanout. These are bounded startup equivalents, not claims of fully playable conventional games. [Exact proof](STARTUP007_SPRITE_DEMO_PASSES.json).

## Evidence-supported input defects

Six variants were confirmed defective through their actual initially fetched PC and physical reset-vector data compared with tightly matching authenticated siblings. For example, the bad Viva! Las Vegas control differs in exactly two PRG bytes (the reset word), starts partway through a subroutine, and returns into CPU RAM; the bad Mike Tyson's Punch-Out!! and TwinBee 3 variants point to the open-bus region at $5810. A modified Jesus conversion cleanly enters a credible patched bootstrap, and the plug-through-labelled Quattro Sports setup remains uncertain; neither was mislabeled BAD. [Measured vectors and exact sibling evidence](STARTUP007_VECTOR_MUTATION_PROOF.json).

## Crawlin: documented hardware mismatch, not fixed or declared bad

The unchanged input's small guest program disables display and intends to stream DMC music, rather than show a title. An independent analysis of the exact source bytes predicts 202 sample chunks and bank requests reaching 101. On the documented physical 512 KiB Super Magic Card, only 64 such 8 KiB banks exist; 76 authored chunks are outside the board. Each tested alias differs from the intended bytes, with 305,315 differing sample bytes in total. The analysis is of the original program's intended schedule, not successful playback or a claim that the file is corrupted. Keep the loader hold. [Exact program and board envelope](STARTUP007_CRAWLIN_GEOMETRY.json).

## Ongoing replay queue

Measured process completion, frame hashes, visual-only preliminary observations, and the exact startup verdicts are separate. No firmware, actual ROMs or captures are bundled. [Incremental replay measurements](STARTUP007_REPLAY_PROGRESS.json).
