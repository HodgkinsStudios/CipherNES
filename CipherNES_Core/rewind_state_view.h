#pragma once
#include "ciphernes_core.h"
#include <cstdint>

// Internal interface for the statically linked frontend. The public C API
// and its caller-owned buffer/lifetime contract remain unchanged.
namespace ciphernes_rewind_state {
struct View {
    const uint8_t* data = nullptr;
    uint32_t size = 0;
    explicit operator bool() const { return data && size; }
};
// The view borrows the core's transient serialization scratch. Consume it
// synchronously, before making another call into the handle. Never retain the
// pointer in the history, across another serialization, reset or destruction.
View borrow(CIPHERNES_Handle* handle);
}
