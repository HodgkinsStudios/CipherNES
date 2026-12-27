#pragma once
#include <algorithm>
#include <cstdint>
#include <deque>
#include "state_io.h"

namespace ciphernes_peripheral {
// PS/2 physical byte format: start low, eight LSB-first bits, odd parity,
// stop high. A separate controller-port adapter selects clock/data with OUT2.
// The empirically compatible direct-adapter half-clock is 70 CPU cycles
// (~12.8 kHz NTSC). The rotation and button wiring are configurable variants,
// not modifications to generic PS/2 traffic.
struct Ps2Mouse {
    enum Wiring:uint8_t {Left90,Right90,InvertX};
    enum Phase:uint8_t {Idle,HostFrame,LinkAck,DeviceFrame};
    static constexpr unsigned Half=70,MaxQueue=64;
    Wiring wiring=Left90;Phase phase=Idle;
    bool hostReleased=true,deviceReleased=true,clockHigh=true,dataSelected=false;
    bool remote=false,reporting=false,scaling=false,rxParity=true,parityValid=true;
    uint8_t index=0,byte=0,ones=0,expect=0,resolution=2,sampleRate=100,buttons=0;
    uint16_t countdown=0;
    uint32_t streamTicks=0;
    int dx=0,dy=0;
    uint8_t lastOut=0,previousButtons=0;
    std::deque<uint8_t> reply;
    void reset(Wiring w){*this=Ps2Mouse{};wiring=w;}
    void motion(int x,int y,unsigned b){
        dx=int(std::clamp<int64_t>(int64_t(dx)+x,-32767,32767));
        dy=int(std::clamp<int64_t>(int64_t(dy)+y,-32767,32767));buttons=b&7;
    }
    bool dataLine()const{return hostReleased&&deviceReleased;}
    uint8_t readPin()const{return dataSelected?uint8_t(!dataLine()):uint8_t(clockHigh);}
    void writePort(uint8_t output){
        const bool right=wiring==Right90;
        dataSelected=right?!(output&4):bool(output&4);
        hostReleased=right?!(output&1):bool(output&1);
    }
    void enqueue(uint8_t b){if(reply.size()<MaxQueue)reply.push_back(b);}
    uint8_t wireButtons() const {
        const bool l=buttons&1,r=buttons&2,m=buttons&4;
        return wiring==Right90?uint8_t((l?4:0)|(r?1:0)|(m?2:0)):uint8_t((l?2:0)|(r?1:0)|(m?4:0));
    }
    void packet(){
        int x=0,y=0;if(wiring==Right90){x=dy;y=-dx;}else if(wiring==InvertX){x=-dx;y=dy;}else{x=-dy;y=dx;}
        auto displacement=[&](int v){if(resolution<2)v/=1<<(2-resolution);else if(resolution>2)v*=1<<(resolution-2);
            if(scaling){int sign=v<0?-1:1;unsigned m=unsigned(v<0?-v:v);const unsigned map[]={0,1,1,3,6,9};v=sign*int(m<6?map[m]:m*2);}return v;};
        x=displacement(x);y=displacement(y);
        const auto b=wireButtons();
        const uint8_t header=uint8_t(b|8|(x<0?16:0)|(y<0?32:0)|(x<-255||x>255?64:0)|(y<-255||y>255?128:0));
        x=std::clamp(x,-255,255);y=std::clamp(y,-255,255);
        enqueue(header);enqueue(uint8_t(x));enqueue(uint8_t(y));
        dx=dy=0;previousButtons=buttons;
    }
    void defaults(){remote=false;reporting=false;scaling=false;resolution=2;sampleRate=100;expect=0;streamTicks=0;}
    void command(uint8_t b){
        if(expect){if(expect==0xe8)resolution=b&3;else sampleRate=b?b:100;expect=0;enqueue(0xfa);return;}
        switch(b){
        case 0xff:reply.clear();defaults();dx=dy=0;enqueue(0xfa);enqueue(0xaa);enqueue(0);break;
        case 0xf0:remote=true;enqueue(0xfa);break;
        case 0xeb:enqueue(0xfa);packet();break;
        case 0xea:remote=false;enqueue(0xfa);break;
        case 0xf4:reporting=true;enqueue(0xfa);break;
        case 0xf5:reporting=false;enqueue(0xfa);break;
        case 0xf6:defaults();enqueue(0xfa);break;
        case 0xf2:enqueue(0xfa);enqueue(0);break;
        case 0xe9:enqueue(0xfa);enqueue(uint8_t(wireButtons()|(remote?64:0)|(reporting?32:0)|(scaling?16:0)));enqueue(resolution);enqueue(sampleRate);break;
        case 0xe6:scaling=false;enqueue(0xfa);break;
        case 0xe7:scaling=true;enqueue(0xfa);break;
        case 0xe8:case 0xf3:expect=b;enqueue(0xfa);break;
        case 0xfe:enqueue(lastOut);break;
        default:enqueue(0xfe);break;
        }
    }
    void beginReceive(){phase=HostFrame;index=byte=ones=0;parityValid=true;deviceReleased=true;clockHigh=true;countdown=Half;}
    void beginTransmit(){phase=DeviceFrame;index=ones=0;byte=reply.front();reply.pop_front();deviceReleased=false;clockHigh=true;countdown=Half;}
    void ready(){phase=Idle;index=countdown=0;clockHigh=deviceReleased=true;}
    void tick(bool pal){
        if(reporting&&!remote&&++streamTicks>=uint32_t((pal?1662607u:1789773u)/std::max(1u,unsigned(sampleRate)))){
            streamTicks=0;if((dx||dy||buttons!=previousButtons)&&reply.size()<=MaxQueue-3)packet();
        }
        if(phase==Idle){if(!hostReleased)beginReceive();else if(!reply.empty())beginTransmit();return;}
        if(phase==DeviceFrame&&!hostReleased&&clockHigh){reply.clear();beginReceive();return;}
        if(countdown&&--countdown)return;
        clockHigh=!clockHigh;countdown=Half;
        if(!clockHigh)return; // host samples on falling edge; device reads host on rising edge
        if(phase==HostFrame){
            const bool bit=dataLine();
            if(index==0){if(bit){ready();return;}}
            else if(index<=8){if(bit){byte|=uint8_t(1u<<(index-1));++ones;}}
            else if(index==9){rxParity=bit;parityValid=((ones+(bit?1:0))&1)!=0;}
            else {const bool ok=bit&&parityValid;deviceReleased=!ok;phase=LinkAck;index=0;
                if(ok)command(byte);else enqueue(0xfe);return;}
            ++index;return;
        }
        if(phase==LinkAck){ready();return;}
        if(phase==DeviceFrame){
            if(index==10){lastOut=byte;ready();return;}
            ++index;
            if(index<=8){const bool bit=(byte>>(index-1))&1;deviceReleased=bit;ones+=bit?1:0;}
            else if(index==9)deviceReleased=(ones&1)==0;
            else deviceReleased=true;
        }
    }
    void save(std::vector<uint8_t>&o)const{
        using namespace ciphernes_state;write_u8(o,wiring);write_u8(o,phase);
        for(bool x:{hostReleased,deviceReleased,clockHigh,dataSelected,remote,reporting,scaling,rxParity,parityValid})write_bool(o,x);
        for(auto x:{index,byte,ones,expect,resolution,sampleRate,buttons,lastOut,previousButtons})write_u8(o,x);
        write_u16(o,countdown);write_u32(o,streamTicks);write_u16(o,uint16_t(int16_t(dx)));write_u16(o,uint16_t(int16_t(dy)));
        write_u8(o,uint8_t(reply.size()));for(auto b:reply)write_u8(o,b);
    }
    bool load(const uint8_t*&p,const uint8_t*e,Wiring expected){
        using namespace ciphernes_state;uint8_t w=0,ph=0,n=0;uint16_t x=0,y=0;
        if(!read_u8(p,e,w)||w!=expected||!read_u8(p,e,ph)||ph>DeviceFrame)return false;wiring=Wiring(w);phase=Phase(ph);
        for(bool*v:{&hostReleased,&deviceReleased,&clockHigh,&dataSelected,&remote,&reporting,&scaling,&rxParity,&parityValid}){uint8_t z;if(!read_u8(p,e,z)||z>1)return false;*v=z!=0;}
        for(auto*v:{&index,&byte,&ones,&expect,&resolution,&sampleRate,&buttons,&lastOut,&previousButtons})if(!read_u8(p,e,*v))return false;
        if(!read_u16(p,e,countdown)||countdown>Half||!read_u32(p,e,streamTicks)||streamTicks>1789773u||!read_u16(p,e,x)||!read_u16(p,e,y)||!read_u8(p,e,n)||n>MaxQueue||size_t(e-p)<n)return false;
        if(index>10||ones>8||resolution>3||buttons>7||previousButtons>7||!sampleRate||(expect&&expect!=0xe8&&expect!=0xf3))return false;
        if(phase==Idle&&(countdown||index||!clockHigh||!deviceReleased))return false;
        dx=int16_t(x);dy=int16_t(y);if(dx==-32768||dy==-32768)return false;reply.assign(p,p+n);p+=n;return true;
    }
};
}
