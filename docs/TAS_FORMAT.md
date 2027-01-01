# CipherNES native movie formats (revision 1)

A `.cntas` is an editable, multi-branch project. A `.cnmovie` is a read-only single-branch replay. Neither contains a ROM. This layout is distinct from `PIXELCI1`; renaming a file does not convert its format.

**Simple Studio editor:** New work contains one editable timeline. When an earlier native project has multiple takes, markers or protection, the selected take opens read-only. Explicit conversion creates a separate unmarked single-timeline project and leaves the source intact. The version-1 reader and its branch/marker fields remain compatible; this is an editor change, not a format bump.

All integers are unsigned little-endian 32-bit unless noted. A string is a byte length followed by that many bytes (no terminator/embedded NUL). A blob is a byte count followed by its payload. Identifier fields and explicit limits are checked before applying any machine state.

1. Eight magic bytes: `CNTAS001` for a project, `CNMOV001` for replay.
2. Container version: 1.
3. A sequence of chunks to EOF. Each header is `id, payload_bytes, CRC32` followed by its payload. CRC-32 uses the standard reflected polynomial 0xEDB88320; it detects damaged data, not authorship or tampering. Each ID may appear only once. Unknown IDs with the high bit set are optional and skipped after checksum validation. Unrecognized extension chunks are not round-tripped when a file is rewritten; edit a separate copy if another tool stored optional private extensions. Unknown required IDs fail. The loader rejects trailing partial data.

### Chunk 1: execution manifest (required)

In sequence: policy version 1, core API version, state format version, full loaded-image SHA-256 string (64 lowercase hexadecimal digits), ROM name, source format, optional original input-file SHA-256, region (0 NTSC / 1 PAL / 2 Dendy), connected-pad bit mask (bit 0=P1; bit 1=P2), initial RAM profile (0 auto / 1 zero / 2 Famicom pattern), boundary (0 render / 1 CPU-aligned vblank), consumed lead rows (0 or 1), flags (bit 0 legacy unknown initial condition; bit 1 uninterpreted foreign sync settings), native initial-state blob, initial-battery blob, origin display pixel count and optional 32-bit ARGB pixels. No bit in a row on an absent port is permitted. State and battery blobs are mutually exclusive: an empty pair requests cartridge power-on initialization. The native build must recognize both versions and the bound physical cartridge. New projects default to render timing; import keeps its own policy.

A project's optional state-origin display is exactly 256×240. Replays store no display pixels. Custom host palette, window size and user filesystem paths are not execution parameters.

### Chunk 2: timeline (required)

Branch count and selected zero-based index precede that many branch records. Each record is: protected flag (0/1), name, row count, three bytes per row, marker count, then marker boundary/string pairs. Each row is P1, P2, machine command. In both port masks the eight bits from MSB to LSB are A, B, Select, Start, Up, Down, Left, Right. Command bits 0=soft reset and 1=power; other bits fail. Power wins if both bits are set. The first native row executes at cursor zero. Markers can be at EOF but not beyond it.

The flattened export contains only the selected branch, renamed Replay, and no markers, author notes, screenshots, caches or undo journal. It retains every emulation-relevant input, event and origin seed. The project stores logical branch rows directly on disk; in memory shared chunks avoid copying unchanged prefixes during editing.

### Optional metadata

- `0x80000003`: author string, notes string, rerecord count as little-endian low and high 32-bit words. This counter is editorial metadata, not an authentication claim.
- `0x80000004`: unverified foreign checksum string and originating core/version string. These fields have format-specific byte domains; they are not compared to the full loaded-image SHA-256.

### Bounds and migration

Container maximum: 128 MiB; 64 branches; 10,000,000 total logical rows; up to 100,000 markers per branch; names/markers 256 bytes or less; ROM name 4,096 bytes; source string 40; native initial state 16 MiB; battery seed 8 MiB; author 4,096 bytes; notes 65,536 bytes. Imported FM2/BK2 retain their tighter existing bounds (64 MiB / 3,000,000 rows). The core separately bounds loaded cartridge bytes to 64 MiB. CRC and size checks precede session replacement.

`PIXELCI1` is read as a legacy 32-byte fixed header plus variable ROM name and two pad bytes per row, version 1, with no forced origin or region inference. Legacy export must be requested explicitly and rejects state starts, seeds, non-render timing, non-two-pad wiring and reset/power commands. A successful CI export still loses cartridge hash and origin metadata. Neither native format is a foreign-emulator savestate or a BK2/FM2 exporter.

