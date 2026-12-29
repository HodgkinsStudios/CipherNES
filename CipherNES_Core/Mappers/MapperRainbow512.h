#pragma once
#include "MapperUnrom512.h"
#include "../state_io.h"
#include <vector>
#include <algorithm>

// Historical RAINBOW512 (private-assignment mapper 3870, not mapper 682).
// Factual interface: original developer's sgadrat/fceux rainbow branch,
// src/ines.cpp c1b3d7e0e8474424ef7b7fbdd612d72829a0486f,
// src/boards/rainbow512.cpp fd83ad1a8cb79ff7f66df89beb392ab1b0b89519 and
// rainbow_esp.h a9bec8e09ab4f3ac2cc592856fbe0b86895ce463. This independent
// implementation reuses this project's physical UNROM-512 flash/bank chip.
// Only local documented serial framing, power/IRQ flags and safe offline
// status are modeled. No network stack, external server, real ESP firmware,
// synthesized WiFi association, media downloads, host files or fake packets.
class MapperRainbow512 final : public Mapper {
public:
    explicit MapperRainbow512(const std::vector<uint8_t>&image)
        : Mapper(32,0), board(32,8192,0,true,false,false,image) {reset();}
    static bool geometry(uint16_t prg,uint16_t chr,uint32_t vram,uint32_t wram,bool battery){return prg==32&&chr==0&&vram==8192&&wram==0&&battery;}
    uint32_t capabilities()const override{return board.capabilities()|MAPPER_CAP_CPU_DIRECT|MAPPER_CAP_IRQ;}
    bool usesCpuClock()const override{return true;}
    void cpuClock()override{board.cpuClock();}
    void reset()override{reset(true);}
    void reset(bool hard)override{board.reset(hard);if(hard){enabled=true;irqEnabled=true;last=debug=lastCmd=0;rx.clear();tx.clear();pending.clear();count=unsupported=0;}}
    bool cpuMapRead(uint16_t a,uint32_t&m)override{return board.cpuMapRead(a,m);}
    bool cpuMapWrite(uint16_t a,uint32_t&m,uint8_t b)override{return board.cpuMapWrite(a,m,b);}
    bool ppuMapRead(uint16_t a,uint32_t&m)override{return board.ppuMapRead(a,m);}
    bool ppuMapWrite(uint16_t a,uint32_t&m,uint8_t d)override{return board.ppuMapWrite(a,m,d);}
    bool cpuPeekDirect(uint16_t a,uint8_t&d)const override{
        if(a==0x5000){d=tx.empty()?last:tx.front();return true;}
        if(a==0x5001){d=uint8_t((enabled?1:0)|(irqEnabled?0x40:0)|(ready()?0x80:0));return true;}
        if(a==0x5c03){d=0x20;return true;}return board.cpuPeekDirect(a,d);
    }
    bool cpuReadDirect(uint16_t a,uint8_t&d)override{
        if(a==0x5000){
            if(enabled&&tx.empty()&&!pending.empty()){tx.push_back(last);const auto &message=pending.front();tx.insert(tx.end(),message.begin(),message.end());pending.erase(pending.begin());}
            if(enabled&&!tx.empty()){last=tx.front();tx.erase(tx.begin());}d=last;return true;
        }
        if(a==0x5001||a==0x5c03)return cpuPeekDirect(a,d);return board.cpuReadDirect(a,d);
    }
    bool cpuWriteDirect(uint16_t a,uint8_t d)override{
        if(a==0x5000){if(enabled)accept(d);return true;}
        if(a==0x5001){const bool on=(d&1)!=0;if(enabled&&!on){rx.clear();tx.clear();pending.clear();last=0;}enabled=on;irqEnabled=(d&0x40)!=0;return true;}
        return board.cpuWriteDirect(a,d);
    }
    bool irqState()const override{return irqEnabled&&ready();}
    size_t persistentRamSize()const override{return board.persistentRamSize();}
    void copyPersistentRam(uint8_t*p,size_t n)const override{board.copyPersistentRam(p,n);}
    void restorePersistentRam(const uint8_t*p,size_t n)override{board.restorePersistentRam(p,n);}
    bool persistentRamDirty()const override{return board.persistentRamDirty();}
    void clearPersistentRamDirty()override{board.clearPersistentRamDirty();}
    std::string debugText()const override{return "Rainbow512 offline; local serial messages="+std::to_string(count)+" unsupported="+std::to_string(unsupported)+" last command="+std::to_string(lastCmd)+" IRQ="+std::to_string(irqState())+"; no network/host files";}
    void saveState(std::vector<uint8_t>&out)const override{
        using namespace ciphernes_state;board.saveState(out);write_u32(out,0x31325242u);write_bool(out,enabled);write_bool(out,irqEnabled);write_u8(out,last);write_u8(out,debug);write_u8(out,lastCmd);write_u32(out,count);write_u32(out,unsupported);write_vec(out,rx);write_vec(out,tx);write_u32(out,uint32_t(pending.size()));for(const auto&m:pending)write_vec(out,m);
    }
    bool loadState(const uint8_t*&p,const uint8_t*e)override{
        using namespace ciphernes_state;if(!board.loadState(p,e))return false;uint32_t tag,c,u,n;uint8_t a,b,l;bool en,irq;std::vector<uint8_t> r,t;std::vector<std::vector<uint8_t>> q;
        if(!read_u32(p,e,tag)||tag!=0x31325242u||!read_bool(p,e,en)||!read_bool(p,e,irq)||!read_u8(p,e,a)||!read_u8(p,e,b)||!read_u8(p,e,l)||!read_u32(p,e,c)||!read_u32(p,e,u)||!read_vec(p,e,r)||r.size()>255u||(!r.empty()&&r.size()>r.front())||!read_vec(p,e,t)||t.size()>257u||!read_u32(p,e,n)||n>16)return false;
        for(uint32_t i=0;i<n;++i){std::vector<uint8_t> m;if(!read_vec(p,e,m)||m.size()<2||m.size()>256||m.size()!=size_t(m[0])+1u)return false;q.push_back(std::move(m));}
        enabled=en;irqEnabled=irq;last=a;debug=b;lastCmd=l;count=c;unsupported=u;rx.swap(r);tx.swap(t);pending.swap(q);return true;
    }
private:
    bool ready()const{return enabled&&(!tx.empty()||!pending.empty());}
    void response(std::initializer_list<uint8_t> m){if(pending.size()<16)pending.emplace_back(m);else ++unsupported;}
    void accept(uint8_t d){
        if(rx.empty()&&!d){++unsupported;return;}rx.push_back(d);if(rx.size()<=rx.front())return;
        if(rx.size()!=size_t(rx.front())+1u){rx.clear();++unsupported;return;}
        ++count;lastCmd=rx[1];
        // Documented local board status/readout only. READY means serial
        // controller processed its request, not an associated WiFi or server.
        switch(lastCmd){
        case 0:if(rx.size()==2)response({1,0});else ++unsupported;break;
        case 1:if(rx.size()==2)response({2,1,debug});else ++unsupported;break;
        case 2:if(rx.size()==3)debug=rx[2];else ++unsupported;break;
        case 3:break; // Guest debug text intentionally not persisted or transmitted.
        case 4:tx.clear();pending.clear();break;
        case 8:if(rx.size()==2)response({2,3,6});else ++unsupported;break; // ESP8266 WL_DISCONNECTED
        case 17:if(rx.size()==2)response({2,8,0});else ++unsupported;break; // server disconnected
        default:++unsupported;break;
        }
        rx.clear();
    }
    MapperUnrom512 board;bool enabled=true,irqEnabled=true;uint8_t last=0,debug=0,lastCmd=0;
    uint32_t count=0,unsupported=0;std::vector<uint8_t> rx,tx;std::vector<std::vector<uint8_t>> pending;
};
