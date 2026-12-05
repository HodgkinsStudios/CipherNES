#include "ciphernes_core.cpp"
#include <cstdio>
#include <algorithm>
// Exact NEStress PRG diagnostic, not part of emulator behavior.
int main(int argc,char**argv) {
    if(argc!=2)return 2;auto*h=ciphernes_create();if(!ciphernes_load_rom(h,argv[1]))return 3;
    auto& b=h->bus;auto& cpu=h->cpu;auto& p=b.ppu;
    for(int f=1;f<=1500;f++) {
        uint8_t btn=((f>=120&&f<125)||(f>=240&&f<1500&&f%120<5))?16:0;
        ciphernes_set_controller(h,0,btn);p.frame_complete=false;
        while(!p.frame_complete){
            bool preDma=b.dmaTransfer;uint16_t pc=cpu.PC;
            bool inTest=pc>=0xaaed&&pc<=0xabdf;
            if(inTest&&b.cpuClockDivider==0&&cpu.complete()) {
                // Only report status-loop exit paths, initial/updated DMA, and setup.
                if(pc==0xaaed||pc==0xab1c||pc==0xab95||pc==0xab14||pc==0xab37||pc==0xab8a||pc==0xabbe) {
                    // Loop entry itself is noisy, so report only if status flags nonzero, or DMA setup.
                    uint8_t status=p.cpuRead(2,true);
                    if(pc==0xaaed||pc==0xab1c||pc==0xab95||((pc==0xab14||pc==0xab37)&&(status&0xc0))||((pc==0xab8a||pc==0xabbe)&&(status&0xa0)))
                        std::printf("F%d PC=%04X sl=%d dot=%d status=%02X OAM0=%02X,%02X,%02X,%02X OAM1Y=%02X OAM8Y=%02X A=%02X\n",f,pc,p.currentScanline(),p.currentCycle(),status,p.oam[0],p.oam[1],p.oam[2],p.oam[3],p.oam[4],p.oam[32],cpu.A);
                }
            }
            b.clock();
            if(inTest&&preDma!=b.dmaTransfer)std::printf("F%d DMA %s PC=%04X sl=%d dot=%d OAMaddr=%02X OAM0=%02X,%02X,%02X,%02X Y1=%02X Y8=%02X page0=%02X,%02X,%02X,%02X\n",f,b.dmaTransfer?"start":"end",pc,p.currentScanline(),p.currentCycle(),p.cpuRead(3,true),p.oam[0],p.oam[1],p.oam[2],p.oam[3],p.oam[4],p.oam[32],b.ram[0x700],b.ram[0x701],b.ram[0x702],b.ram[0x703]);
        }
        int16_t audio[4096];while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
    }ciphernes_destroy(h);
}
