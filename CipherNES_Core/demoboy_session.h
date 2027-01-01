#pragma once
#include "demoboy_firmware.h"
#include "milogb_adapter.h"
#if defined(CIPHERNES_EMBED_MILOGB)
#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <cmath>
namespace ciphernes_demoboy {
// Owns a separate NES processor/PPU plus the existing ASM DMG core. Not
// admitted into ordinary save-state/TAS formats; qualification required.
class KioskSession {
    Firmware firmware_;
    CaptureBoard board_;
    Handheld handheld_;
    Bus bus_;
    CPU6502 cpu_;
    std::shared_ptr<Cartridge> cart_;
    ClockRatio ratio_;
    uint64_t dueClocks_=0,executedClocks_=0,gbFrames_=0,tvFrames_=0;
    uint8_t line_=0;
    bool prevHeld_=true,valid_=false;
    bool captureEnabled_=true;
    uint32_t irqLength_=64; // provisional; requires independent timing evidence
    uint8_t joypad_=0xff;
    std::vector<int16_t> audio_;
    size_t audioRead_=0;
    uint64_t samplePhase_=0;
    uint32_t sampleRate_=44100;
    bool audioEnabled_=true;
    std::filesystem::path batteryPath_;
    unsigned batteryBytes_=0;
    bool batteryDirty_=false;
    bool configureBattery(const std::vector<uint8_t>& gb,const std::string& saveDirectory){
        const auto kind=gb[0x147],ram=gb[0x149];
        if(kind==0x03||kind==0x1b)batteryBytes_=ram==2?8192:ram==3?32768:0;
        if(kind==0x06)batteryBytes_=512;
        if((kind==0x03||kind==0x1b)&&!batteryBytes_)return false;
        if(!batteryBytes_||saveDirectory.empty())return true;
        batteryPath_=std::filesystem::path(saveDirectory)/(ciphernes_image::sha256(gb.data(),gb.size())+".sav");
        std::error_code ec;
        if(!std::filesystem::exists(batteryPath_,ec))return !ec;
        if(ec||std::filesystem::file_size(batteryPath_,ec)!=batteryBytes_||ec)return false;
        Handheld::Battery data{};std::ifstream in(batteryPath_,std::ios::binary);
        return bool(in.read(reinterpret_cast<char*>(data.data()),batteryBytes_))&&in.peek()==EOF&&handheld_.importBattery(data);
    }
    void collectAudio(){
        Handheld::Audio a;auto n=handheld_.audio(a);
        if(!audioEnabled_){audio_.clear();audioRead_=0;return;}
        // Continuous integer sample-rate conversion. No fractional drift,
        // independent of NES/DMG frame boundaries.
        if(audioRead_){audio_.erase(audio_.begin(),audio_.begin()+audioRead_);audioRead_=0;}
        for(unsigned i=0;i<n;++i){
            samplePhase_+=sampleRate_;
            while(samplePhase_>=44100){samplePhase_-=44100;if(audio_.size()<sampleRate_)audio_.push_back(a[i]);}
        }
    }
    void captureLine(unsigned y) {
        if(!captureEnabled_||y>=144)return;
        const uint8_t* shades=handheld_.shades();
        if(!shades)return;
        // Candidate physical linear capture slots. Verify against firmware
        // nametable/extended-attribute mapping before qualifying the layout.
        for(unsigned t=0;t<20;++t){
            uint8_t lo=0,hi=0;
            for(unsigned x=0;x<8;++x){uint8_t s=shades[y*160+t*8+x]&3;lo|=(s&1)<<(7-x);hi|=((s>>1)&1)<<(7-x);}
            size_t tile=(y/8)*32+t;
            board_.captureWrite(tile*16+y%8,lo);board_.captureWrite(tile*16+y%8+8,hi);
        }
    }
public:
    explicit KioskSession(Firmware f,std::vector<uint8_t> gb,const std::string& saveDirectory={},bool captureEnabled=true):firmware_(std::move(f)),board_(firmware_.border),captureEnabled_(captureEnabled){
        if(firmware_.original.empty()||gb.size()<32768||!handheld_.load(gb)||!configureBattery(gb,saveDirectory))return;
        auto image=firmware_.kioskBusImage();
        cart_=std::make_shared<Cartridge>(image,"demoboy-kiosk",true);
        if(!cart_->attachDemoBoyBoard(&board_))return;
        cpu_.connect(&bus_);bus_.cpu=&cpu_;bus_.insertCartridge(cart_);bus_.reset(true);
        bus_.apu.setAudioEnabled(false); // unused NES-side PCM; preserve digital APU/DMA/IRQ
        valid_=true;
    }
    ~KioskSession(){flushBattery();}
    bool valid()const{return valid_;}
    bool flushBattery(){
        if(!valid_||!batteryDirty_||batteryPath_.empty())return true;
        Handheld::Battery b;if(!handheld_.exportBattery(b))return false;
        std::error_code ec;std::filesystem::create_directories(batteryPath_.parent_path(),ec);if(ec)return false;
        auto tmp=batteryPath_;tmp+=".tmp";
        std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
        if(!out.write(reinterpret_cast<const char*>(b.data()),batteryBytes_))return false;
        out.close();if(!out)return false;
        std::filesystem::rename(tmp,batteryPath_,ec);if(ec)return false;
        batteryDirty_=false;return true;
    }
    void setSampleRate(double rate){if(std::isfinite(rate)&&rate>=8000&&rate<=192000)sampleRate_=uint32_t(std::llround(rate));}
    void enableAudio(bool enabled){audioEnabled_=enabled;if(!enabled){audio_.clear();audioRead_=0;}}
    int takeAudio(int16_t* out,int capacity){
        if(!out||capacity<=0)return 0;
        unsigned count=unsigned(std::min(size_t(capacity),audio_.size()-audioRead_));
        if(count)std::copy_n(audio_.data()+audioRead_,count,out);audioRead_+=count;return int(count);
    }
    void reset(bool hard){
        flushBattery();board_.write4016(0);prevHeld_=true;
        if(hard)board_.clearMemory();
        handheld_.resetPreservingBattery();handheld_.input(joypad_);
        line_=0;dueClocks_=executedClocks_=0;ratio_=ClockRatio{};
        bus_.reset(hard);audio_.clear();audioRead_=0;samplePhase_=0;
    }
    const auto& framebuffer()const{return bus_.ppu.getFrame();}
    uint64_t gbFrames()const{return gbFrames_;}
    uint64_t tvFrames()const{return tvFrames_;}
    uint64_t gbCycles()const{return handheld_.cycles();}
    uint64_t tvDots()const{return bus_.systemClockCounter;}
    const uint8_t* gbShades()const{return handheld_.shades();}
    uint16_t pc()const{return cpu_.PC;}
    unsigned activeBank()const{return board_.activeBank();}
    bool held()const{return board_.resetHeld();}
    uint8_t peekCpu(uint16_t addr){return bus_.cpuRead(addr,true);}
    bool readPpu(uint16_t addr,uint8_t& out){return cart_->ppuRead(addr,out);}
    void setDip(uint8_t d){board_.setDip(d);}
    void input(uint8_t mask){joypad_=mask;handheld_.input(mask);}
    bool runFrame(){
        if(!valid_)return false;
        bus_.ppu.frame_complete=false;
        for(unsigned i=0;i<100000;++i){
            bus_.clock();
            bool held=board_.resetHeld();
            if(held!=prevHeld_){
                if(!held){
                    if(!handheld_.resetPreservingBattery())return false;
                    handheld_.input(joypad_);line_=0;dueClocks_=executedClocks_=0;ratio_=ClockRatio{};
                }
                prevHeld_=held;
            }
            if(!held){
                // Exact same instruction and event boundary as the generic
                // rational step. No batching GB past any NES master dot.
                dueClocks_+=ratio_.advanceNtscGbDot();
                while(executedClocks_<dueClocks_){
                    const auto observed=handheld_.stepObserved();
                    const auto delta=observed&0xffffu;
                    if(!delta)return false;
                    executedClocks_+=delta;
                    const auto cur=(observed>>16)&0xffu;
                    if(cur!=line_&&cur==unsigned(line_+1)&&line_<144)captureLine(line_);
                    line_=uint8_t(cur);
                    if(observed&0x01000000u){++gbFrames_;board_.beginIrq(irqLength_);}
                }
            }
            if(bus_.ppu.frame_complete){++tvFrames_;collectAudio();batteryDirty_=batteryBytes_!=0;return true;}
        }
        return false;
    }
};
}
#endif
