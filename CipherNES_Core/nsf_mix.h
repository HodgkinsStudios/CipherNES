#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstring>

// NSF-only digital post-mix controls and sample-synchronous analysis.
// Original mono takes the unmodified APU nonlinear mixer + expansion sum.
// Custom stereo is an artistic remix, not an analog hardware model.
struct NsfMix {
    static constexpr int channels=11, window=256;
    struct Filter {
        float h1=0,x1=0,h2=0,x2=0,low=0;
        float run(float x,const std::array<float,3>& a){h1=a[0]*(h1+x-x1);x1=x;h2=a[1]*(h2+h1-x2);x2=h1;low=a[2]*low+(1-a[2])*h2;return low;}
    };
    std::array<float,channels> gains{},pans{};
    int solo=-1;bool stereo=false,captureStems=false,custom=false;
    std::array<Filter,2> filters{};std::array<Filter,channels> stemFilters{};
    std::array<float,3> coeff{};
    std::array<std::array<float,window>,channels> history{};
    std::array<std::vector<int16_t>,channels> stems;
    std::vector<int16_t> stereoPcm;
    size_t pos=0,valid=0;double rate=44100;
    NsfMix(){gains.fill(1);configure(rate);}
    void configure(double r){rate=r;coeff={float(std::exp(-6.283185307179586*90/r)),float(std::exp(-6.283185307179586*440/r)),float(std::exp(-6.283185307179586*14000/r))};clearQueues();}
    void clearQueues(){stereoPcm.clear();for(auto& s:stems)s.clear();}
    void resetSignal(){clearQueues();filters={};stemFilters={};history={};pos=valid=0;}
    void update(){custom=solo>=0||stereo;for(int i=0;i<channels;++i)custom|=gains[i]!=1||pans[i]!=0;}
    bool channel(int i,float gain,float pan){if(i<0||i>=channels||!std::isfinite(gain)||!std::isfinite(pan)||gain<0||gain>2||pan<-1||pan>1)return false;gains[i]=gain;pans[i]=pan;update();return true;}
    bool setSolo(int i){if(i<-1||i>=channels)return false;solo=i;update();return true;}
    void setStereo(bool enabled){if(stereo!=enabled){stereo=enabled;stereoPcm.clear();filters={};update();}}
    void restore(){gains.fill(1);pans.fill(0);solo=-1;setStereo(false);update();}
    static int16_t pcm(float x){return int16_t(std::clamp(x,-1.f,1.f)*32767);}
    static float nonlinear(const std::array<float,channels>& v){float p=v[0]+v[1];float d=v[2]/8227.f+v[3]/12241.f+v[4]/22638.f;float out=(p==0?0:95.88f/(8128.f/p+100.f))+(d==0?0:159.79f/(1.f/d+100.f));for(int i=5;i<channels;++i)out+=v[i];return out;}
    float process(float original,const std::array<float,channels>& raw,uint8_t mask){
        for(int i=0;i<channels;++i){history[i][pos]=raw[i]/(i<4?15.f:i==4?127.f:1.f);if(captureStems){std::array<float,channels> one{};one[i]=raw[i];auto& s=stems[i];if(s.size()<size_t(rate*2))s.push_back(pcm(stemFilters[i].run(nonlinear(one),coeff)));}}
        pos=(pos+1)%window;valid=std::min<size_t>(valid+1,window);
        if(!custom)return original;
        std::array<float,channels> left{},right{};
        for(int i=0;i<channels;++i){if((i<5&&!(mask&(1<<i)))||(solo>=0&&solo!=i))continue;float v=raw[i]*gains[i];left[i]=v*(1-std::max(0.f,pans[i]));right[i]=v*(1+std::min(0.f,pans[i]));}
        float l=nonlinear(left),r=nonlinear(right);
        if(stereo){if(stereoPcm.size()<size_t(rate*4)){stereoPcm.push_back(pcm(filters[0].run(l,coeff)));stereoPcm.push_back(pcm(filters[1].run(r,coeff)));}}
        return (l+r)*0.5f;
    }
    int scope(int i,float* out,int cap)const{if(!out||cap<=0||i<0||i>=channels)return 0;int n=std::min<int>(cap,valid);size_t start=(pos+window-n)%window;for(int j=0;j<n;++j)out[j]=history[i][(start+j)%window];return n;}
    static int take(std::vector<int16_t>& q,int16_t* out,int cap){if(!out||cap<=0)return 0;int n=std::min<int>(cap,q.size());std::copy_n(q.begin(),n,out);q.erase(q.begin(),q.begin()+n);return n;}
};
