#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>
#include <algorithm>
#include <string>
#include <utility>

// Mapper 400 retroUSB 8-BIT XMAS 2017.  Technical sources:
// https://www.nesdev.org/wiki/NES_2.0_Mapper_400
// ILI9341 datasheet v1.11, 8080 MCU 8-bit parallel display interface,
// memory address/format controls and GRAM access (2A/2B/2C/3C/36/3A).
// The 240x320 accessory display remains separate from the NES PPU.
// Write-only digital modeling; no analog gamma, real electrical timing or
// undocumented controller readback. CHR and PRG mapping follow physical pins.
class Mapper400 final : public Mapper {
public:
    static constexpr unsigned LCDWidth=240,LCDHeight=320;
    Mapper400(uint16_t prg) : Mapper(prg,0) {}
    static bool geometry(uint16_t prg,uint16_t chr,uint32_t ram,uint32_t vram) {
        return (prg==128 || prg==256)&&chr==0&&ram==0&&vram==32768;
    }
    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_OBSERVE|MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_MIRRORING;
    }
    void reset() override {
        latch=lower=0;upper=0x80;leds=0xff;csdc=3;
        displayDefaults(); // reset the controller's register view; GRAM separate
    }
    void reset(bool hard) override {
        if(hard){reset();lcd.fill(0);counters.fill(0);pixelCount=0;clipped=0;}
        else {latch=lower=0;upper=0x80;leds=0xff;csdc=3;}
    }
    uint8_t mirroringOverride() const override {return upper&0x20u ?0u:1u;}
    bool cpuMapRead(uint16_t a,uint32_t& m) override {
        if(a<0x8000u)return false;
        unsigned page=a<0xc000u ?(lower&0xf8u)|(latch&7u):(upper&0xf8u)|7u;
        // NES2 declares the actual physical ROM capacity.  Unconnected
        // high address lines mirror the provided chips, never invent data.
        m=(page&(prgBanks-1u))*0x4000u+(a&0x3fffu);return true;
    }
    bool cpuWriteDirect(uint16_t a,uint8_t d) override {
        if((a&0xf800u)==0x6800u){csdc=d&3u;return true;}
        if((a&0xf83fu)==0x7000u){lower=d;return true;}
        if((a&0xf800u)==0x7800u){upper=d;return true;}
        if(a>=0xc000u){latch=d;return true;}
        if(a>=0x8000u){leds=d;return true;}
        return false;
    }
    bool cpuMapWrite(uint16_t,uint32_t&,uint8_t) override {return false;}
    void beforeCpuWrite(uint16_t a,uint8_t d) override {
        // Actual board firmware qualifies all LCD command/data strobes at
        // $00FF.  A full RAMWR transfer contains exactly 163840 writes
        // there, but also ~4800 unrelated RAM/stack/APU writes while CS
        // is low (trace). Those writes are not LCD data. The hardware
        // document's other address-decode possibilities remain unmeasured.
        // Do not consume the simultaneous normal CPU RAM write.
        if(a!=0x00ffu || (csdc&1u))return;
        if(!(csdc&2u)){command(d);return;}
        data(d);
    }
    bool ppuMapRead(uint16_t a,uint32_t& m) override {
        if(a>=0x2000u)return false;
        m=uint32_t((latch>>5)&3u)*8192u+a;return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t& m,uint8_t) override {return ppuMapRead(a,m);}
    uint8_t litLEDs() const {return uint8_t(~leds);}
    bool panelVisible() const {return displayOn&&!sleeping;}
    const uint16_t* gram() const {return lcd.data();}
    uint64_t pixelsWritten() const {return pixelCount;}
    uint64_t clippedPixels() const {return clipped;}
    uint64_t commands(uint8_t cmd) const {return counters[cmd];}
    std::string debugText() const override {
        return "XMAS LCD pixels="+std::to_string(pixelCount)+
            " clipped="+std::to_string(clipped)+" RAMWR="+std::to_string(counters[0x2c])+
            " visible="+std::to_string(panelVisible())+" LED="+std::to_string(litLEDs());
    }
    void saveState(std::vector<uint8_t>& o) const override {
        using namespace ciphernes_state;
        for(uint8_t v:{latch,lower,upper,leds,csdc,cmd,madctl,format,paramCount,componentCount,highByte,red,green})
            write_u8(o,v);
        write_u8(o,displayOn);write_u8(o,sleeping);write_u8(o,writing);write_u8(o,windowComplete);
        for(uint16_t v:{x0,x1,y0,y1,x,y})write_u16(o,v);
        write_bytes(o,params.data(),params.size());write_bytes(o,lcd.data(),sizeof(lcd));
        write_bytes(o,counters.data(),sizeof(counters));write_pod(o,pixelCount);write_pod(o,clipped);
    }
    bool loadState(const uint8_t*& p,const uint8_t* e) override {
        using namespace ciphernes_state;
        Mapper400 fresh(prgBanks);
        for(uint8_t* v:{&fresh.latch,&fresh.lower,&fresh.upper,&fresh.leds,&fresh.csdc,&fresh.cmd,
                        &fresh.madctl,&fresh.format,&fresh.paramCount,&fresh.componentCount,&fresh.highByte,&fresh.red,&fresh.green})
            if(!read_u8(p,e,*v))return false;
        uint8_t on,sleep,wr,done;
        if(!read_u8(p,e,on)||!read_u8(p,e,sleep)||!read_u8(p,e,wr)||!read_u8(p,e,done)||on>1||sleep>1||wr>1||done>1)return false;
        fresh.displayOn=on;fresh.sleeping=sleep;fresh.writing=wr;fresh.windowComplete=done;
        for(uint16_t* v:{&fresh.x0,&fresh.x1,&fresh.y0,&fresh.y1,&fresh.x,&fresh.y})
            if(!read_u16(p,e,*v))return false;
        if(fresh.csdc>3||fresh.paramCount>4||fresh.componentCount>2||
           fresh.x0>fresh.x1||fresh.y0>fresh.y1||fresh.x<fresh.x0||fresh.x>fresh.x1||
           fresh.y<fresh.y0||fresh.y>fresh.y1)return false;
        if(!read_bytes(p,e,fresh.params.data(),fresh.params.size())||
           !read_bytes(p,e,fresh.lcd.data(),sizeof(lcd))||!read_bytes(p,e,fresh.counters.data(),sizeof(counters))||
           !read_pod(p,e,fresh.pixelCount)||!read_pod(p,e,fresh.clipped)||fresh.clipped>fresh.pixelCount)return false;
        *this=std::move(fresh);return true;
    }
private:
    uint8_t latch=0,lower=0,upper=0x80,leds=0xff,csdc=3;
    uint8_t cmd=0,madctl=0,format=0x66,paramCount=0,componentCount=0,highByte=0,red=0,green=0;
    bool displayOn=false,sleeping=true,writing=false,windowComplete=false;
    uint16_t x0=0,x1=239,y0=0,y1=319,x=0,y=0;
    std::array<uint8_t,4> params{};
    std::array<uint16_t,LCDWidth*LCDHeight> lcd{};
    std::array<uint64_t,256> counters{};
    uint64_t pixelCount=0,clipped=0;
    void displayDefaults(){
        cmd=madctl=paramCount=componentCount=highByte=red=green=0;
        format=0x66;displayOn=false;sleeping=true;writing=false;windowComplete=false;
        x0=y0=x=y=0;x1=239;y1=319;params.fill(0);
    }
    void command(uint8_t c) {
        ++counters[c];cmd=c;paramCount=0;componentCount=0;writing=false;
        switch(c){
            case 1:{const uint8_t oldFormat=format,oldAccess=madctl;displayDefaults();format=oldFormat;madctl=oldAccess;break;} // software reset leaves GRAM and these register values
            case 0x10:sleeping=true;break;
            case 0x11:sleeping=false;break;
            case 0x28:displayOn=false;break;
            case 0x29:displayOn=true;break;
            case 0x2c:x=x0;y=y0;writing=true;windowComplete=false;break;
            case 0x3c:writing=true;break;
            default:break;
        }
    }
    void data(uint8_t d){
        if(writing){
            const unsigned pixelMode=format&7u;
            if(pixelMode==5u){
                if(!componentCount){highByte=d;componentCount=1;}
                else {componentCount=0;pixel(uint16_t(uint16_t(highByte)<<8|d));}
            }else if(pixelMode==6u){
                if(componentCount==0){red=d;componentCount=1;}
                else if(componentCount==1){green=d;componentCount=2;}
                else{componentCount=0;pixel(uint16_t((red&0xf8u)<<8|(green&0xfcu)<<3|d>>3));}
            }
        }else if(cmd==0x2a||cmd==0x2b){
            if(paramCount>=4)return;
            params[paramCount++]=d;
            if(paramCount==4){
                const uint16_t a=uint16_t(uint16_t(params[0])<<8|params[1]),b=uint16_t(uint16_t(params[2])<<8|params[3]);
                // Datasheet CASET/PASET restrictions: outside the physical
                // dimensions an invalid address pair is ignored, not a
                // fictitious larger LCD. MV changes the logical axes.
                const unsigned xmax=(madctl&0x20u)?319u:239u,ymax=(madctl&0x20u)?239u:319u;
                if(a>b||b>(cmd==0x2a?xmax:ymax))return;
                if(cmd==0x2a){x0=a;x1=b;x=a;}else{y0=a;y1=b;y=a;}
            }
        }else if(!paramCount&&(cmd==0x36||cmd==0x3a)){
            if(cmd==0x36){
                const bool swapped=(madctl^d)&0x20u;
                madctl=d;
                if(swapped){x0=y0=x=y=0;x1=(d&0x20u)?319u:239u;y1=(d&0x20u)?239u:319u;}
            }else format=d;
            ++paramCount;
        }
    }
    void pixel(uint16_t value){
        unsigned px=x,py=y;
        if(madctl&0x20u)std::swap(px,py);
        ++pixelCount;
        if(windowComplete){++clipped;return;} // default controller WEMODE=0 ignores excess data
        if(px<LCDWidth&&py<LCDHeight){
            if(madctl&((madctl&0x20u)?0x80u:0x40u))px=LCDWidth-1-px;
            if(madctl&((madctl&0x20u)?0x40u:0x80u))py=LCDHeight-1-py;
            if(madctl&8u)value=uint16_t((value&0x07e0u)|((value&31u)<<11)|(value>>11));
            lcd[py*LCDWidth+px]=value;
        }else ++clipped;
        if(x==x1){if(y==y1)windowComplete=true;else{x=x0;++y;}}else ++x;
    }
};
