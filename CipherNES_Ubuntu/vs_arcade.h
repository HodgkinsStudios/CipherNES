#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <system_error>

// Host-side cabinet inputs, not an emulated electromechanical meter.
// Four NTSC frames (~66 ms), three PAL frames (~60 ms); at least two
// inactive frames between successive pulses on the same contact.
namespace vs_arcade {
inline bool validHash(const std::string& h) {
    return h.size()==64 && std::all_of(h.begin(),h.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f');});
}
struct Settings {
    uint8_t dips=0;
    std::array<uint64_t,2> coins{};
    bool load(const std::filesystem::path& p) {
        *this=Settings{};
        std::ifstream in(p); if(!in) return false;
        std::string magic,ds,as,bs,extra; uint64_t d=0,a=0,b=0;
        auto parse=[](const std::string& s,uint64_t& v){auto r=std::from_chars(s.data(),s.data()+s.size(),v);return r.ec==std::errc{}&&r.ptr==s.data()+s.size();};
        if(!(in>>magic>>ds>>as>>bs)||magic!="CipherNES-VS-1"||!parse(ds,d)||d>255||!parse(as,a)||!parse(bs,b)||(in>>extra))return false;
        dips=uint8_t(d); coins={{a,b}}; return true;
    }
    bool save(const std::filesystem::path& p) const {
        std::error_code ec; std::filesystem::create_directories(p.parent_path(),ec);if(ec)return false;
        auto tmp=p;tmp+=".tmp";
        {std::ofstream out(tmp,std::ios::trunc);if(!out)return false;
         out<<"CipherNES-VS-1\n"<<unsigned(dips)<<" "<<coins[0]<<" "<<coins[1]<<"\n";out.close();if(!out){std::filesystem::remove(tmp,ec);return false;}}
        std::filesystem::rename(tmp,p,ec);if(ec){std::filesystem::remove(tmp,ec);return false;}return true;
    }
};
struct PulseBank {
    std::array<unsigned,3> pending{}, remaining{}, gap{};
    std::array<bool,3> held{{true,true,true}};
    bool request(int i) { if(i<0||i>=3||pending[i]>=8)return false;++pending[i];return true; }
    void observe(int i,bool down,bool enabled) {
        if(!enabled){held[i]=true;return;}
        if(down&&!held[i])request(i);held[i]=down;
    }
    void cancel(){pending={};remaining={};gap={};held={{true,true,true}};}
    struct Frame { int coins=0,service=0; unsigned started=0; };
    Frame next(double fps) {
        Frame f;unsigned length=unsigned(std::clamp(std::lround(fps*0.065),1l,8l));
        for(int i=0;i<3;++i){
            if(gap[i]){--gap[i];continue;}
            if(!remaining[i]&&pending[i]){--pending[i];remaining[i]=length;f.started|=1u<<i;}
            if(remaining[i]){if(i<2)f.coins|=1<<i;else f.service=1;if(--remaining[i]==0)gap[i]=2;}
        }return f;
    }
};
}
