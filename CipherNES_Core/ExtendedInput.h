#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include "state_io.h"
#include "Vaus.h"
#include "Ps2Mouse.h"

// Logical values after the console's controller input inverter. Not a host
// joystick abstraction: each kind has its own serial latch and wire protocol.
namespace ciphernes_peripheral {
enum Kind : uint8_t { None, SnesPad, SnesMouse, HyperClick, SuborMouse,
    MacroWinners, MegaBook, Yuxing, HoriTrack, PartyTap, MiraclePiano, Ps2Left=14, Ps2Right=15, Ps2Invert=16 };
inline bool ps2Kind(Kind k){return k>=Ps2Left&&k<=Ps2Invert;}
inline bool pointer(Kind k) { return (k>=SnesMouse && k<=HoriTrack)||ps2Kind(k); }
inline bool serialKind(Kind k) {return k>=SnesPad && k<=HoriTrack;}
inline bool slotAllows(unsigned slot,Kind k) {
    if(k==None) return slot<4;
    if(slot>=4)return false;
    if(k==MiraclePiano)return slot==0;
    if(ps2Kind(k))return slot==1;
    if(k==PartyTap)return slot==3;
    if(k==HoriTrack)return slot==3||slot<2;
    if(k==MacroWinners||k==MegaBook)return slot==1;
    if(k==SuborMouse||k==Yuxing)return slot<2;
    return k==SnesPad||k==SnesMouse||k==HyperClick;
}
inline uint8_t signedMagnitude(int v,unsigned max,bool& negative) {
    if(v)negative=v<0;
    return uint8_t((negative?0x80:0)|std::min<unsigned>(unsigned(std::abs(v)),max));
}
struct Serial {
    Kind kind=None;
    bool strobe=false,xneg=false,yneg=false,trackLow=false,trackLeft=true;
    uint8_t sensitivity=0,trackId=1,buttons=0,remainingBytes=0,byteIndex=0;
    uint16_t pad=0;
    int dx=0,dy=0;
    uint32_t report=0;
    uint8_t length=0,at=0;
    std::array<uint8_t,3> bytes{};
    uint64_t lastClock=0;
    bool clocked=false,cloneUnstable=false;
    void reset(bool high=false) {
        const Kind k=kind;const auto speed=sensitivity;const bool l=trackLeft,low=trackLow;const auto id=trackId;
        *this=Serial{};kind=k;strobe=high;sensitivity=speed;trackLeft=l;trackLow=low;trackId=id;
    }
    void attach(Kind k,bool high) {if(kind!=k){*this=Serial{};kind=k;strobe=high;}}
    void motion(int x,int y,uint8_t b) {
        dx=int(std::clamp<int64_t>(int64_t(dx)+x,-32767,32767));
        dy=int(std::clamp<int64_t>(int64_t(dy)+y,-32767,32767));buttons=b&3;
    }
    static uint8_t snesAxis(int v,uint8_t mode,bool& neg) {
        static constexpr uint8_t remap[2][8]={{0,1,2,3,8,10,12,21},{0,1,4,9,12,20,24,28}};
        if(v)neg=v<0;const unsigned m=std::abs(v);
        return uint8_t((neg?0x80:0)|(mode?remap[mode-1][std::min(m,7u)]:std::min(m,63u)));
    }
    void loadMacro() {
        if(remainingBytes==0) {
            const int x=std::clamp(dx,-31,31), y=std::clamp(dy,-31,31);dx=dy=0;
            const uint8_t b=uint8_t((buttons&1?0x80:0)|(buttons&2?0x40:0));
            auto small=[](int v){return v<0?3u:v>0?1u:0u;};
            if(std::abs(x)<=1&&std::abs(y)<=1) {
                bytes[0]=uint8_t(b|(kind==MacroWinners? (small(x)<<4)|(small(y)<<2):(small(x)<<2)|small(y)));remainingBytes=1;
            } else {
                const unsigned mx=unsigned(std::abs(x)),my=unsigned(std::abs(y));
                const uint8_t dirs=uint8_t((x<0?8:0)|((mx>>4)<<2)|(y<0?2:0)|(my>>4));
                if(kind==MacroWinners) {bytes[0]=b|uint8_t(dirs<<2)|1;bytes[1]=uint8_t((mx&15)<<2)|2;bytes[2]=uint8_t((my&15)<<2)|3;}
                else {bytes[0]=b|0x10|dirs;bytes[1]=uint8_t(0x20|(mx&15));bytes[2]=uint8_t(0x30|(my&15));}
                remainingBytes=3;
            }
            byteIndex=0;
        } else if(at>=length) ++byteIndex;
        if(byteIndex>=remainingBytes){remainingBytes=0;loadMacro();return;}
        report=bytes[byteIndex];length=8;at=0;
    }
    static uint32_t serialPacket(uint8_t data) {
        // Seven data bits transmitted low-bit first, framed by start 0 and stop 1.
        uint32_t r=0;for(unsigned n=0;n<7;++n)r=(r<<1)|((data>>n)&1);return ((r<<1)|1)^0x1FFu;
    }
    void latch() {
        at=0;clocked=false;cloneUnstable=false;
        if(kind==SnesPad) {report=pad&0xFFF0u;length=16;return;}
        if(kind==MacroWinners||kind==MegaBook) { // old report position needed to advance packet byte on subsequent strobe
            return;
        }
        if(kind==SnesMouse||kind==HyperClick) {
            const uint8_t y=kind==SnesMouse?snesAxis(dy,sensitivity,yneg):signedMagnitude(dy,trackLow?31:63,yneg);
            const uint8_t x=kind==SnesMouse?snesAxis(dx,sensitivity,xneg):signedMagnitude(dx,trackLow?31:63,xneg);
            report=(uint32_t(1|((kind==SnesMouse?sensitivity:0)<<4)|((buttons&1)?0x40:0)|((buttons&2)?0x80:0))<<16)|(uint32_t(y)<<8)|x;
            length=32;
        } else if(kind==SuborMouse) {
            const int x=std::clamp(dx,-127,127),y=std::clamp(dy,-127,127);
            // Long motion uses magnitudes. A selectable E-always variant supports
            // observed software which requires it even for button-only reports.
            const unsigned b=(buttons&1?0x80u:0)|(buttons&2?0x40u:0)|((trackLow||std::abs(x)>1||std::abs(y)>1)?0x20u:0)|(y<0?8u:y>0?4u:0)|(x<0?2u:x>0?1u:0);
            report=(b<<16)|(unsigned(std::abs(x))<<8)|unsigned(std::abs(y));length=24;
        } else if(kind==Yuxing) {
            // Standard serial mouse framing, inverted by console pins. Yuxing
            // exchanges the X/Y streams; host positive Y is downward.
            const uint8_t x=uint8_t(std::clamp(dx,-128,127));const uint8_t y=uint8_t(std::clamp(dy,-128,127));
            const uint8_t h=uint8_t(0x40|(buttons&1?0:0x20)|(buttons&2?0x10:0)|((x>>6)<<2)|(y>>6));
            report=(serialPacket(h)<<18)|(serialPacket(y&63)<<9)|serialPacket(x&63);length=27;
        } else if(kind==HoriTrack) {
            auto axis=[this](int v){return uint8_t((std::clamp(trackLow?v/2:v,-8,7)&15)^15);};
            const uint8_t a=trackLeft?axis(dy):axis(-dx),b=trackLeft?axis(dx):axis(dy);
            report=(uint32_t((pad>>8)&255)<<16)|(uint32_t(a<<4|b)<<8)|uint8_t((trackLeft?0x80:0)|(trackLow?0x40:0)|(trackId<<4));length=24;
        } else {report=0;length=0;}
        dx=dy=0;
    }
    void write(bool high) {
        if(!serialKind(kind))return;
        if(high==strobe)return;
        if(kind==Yuxing) {if(high)latch();}
        else if(!high) {if(kind==MacroWinners||kind==MegaBook)loadMacro();else latch();}
        strobe=high;
    }
    bool highClock()const{return kind==SnesMouse||kind==HyperClick||kind==Yuxing;}
    uint8_t read()const {
        if(!serialKind(kind))return 0;
        if(strobe&&kind!=Yuxing) return kind==SnesPad||kind==HoriTrack?uint8_t((pad>>15)&1):0;
        if(at<length)return uint8_t((report>>(length-at-1))&1);
        if(kind==HyperClick)return at==32;
        if(kind==Yuxing)return 0;
        return 1;
    }
    void advance(uint64_t cycle) {
        if(!serialKind(kind))return;
        if(strobe&&kind!=Yuxing) {
            if(kind==SnesMouse)sensitivity=(sensitivity+1)%3;
            return;
        }
        if(kind==HyperClick&&clocked&&cycle-lastClock<(at==16?28u:14u)) {
            // Physical output is documented unstable below this spacing;
            // hold rather than invent a repeatable proprietary MCU pattern.
            cloneUnstable=true;lastClock=cycle;return;
        }
        clocked=true;lastClock=cycle;if(at<33)++at;
    }
    void save(std::vector<uint8_t>& o)const {
        using namespace ciphernes_state;
        write_u8(o,kind);for(bool v:{strobe,xneg,yneg,trackLow,trackLeft,clocked,cloneUnstable})write_bool(o,v);
        for(auto v:{sensitivity,trackId,buttons,remainingBytes,byteIndex,length,at})write_u8(o,v);
        write_u16(o,pad);write_u16(o,uint16_t(int16_t(dx)));write_u16(o,uint16_t(int16_t(dy)));write_u32(o,report);write_u64(o,lastClock);write_bytes(o,bytes.data(),bytes.size());
    }
    bool load(const uint8_t*&p,const uint8_t*e,unsigned slot) {
        using namespace ciphernes_state;uint8_t k=0;uint16_t x=0,y=0;
        if(!read_u8(p,e,k)||k>Ps2Invert||!slotAllows(slot,Kind(k)))return false;kind=Kind(k);
        for(bool*v:{&strobe,&xneg,&yneg,&trackLow,&trackLeft,&clocked,&cloneUnstable}){uint8_t b;if(!read_u8(p,e,b)||b>1)return false;*v=b!=0;}
        for(auto*v:{&sensitivity,&trackId,&buttons,&remainingBytes,&byteIndex,&length,&at})if(!read_u8(p,e,*v))return false;
        if(!read_u16(p,e,pad)||!read_u16(p,e,x)||!read_u16(p,e,y)||!read_u32(p,e,report)||!read_u64(p,e,lastClock)||!read_bytes(p,e,bytes.data(),bytes.size()))return false;
        dx=int16_t(x);dy=int16_t(y);return sensitivity<=2&&trackId>=1&&trackId<=2&&buttons<=3&&remainingBytes<=3&&byteIndex<=2&&length<=32&&at<=33&&dx>=-32767&&dy>=-32767;
    }
};

struct Party {
    uint8_t buttons=0, latched=0,index=0;bool high=false;
    void write(bool s){if(s){latched=buttons;index=0;}else if(high)latched=buttons;high=s;}
    uint8_t read()const {const uint8_t n=high?buttons:latched;return index<2?uint8_t(((n>>(index*3))&7u)<<2):0x14;}
    void advance(){if(!high&&index<2)++index;}
    void save(std::vector<uint8_t>&o)const{using namespace ciphernes_state;write_u8(o,buttons);write_u8(o,latched);write_u8(o,index);write_bool(o,high);}
    bool load(const uint8_t*&p,const uint8_t*e){using namespace ciphernes_state;uint8_t h;return read_u8(p,e,buttons)&&buttons<64&&read_u8(p,e,latched)&&latched<64&&read_u8(p,e,index)&&index<=2&&read_u8(p,e,h)&&h<=1&&(high=h,true);}
};

// Bidirectional controller-port byte transport. The short and long command
// apertures are characterized around 12/79 CPU cycles; the discriminator
// between those ranges is a software model, not a measured ASIC boundary.
struct Miracle {
    enum Mode:uint8_t{Idle,Receive,Transmit};Mode mode=Idle;
    bool high=false,haveByte=false;
    uint64_t clocks=0,rise=0;
    uint8_t index=0,rx=0,tx=0,channel=0;
    std::deque<uint8_t> incoming,outgoing;
    std::vector<uint8_t> sysex;
    static constexpr size_t cap=4096;
    void reset() {*this=Miracle{};}
    bool push(const uint8_t*data,size_t n){if(n>cap-incoming.size())return false;for(size_t i=0;i<n;++i)incoming.push_back(data[i]);return true;}
    bool pushNote(unsigned key,unsigned velocity){if(key>127||velocity>127)return false;const uint8_t m[]={uint8_t(0x90|channel),uint8_t(key),uint8_t(velocity)};return push(m,3);}
    bool panel(unsigned button,bool pressed){if(button>7)return false;const uint8_t m[]={0xF0,0,0,0x42,1,1,uint8_t(button|(pressed?8:0)),0xF7};return push(m,sizeof m);}
    void sysexByte(uint8_t b) {
        // The physical firmware does not require F7. Complete known fixed-size
        // commands as soon as their bytes arrive; the memory test can answer
        // even with no parameters and optional channel selection follows.
        if(b==0xF0){sysex.clear();sysex.push_back(b);return;}
        if(sysex.empty()||b>=0xF8)return;
        if(b>=0x80){sysex.clear();return;}
        if(sysex.size()>=64){sysex.clear();return;}sysex.push_back(b);
        if(sysex.size()>=6&&sysex[1]==0&&sysex[2]==0&&sysex[3]==0x42&&sysex[4]==1){
            const auto cmd=sysex[5];const auto n=sysex.size();
            if(n==6){
                if(cmd==4){const uint8_t v[]={0xF0,0,0,0x42,1,5,2,3,0xF7};push(v,sizeof v);sysex.clear();}
                else if(cmd==7){incoming.clear();sysex.clear();}
                else if(cmd==0x0B){const uint8_t v[]={0xF0,0,0,0x42,1,0x0B,1,0xF7};push(v,sizeof v);}
                else if(cmd==8||cmd==9)sysex.clear();
            }
            if(n==7&&(cmd==0x0A||cmd==0x0B))channel=b&15;
            if((n==7&&cmd==2)||(n==8&&(cmd==0x0A||cmd==0x0B))||(n==9&&cmd==6))sysex.clear();
        }
    }
    void received(uint8_t b) {
        if(outgoing.size()<cap)outgoing.push_back(b);
        sysexByte(b);
        if(b==0xFF){incoming.clear();sysex.clear();channel=0;}
    }
    void commenceRx(){mode=Receive;index=0;haveByte=!incoming.empty();if(haveByte)rx=incoming.front();}
    void commenceTx(){mode=Transmit;index=0;tx=0;}
    void write(bool s) {
        if(mode==Transmit){high=s;return;}
        if(s&&!high){rise=clocks;mode=Idle;index=0;haveByte=false;}
        if(!s&&high){if(clocks-rise>=40)commenceTx();else commenceRx();}
        high=s;
    }
    uint8_t read()const {
        if(mode!=Receive)return 0;
        if(index==0)return haveByte;
        return haveByte&&index<=8?uint8_t((uint8_t(~rx)>>(8-index))&1):0;
    }
    void advance() {
        if(mode==Idle&&high&&clocks-rise>=40)commenceTx();
        if(mode==Receive){if(!haveByte){mode=Idle;return;}if(++index==9){incoming.pop_front();mode=Idle;index=0;haveByte=false;}return;}
        if(mode==Transmit){tx=uint8_t((tx<<1)|(high?1:0));if(++index==8){received(tx);mode=Idle;index=0;rise=clocks;}}
    }
    void tick(){++clocks;}
    void save(std::vector<uint8_t>&o)const{using namespace ciphernes_state;write_u8(o,mode);write_bool(o,high);write_bool(o,haveByte);write_u64(o,clocks);write_u64(o,rise);for(auto v:{index,rx,tx,channel})write_u8(o,v);for(auto*q:{&incoming,&outgoing}){write_u16(o,uint16_t(q->size()));for(uint8_t b:*q)write_u8(o,b);}write_u8(o,uint8_t(sysex.size()));write_bytes(o,sysex.data(),sysex.size());}
    bool load(const uint8_t*&p,const uint8_t*e){using namespace ciphernes_state;uint8_t m,h,r,n;if(!read_u8(p,e,m)||m>Transmit||!read_u8(p,e,h)||h>1||!read_u8(p,e,r)||r>1||!read_u64(p,e,clocks)||!read_u64(p,e,rise)||rise>clocks)return false;mode=Mode(m);high=h;haveByte=r;for(auto*v:{&index,&rx,&tx,&channel})if(!read_u8(p,e,*v))return false;if(index>8||channel>15||(mode==Transmit&&index>7))return false;for(auto*q:{&incoming,&outgoing}){uint16_t count;if(!read_u16(p,e,count)||count>cap||size_t(e-p)<count)return false;q->assign(p,p+count);p+=count;}if(haveByte&&(incoming.empty()||incoming.front()!=rx||mode!=Receive))return false;if(!read_u8(p,e,n)||n>64||size_t(e-p)<n)return false;sysex.assign(p,p+n);p+=n;return true;}
};

struct Group {
    std::array<Serial,4> device{};
    Party party{};Miracle miracle{};Ps2Mouse ps2{};
    Vaus chainSecond{};uint8_t chainMode=0;uint64_t cycle=0;bool connected=false;
    void refresh(){connected=chainMode!=0;for(const auto&d:device)connected=connected||d.kind!=None;}
    bool active()const{return connected;}
    void reset(){for(auto&d:device)d.reset();party=Party{};miracle.reset();ps2.reset(ps2Kind(device[1].kind)?Ps2Mouse::Wiring(device[1].kind-Ps2Left):Ps2Mouse::Left90);chainSecond.reset();cycle=0;}
    void attach(unsigned slot,Kind kind,bool high){if(device[slot].kind==kind)return;device[slot].attach(kind,high);if(slot==3){party=Party{};party.high=high;}if(slot==0)miracle.reset();if(slot==1)ps2.reset(ps2Kind(kind)?Ps2Mouse::Wiring(kind-Ps2Left):Ps2Mouse::Left90);if(kind==HoriTrack)device[slot].trackId=slot<2?2:1;refresh();}
    bool highClock(unsigned port)const{return device[port].highClock()||device[port+2].highClock()||(port==0&&device[0].kind==MiraclePiano);}
    uint8_t front(unsigned port)const{return device[port].kind==MiraclePiano?miracle.read():ps2Kind(device[port].kind)?ps2.readPin():device[port].read();}
    uint8_t expansion(unsigned port)const{return (device[port+2].kind==PartyTap?party.read():uint8_t(device[port+2].read()<<1));}
    void write(bool high,bool pal){for(auto&d:device)d.write(high);if(device[3].kind==PartyTap)party.write(high);if(device[0].kind==MiraclePiano)miracle.write(high);if(chainMode)chainSecond.write(high,pal);}
    void writePort(uint8_t output,bool pal){write((output&1)!=0,pal);if(ps2Kind(device[1].kind))ps2.writePort(output);}
    void advance(unsigned p){device[p].advance(cycle);device[p+2].advance(cycle);if(p==1&&device[3].kind==PartyTap)party.advance();if(p==0&&device[0].kind==MiraclePiano)miracle.advance();if(p==1&&chainMode)chainSecond.advance();}
    void tick(bool pal){++cycle;if(device[0].kind==MiraclePiano)miracle.tick();if(ps2Kind(device[1].kind))ps2.tick(pal);if(chainSecond.busy)chainSecond.clock(pal);}
    void save(std::vector<uint8_t>&o)const{using namespace ciphernes_state;for(auto&d:device)d.save(o);party.save(o);miracle.save(o);write_u8(o,chainMode);chainSecond.save(o);write_u64(o,cycle);if(ps2Kind(device[1].kind)){write_u8(o,0xb4);ps2.save(o);}}
    bool load(const uint8_t*&p,const uint8_t*e,bool pal){using namespace ciphernes_state;for(unsigned i=0;i<4;++i)if(!device[i].load(p,e,i))return false;if(!party.load(p,e)||!miracle.load(p,e)||!read_u8(p,e,chainMode)||chainMode>2||!chainSecond.load(p,e,pal)||chainSecond.connected!=(chainMode!=0)||!read_u64(p,e,cycle))return false;for(auto&d:device)if(d.clocked&&d.lastClock>cycle)return false;if(ps2Kind(device[1].kind)){uint8_t tag;if(!read_u8(p,e,tag)||tag!=0xb4||!ps2.load(p,e,Ps2Mouse::Wiring(device[1].kind-Ps2Left)))return false;}refresh();return true;}
};
}
