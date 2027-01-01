<a id="startup097-two-mmc3-king-of-fighters-conversions-cold-start-apu-irq"></a>
# Two MMC3 King of Fighters conversions: cold-start APU IRQ

The file contains a mapper-4 conversion of King of Fighters '97. On the normal 2A03 cold-start path the program enables CPU interrupts, never acknowledges the APU frame interrupt, and its interrupt handler acknowledges the cartridge IRQ instead. A CPU-bus trace over 18,000,000 master clocks found no APU status read or frame-counter write and 5,970,171 CPU clocks with APU IRQ asserted, with no cartridge IRQ asserted. The supplied image stayed visually blank in strict mode for 3,000 frames. Initializing just the frame IRQ inhibit before the first CPU instruction yielded the boot announcement, selectable menu and fighters, followed by a rendered bout. Public hardware documentation independently records this issue with the MMC3 conversions; this concerns standard cold boot, not every possible clone or reset history. Neither an emulator-wide IRQ change nor evidence of damaged bytes; no physical testing or whole-game claim.

Compatibility Mode is off by default. The two independently identified images have distinct stable IDs; each matches the full original size and SHA-256. For the specific matched image the ordinary cold boot writes $40 once to $4017; all later program writes remain effective. Strict and unlisted behavior, renamed matching, related state rejection and reset/reload are tested. No ROM patches and no passthrough-session workaround.

[Trace matrix, independent audiovisual hashes and controls](STARTUP097_PROOF.json).
