#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <set>
#include "nsf_expansion.h"
#include "nsf_mix.h"

// NSF v1, NSF2 and NSFe. File-supplied track metadata is retained separately.
struct NsfMemory {
    static constexpr size_t maxFile=4*1024*1024, maxProgram=1048576;
    std::array<uint8_t,32768> rom{};
    std::array<uint8_t,8192> ram{};
    std::array<uint8_t,8> initialBanks{},banks{};
    std::vector<uint8_t> payload,bankRom;
    std::array<uint8_t,30> driver{{0x20,0,0,0x4c,0x03,0x50}};
    uint8_t flags=0; uint16_t irqVector=0, timerReload=0,timerCounter=0; bool timerEnabled=false,timerIrq=false;
    bool irqFeatures()const{return flags&0x10;} bool nonreturning()const{return flags&0x20;} bool noPlay()const{return flags&0x40;} bool vectors()const{return flags&0x30;}
    void tickTimer(){if(!timerEnabled)timerCounter=timerReload;else if(timerCounter==0){timerIrq=true;timerCounter=timerReload;}else --timerCounter;}
    bool banked=false;
    uint16_t load=0,init=0,play=0,period=16639;
    uint8_t tracks=0,first=0,expansionMask=0,region=0,format=1;
    std::string title,artist,copyright;
    std::vector<std::string> labels;
    std::vector<int32_t> times,fades;
    NsfExpansion expansion;
    NsfMix mix;
    std::array<uint8_t,24> apuRegisters{};
    struct WriteEvent{uint64_t tick;uint16_t address;uint8_t data;};
    std::vector<WriteEvent> writes;
    bool logWrites=false;
    void recordWrite(uint64_t tick,uint16_t address,uint8_t data){if(address>=0x4000&&address<=0x4017)apuRegisters[address-0x4000]=data;if(logWrites&&address>=0x4000&&(address<0x6000||address==0x9000||address==0x9001||address==0x9002||address==0x9003||address==0x9010||address==0x9030||address==0xa000||address==0xa001||address==0xa002||address==0xb000||address==0xb001||address==0xb002||address==0xc000||address==0xe000||address==0xf800)&&writes.size()<65536)writes.push_back({tick,address,data});}
    static uint16_t word(const uint8_t* p){return uint16_t(p[0]|(uint16_t(p[1])<<8));}
    static uint32_t dword(const uint8_t* p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
    static bool magic(const uint8_t* p,size_t n){return p&&((n>=5&&!std::memcmp(p,"NESM\x1a",5))||(n>=4&&!std::memcmp(p,"NSFE",4)));}
    static std::string text(const uint8_t* p){std::string s;for(int i=0;i<32&&p[i];++i)s+=p[i]>=32&&p[i]<127?char(p[i]):'?';return s;}
    static bool strings(const uint8_t* p,size_t n,std::vector<std::string>& out){while(n){auto end=static_cast<const uint8_t*>(std::memchr(p,0,n));if(!end)return false;out.emplace_back(reinterpret_cast<const char*>(p),size_t(end-p));size_t used=size_t(end-p)+1;p+=used;n-=used;}return true;}
    uint16_t driverBase()const{return expansionMask&8?0x4100:0x5000;}
    bool fds()const{return (expansionMask&4)!=0;}
    bool chunks(const uint8_t* p,size_t n,bool standalone){
        bool info=false,data=false,end=false;std::set<std::string> seen;
        while(n>=8){uint32_t len=dword(p);std::string id(reinterpret_cast<const char*>(p+4),4);p+=8;n-=8;if(len>n||!seen.insert(id).second)return false;
            if(id=="NEND"){if(len||n)return false;end=true;break;}
            if(id=="INFO"&&standalone){if(len<8||data)return false;load=word(p);init=word(p+2);play=word(p+4);region=p[6];expansionMask=p[7];tracks=len>=9?p[8]:1;if(!tracks)return false;first=len>=10?uint8_t(p[9]+1):1;info=true;}
            else if(id=="DATA"&&standalone){if(!info||!len||len>maxProgram)return false;payload.assign(p,p+len);data=true;}
            else if(id=="BANK"&&standalone){banked=true;std::copy_n(p,std::min<uint32_t>(len,8),initialBanks.begin());}
            else if(id=="RATE"){if(len!=2&&len!=4&&len!=6)return false;period=word(p);if(!period)period=16639;}
            else if(id=="NSF2"&&standalone){if(len!=1||(p[0]&15))return false;flags=p[0];}
            else if(id=="auth"){std::vector<std::string> a;if(!strings(p,len,a))return false;if(a.size()>0)title=a[0];if(a.size()>1)artist=a[1];if(a.size()>2)copyright=a[2];}
            else if(id=="tlbl"){if(!strings(p,len,labels))return false;}
            else if(id=="time"||id=="fade"){if(len%4)return false;auto& v=id=="time"?times:fades;for(size_t i=0;i<len;i+=4){uint32_t t=dword(p+i);v.push_back(t<=0x7fffffff?int32_t(t):-1);}}
            else if(id=="regn"){ // No Dendy/PAL-only playback in this pass; require NTSC support.
                if(len<1||!(p[0]&1))return false;region=(p[0]&2)?2:0;
            }
            else if(id=="VRC7"){if(len!=1||p[0]!=0)return false;}
            else if(id[0]>='A'&&id[0]<='Z')return false;
            // Optional metadata including embedded playlist ordering is not used.
            p+=len;n-=len;
        }
        // Optional NSF2 metadata is bounded by the declared program size and EOF.
        // Accept complete chunks even without the recommended NEND marker.
        // Standalone NSFe and NSF2 required metadata retain strict final NEND.
        return standalone ? end&&info&&data : end||(!(flags&0x80)&&n==0);
    }
    bool parse(const uint8_t* p,size_t n){
        if(!magic(p,n)||n>maxFile)return false;
        NsfMemory next;
        if(!std::memcmp(p,"NSFE",4)){next.format=3;if(!next.chunks(p+4,n-4,true))return false;}
        else{
            if(n<=128||(p[5]!=1&&p[5]!=2))return false;
            next.format=p[5];next.tracks=p[6];next.first=p[7];next.load=word(p+8);next.init=word(p+10);next.play=word(p+12);next.region=p[122];next.expansionMask=p[123];
            next.period=word(p+110);if(!next.period)next.period=16639;
            next.title=text(p+14);next.artist=text(p+46);next.copyright=text(p+78);std::copy(p+112,p+120,next.initialBanks.begin());
            size_t length=n-128;
            if(next.format==2){if(p[124]&15)return false;next.flags=p[124];uint32_t declared=uint32_t(p[125])|(uint32_t(p[126])<<8)|(uint32_t(p[127])<<16);if(declared){if(declared>length)return false;length=declared;if(n>128+length&&!next.chunks(p+128+length,n-128-length,false))return false;}if((p[124]&0x80)&&(!declared||n==128+length))return false;}
            if(!length||length>maxProgram)return false;next.payload.assign(p+128,p+128+length);
        }
        if(!next.tracks||!next.first||next.first>next.tracks||(next.region&3)==1||(next.expansionMask&0xc0)||next.load<0x6000||next.init<0x6000||(!next.noPlay()&&next.play<0x6000))return false;
        next.banked=next.banked||std::any_of(next.initialBanks.begin(),next.initialBanks.end(),[](uint8_t v){return v!=0;});
        if((!next.banked&&next.payload.size()>65536u-next.load)||(next.banked&&((next.load<0x8000&&!next.fds())||next.payload.size()+(next.load&4095)>maxProgram)))return false;
        if(next.banked){next.bankRom.assign((next.payload.size()+(next.load&4095)+4095)&~size_t(4095),0);std::copy(next.payload.begin(),next.payload.end(),next.bankRom.begin()+(next.load&4095));}
        *this=std::move(next);reset();return true;
    }
    void copyBank(uint16_t a,uint8_t bank){auto dst=a<0x8000?ram.data()+a-0x6000:rom.data()+a-0x8000;size_t off=size_t(bank)*4096;if(off<bankRom.size())std::copy_n(bankRom.data()+off,4096,dst);else std::fill_n(dst,4096,0);}
    void reset(){ram.fill(0);rom.fill(0);banks=initialBanks;expansion.reset(expansionMask);mix.resetSignal();apuRegisters.fill(0);writes.clear();if(!banked){for(size_t i=0;i<payload.size();++i){size_t a=load+i;if(a<0x8000)ram[a-0x6000]=payload[i];else rom[a-0x8000]=payload[i];}}else if(fds()){copyBank(0x6000,banks[6]);copyBank(0x7000,banks[7]);for(int i=0;i<8;++i)copyBank(uint16_t(0x8000+i*4096),banks[i]);}driver[5]=uint8_t(driverBase()>>8);call(init);timerEnabled=timerIrq=false;timerReload=timerCounter=0;irqVector=uint16_t(underlying(0xfffe)|(uint16_t(underlying(0xffff))<<8));const uint8_t wrapper[]={0x48,0x8a,0x48,0x98,0x48,0x20,uint8_t(play),uint8_t(play>>8),0x68,0xa8,0x68,0xaa,0x68,0x40};std::copy_n(wrapper,14,driver.begin()+16);}
    void call(uint16_t addr){driver[1]=uint8_t(addr);driver[2]=uint8_t(addr>>8);}
    uint8_t underlying(uint16_t a)const{if(a<0x8000)return ram[a-0x6000];if(!banked||fds())return rom[a-0x8000];size_t off=size_t(banks[(a-0x8000)>>12])*4096+(a&4095);return off<bankRom.size()?bankRom[off]:0;}
    uint8_t read(uint16_t a,uint8_t open,bool peek=false){
        if(irqFeatures()&&a>=0x401b&&a<=0x401d){if(a==0x401b)return uint8_t(timerReload);if(a==0x401c)return uint8_t(timerReload>>8);uint8_t v=(timerIrq?128:0)|(timerEnabled?1:0);if(!peek)timerIrq=false;return v;}
        if(vectors()&&a>=0xfffa){uint16_t v=a<0xfffc?uint16_t(driverBase()+((nonreturning()&&!noPlay())?16:29)):a<0xfffe?driverBase():irqVector;return uint8_t(v>>((a&1)*8));}
        if(a>=driverBase()&&a<driverBase()+(vectors()?driver.size():6))return driver[a-driverBase()];
        uint8_t v=open;if(expansionMask&&expansion.read(a,v,peek))return v;
        if(a>=0x6000&&a<0x8000)return ram[a-0x6000];
        if(a>=0x8000){if(!banked||fds())v=rom[a-0x8000];else{size_t off=size_t(banks[(a-0x8000)>>12])*4096+(a&4095);v=off<bankRom.size()?bankRom[off]:0;}if(!peek&&(expansionMask&8))expansion.observeRead(a,v);return v;}
        return open;
    }
    void write(uint16_t a,uint8_t v){if(irqFeatures()&&a>=0x401b&&a<=0x401d){if(a==0x401b)timerReload=(timerReload&0xff00)|v;else if(a==0x401c)timerReload=(timerReload&255)|(uint16_t(v)<<8);else timerEnabled=v&1;return;}if(vectors()&&a>=0xfffe){if(a==0xfffe)irqVector=(irqVector&0xff00)|v;else irqVector=(irqVector&255)|(uint16_t(v)<<8);return;}if(expansionMask)expansion.write(a,v);if(a>=0x6000&&a<0x8000)ram[a-0x6000]=v;else if(fds()&&a>=0x8000&&a<0xe000)rom[a-0x8000]=v;else if(banked&&a>=0x5ff8){if(a<=0x5fff){banks[a-0x5ff8]=v;if(fds())copyBank(uint16_t(0x8000+(a-0x5ff8)*4096),v);}}else if(banked&&fds()&&a>=0x5ff6&&a<=0x5ff7)copyBank(uint16_t(0x6000+(a-0x5ff6)*4096),v);}
};
