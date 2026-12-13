#pragma once
#include "sdl2_minimal.h"
#include <array>
#include <algorithm>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

namespace dual_input {
inline constexpr int defaults[4][8]={
    {SDL_SCANCODE_UP,SDL_SCANCODE_DOWN,SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_Z,SDL_SCANCODE_X,SDL_SCANCODE_RETURN,SDL_SCANCODE_RSHIFT},
    {SDL_SCANCODE_W,SDL_SCANCODE_S,SDL_SCANCODE_A,SDL_SCANCODE_D,SDL_SCANCODE_Q,SDL_SCANCODE_E,SDL_SCANCODE_R,SDL_SCANCODE_T},
    {SDL_SCANCODE_I,SDL_SCANCODE_K,SDL_SCANCODE_J,SDL_SCANCODE_L,SDL_SCANCODE_U,SDL_SCANCODE_O,SDL_SCANCODE_P,SDL_SCANCODE_H},
    {SDL_SCANCODE_8,SDL_SCANCODE_5,SDL_SCANCODE_4,SDL_SCANCODE_6,SDL_SCANCODE_7,SDL_SCANCODE_9,SDL_SCANCODE_0,SDL_SCANCODE_1}};
struct Binding {int kind=0,control=-1,direction=0;};
inline bool validKey(int k){return k==0||(k>0&&k<512&&k!=SDL_SCANCODE_ESCAPE&&k!=SDL_SCANCODE_TAB&&k!=SDL_SCANCODE_BACKSPACE&&k!=SDL_SCANCODE_SPACE&&k!=SDL_SCANCODE_M&&!(k>=SDL_SCANCODE_F1&&k<=SDL_SCANCODE_F12));}
inline bool validBinding(Binding b){
    if(b.kind==0)return b.control==-1&&b.direction==0;
    if(b.kind==1)return b.control>=0&&b.control<4&&b.direction==0;
    if(b.kind==2)return b.control>=0&&b.control<=20&&b.direction==0;
    if(b.kind==3)return b.control>=0&&b.control<6&&(b.direction==-1||b.direction==1);
    if(b.kind==4)return b.control>=0&&b.control<256&&b.direction==0;
    if(b.kind==5)return b.control>=0&&b.control<256&&(b.direction==-1||b.direction==1);
    return b.kind==6&&b.control>=0&&b.control<256&&(b.direction==1||b.direction==2||b.direction==4||b.direction==8);
}
struct Port {std::array<int,8> keys{};std::array<Binding,8> pads{};std::string device="AUTO";};
struct Config {
    std::array<Port,4> ports;
    Config(){constexpr int buttons[]={SDL_CONTROLLER_BUTTON_A,SDL_CONTROLLER_BUTTON_B,SDL_CONTROLLER_BUTTON_START,SDL_CONTROLLER_BUTTON_BACK};for(unsigned p=0;p<4;++p)for(unsigned i=0;i<8;++i){ports[p].keys[i]=defaults[p][i];ports[p].pads[i]=i<4?Binding{1,int(i),0}:Binding{2,buttons[i-4],0};}}
    bool valid()const{for(unsigned p=0;p<4;++p){auto& v=ports[p];if(v.device.empty()||v.device.size()>128||v.device.find_first_of("\r\n\t ")!=std::string::npos)return false;for(unsigned i=0;i<8;++i)if(!validKey(v.keys[i])||!validBinding(v.pads[i]))return false;if(v.device!="AUTO"&&v.device!="NONE")for(unsigned q=0;q<p;++q)if(ports[q].device==v.device)return false;}return true;}
    std::array<int,4> assign(const std::vector<std::string>& ids)const{std::array<int,4> out{{-1,-1,-1,-1}};for(unsigned p=0;p<4;++p){const auto& s=ports[p].device;if(s=="AUTO"||s=="NONE")continue;auto it=std::find(ids.begin(),ids.end(),s);if(it!=ids.end())out[p]=int(it-ids.begin());}for(unsigned p=0;p<4;++p)if(ports[p].device=="AUTO")for(unsigned i=0;i<ids.size();++i)if(std::find(out.begin(),out.end(),int(i))==out.end()){out[p]=int(i);break;}return out;}
    void choose(unsigned port,const std::string& id){if(port>=4)return;if(id!="AUTO"&&id!="NONE")for(unsigned p=0;p<4;++p)if(p!=port&&ports[p].device==id)ports[p].device="NONE";ports[port].device=id;}
    std::string encode()const{if(!valid())return {};std::ostringstream s;s<<"CipherNES-VS-INPUT-1\n";for(auto& p:ports){s<<p.device<<'\n';for(unsigned i=0;i<8;++i)s<<p.keys[i]<<' '<<p.pads[i].kind<<' '<<p.pads[i].control<<' '<<p.pads[i].direction<<'\n';}return s.str();}
    static bool decode(const std::string& bytes,Config& out){if(bytes.size()>16384)return false;std::istringstream s(bytes);std::string magic;if(!(s>>magic)||magic!="CipherNES-VS-INPUT-1")return false;Config next;for(auto& p:next.ports){if(!(s>>p.device))return false;for(unsigned i=0;i<8;++i)if(!(s>>p.keys[i]>>p.pads[i].kind>>p.pads[i].control>>p.pads[i].direction))return false;}s>>std::ws;if(!s.eof()||!next.valid())return false;out=std::move(next);return true;}
};
// A testable polling adapter: distinct mapped/raw paths, bound control indexes.
// D implements mapped(), button(), axis(), rawButton(), rawAxis(), hat().
template<class D> bool down(const D& d,Binding b){if(!validBinding(b)||b.kind==0)return false;constexpr int dead=16000;
    if(b.kind==1){constexpr int buttons[]={SDL_CONTROLLER_BUTTON_DPAD_UP,SDL_CONTROLLER_BUTTON_DPAD_DOWN,SDL_CONTROLLER_BUTTON_DPAD_LEFT,SDL_CONTROLLER_BUTTON_DPAD_RIGHT};constexpr int hats[]={SDL_HAT_UP,SDL_HAT_DOWN,SDL_HAT_LEFT,SDL_HAT_RIGHT};int axis=b.control<2?1:0;int val=d.mapped()?d.axis(axis):d.rawAxis(axis);return (d.mapped()?d.button(buttons[b.control]):bool(d.hat(0)&hats[b.control]))||((b.control==0||b.control==2)?val<-dead:val>dead);}
    if(b.kind==2){if(d.mapped())return d.button(b.control);int raw=b.control==SDL_CONTROLLER_BUTTON_START?7:b.control==SDL_CONTROLLER_BUTTON_BACK?6:b.control;return d.rawButton(raw);}
    if(b.kind==3){if(!d.mapped())return false;int val=d.axis(b.control);return b.direction<0?val<-dead:val>dead;}
    if(b.kind==4)return d.rawButton(b.control);
    if(b.kind==5){int val=d.rawAxis(b.control);return b.direction<0?val<-dead:val>dead;}
    return (d.hat(b.control)&b.direction)!=0;
}
}
