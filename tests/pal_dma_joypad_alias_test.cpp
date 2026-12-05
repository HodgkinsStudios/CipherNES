#include "bus.h"
#include <cassert>
#include <cstdio>
// Direct bus arbitration: PAL hardware does not clock the opposite port
// when a DMA read aliases it while a controller port is the halted address.
// See https://www.nesdev.org/wiki/DMA (register conflicts, PAL behavior).
int main() {
    for(bool pal:{false,true}) for(unsigned port=0;port<2;++port) {
        Bus b;b.setPalTiming(pal);b.reset();
        b.controllerState={{0x80,0x40}};
        const uint16_t halted=uint16_t(0x4016+port);
        const uint16_t alias=uint16_t(0xC016+(port^1));
        b.dmaFetch(alias,halted);
        assert(b.controllerShiftDelay[port]==0);
        assert(b.controllerShiftDelay[port^1]==(pal?0:2));
        b.controllerShiftDelay={{0,0}};
        b.dmaFetch(uint16_t(0xC016+port),halted);
        assert(b.controllerShiftDelay[port]==2 && b.controllerShiftDelay[port^1]==0);
        // Ordinary external reads do not spuriously select either controller.
        b.controllerShiftDelay={{0,0}};b.dmaFetch(alias,0x8000);
        assert(b.controllerShiftDelay[0]==0 && b.controllerShiftDelay[1]==0);
    }
    std::puts("PASS PAL opposite-joypad DMA alias clock suppression; same-port and NTSC controls");
}
