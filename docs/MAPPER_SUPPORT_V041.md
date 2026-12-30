# Mapper and board registration — v0.4.1

The source contains **243 mapper-number factory paths**, up from 189 in v0.4.0 (including the separate FDS path). This is not a claim of complete submapper, PCB, timing or all-game support. Every path is constrained by its image geometry and declared or exactly identified board. Some identifiers require exact default-off metadata/profile selection; mapper 256 is a separate optional OneBus/VT mode, not a standard NES motherboard feature. Mapper 284 (DripGame) and specialized devices remain incomplete. For actual compatibility consult the [per-image evidence](COMPATIBILITY_FOLLOWUP_RESULTS.csv) and [hardware boundaries](SPECIALIZED_HARDWARE_ROADMAP.md).

## Current development qualification

The mapper-number factory count is unchanged in this development update. Actual diagnostic follow-ups correct NES 2.0 mapper 118 absent WRAM, explicit banked 32 KiB CHR RAM for mapper 11 and mapper 78.3, measured RAMBO-1 banking and IRQ behavior in mappers 64/158 (65/65 guest checks), and VRC7 test-register digital controls (mapper 85). Mapper 158 retains its distinct CIRAM wiring. These are targeted board and diagnostic results, not new sweeping compatibility verdicts or claims of complete physical/audio equivalence. NROM's fixed 8 KiB CHR aperture remains a deliberate rejection for the unsupported 32 KiB unbanked fixture. [Current results and exact files](NEW_TEST_PROGRESS.md).

## Newly registered identifiers (54)

27, 29, 30, 31, 63, 104, 116, 126, 134, 143, 148, 154, 156, 175, 178, 186, 212, 213, 214, 217, 218, 219, 221, 236, 256, 259, 260, 261, 265, 268, 281, 283, 285, 286, 287, 289, 290, 291, 299, 300, 314, 319, 329, 331, 348, 355, 366, 369, 400, 520, 528, 547, 555, 3870

## All factory paths

0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 37, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 99, 100, 103, 104, 105, 107, 108, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 123, 125, 126, 128, 129, 130, 133, 134, 138, 139, 140, 141, 142, 143, 144, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 175, 176, 178, 180, 182, 184, 185, 186, 187, 188, 189, 192, 193, 195, 196, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 217, 218, 219, 221, 222, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 240, 241, 242, 243, 244, 245, 246, 248, 249, 250, 251, 252, 254, 255, 256, 259, 260, 261, 265, 268, 281, 283, 285, 286, 287, 289, 290, 291, 299, 300, 302, 305, 306, 314, 319, 329, 331, 332, 348, 355, 366, 369, 400, 520, 528, 547, 552, 555, 561, 3870
