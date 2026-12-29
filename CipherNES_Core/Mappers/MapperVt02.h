#pragma once
#include "Mapper.h"
#include "../state_io.h"
#include <array>

// Explicit VT02/OneBus standard-register 2bpp address decoder, distinct
// optional console mode. Primary V.R. Technology VT02 Data Sheet Rev A5
// pp.23-26 and NESdev VT02+ PRG/CHR bank tables, MMC3 forwarding.
// Separately selected VT03 adds bounded 8-bit 4bpp/EVA/CGRAM mode. No
// opcode scrambling, second APU, later SoC peripherals or internal VRAM-as-CHR claimed.
class MapperVt02 final : public Mapper {
public:
    explicit MapperVt02(uint16_t p,bool swapPrg=false,uint16_t splitChr=0,bool vt03=false,bool sports=false):Mapper(p,splitChr),bytes(uint32_t(p)*16384u),videoBytes(splitChr?uint32_t(splitChr)*8192u:bytes),swappedPrg(swapPrg),waixingSplit(splitChr!=0),enhancedVt03(vt03),sportsNativePermutation(sports){reset();}
    static bool geometry(uint16_t p,uint16_t chr){uint32_t n=uint32_t(p)*16384u;return !chr&&n>=0x80000u&&n<=0x2000000u&&!(n&(n-1u));}
    uint32_t capabilities()const override{return MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_MIRRORING|MAPPER_CAP_IRQ|MAPPER_CAP_PPU_ADDRESS_BUS;}
    bool usesPpuClock()const override{return true;}
    void reset()override{cpu.fill(0);video.fill(0);timer=0;counting=irqEnable=irq=false;oldA12=false;unsupported=0;nativeWrites=0;waixingReload=false;waixingIrqClocks=0;waixingIrqAsserts=0;}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{
        if(a<0x8000u||(cpu[11]&0x10u))return false;
        unsigned slot=(a>>13)&3u;if((cpu[5]&0x40u)&&!(slot&1u))slot^=2u;
        uint8_t inner=slot==0?cpu[7]:slot==1?cpu[8]:slot==2?((cpu[11]&0x40u)?cpu[9]:0xfeu):0xffu;
        constexpr uint8_t masks[]={0x3f,0x1f,0x0f,7,3,1,0,0xff};uint8_t mask=masks[cpu[11]&7u];
        uint32_t page=(uint32_t(cpu[0]>>4)<<8)|(cpu[10]&uint8_t(~mask))|(inner&mask);
        m=((page<<13)|(a&0x1fffu))&(bytes-1u);return true;
    }
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t v)override{
        if(a<0x8000u)return false;m=0;if(cpu[11]&8u)return true;
        switch(a&0xe001u){
        case 0x8000:writeCpu(5,uint8_t((v&0xdfu)|(cpu[5]&0x20u)));break;
        case 0x8001:{unsigned i=cpu[5]&7u;if(i<6){constexpr uint8_t vf[]={6,7,2,3,4,5};writeVideo(vf[waixingSplit?5u-i:i],v);}else writeCpu(prgRegister(i==6?7:8),v);break;}
        case 0xa000:writeCpu(6,v);break;
        case 0xc000:writeCpu(1,v);break;
        case 0xc001:writeCpu(2,v);break;
        case 0xe000:writeCpu(3,v);break;
        case 0xe001:writeCpu(4,v);break;
        default:break;
        }return true;
    }
    bool cpuWriteDirect(uint16_t a,uint8_t d)override{
        if(a>=0x4100&&a<=0x410b){++nativeWrites;writeCpu(prgRegister(a&15u),d);return true;}
        if(a>=0x2010&&a<=0x201a){++nativeWrites;unsigned i=a&15u;if(waixingSplit&&i>=2&&i<=7){constexpr uint8_t map[]={3,2,7,6,5,4};i=map[i-2];}
            else if(sportsNativePermutation&&i>=2&&i<=7){constexpr uint8_t map[]={4,7,2,6,5,3};i=map[i-2];}writeVideo(i,d);return true;}
        // These are not ordinary PPU register mirrors on the selected VT
        // device. Preserve explicit unsupported writes instead of accidentally
        // interpreting them as normal $2000-$2007 writes.
        if(a>=0x201b&&a<=0x201f){if(d)++unsupported;return true;}
        return false;
    }
    bool ppuMapRead(uint16_t a,uint32_t&m)override{
        if(a>=0x2000u)return false;
        if(enhancedVt03)return mapVt03Plane(a,0,0,(a>>3)&1u,m);
        if((cpu[5]&0x20u)||video[0]||video[1]||((video[10]&7u)==3u)||((video[10]&7u)==7u)) {m=CHR_OPEN_BUS;return true;}
        unsigned slot=(a>>10)&7u;if(cpu[5]&0x80u)slot^=4u;
        uint8_t inner=slot<2?uint8_t((video[6]&0xfeu)|(slot&1u)):slot<4?uint8_t((video[7]&0xfeu)|(slot&1u)):video[slot-2u];
        constexpr uint8_t masks[]={0xff,0x7f,0x3f,0,0x1f,0x0f,7,0};uint8_t mask=masks[video[10]&7u];
        uint32_t page=(uint32_t(cpu[0]&15u)<<11)|(uint32_t((video[8]>>4)&7u)<<8)|(video[10]&uint8_t(~mask))|(inner&mask);
        m=((page<<10)|(a&0x3ffu))&(videoBytes-1u);return true;
    }
    bool isVt03()const{return enhancedVt03;}
    uint8_t videoControl()const{return video[0];}
    // kind 0 CPU transfer; kind 3/4 background and 5/6 sprite pattern.
    // The VT03 8-bit data bus serial planes occupy sequential 8-byte rows.
    // Faster physical sub-dot sampling is not equivalently timed by this path.
    bool mapVt03Plane(uint16_t a,uint8_t kind,uint8_t attr,unsigned plane,uint32_t&m)const {
        if(a>=0x2000u)return false;
        const uint8_t mode=video[0];
        if((cpu[5]&0x20u)||(mode!=0u&&mode!=0x96u)||video[1]>1u||((video[10]&7u)==3u)||((video[10]&7u)==7u)){m=CHR_OPEN_BUS;return true;}
        const bool bg=kind==3||kind==4,sp=kind==5||kind==6;
        const bool four=bg?(mode&2u):sp?(mode&4u):(mode&6u);
        const bool ext=bg?(mode&16u):sp?(mode&8u):(mode&24u);
        unsigned eva=0;
        if(ext){if(bg)eva=(attr&3u)|((video[1]&1u)?((cpu[6]&1u)<<2):((video[8]&8u)>>1));else if(sp)eva=(attr>>2)&7u;else eva=video[8]&7u;}
        unsigned slot=(a>>10)&7u;if(cpu[5]&0x80u)slot^=4u;
        uint8_t inner=slot<2?uint8_t((video[6]&0xfeu)|(slot&1u)):slot<4?uint8_t((video[7]&0xfeu)|(slot&1u)):video[slot-2u];
        constexpr uint8_t masks[]={0xff,0x7f,0x3f,0,0x1f,0x0f,7,0};uint8_t mask=masks[video[10]&7u];
        uint32_t bank=uint32_t(cpu[0]&15u)<<11;const uint32_t middle=(video[10]&uint8_t(~mask))|(inner&mask);
        bank|=ext?((middle<<3)|eva):((uint32_t((video[8]>>4)&7u)<<8)|middle);
        uint32_t tile=(a&0x3f0u)>>4;uint32_t row=a&7u;
        m=((bank<<(four?11u:10u))+(tile<<(four?5u:4u))+((plane&(four?3u:1u))<<3)+row)&(videoBytes-1u);
        return true;
    }
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t)override{if(a>=0x2000u)return false;m=CHR_OPEN_BUS;return true;}
    uint8_t mirroringOverride()const override{return (cpu[6]&1u)?0u:1u;} // H/V scrolling, complementary nametable arrangement
    bool irqState()const override{return irq;}
    void irqClear()override{irq=false;}
    void ppuAddressBus(uint16_t a)override{bool now=(a&0x1000u)!=0;if(!waixingSplit&&oldA12&&!now&&!(cpu[11]&0x80u))clockTimer();oldA12=now;}
    void ppuClock(int16_t line,int16_t dot,uint64_t)override{
        // Split-ROM Waixing images target an emulator, not physical OneBus.
        // Test its conventional visible-line IRQ interpretation independently.
        if(waixingSplit){if(line>=0&&line<240&&dot==260){++waixingIrqClocks;uint8_t prior=timer;if(!timer||waixingReload){timer=cpu[1];waixingReload=false;}else --timer;if(prior&&!timer&&irqEnable){irq=true;++waixingIrqAsserts;}}return;}
        if(dot==0&&(cpu[11]&0x80u))clockTimer();
    }
    std::string debugText()const override{return std::string(enhancedVt03?"VT03 bounded 8-bit video/CGRAM; native writes=":(waixingSplit?"Waixing split-ROM 2bpp; native writes=":"VT02 standard 2bpp shared ROM; native writes="))+std::to_string(nativeWrites)+" unsupported writes="+std::to_string(unsupported)+" video control="+std::to_string(video[0])+"/"+std::to_string(video[1])+" native IRQ="+std::to_string(irq)+(waixingSplit?(" host clocks="+std::to_string(waixingIrqClocks)+" asserts="+std::to_string(waixingIrqAsserts)):"");}
    void saveState(std::vector<uint8_t>&o)const override{using namespace ciphernes_state;for(auto x:cpu)write_u8(o,x);for(auto x:video)write_u8(o,x);write_u8(o,timer);write_bool(o,counting);write_bool(o,irqEnable);write_bool(o,irq);write_bool(o,oldA12);write_u32(o,unsupported);write_u32(o,nativeWrites);if(waixingSplit){write_bool(o,waixingReload);write_u32(o,waixingIrqClocks);write_u32(o,waixingIrqAsserts);}}
    bool loadState(const uint8_t*&p,const uint8_t*e)override{using namespace ciphernes_state;for(auto&x:cpu)if(!read_u8(p,e,x))return false;for(auto&x:video)if(!read_u8(p,e,x))return false;return read_u8(p,e,timer)&&read_bool(p,e,counting)&&read_bool(p,e,irqEnable)&&read_bool(p,e,irq)&&read_bool(p,e,oldA12)&&read_u32(p,e,unsupported)&&read_u32(p,e,nativeWrites)&&(!waixingSplit||(read_bool(p,e,waixingReload)&&read_u32(p,e,waixingIrqClocks)&&read_u32(p,e,waixingIrqAsserts)));}
private:
    unsigned prgRegister(unsigned i)const{return swappedPrg&&(i==7||i==8)?15u-i:i;}
    void writeCpu(unsigned i,uint8_t v){cpu[i]=v;if(i==2){if(waixingSplit)waixingReload=true;else{timer=cpu[1];counting=true;}}else if(i==3){irqEnable=false;irq=false;}else if(i==4)irqEnable=true;else if(i==5&&(v&0x20u))++unsupported;else if(i==11&&(v&0x20u))++unsupported;}
    void writeVideo(unsigned i,uint8_t v){video[i]=v;if(i<2&&v&&(!enhancedVt03||(i==0&&v!=0x96u)||(i==1&&v>1u)))++unsupported;if(i==10&&((v&7u)==3u||(v&7u)==7u))++unsupported;}
    void clockTimer(){if(!counting)return;if(timer)--timer;if(!timer){if(irqEnable)irq=true;counting=false;}}
    const uint32_t bytes,videoBytes;const bool swappedPrg,waixingSplit,enhancedVt03,sportsNativePermutation;std::array<uint8_t,12>cpu{};std::array<uint8_t,11>video{};uint8_t timer=0;bool counting=false,irqEnable=false,irq=false,oldA12=false;uint32_t unsupported=0,nativeWrites=0,waixingIrqClocks=0,waixingIrqAsserts=0;bool waixingReload=false;
};
