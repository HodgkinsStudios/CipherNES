#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
// Raw MIDI is an optional user-selected endpoint. The basic internal tone monitor
// is deliberately independent of the original sampled Miracle sound module.
struct MiracleHost {
    struct Voice {double phase=0,amp=0,goal=0,age=0;bool key=false;};
    struct Channel {std::array<Voice,128> voices{};uint8_t volume=100,program=0,lowPatch=0,highPatch=0;bool split=false,sustain=false;};
    std::array<Channel,8> channels{};bool localControl=true;std::deque<uint8_t> pending;
    int fd=-1,status=0,part=0,first=0;std::vector<uint8_t> sysData;bool sysex=false;
    std::string endpoint;
    ~MiracleHost(){closePort();}
    static std::vector<std::string> endpoints(){
        std::vector<std::string> out{""};if(DIR*d=opendir("/dev/snd")){while(auto* e=readdir(d)){std::string n=e->d_name;if(n.rfind("midiC",0)==0&&n.find('D')!=std::string::npos)out.push_back("/dev/snd/"+n);}closedir(d);}std::sort(out.begin(),out.end());return out;
    }
    void silence(){channels={};localControl=true;status=part=first=0;sysex=false;sysData.clear();}
    void closePort(){if(fd>=0){::close(fd);fd=-1;}endpoint.clear();pending.clear();silence();}
    bool openPort(const std::string& path){closePort();if(path.empty())return true;auto list=endpoints();if(std::find(list.begin(),list.end(),path)==list.end())return false;fd=::open(path.c_str(),O_RDWR|O_NONBLOCK|O_CLOEXEC);if(fd<0)return false;endpoint=path;return true;}
    void noteChannel(int channel,int key,int velocity){
        if(channel<0||channel>=int(channels.size())||key<0||key>127)return;
        auto& c=channels[channel];auto& x=c.voices[key];x.key=velocity>0;
        if(velocity>0){x.goal=velocity/127.;x.age=0;x.phase=0;if(x.amp<0.0001)x.amp=0;}
        else if(!c.sustain)x.goal=0;
    }
    void note(int key,int velocity){if(localControl||!velocity)noteChannel(0,key,velocity);}
    void message(uint8_t s,uint8_t a,uint8_t b){
        const int ch=s&15;if(ch>=int(channels.size()))return;auto& c=channels[ch];
        if((s&0xf0)==0x90)noteChannel(ch,a,b);else if((s&0xf0)==0x80)noteChannel(ch,a,0);
        else if((s&0xf0)==0xc0){c.program=a;c.split=false;}
        else if((s&0xf0)==0xb0){
            if(a==7)c.volume=b;else if(a==64){c.sustain=b==127;if(!c.sustain)for(auto& x:c.voices)if(!x.key)x.goal=0;}
            else if(a==120||a==123){for(auto& x:c.voices){x.key=false;x.goal=0;if(a==120)x.amp=0;}}
            else if(a==122&&ch==0){localControl=(b&1)!=0;if(!localControl)for(auto&x:c.voices){x.key=false;x.goal=0;}}
        }
    }
    void byte(uint8_t b){
        if(fd>=0&&pending.size()<4096)pending.push_back(b);
        if(b==0xff){silence();return;}if(b>=0xf8)return;if(b==0xf0){sysex=true;sysData.clear();status=part=0;return;}if(b==0xf7){sysex=false;sysData.clear();return;}
        if(b&0x80){sysex=false;status=b<0xf0?b:0;part=0;return;}
        if(sysex){if(sysData.size()<8)sysData.push_back(b);if(sysData.size()>=5&&sysData[0]==0&&sysData[1]==0&&sysData[2]==0x42&&sysData[3]==1){
                if(sysData[4]==7){for(auto&c:channels)for(auto&x:c.voices)x=Voice{};}
                else if(sysData[4]==6&&sysData.size()>=7&&(sysData[5]&15)<channels.size()){auto&c=channels[sysData[5]&15];c.split=true;c.lowPatch=sysData[6];if(sysData.size()>=8)c.highPatch=sysData[7];}
            }return;}if(!status)return;if((status&0xf0)==0xc0){message(status,b,0);return;}if((status&0xf0)==0xd0)return;
        if(!part){first=b;part=1;}else{message(status,uint8_t(first),b);part=0;}
    }
    void writePending(){if(fd<0)return;while(!pending.empty()){uint8_t b=pending.front();if(::write(fd,&b,1)!=1)break;pending.pop_front();}}
    int readInput(uint8_t*b,size_t n){if(fd<0)return 0;auto got=::read(fd,b,n);return got>0?int(got):0;}
    void mix(std::vector<int16_t>& samples,int rate,int countChannels){
        if(fd>=0||rate<1||countChannels<1)return;
        struct Active {Voice* v;double inc,volume;unsigned style;};std::vector<Active> active;
        for(auto& c:channels)for(unsigned k=0;k<128;++k){auto& x=c.voices[k];if(x.amp>0.0001||x.goal>0){
            // Generic, original tone families. These are not the Miracle's
            // proprietary samples, split-patch waveforms or analog model.
            unsigned patch=c.split?(k<60?c.lowPatch:c.highPatch):c.program;
            active.push_back({&x,440.*std::pow(2.,(int(k)-69)/12.)/rate,c.volume/127.,(patch/8)%4});
        }}if(active.empty())return;
        const double norm=2100/std::max(1.,std::sqrt(double(active.size())));
        constexpr double tau=6.283185307179586;
        for(size_t n=0;n+countChannels<=samples.size();n+=countChannels){
            double sum=0;
            for(auto& a:active){auto&x=*a.v;
                x.amp+=(x.goal-x.amp)*(x.goal>x.amp?0.013:0.0014);x.phase+=a.inc;x.phase-=std::floor(x.phase);x.age+=1.0/rate;
                double f=x.phase*tau;double wave=std::sin(f);
                if(a.style==0){const double d=std::exp(-x.age*1.1),h=std::exp(-x.age*6.5);wave=d*(wave+0.28*h*std::sin(2*f)+0.12*h*std::sin(3*f));}
                else if(a.style==1)wave=0.78*wave+0.18*std::sin(2*f)+0.04*std::sin(3*f);
                else if(a.style==2)wave=(wave+0.18*std::sin(3*f))*std::exp(-x.age*0.45);
                else wave=0.72*wave+0.16*std::sin(2*f)+0.07*std::sin(4*f);
                sum+=x.amp*a.volume*wave;
            }int out=int(sum*norm);for(int c=0;c<countChannels;++c)samples[n+c]=int16_t(std::clamp(int(samples[n+c])+out,-32768,32767));
        }
    }
};
