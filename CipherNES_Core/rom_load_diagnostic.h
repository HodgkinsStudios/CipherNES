#pragma once
#include <cstdint>

// Diagnostic for the most recent single-image load attempt, not the active ROM.
// The byte counts describe the effective image after any existing normalization.
enum CIPHERNES_RomLoadCode : uint32_t {
    CIPHERNES_ROM_LOAD_NONE = 0,
    CIPHERNES_ROM_LOAD_IO,
    CIPHERNES_ROM_LOAD_INVALID_HEADER,
    CIPHERNES_ROM_LOAD_TRUNCATED_PAYLOAD,
    CIPHERNES_ROM_LOAD_TRAINER_OR_PAYLOAD_SHORT,
    CIPHERNES_ROM_LOAD_UNSUPPORTED_MAPPER,
    CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY,
    CIPHERNES_ROM_LOAD_MISSING_PREREQUISITE,
    CIPHERNES_ROM_LOAD_UNSUPPORTED_CONTAINER,
    CIPHERNES_ROM_LOAD_INVALID_MUSIC,
    CIPHERNES_ROM_LOAD_INVALID_ARGUMENT,
    CIPHERNES_ROM_LOAD_CLOCK_PROFILE_UNSUPPORTED
};
struct CIPHERNES_RomLoadDiagnostic {
    uint32_t code = CIPHERNES_ROM_LOAD_NONE;
    uint32_t mapper = 0xffffffffu; // unknown / not applicable
    uint64_t actualBytes = 0;
    uint64_t requiredBytes = 0; // zero when not established
};
