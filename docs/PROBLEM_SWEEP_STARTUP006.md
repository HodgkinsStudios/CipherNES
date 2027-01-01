<a id="ciphernes-startup006-exact-reset-damage-and-an-author-release-startup-diagnosis"></a>
# Exact reset damage and an author-release startup diagnosis

The independently verified STARTUP003 engine remains unchanged. The exact 147/147 AccuracyCoin and 118/118 ROM-free baseline are carried forward, not rerun.

**10,044 PASS, 397 BAD_ROM, 342 unresolved** (10 graphics, 1 load, 331 inconclusive), out of 10,783 original identities.

## Confirmed malformed original cartridges

The additional reset displacements were found by surveying declared banks against independently passing, same-lineage originals. Each changed row required a different actual reset program counter from the authentic counterpart, the exact known-good vector bytes elsewhere in the unchanged target at the measured byte displacement, and unique informative bytes on the same shifted layout. Tests used real cold-reset opcode fetches through the actual core, not labels or a blank screen. Low-entropy, weak, ambiguous or mapper-inconsistent matches were held. See [the per-hash and ROM-free numeric proof](STARTUP006_ADDITIONAL_RESET_DAMAGE.json).

## Stars SE: original release, not a bad dump

The archive matches Chris Covell's original 40,976-byte release exactly. The stock image calls its sound initializer and clears the I flag at $8007, well after the first normal APU frame interrupt asserts. The exact IRQ handler at $D7B6 is RTI with no frame-IRQ acknowledgement. The stock path repeatedly vectors before reaching rendering enable (288,070 IRQ vector reads; zero rendering enable or NMI entries in 130 frames). The isolated diagnostic inhibited the frame IRQ before CPU startup with one host bus write, with no ROM or production-engine alteration. This reached the recognizable CMC'99 title, starfield and PCM audio. It is not an unchanged-original PASS, and the exact matching original is not a BAD_ROM. [Author identity and independent comparison](STARTUP006_STARSSE_DIAGNOSIS.json).

## Continuing work

The remaining original files still require authentic title evidence, correct generic runtime behavior, or affirmative source-damage proof. The exact Crawlin input is still the only loader hold. Bounded replays were restarted after the author-approved resume; completed preread reports are reused by exact file/frame hash, not repeated. [Incremental replay journal](STARTUP006_REPLAY_PROGRESS.json).
