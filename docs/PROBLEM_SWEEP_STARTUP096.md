<a id="startup096-subor-iii-historical-educational-cartridge-conversion"></a>
# Subor III: historical educational cartridge conversion

The supplied Subor III educational program is an archival mapper-15 conversion, not the original mapper-241 board. NewRisingSun’s XML identifies this exact program by SHA-1 A4BDAB3720458AD313E2A51EC80740BE4F305479 and lists work RAM and graphics RAM. The physical K-1029 board has no CPU work RAM, and its graphics RAM is not writable in bank modes 0 and 3. With work RAM available the program attempts 27,328 graphics writes in mode 0 by frame 1,800; 19,490 carry nonzero data. Strict wiring, graphics RAM alone, and work RAM alone fail to display the educational screen. With both nonstandard wiring choices the unmodified program opens the Subor III menu, lets the user choose Chinese Chess and difficulty, and displays the board. This is incompatibility of the exact historical conversion with documented mapper-15 hardware, not a damaged dump or an emulator-wide error. No physical reproduction, keyboard validation, or full-game claim.

The optional profile is off by default and compares the complete original file size and SHA-256, never a filename. For this image only it maps 8 KiB of volatile CPU work RAM and provides writable graphics RAM in all bank modes. Cartridge bytes are untouched. Strict and assisted states are separate; an altered or different cartridge remains unchanged. No assistance in a cartridge-passthrough session.

[Trace matrix, independent audiovisual hashes and controls](STARTUP096_PROOF.json).
