// Synthetic Magic Card trainers may change the mapped reset vector before RTS.
#include "cartridge.h"
#include "bus.h"
#include "cpu6502.h"
#include "ciphernes_core.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* path, unsigned mapper, bool legacy) {
    constexpr unsigned off=528, prg=16*16384;
    std::vector<uint8_t> b(off+prg,0xea);
    std::fill_n(b.begin(),off,0); b[0]='N'; b[1]='E'; b[2]='S'; b[3]=26;
    b[4]=16; b[6]=uint8_t((mapper<<4)|5); b[7]=legacy?0:8; b[8]=mapper==6&&!legacy?0x10:0;
    // Select reverse UOROM, then bank 3 at $C000-$FFFF.
    const uint8_t trainer[]={0xa9,0x60,0x8d,0xff,0x42,0xa9,0x03,0x8d,0x00,0x80,0x60};
    std::copy(std::begin(trainer),std::end(trainer),b.begin()+19);
    for(unsigned i=0;i<16;++i){b[off+i*16384+0x3ffc]=0; b[off+i*16384+0x3ffd]=0xc2;}
    b[off+3*16384+0x3ffc]=0; b[off+3*16384+0x3ffd]=0xc1;
    const uint8_t target[]={0xa9,0x5a,0x85,0x11,0x4c,0x04,0xc1};
    std::copy(std::begin(target),std::end(target),b.begin()+off+3*16384+0x100);
    std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
    for(unsigned mapper:{6u,8u}) for(bool legacy:{false,true}){
        fixture("trainer.nes",mapper,legacy);
        auto c=std::make_shared<Cartridge>("trainer.nes"); assert(c->imageValid());
        Bus b; CPU6502 cpu; b.cpu=&cpu; cpu.connect(&b); b.insertCartridge(c); b.reset(true);
        assert(b.ffe4mTrainerPending&&cpu.PC==0x7003&&cpu.SP==0xfb);
        // FFE trainer return is pending, but a home NTSC MMC1/Color Dreams terminal M2 write is not.
        assert(!b.pendingBoardWrite);
        constexpr uint32_t quiescentStateVersion=28u;
        std::vector<uint8_t> pending; b.saveState(pending);
        for(int i=0;i<1500;++i)b.clock(); assert(!b.ffe4mTrainerPending&&b.ram[0x11]==0x5a);
        b.reset(true);const uint8_t* p=pending.data();assert(b.loadState(p,p+pending.size(),quiescentStateVersion)&&p==pending.data()+pending.size());
        // Bus state does not itself serialize CPU registers; restore pending CPU state.
        cpu.PC=0x7003;cpu.SP=0xfb;
        for(int i=0;i<1500;++i)b.clock();assert(!b.ffe4mTrainerPending&&b.ram[0x11]==0x5a);
        b.reset(false);assert(!b.ffe4mTrainerPending);
        // Old v23 states contain no deferred flag; keep their historical RTS stack.
        std::vector<uint8_t> old, cartState;b.saveState(old);c->saveState(cartState);
        auto where=std::search(old.begin(),old.end(),cartState.begin(),cartState.end());assert(where!=old.end());
        const auto tail=where+cartState.size();old.erase(tail-5,tail); // v25 2M shadow registers
        old.pop_back();p=old.data();assert(b.loadState(p,p+old.size(),23)&&p==old.data()+old.size()&&!b.ffe4mTrainerPending);
    }
    std::remove("trainer.nes");puts("PASS mapper 6/8 legacy and NES2 trainers change reset bank, pending state, soft reset and v23 migration");
}
