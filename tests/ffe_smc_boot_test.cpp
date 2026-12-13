// Synthetic SMC loader handoff, trainer placements, register shadows and IRQ.
#include "cartridge.h"
#include "bus.h"
#include "cpu6502.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <memory>
#include <vector>
static void fixture(unsigned mapper,unsigned sub,bool trainer,unsigned prg=8,unsigned chr=4,bool legacy=false) {
    unsigned off=16+(trainer?512:0);std::vector<uint8_t>b(off+prg*16384+chr*8192,0);
    b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=prg;b[5]=chr;b[6]=uint8_t((mapper<<4)|1|(trainer?4:0));b[7]=uint8_t((mapper&0xf0)|(legacy?0:8));b[8]=sub<<4;
    for(unsigned i=0;i<prg*2;++i)std::fill_n(b.begin()+off+i*8192,8192,uint8_t(0x20+i));
    if(trainer){const unsigned load=sub==0?0x7000:0x5c00+sub*256;const unsigned last=load+511;const uint8_t code[]={0xa9,0x5a,0x85,0x12,0xad,uint8_t(last),uint8_t(last>>8),0x85,0x13,0x4c,0x00,0x80};std::copy(std::begin(code),std::end(code),b.begin()+16);b[16+511]=0xad;}
    if(prg>=2){b[off+(prg*2-4)*8192]=0x4c;b[off+(prg*2-4)*8192+1]=0;b[off+(prg*2-4)*8192+2]=0x80;b[off+prg*16384-4]=0;b[off+prg*16384-3]=0x80;}
    std::ofstream f("smc.nes",std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
static uint8_t rd(Cartridge&c,uint16_t a,bool peek=false){uint8_t d=0;assert(c.cpuRead(a,d,peek));return d;}
static void shadows(Cartridge&c,bool four){assert(rd(c,0x5500)==(four?0x42:0x47));for(unsigned i=0;i<4;++i)assert(rd(c,0x5504+i)==c.prgBanks()*2-4+i);}
int main(){
    for(unsigned sub=0;sub<4;++sub){fixture(17,sub,true);auto c=std::make_shared<Cartridge>("smc.nes");assert(c->imageValid());Bus b;CPU6502 cpu;b.cpu=&cpu;cpu.connect(&b);b.insertCartridge(c);b.reset(true);
        const unsigned base=sub?0x5c00+sub*256:0x7000;assert(c->trainerBootAddress()==base&&cpu.PC==base&&!b.ffe4mTrainerPending);assert(rd(*c,base)==0xa9&&rd(*c,base+511)==0xad);shadows(*c,false);
        for(unsigned i=0;i<1500;++i)b.clock();assert(b.ram[0x12]==0x5a&&b.ram[0x13]==0xad);
        assert(rd(*c,0x4500)==rd(*c,0x4500,true)&&rd(*c,0x4501)==rd(*c,0x4501,true));
        assert(c->cpuWrite(0x42fc,0xd0)&&rd(*c,0x4500)==0x74&&rd(*c,0x4500,true)==0x74); // mode 6, one-screen high, writable
        assert(c->cpuWrite(0x43fe,2)&&rd(*c,0x4501)==2&&rd(*c,0x4501,true)==2);
        assert(c->cpuWrite(0x4500,0x77)&&rd(*c,0x5500)==0x77&&c->cpuWrite(0x4504,0x26)&&rd(*c,0x5504)==0x26);
        b.cpuWrite(0x2000,0x80);b.cpuWrite(0x4000,0x35);assert(rd(*c,0x5800)==0x80&&rd(*c,0x5000)==0x35);
        assert(c->cpuWrite(0x500f,0xb1));b.reset(false);shadows(*c,false);assert(rd(*c,0x500f)==0xb1);assert(cpu.PC==0x8000);
        c->resetMapper(true);shadows(*c,false);assert(rd(*c,0x500f)==0);
        // Counter runs on M2 or raw PA12 rises and remains independent of FDS byte IRQ.
        assert(c->cpuWrite(0x4502,0xfe)&&c->cpuWrite(0x4503,0xff));c->cpuClock();assert(!c->irqState());c->cpuClock();assert(c->irqState());
        assert(c->cpuWrite(0x4501,0)&&!c->irqState());assert(c->cpuWrite(0x4500,0x4f)&&c->cpuWrite(0x4502,0xfe)&&c->cpuWrite(0x4503,0xff));c->cpuClock();assert(!c->irqState());
        c->ppuAddressBus(0);c->ppuAddressBus(0x1000);assert(!c->irqState());c->ppuAddressBus(0x1001);assert(!c->irqState());c->ppuAddressBus(0);c->ppuAddressBus(0x1000);assert(c->irqState());
        std::vector<uint8_t>s;c->saveState(s);c->resetMapper(true);const uint8_t*p=s.data();assert(c->loadState(p,p+s.size())&&p==s.data()+s.size()&&c->irqState()&&rd(*c,0x5500)==0x4f);
    }
    fixture(12,1,false);{Cartridge c("smc.nes");assert(c.imageValid()&&c.isFfeMagicCard4m());c.resetMapper(true);shadows(c,true);}
    for(auto v:std::vector<std::vector<unsigned>>{{17,4,8,4},{17,0,1,4},{17,0,33,4},{17,0,8,33}}){fixture(v[0],v[1],false,v[2],v[3]);Cartridge c("smc.nes");assert(!c.imageValid());}
    std::remove("smc.nes");puts("PASS SMC all four trainer addresses and execution, boot shadows and reset, read/peek status, IRQ phase and state, explicit geometry rejection");
}
