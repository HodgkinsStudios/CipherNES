#pragma once
#include <cstdint>
#include "../state_io.h"

// Write-mode byte-transfer clock of the FDS RAM adapter behind FFE cards.
// 1792 master clocks / 12 master clocks per NTSC CPU cycle = 149 1/3.
// This models the documented diskless write-mode timing use, not disk I/O.
struct FfeFdsByteIrq {
    uint16_t phase = 0;
    bool running = false, enabled = false, pending = false;
    void reset() { phase = 0; running = enabled = pending = false; }
    bool write(uint16_t addr, uint8_t data) {
        if (addr == 0x4024u) { pending = false; return true; }
        if (addr != 0x4025u) return false;
        const bool nextRunning = (data & 0x64u) == 0x60u;
        if (nextRunning != running) { phase = 0; pending = false; }
        running = nextRunning;
        enabled = (data & 0x80u) != 0;
        return true;
    }
    void clock() {
        if (!running) return;
        phase += 12;
        if (phase >= 1792u) { phase -= 1792u; pending = true; }
    }
    bool irq() const { return enabled && pending; }
    void save(std::vector<uint8_t>& out) const {
        using namespace ciphernes_state;
        write_u16(out,phase); write_bool(out,running); write_bool(out,enabled); write_bool(out,pending);
    }
    bool load(const uint8_t*& p,const uint8_t* end) {
        using namespace ciphernes_state;
        return read_u16(p,end,phase) && phase < 1792u && read_bool(p,end,running) &&
               read_bool(p,end,enabled) && read_bool(p,end,pending);
    }
};
