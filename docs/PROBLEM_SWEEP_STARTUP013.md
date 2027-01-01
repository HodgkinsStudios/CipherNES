<a id="ciphernes-startup013-reset-vector-and-start-region-evidence"></a>
# Reset-vector and start-region evidence

The emulator build and the existing test sources have not changed between STARTUP012 and this checkpoint. AccuracyCoin 147/147 and 118/118 native suites remain carried from the verified identical engine.

**10,054 PASS, 438 BAD_ROM, 291 unresolved** (10 graphics, 1 load, 280 inconclusive), of 10,783 exact original identities.

## 21 cold-start reset entries cannot fetch their initial program from this cartridge

For each original and a previously verified same-title reference we recorded native, actual bus vector reads at $FFFC/$FFFD during reset, then the actual first opcode fetch. We repeated this under both zero-filled and patterned power-on RAM. Each original is a conventional decoded cart with no executable trainer, and its vector takes execution to memory owned by the CPU or PPU inside the console, never the initial program in cartridge ROM. The same-title controls enter their actual PRG program from the same board family. The stock memory map and the original vector data establish the defect, not a short-run timeout or the original filename's [b] label. The matched controls share 18–2,025 informative 128-byte PRG blocks per identity.

For Xevious specifically, the two good lineages produced 12 exact matching capture frames, including the authentic title. The defective image's vector goes to mirrored PPU register $24C9, its recognizable reset routine bytes displaced beyond the declared PRG extent.

## 2 Hammer Bros variants begin with data that replaced the reset program

Both no-trainer images fetched the author’s comment prefix instead of code at the $8000 reset target. 494/512 first-region bytes matched the known comment prefix instead of the executable first page (31/512). The remaining measured PRG area shared 31,664/32,256 bytes and retained the same vectors. The qualified trainer-style same-title image separates the two regions and reaches the authentic menu, then World 1-1. Each malformed input remains flat in all 12 anchored frames while still loading normally.

[CPU memory map](https://www.nesdev.org/wiki/CPU_memory_map) · [Full numerical source and startup evidence](STARTUP013_RESET_PROOF.json)
