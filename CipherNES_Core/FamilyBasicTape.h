#pragma once
#include <cstdint>
#include <vector>
#include <algorithm>
#include "state_io.h"

// HVC-008 digital signal transport. Each run stores a level and its duration
// in CPU clocks. No BASIC/KCS decoding or ROM-specific hooks.
struct FamilyBasicTape {
    enum Mode : uint8_t { Stopped, Playing, Recording };
    static constexpr uint32_t MaxRuns=1000000, MaxRun=0x7fffffffu;
    static constexpr uint32_t ntscHz=1789773, palHz=1662607, dendyHz=1773448;
    std::vector<uint32_t> runs;
    bool mounted=false, output=false;
    uint8_t mode=Stopped;
    uint32_t rate=ntscHz, index=0, offset=0, phase=0;
    uint64_t totalTicks=0,cursorTicks=0;
    static constexpr uint32_t MaxSeconds=7200;
    static uint32_t hz(uint8_t region){return region==2?dendyHz:region==1?palHz:ntscHz;}
    uint64_t length() const {return totalTicks;}
    uint64_t position() const {return cursorTicks;}
    bool append(bool high,uint32_t ticks=1){
        if(!ticks)return true;
        if(ticks>uint64_t(rate)*MaxSeconds-totalTicks)return false;
        uint32_t bit=high?0x80000000u:0;
        if(!runs.empty() && (runs.back()&~MaxRun)==bit && ticks<=MaxRun-(runs.back()&MaxRun)){runs.back()+=ticks;totalTicks+=ticks;return true;}
        if(runs.size()>=MaxRuns||ticks>MaxRun)return false;
        runs.push_back(bit|ticks);totalTicks+=ticks;return true;
    }
    void create(uint8_t region){*this=FamilyBasicTape();mounted=true;rate=hz(region);}
    void rewind(){mode=Stopped;index=offset=phase=0;cursorTicks=0;}
    void end(){mode=Stopped;index=uint32_t(runs.size());offset=phase=0;cursorTicks=totalTicks;}
    void seek(uint64_t ticks){rewind();ticks=std::min(ticks,totalTicks);cursorTicks=ticks;while(index<runs.size()&&ticks>=(runs[index]&MaxRun)){ticks-=runs[index]&MaxRun;++index;}if(index<runs.size())offset=uint32_t(ticks);}
    bool play(){if(!mounted||index>=runs.size())return false;mode=Playing;return true;}
    bool record(uint8_t region){if(!mounted||index!=runs.size()||rate!=hz(region)||totalTicks>=uint64_t(rate)*MaxSeconds)return false;mode=Recording;return true;}
    void tick(uint8_t region){
        if(mode==Recording){if(!append(output)){mode=Stopped;}index=uint32_t(runs.size());cursorTicks=totalTicks;return;}
        if(mode!=Playing)return;
        const uint32_t clock=hz(region);phase+=rate;
        while(phase>=clock){phase-=clock;++cursorTicks;if(++offset==(runs[index]&MaxRun)){offset=0;if(++index==runs.size()){mode=Stopped;phase=0;break;}}}
    }
    uint8_t read(bool enabled) const {return enabled&&mode==Playing&&index<runs.size()&&(runs[index]>>31)?2:0;}
    // Native portable little-endian encoding; checksum over payload.
    static void put(std::vector<uint8_t>& v,uint32_t n){for(int i=0;i<4;++i)v.push_back(uint8_t(n>>(8*i)));}
    static uint32_t get(const uint8_t* p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
    static uint32_t checksum(const uint8_t* p,size_t n){uint32_t h=2166136261u;while(n--){h^=*p++;h*=16777619u;}return h;}
    std::vector<uint8_t> encode() const {std::vector<uint8_t> v{'C','N','T','1'};put(v,rate);put(v,uint32_t(runs.size()));for(auto r:runs)put(v,r);put(v,checksum(v.data(),v.size()));return v;}
    bool decode(const uint8_t* p,size_t n){if(!p||n<16||get(p)!=0x31544e43u)return false;uint32_t r=get(p+4),c=get(p+8);if((r!=ntscHz&&r!=palHz&&r!=dendyHz)||c>MaxRuns||n!=16ull+4ull*c||get(p+n-4)!=checksum(p,n-4))return false;FamilyBasicTape t;t.mounted=true;t.rate=r;t.runs.reserve(c);for(uint32_t i=0;i<c;++i){uint32_t x=get(p+12+4*i);if(!(x&MaxRun)||(x&MaxRun)>uint64_t(r)*MaxSeconds-t.totalTicks)return false;t.runs.push_back(x);t.totalTicks+=x&MaxRun;}*this=std::move(t);return true;}
    void save(std::vector<uint8_t>& v) const {
        using namespace ciphernes_state;write_bool(v,mounted);if(!mounted)return;
        write_u8(v,mode);write_bool(v,output);write_u32(v,index);write_u32(v,offset);write_u32(v,phase);auto data=encode();write_vec(v,data);
    }
    bool load(const uint8_t*& p,const uint8_t* e,uint8_t region){
        using namespace ciphernes_state;bool m=false;if(!read_bool(p,e,m))return false;if(!m){*this=FamilyBasicTape();return true;}
        uint8_t md;bool out;uint32_t i,o,ph,n;if(!read_u8(p,e,md)||!read_bool(p,e,out)||!read_u32(p,e,i)||!read_u32(p,e,o)||!read_u32(p,e,ph)||!read_u32(p,e,n)||n>16+4*MaxRuns||size_t(e-p)<n)return false;
        FamilyBasicTape t;if(!t.decode(p,n)||md>Recording||i>t.runs.size()||ph>=hz(region)||(i==t.runs.size()?o!=0:o>=(t.runs[i]&MaxRun))||(md==Playing&&i==t.runs.size())||(md==Recording&&(i!=t.runs.size()||t.rate!=hz(region))))return false;
        p+=n;t.mode=md;t.output=out;t.index=i;t.offset=o;t.phase=ph;t.cursorTicks=o;for(uint32_t j=0;j<i;++j)t.cursorTicks+=t.runs[j]&MaxRun;*this=std::move(t);return true;
    }
};
