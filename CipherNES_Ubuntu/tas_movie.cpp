#include "tas_movie.h"
#include "zip_rom_loader.h"
#include "../CipherNES_Core/ciphernes_core.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <regex>

namespace tas_movie {
namespace {
constexpr size_t maxBytes = 64u * 1024u * 1024u;
constexpr size_t maxFrames = 3000000;
std::string lower(std::string s) {
    for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
std::string trim(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    return first == std::string::npos ? "" : s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}
void stripCr(std::string& s) { if (!s.empty() && s.back() == '\r') s.pop_back(); }
void stripBom(std::string& s) { if (s.compare(0, 3, "\xef\xbb\xbf") == 0) s.erase(0,3); }
bool fail(std::string& error, const std::string& message) { error = message; return false; }
bool integer(const std::string& s, int& n) {
    if (s.empty()) return false;
    auto r = std::from_chars(s.data(), s.data()+s.size(), n);
    return r.ec == std::errc() && r.ptr == s.data()+s.size();
}
using Header = std::map<std::string,std::string>;
bool headerLine(Header& h, const std::string& line) {
    auto pos = line.find_first_of(" \t");
    std::string key = lower(line.substr(0,pos));
    // Comments/subtitles may repeat. Other duplicate keys are ambiguous.
    if (key=="comment" || key=="subtitle" || key=="author") return true;
    return h.emplace(key, pos==std::string::npos ? "" : trim(line.substr(pos+1))).second;
}
std::string value(const Header& h, const char* key) {
    const auto it=h.find(key); return it==h.end() ? "" : it->second;
}
bool getInt(const Header& h, const char* key, int fallback, int& out) {
    auto it=h.find(key);
    if(it==h.end()){out=fallback;return true;}
    return integer(it->second,out);
}
bool getBool(const Header& h, const char* key, bool& out) {
    auto it=h.find(key);
    if(it==h.end()){out=false;return true;}
    auto s=lower(it->second);
    if(s=="1" || s=="true"){out=true;return true;}
    if(s=="0" || s=="false"){out=false;return true;}
    return false;
}
std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> fields;
    size_t start=0;
    for (;;) {
        auto end=s.find(sep,start);
        fields.push_back(s.substr(start,end==std::string::npos ? end : end-start));
        if (end==std::string::npos) break;
        start=end+1;
    }
    return fields;
}
bool pressed(char c) { return c!='.' && c!=' '; }
uint8_t reverseBits(uint8_t b) {
    uint8_t result=0;
    for(int i=0;i<8;++i) if(b&(1u<<i)) result|=uint8_t(0x80u>>i);
    return result;
}
bool pad(const std::string& field, int device, uint8_t& out) {
    out=0;
    if(!device) return field.empty();
    if(field.size()!=8) return false;
    for(size_t i=0;i<8;++i) if(pressed(field[i])) out|=uint8_t(1u<<i);
    return true;
}
bool add(Movie& m,TasInputFrame f,std::string& error) {
    if(f.commands & ~3u) return fail(error,"Unsupported movie command (disk, coin or other peripheral).");
    if(m.frames.size()>=maxFrames) return fail(error,"Movie exceeds the 3,000,000 frame limit.");
    m.frames.push_back(f); return true;
}
bool fm2(std::string bytes, Movie& m, std::string& error) {
    stripBom(bytes);
    Header h;
    size_t at=0;
    while(at<bytes.size() && bytes[at]!='|') {
        auto end=bytes.find('\n',at);
        if(end==std::string::npos || end>1024u*1024u) return fail(error,"FM2 header missing or too large.");
        auto line=trim(bytes.substr(at,end-at)); at=end+1;
        if(!line.empty() && !headerLine(h,line)) return fail(error,"Duplicate FM2 header key.");
    }
    int version=0,port0=1,port1=1,port2=0,length=-1;
    bool binary=false,pal=false,fds=false,fourscore=false;
    if(!getInt(h,"version",0,version)||version!=3 ||
       !getInt(h,"port0",1,port0)||!getInt(h,"port1",1,port1)||!getInt(h,"port2",0,port2) ||
       !getInt(h,"length",-1,length)||length < -1 || length>int(maxFrames) ||
       !getBool(h,"binary",binary)||!getBool(h,"palflag",pal)||!getBool(h,"fds",fds)||!getBool(h,"fourscore",fourscore))
        return fail(error,"Invalid or unsupported FM2 header (expected version 3).");
    if(port0<0||port0>1||port1<0||port1>1||port2!=0||fds||fourscore)
        return fail(error,"FM2 requires ordinary NES controllers; FDS and accessories are unsupported.");
    if(h.count("savestate")||h.count("saveram"))
        return fail(error,"FM2 movies starting from a foreign state or SaveRAM are unsupported.");
    m.foreignChecksum=value(h,"romchecksum");m.sourceCore=value(h,"emuversion");m.connected=uint8_t(port0|(port1<<1)); m.romName=value(h,"romfilename"); m.region=pal?1:0;
    if(at>=bytes.size() || bytes[at]!='|') return fail(error,"FM2 has no input log.");
    if(binary) {
        ++at;
        const size_t record=1+port0+port1;
        size_t available=bytes.size()-at;
        if((length<0 && available%record) || (length>=0 && size_t(length)>available/record))
            return fail(error,"Truncated FM2 binary log.");
        size_t count=length<0?available/record:size_t(length);
        if(count>maxFrames) return fail(error,"FM2 exceeds frame limit.");
        for(size_t n=0;n<count;++n) {
            TasInputFrame f; f.commands=uint8_t(bytes[at++]);
            if(port0) f.port1=reverseBits(uint8_t(bytes[at++]));
            if(port1) f.port2=reverseBits(uint8_t(bytes[at++]));
            if(!add(m,f,error)) return false;
        }
    } else {
        std::istringstream in(bytes.substr(at));
        std::string line;
        while((length<0 || m.frames.size()<size_t(length)) && std::getline(in,line)) {
            stripCr(line); if(trim(line).empty()) continue;
            auto fields=split(line,'|'); int cmd=0; TasInputFrame f;
            if(fields.size()!=6 || !fields.front().empty() || !fields.back().empty() ||
               !integer(fields[1],cmd)||cmd<0||cmd>255||!pad(fields[2],port0,f.port1)||
               !pad(fields[3],port1,f.port2)||!fields[4].empty())
                return fail(error,"Malformed FM2 input row "+std::to_string(m.frames.size()+1)+".");
            f.commands=uint8_t(cmd);
            if(!add(m,f,error)) return false;
        }
        if(length>=0 && m.frames.size()!=size_t(length)) return fail(error,"Truncated FM2 text log.");
    }
    // FCEUX's power-on PPU suppresses the initial vblank/NMI. Its first
    // log row represents a lead frame rather than a hardware input frame.
    // Do not execute its reset/power indication on a freshly powered NES.
    // Reject active input rather than silently dropping controller actions.
    if(m.frames.empty()) return fail(error,"FM2 has no input log.");
    if(m.frames.front().port1 || m.frames.front().port2)
        return fail(error,"FM2 power-on lead row must have neutral controllers.");
    m.frames.erase(m.frames.begin());
    m.boundary = FrameBoundary::Vblank;
    return true;
}
int regionSetting(const std::string& raw) {
    const auto s=lower(raw);
    if(s=="ntsc"||s=="1")return 0;
    if(s=="pal"||s=="2")return 1;
    if(s=="dendy"||s=="3")return 2;
    if(s=="auto"||s=="0")return -1;
    return -2;
}
bool bk2(const std::string& path,Movie& m,std::string& error) {
    Bk2ZipContents zip; if(!loadBk2Zip(path,zip,error)) return false;
    stripBom(zip.header); stripBom(zip.input);
    std::istringstream header(zip.header); Header h; std::string line;
    while(std::getline(header,line)) {
        line=trim(line);
        if(!line.empty() && !headerLine(h,line)) return fail(error,"Duplicate BK2 header key.");
    }
    if(lower(value(h,"platform"))!="nes") return fail(error,"BK2 is not an NES movie.");
    const auto core=lower(value(h,"core"));
    if(!core.empty()&&core!="neshawk"&&core!="quicknes")
        return fail(error,"Unsupported BK2 core: "+core);
    bool state=false,save=false,pal=false;
    if(!getBool(h,"startsfromsavestate",state)||!getBool(h,"startsfromsaveram",save)||
       !getBool(h,"pal",pal)||state||save)
        return fail(error,"BK2 foreign savestate/SaveRAM start or invalid metadata.");
    m.sourceCore=core;m.foreignChecksum=value(h,"sha1");if(m.foreignChecksum.empty())m.foreignChecksum=value(h,"md5");
    m.romName=value(h,"gamename");
    m.region=h.count("pal") ? (pal?1:0) : -1;
    // BizHawk stores region overrides inside its optional sync settings.
    // Decode only this scalar, not foreign emulator states or settings.
    m.connected=0;
    if(!zip.sync.empty()) {
        m.unknownSync=true;
        std::regex regionRx(R"REGEX("(RegionOverride|Region)"\s*:\s*(?:"([^"]{1,32})"|([0-9]{1,3})))REGEX");
        for(std::sregex_iterator i(zip.sync.begin(),zip.sync.end(),regionRx),end;i!=end;++i) {
            const int r=regionSetting((*i)[2].matched?(*i)[2].str():(*i)[3].str());
            if(r==-2 || (r>=0&&m.region>=0&&r!=m.region))return fail(error,"Conflicting or unsupported BK2 region.");
            if(r>=0)m.region=r;
        }
    }
    std::istringstream input(zip.input);
    // Each # starts a mnemonic group. The names, not hard-coded offsets,
    // determine mapping (including Reset/Power ordering).
    struct Column { int port; uint8_t bit; };
    std::vector<std::vector<Column>> groups;
    std::set<std::string> seen;
    const std::map<std::string,uint8_t> buttons={
        {"a",CIPHERNES_BTN_A},{"b",CIPHERNES_BTN_B},{"select",CIPHERNES_BTN_SELECT},
        {"start",CIPHERNES_BTN_START},{"up",CIPHERNES_BTN_UP},{"down",CIPHERNES_BTN_DOWN},
        {"left",CIPHERNES_BTN_LEFT},{"right",CIPHERNES_BTN_RIGHT}};
    bool opened=false,closed=false,logKey=false;
    while(std::getline(input,line)) {
        stripCr(line); if(trim(line).empty())continue;
        if(line=="[Input]"&&!opened){opened=true;continue;}
        if(line=="[/Input]"&&opened&&!closed){closed=true;continue;}
        if(closed || !opened) return fail(error,"Malformed BK2 input section.");
        if(line.compare(0,7,"LogKey:")==0&&!logKey) {
            logKey=true;
            for(auto key:split(line.substr(7),'|')) {
                if(key.empty())continue;
                if(key.front()=='#'){groups.emplace_back();key.erase(0,1);}
                if(groups.empty())return fail(error,"Malformed BK2 LogKey group.");
                key=lower(trim(key));
                if(!seen.insert(key).second)return fail(error,"Duplicate BK2 input column.");
                if(key=="power"||key=="reset")groups.back().push_back({0,uint8_t(key=="power"?2:1)});
                else if(key.size()>3 && (key.compare(0,3,"p1 ")==0||key.compare(0,3,"p2 ")==0)) {
                    auto button=buttons.find(key.substr(3));
                    if(button==buttons.end())return fail(error,"Unsupported BK2 input: "+key);
                    m.connected|=uint8_t(1u<<(key[1]-'1')); groups.back().push_back({key[1]-'0',button->second});
                } else return fail(error,"Unsupported BK2 input: "+key);
            }
            if(groups.empty()||std::any_of(groups.begin(),groups.end(),[](const auto& g){return g.empty();}))
                return fail(error,"BK2 requires an explicit standard-controller LogKey.");
            continue;
        }
        if(!logKey || line.empty() || line.front()!='|' || line.back()!='|')
            return fail(error,"Malformed BK2 input row.");
        auto fields=split(line,'|');
        while(fields.size()>groups.size()+2 && fields.back().empty() && fields[fields.size()-2].empty())fields.pop_back();
        if(fields.size()!=groups.size()+2||!fields.front().empty()||!fields.back().empty())
            return fail(error,"BK2 input row does not match LogKey.");
        TasInputFrame f;
        for(size_t g=0;g<groups.size();++g) {
            const auto& field=fields[g+1]; const auto& columns=groups[g];
            if(field.size()!=columns.size())return fail(error,"BK2 input group width mismatch.");
            for(size_t c=0;c<columns.size();++c) {
                if(field[c]==','||static_cast<unsigned char>(field[c])<32)return fail(error,"Unsupported BK2 analog input.");
                if(!pressed(field[c]))continue;
                const auto col=columns[c];
                if(col.port==0)f.commands|=col.bit;
                else if(col.port==1)f.port1|=col.bit;
                else f.port2|=col.bit;
            }
        }
        if(!add(m,f,error))return false;
    }
    if(!opened||!closed||!logKey)return fail(error,"Incomplete BK2 input log.");
    return true;
}
} // namespace

bool load(const std::string& path,Movie& output,std::string& error) {
    output={}; error.clear(); Movie movie;
    const auto ext=lower(path.substr(path.find_last_of('.')==std::string::npos?path.size():path.find_last_of('.')));
    bool ok=false;
    if(ext==".bk2")ok=bk2(path,movie,error);
    else if(ext==".fm2") {
        std::ifstream in(path,std::ios::binary|std::ios::ate);
        if(!in||in.tellg()<=0||uint64_t(in.tellg())>maxBytes)
            return fail(error,"FM2 missing, empty or exceeds 64 MiB.");
        std::string bytes(size_t(in.tellg()),'\0'); in.seekg(0);
        if(!in.read(bytes.data(),std::streamsize(bytes.size())))return fail(error,"Could not read FM2.");
        ok=fm2(std::move(bytes),movie,error);
    } else return fail(error,"Unsupported TAS file extension.");
    if(!ok)return false;
    if(movie.frames.empty())return fail(error,"Movie contains no input frames.");
    output=std::move(movie);return true;
}
} // namespace tas_movie
