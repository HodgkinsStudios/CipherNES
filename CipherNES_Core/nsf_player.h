#pragma once
#include "nsf_memory.h"
#include "bus.h"
#include "cpu6502.h"
#include <cmath>
// NSF player owns a separate bus/CPU. The ordinary game machine is never
// repurposed or patched. INIT/PLAY use real JSR/RTS; no nested host calls.
struct NsfPlayer {
    NsfMemory memory;
    std::vector<uint8_t> image;
    double seekTarget=-1;
    Bus bus;
    CPU6502 cpu;
    int track=1;
    bool stopped=false, initReturned=false, callActive=true, nmiActive=false,nmiRti=false;
    uint64_t completedCalls=0, playCalls=0, ticks=0;
    double nextPlay=0;
    double outputRate=44100;
    double cpuHz=1789773.0, playHz=0, tickFraction=0, elapsedBase=0;
    uint64_t elapsedAnchor=0;
    std::array<uint8_t,5> peaks{};
    static constexpr double clockHz=236250000.0/44.0;
    NsfPlayer(){cpu.connect(&bus);bus.cpu=&cpu;bus.nsfMemory=&memory;bus.apu.connectBus(&bus);}
    bool load(const uint8_t* p,size_t n){if(!memory.parse(p,n))return false;image.assign(p,p+n);return select(memory.first);}
    double originalRate() const{return 1000000.0/memory.period;}
    double effectiveRate() const{return playHz>0?playHz:originalRate();}
    double masterHz() const{return clockHz*(cpuHz/1789773.0);}
    double interval() const{return playHz==0 && cpuHz==1789773.0?clockHz*memory.period/1000000.0:masterHz()/effectiveRate();}
    bool timing(double hz,double rate){
        if(!std::isfinite(hz)||!std::isfinite(rate)||hz<500000||hz>4000000||(rate!=0&&(rate<10||rate>240)))return false;
        if(hz==cpuHz&&rate==playHz)return true;
        const double remaining=nextPlay-double(ticks), oldInterval=interval();
        elapsedBase=elapsed();elapsedAnchor=ticks;cpuHz=hz;playHz=rate;
        if(initReturned)nextPlay=double(ticks)+remaining*interval()/oldInterval;
        bus.apu.setNsfClock(cpuHz);memory.expansion.configure(outputRate,cpuHz);return true;
    }
    void sampleRate(double rate){outputRate=rate;bus.apu.setSampleRate(rate);bus.apu.setNsfClock(cpuHz);memory.expansion.configure(rate,cpuHz);memory.mix.configure(rate); }
    bool select(int n){
        if(n<1||n>memory.tracks)return false;
        track=n;seekTarget=-1;memory.reset();bus.ram.fill(0);bus.reset(true);bus.apu.setNsfClock(cpuHz);memory.expansion.configure(outputRate,cpuHz);memory.mix.configure(outputRate);
        // NSF initial hardware state per format: reset APU registers, IRQ inhibit,
        // enable four tonal channels. CPU reset completes before JSR fetch.
        for(uint16_t a=0x4000;a<=0x4013;++a)bus.cpuWrite(a,0);
        bus.cpuWrite(0x4015,0);bus.cpuWrite(0x4015,0x0f);bus.cpuWrite(0x4017,0x40);
        cpu.A=uint8_t(n-1);cpu.X=0;cpu.Y=memory.nonreturning()?0x80:0;cpu.SP=0xfd;cpu.P=0x24;cpu.PC=memory.driverBase();
        peaks.fill(0);ticks=completedCalls=playCalls=0;nextPlay=0;tickFraction=elapsedBase=0;elapsedAnchor=0;initReturned=false;callActive=true;nmiActive=nmiRti=false;stopped=false;return true;
    }
    uint64_t frame(){
        if(stopped)return 0;
        // Host presents at 60.0988 fps; NSF PLAY is scheduled independently
        // using the header's microsecond interval and the emulated master clock.
        peaks.fill(0);
        const double exactTicks=89342.0*(cpuHz/1789773.0)+tickFraction;
        const uint64_t frameTicks=uint64_t(exactTicks);tickFraction=exactTicks-frameTicks;
        const double interval=this->interval();
        for(uint64_t i=0;i<frameTicks;++i){
            if(cpu.complete()){
                if(nmiActive){if(nmiRti&&cpu.PC!=memory.driverBase()+29){nmiActive=nmiRti=false;++completedCalls;}else if(cpu.PC==memory.driverBase()+29)nmiRti=true;}
                if(cpu.PC==memory.driverBase()+3){
                    if(callActive){callActive=false;++completedCalls;if(!initReturned){initReturned=true;nextPlay=double(ticks)+interval;if(memory.nonreturning()){cpu.A=uint8_t(track-1);cpu.X=0;cpu.Y=0x81;memory.call(memory.init);cpu.PC=memory.driverBase();callActive=true;}}}
                    if(initReturned&&!memory.nonreturning()&&!memory.noPlay()&&double(ticks)>=nextPlay){memory.call(memory.play);cpu.PC=memory.driverBase();callActive=true;++playCalls;do{nextPlay+=interval;}while(nextPlay<=double(ticks));}
                }
                if(initReturned&&memory.nonreturning()&&!memory.noPlay()&&!nmiActive&&double(ticks)>=nextPlay){cpu.nmi();nmiActive=true;++playCalls;do{nextPlay+=interval;}while(nextPlay<=double(ticks));}
            }
            // Nonreturning diagnostics may legitimately report through WRAM;
            // never overwrite their CPU state or recursively enter PLAY.
            bus.clock();++ticks;
            if(i%24==0)for(int ch=0;ch<5;++ch)peaks[ch]=std::max(peaks[ch],bus.apu.channelLevel(ch));
        }
        return frameTicks;
    }
    bool seekBegin(double seconds){if(!std::isfinite(seconds)||seconds<0||seconds>3600)return false;if(seconds<elapsed()||stopped)select(track);seekTarget=seconds;return true;}
    int seekStep(int budget){if(seekTarget<0)return 1;budget=std::clamp(budget,1,120);int16_t scratch[4096];while(budget--&&elapsed()<seekTarget){frame();while(bus.apu.copyAndClearSamplesI16(scratch,4096)>0){}memory.mix.clearQueues();}if(elapsed()>=seekTarget){seekTarget=-1;return 1;}return 0;}
    double elapsed() const{return elapsedBase+double(ticks-elapsedAnchor)/masterHz();}
};
