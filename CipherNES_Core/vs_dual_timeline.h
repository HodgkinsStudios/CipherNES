#pragma once
#include "ciphernes_core.h"
#include "vs_dual_machine.h"
#include "rewind_history.h"

// Paired host timeline. Never advances or restores one side independently.
namespace vs_dual_timeline {
using Input = std::array<CIPHERNES_VsDualInput,2>;
constexpr size_t maxState=2u*1024u*1024u, maxFrames=216000u;
constexpr size_t maxMovie=16u+maxState+10u*maxFrames+64u;
inline bool valid(const Input& v){for(auto& i:v)if(i.coin_contacts>3||i.service>1)return false;return true;}
inline bool step(VsDualMachine& m,const Input& v){
    if(!valid(v))return false;
    for(unsigned s=0;s<2;++s){const auto& i=v[s];m.setController(s,0,i.port1);m.setController(s,1,i.port2);m.setCabinet(s,i.dips,i.coin_contacts,i.service!=0);}
    return m.runFrame()!=0;
}
struct Movie {
    uint32_t rate=0;
    std::vector<uint8_t> initial;
    std::vector<Input> frames;
    bool start(const VsDualMachine& m,uint32_t hz){
        if(hz<8000||hz>192000)return false;auto state=m.savePairedState();if(state.empty()||state.size()>maxState)return false;
        rate=hz;initial=std::move(state);frames.clear();return true;
    }
    bool append(const Input& in){if(initial.empty()||!valid(in)||frames.size()>=maxFrames)return false;frames.push_back(in);return true;}
    std::vector<uint8_t> encode() const {
        using namespace ciphernes_state;
        if(rate<8000||rate>192000||initial.size()<72||initial.size()>maxState||frames.empty()||frames.size()>maxFrames)return {};
        std::vector<uint8_t> out;out.reserve(16+initial.size()+frames.size()*10+64);write_u32(out,0x31544456u); // VDT1
        write_u32(out,rate);write_u32(out,uint32_t(initial.size()));write_u32(out,uint32_t(frames.size()));write_bytes(out,initial.data(),initial.size());
        for(auto& f:frames){if(!valid(f))return {};for(auto& i:f){write_u8(out,i.port1);write_u8(out,i.port2);write_u8(out,i.dips);write_u8(out,i.coin_contacts);write_u8(out,i.service);}}
        auto hash=ciphernes_image::sha256(out.data(),out.size());write_bytes(out,hash.data(),hash.size());return out;
    }
    static bool decode(const std::vector<uint8_t>& bytes,Movie& out){
        using namespace ciphernes_state;
        if(bytes.size()<16+72+10+64||bytes.size()>maxMovie)return false;
        const uint8_t* p=bytes.data();const uint8_t* end=p+bytes.size()-64;
        if(ciphernes_image::sha256(p,end-p)!=std::string(reinterpret_cast<const char*>(end),64))return false;
        uint32_t magic=0,rate=0,n=0,count=0;
        if(!read_u32(p,end,magic)||magic!=0x31544456u||!read_u32(p,end,rate)||rate<8000||rate>192000||!read_u32(p,end,n)||n<72||n>maxState||!read_u32(p,end,count)||!count||count>maxFrames||size_t(end-p)!=size_t(n)+size_t(count)*10)return false;
        Movie next;next.rate=rate;next.initial.assign(p,p+n);p+=n;next.frames.resize(count);
        for(auto& f:next.frames){for(auto& i:f)if(!read_u8(p,end,i.port1)||!read_u8(p,end,i.port2)||!read_u8(p,end,i.dips)||!read_u8(p,end,i.coin_contacts)||!read_u8(p,end,i.service))return false;if(!valid(f))return false;}
        if(p!=end)return false;out=std::move(next);return true;
    }
    std::unique_ptr<VsDualMachine> restore(const VsDualMachine& current,uint32_t hz)const {
        if(hz!=rate||frames.empty())return {};auto m=current.restorePairedState(initial);if(m)m->setAudioRate(hz);return m;
    }
};
class History {
    struct Entry {std::vector<uint8_t> packed;size_t unpacked=0,cursor=0;size_t storage()const{return sizeof(Entry)+packed.capacity();}};
    std::deque<Entry> frames_;
    size_t bytes_=0,limitBytes_,limitFrames_;
public:
    explicit History(size_t bytes=64u*1024u*1024u,size_t frames=600):limitBytes_(bytes),limitFrames_(frames){}
    void clear(){frames_.clear();bytes_=0;}
    size_t size()const{return frames_.size();}
    size_t usedBytes()const{return bytes_;}
    bool capture(const VsDualMachine& m,size_t cursor){
        auto state=m.savePairedState();if(state.empty()||state.size()>maxState)return false;
        Entry entry{ciphernes_rewind::pack(state.data(),state.size()),state.size(),cursor};auto n=entry.storage();
        if(n>limitBytes_||!limitFrames_){clear();return false;}
        // Trim old snapshots, retaining no hidden future branch.
        while(!frames_.empty()&&(frames_.size()>=limitFrames_||bytes_>limitBytes_-n)){bytes_-=frames_.front().storage();frames_.pop_front();}
        frames_.push_back(std::move(entry));bytes_+=n;return true;
    }
    bool back(std::unique_ptr<VsDualMachine>& m,size_t& cursor){
        if(!m||frames_.size()<2)return false;const auto& prev=frames_[frames_.size()-2];std::vector<uint8_t> state;
        if(!ciphernes_rewind::unpack(prev.packed,state,prev.unpacked))return false;
        auto restored=m->restorePairedState(state);if(!restored)return false;
        cursor=prev.cursor;m=std::move(restored);bytes_-=frames_.back().storage();frames_.pop_back();return true;
    }
};
}
