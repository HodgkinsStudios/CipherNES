#pragma once
// Compile-time diagnostic instrumentation. No code or storage in production
// objects unless explicitly compiled with CIPHERNES_DIAGNOSTIC_TRACE.
#ifdef CIPHERNES_DIAGNOSTIC_TRACE
#include <cstdint>
#include <cstddef>
namespace ciphernes_trace {
extern bool active;
extern uint64_t tick;
extern unsigned frame;
extern int scanline, dot;
void emit(const char* event, uint64_t a=0, uint64_t b=0,
          uint64_t c=0, uint64_t d=0, uint64_t e=0, uint64_t f=0);
void snapshot(const char* event, unsigned index, const uint8_t* data, size_t size);
}
#define CN_TRACE(...) do { if (ciphernes_trace::active) ciphernes_trace::emit(__VA_ARGS__); } while (0)
#else
#define CN_TRACE(...) do {} while (0)
#endif
