<a id="ciphernes-startup071--verified-the-authored-one-shot-audio-only-demo-startup"></a>
# Verified the authored one-shot audio-only demo startup

**10,085 verified startup titles/equivalents, 625 proven defective, 73 unresolved** (71 inconclusive, 2 graphics, 0 loader). 72 actionable and 1 explicitly user-deferred.

No production change. STARTUP070 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **B00DaW's Pokemon Demo (PD).nes**: Audio-only startup equivalent. The exact program clears control and rendering registers, never polls controllers, and issues one non-looping DMC sample start and no other sound-channel writes. All 4,081 expected sample bytes are read in order and exactly match the original bytes at the verified file offset; program board mapping, raw payload and core are unchanged. Four ordinary real file and memory runs across two cold profiles produce identical 1,350-frame observations. The actual native executable emits 67,880 nonzero samples, reports a one-color framebuffer as expected, and passes its state round-trip. Independent Nestopia also renders one-color video and temporally varying audio; no cross-core exact audio or physical-output claim.

Negative differential controls tested the physically documented Famicom/NES-101 style CPU-only reset: none of the three ordinary demos The Duel, Jumpy or Zero Pong 3.0 was recovered; the standard SMB1 control still reaches World 1-1. No new reset setting or behavior. The two unindexed Crazy Climber variants’ visibly garbled intro follows their shared exact last 16 KiB even with the same ordinary RAM, but the diagnosis does not prove archive intent or justify a BAD/PASS. Chinese Odyssey, the user-deferred kiosk and paused DIAG042 retain their earlier dispositions. No runtime change; the existing exact 147/147 qualification still applies. No GitHub and no raw media or ROMs.

[Exact proof and evidence hashes](STARTUP071_PROOF.json)
