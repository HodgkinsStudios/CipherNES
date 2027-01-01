<a id="cp158--continued-extended-passive-startup-sweep"></a>
# Continued extended passive startup sweep

Parent CP157 SHA-256 `eed0df52a5a081ce979cab5549c3781e22bcb0bdaca1102ddda06f77f3e1fbdb` matched the recorded checksum. Restored all 235 pending hashes; 49 local archive groups including reassembled mapper 4. GNU C++17 `-O3 -DNDEBUG -march=native -fomit-frame-pointer` probe exactly matches CP157 SHA-256 `84d2b40f6a1ccf5071dc418104c9844ff73a5ae8f8d830ae7d24658bb766e626`. Four workers, identical no-input 30-emulated-second protocol. No core modifications.

## Completed evidence

235 validated full runs; 3995 sampled framebuffers; 176 identical uniform, 2 changing uniform, 57 nonuniform. 6 new PASS, each confirmed by visually recognizable startup and exact frame comparison with a hash-verified passing reference.

| Original | Reference | Result |
|---|---|---|
| Nightshade (U) [b1].nes | M0004-001380 | all sampled frames exact |
| Wayne's World (U) [b1].nes | M0004-002492 | all sampled frames exact |
| Wayne's World (U) [b3].nes | M0004-002492 | all sampled frames exact |
| Fire Emblem Gaiden (J) [o1][T+Eng97b2_J2e].nes | M0010-000013 | all sampled frames exact |
| SD Gundam Gaiden - Knight Gundam Monogatari 2 - Hikari no Kishi (J) [o1].nes | M0016-000071 | all sampled frames exact |
| SD Gundam Gaiden - Knight Gundam Monogatari 3 - Densetsu no Kishi Dan (J) [o1].nes | M0016-000073 | all sampled frames exact |

Other results remain INCONCLUSIVE; no automatic promotion. 0 incomplete/invalid runs require retry; 0 not started. Sweep window 735.75 wall seconds, including reference replay overhead but excluding extraction/build. Cumulative 644/644 (100.00%), 0 pending. Current register: 9800 PASS, 85 GRAPHICS_FAIL, 115 LOAD_FAIL, 628 INCONCLUSIVE, 155 BAD_ROM; 10,783 total. 90.88% overall; 92.21% excluding confirmed damaged. Full accuracy/desktop/ROM-free regression suite not rerun; resume-tool regression passed. Original ROMs, firmware, raw captures and compiled outputs excluded.

[Per-ROM evidence](INCONCLUSIVE_SWEEP_CP158.csv) · [Frame hashes](CP158_PASSIVE_FRAME_HASHES.csv) · [Target manifest](CP158_PASSIVE_TARGETS.csv) · [Reference comparisons](CP158_REFERENCE_COMPARISON.csv).

## Completed original-cohort audit

Across CP153–CP158, all 644 unique original hashes completed the passive 30-second protocol (10,948 sampled framebuffer hashes). Sixteen PASS, 628 remain INCONCLUSIVE. The aggregate observations are 479 identical uniform, 5 changing uniform and 160 nonuniform. No unfinished or repeated original remains in this cohort. The next stage should target meaningful nonuniform output and explicit controller/peripheral prompts using longer or interactive tests; uniform cases warrant targeted hardware and dump-integrity investigation. Preserve the original passive evidence and never promote a verdict on execution completion alone.
