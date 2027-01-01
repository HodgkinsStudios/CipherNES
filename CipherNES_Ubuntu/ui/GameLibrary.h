#pragma once
// Host-only library. Never owns, calls or mutates an emulator core.
#include <atomic>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <ctime>
#include <sstream>
#include "../zip_rom_loader.h"
#include "../../CipherNES_Core/gb_image.h"
#include "../../CipherNES_Core/nsf_memory.h"
#include "../../CipherNES_Core/image_identity.h"

namespace desktop {
namespace fs = std::filesystem;
inline std::string folded(std::string s) {
    for (auto& c : s) if (c >= 'A' && c <= 'Z') c += 'a'-'A';
    return s;
}
struct GameEntry {
    std::string path, title, hash, format;
    int mapper=-1, submapper=-1;
    uint64_t bytes=0;
    int64_t stamp=0;
    std::string artist;int tracks=0;std::string member;
};
inline bool supportedPath(const fs::path& path) {
    auto e=folded(path.extension().string());
    for(auto ext:{".nes",".unf",".unif",".fds",".qd",".nsf",".nsfe",".nsf2",".zip"})
        if(e==ext)return true;
    return false;
}
inline GameEntry inspectGame(const fs::path& path, bool nsfOnly=false,bool gameOnly=false) {
    GameEntry e; e.path=path.string(); e.title=path.stem().string();
    std::error_code ec; e.bytes=fs::file_size(path,ec);
    if(ec || e.bytes==0 || e.bytes>64ull*1024*1024)return e;
    e.stamp=fs::last_write_time(path,ec).time_since_epoch().count(); if(ec)return e;
    std::vector<unsigned char> data;
    if(folded(path.extension().string())==".zip"){
        ZipRomLoadResult r;std::string error;
        if(!loadNesRomFromZip(e.path,r,error,nsfOnly,gameOnly))return e;
        data=std::move(r.romData);e.title=fs::path(r.entryName).stem().string();
    }else{
        std::ifstream in(path,std::ios::binary);if(!in)return e;
        data.resize(size_t(e.bytes));
        if(!in.read(reinterpret_cast<char*>(data.data()),data.size()))return e;
    }
    if(data.size()>=16&&data[0]=='N'&&data[1]=='E'&&data[2]=='S'&&data[3]==0x1a){
        bool nes2=(data[7]&12)==8;
        e.format=nes2?"NES 2.0":"iNES";
        e.mapper=(data[6]>>4)|(data[7]&0xf0);
        if(nes2){e.mapper|=(data[8]&15)<<8;e.submapper=data[8]>>4;}
    }else if(data.size()>=4&&std::equal(data.begin(),data.begin()+4,"UNIF"))e.format="UNIF";
    else if(NsfMemory::magic(data.data(),data.size())){NsfMemory nsf;if(!nsf.parse(data.data(),data.size()))return e;e.format="NSF";e.artist=nsf.artist;e.tracks=nsf.tracks;if(!nsf.title.empty())e.title=nsf.title;}
    else if(folded(path.extension().string())==".fds"||folded(path.extension().string())==".qd"||(data.size()>=4&&std::equal(data.begin(),data.begin()+3,"FDS")))e.format="Disk image";
    else e.format="Unverified image";
    if((nsfOnly&&e.format!="NSF")||(gameOnly&&e.format=="NSF"))return e;
    e.hash=ciphernes_image::sha256(data.data(),data.size());
    return e;
}
enum class LibraryMediaKind { Nes, Music, GameBoy };
inline bool gameBoyPath(const fs::path& path){
    auto ext=folded(path.extension().string());return ext==".gb"||ext==".gbc";
}
inline bool gameBoyArchive(const fs::path& path){return folded(path.extension().string())==".zip";}
inline bool isGameBoy(const GameEntry& e){return e.format.rfind("GB:",0)==0;}
inline std::string mediaKey(const GameEntry& e){return isGameBoy(e)?"gb:"+e.hash:e.hash;}
inline std::string libraryEntryKey(const GameEntry& e){return isGameBoy(e)?e.hash:e.path;}
inline GameEntry inspectGameBoy(const fs::path& path){
    GameEntry e; e.path=path.string(); e.title=path.stem().string();
    std::error_code ec; e.bytes=fs::file_size(path,ec);
    if(ec||e.bytes<0x150||e.bytes>8ull*1024*1024)return e;
    e.stamp=fs::last_write_time(path,ec).time_since_epoch().count();if(ec)return e;
    std::vector<uint8_t> data(size_t(e.bytes),0);
    std::ifstream in(path,std::ios::binary);
    if(!in.read(reinterpret_cast<char*>(data.data()),data.size())||in.peek()!=EOF)return e;
    uint8_t checksum=0;for(unsigned i=0x134;i<=0x14c;++i)checksum=uint8_t(checksum-data[i]-1);
    if(checksum!=data[0x14d])return e;
    const unsigned code=data[0x148];
    const uint64_t expected=code<=8?(32768ull<<code):code==0x52?72ull*16384:code==0x53?80ull*16384:code==0x54?96ull*16384:0;
    if(!expected||expected!=data.size())return e;
    e.format=data[0x143]==0xc0?"GB: color only (unsupported)":ciphernes_demoboy::gbEligible(data.data(),data.size())?"GB: DMG candidate":"GB: cartridge unsupported";
    e.mapper=-1;
    e.hash=ciphernes_image::sha256(data.data(),data.size());
    return e;
}
inline GameEntry gbArchiveEntry(const fs::path& path,const ZipGbMember& m,uint64_t size,int64_t stamp){
    GameEntry e;e.path=path.string();e.title=fs::path(m.name).stem().string();e.hash=m.hash;
    e.format="GB: DMG candidate";e.bytes=m.bytes;e.stamp=stamp;e.member=m.name;return e;
}
inline std::vector<GameEntry> inspectGameBoyArchive(const fs::path& path){
    std::error_code ec;auto size=fs::file_size(path,ec);if(ec||size>64ull*1024*1024)return {};
    auto stamp=fs::last_write_time(path,ec).time_since_epoch().count();if(ec)return {};
    std::vector<ZipGbMember> members;std::string error;
    if(!listGbRomMembers(path.string(),members,error))return {};
    std::vector<GameEntry> result;for(auto& m:members)result.push_back(gbArchiveEntry(path,m,size,stamp));
    return result;
}
// Cumulative startup register only, not a full-game compatibility claim.
// Fixed-length sorted records avoid allocation and name-based matching.
inline const char* compatibilityStatus(const std::string& hash){
    static constexpr char rows[]=
#include "CompatibilityIndex.inc"
    ;
    if(hash.size()!=64)return "Not tested / unknown";
    size_t lo=0,hi=(sizeof(rows)-1)/65;
    while(lo<hi){size_t mid=lo+(hi-lo)/2;const char* record=rows+mid*65;
        int cmp=hash.compare(0,64,record,64);
        if(cmp<0)hi=mid;else if(cmp>0)lo=mid+1;else switch(record[64]){
        case 'P':return "Startup passed";case 'B':return "Confirmed bad dump";
        case 'H':return "Hardware incompatible";case 'I':return "Inconclusive";
        case 'G':return "Graphics failure";case 'L':return "Load failure";default:break;}
        if(cmp==0)break;
    }
    return "Not tested / unknown";
}
struct PresentationProfile {int volume=100;bool aspect=false,linear=false;};
class GameLibrary {
    bool music=false,gameBoy=false;
    std::string store()const{return gameBoy?"GbLibrary.v1":music?"NsfLibrary.v1":"GameLibrary.v1";}
    std::thread worker;
    std::atomic<bool> cancel{false},busy{false},ready{false};
    std::mutex mutex;
    std::vector<GameEntry> pending;
    static constexpr size_t limit=50000;
    std::atomic<size_t> examined{0};
    static bool validHash(const std::string& h){return h.size()==64&&std::all_of(h.begin(),h.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F');});}
    static std::string normalized(const std::string& p){if(p.empty())return {};std::error_code ec;auto v=fs::weakly_canonical(p,ec);return ec?fs::path(p).lexically_normal().string():v.string();}
    static bool sameGame(const GameEntry& a,const GameEntry& b){
        if(validHash(a.hash)&&validHash(b.hash))return folded(a.hash)==folded(b.hash);
        return !a.path.empty()&&!b.path.empty()&&normalized(a.path)==normalized(b.path);
    }
    static bool within(const fs::path& p,const fs::path& root){auto a=p.begin();for(auto b=root.begin();b!=root.end();++a,++b)if(a==p.end()||*a!=*b)return false;return true;}
    static bool usable(const std::string& p){std::error_code ec;return !p.empty()&&fs::is_regular_file(p,ec);}
    bool repairHistory(){
        std::vector<GameEntry> unique;bool changed=false;
        for(auto& e:recent){auto it=std::find_if(unique.begin(),unique.end(),[&](const auto& r){return sameGame(r,e);});
            if(it==unique.end()){if(unique.size()<30)unique.push_back(e);else changed=true;}
            else {changed=true;if(!validHash(it->hash)&&validHash(e.hash))it->hash=e.hash;if(!usable(it->path)&&usable(e.path))it->path=e.path;}
        }
        if(changed)recent.swap(unique);return changed;
    }
public:
    explicit GameLibrary(bool nsf=false):music(nsf){}
    explicit GameLibrary(LibraryMediaKind kind):music(kind==LibraryMediaKind::Music),gameBoy(kind==LibraryMediaKind::GameBoy){}
    std::vector<std::string> roots;
    std::vector<GameEntry> entries,recent,imported;
    std::unordered_set<std::string> favourites;
    std::unordered_map<std::string,uint64_t> playSeconds;
    std::unordered_map<std::string,std::string> collections;
    std::unordered_map<std::string,PresentationProfile> profiles;
    bool scanning()const{return busy;}
    bool hasPending()const{return ready;}
    size_t scannedFiles()const{return examined.load();}
    void cancelScan(){cancel=true;if(!busy&&ready){std::lock_guard<std::mutex> lock(mutex);pending.clear();ready=false;}}
    ~GameLibrary(){cancel=true;if(worker.joinable())worker.join();}
    void load(){
        entries.clear();roots.clear();recent.clear();imported.clear();favourites.clear();playSeconds.clear();collections.clear();profiles.clear();
        std::ifstream f(store());std::string magic;std::getline(f,magic);if(magic!="CIPHERNES_LIBRARY_1")return;
        char type;size_t count=0;bool complete=true;while(count++<limit*2&&f>>type){
            if(type=='D'){std::string d;if(!(f>>std::quoted(d))){complete=false;break;}roots.push_back(d);}
            else if(type=='F'){std::string hash;if(!(f>>std::quoted(hash))){complete=false;break;}favourites.insert(hash);}
            else if(type=='C'){std::string hash,name;if(!(f>>std::quoted(hash)>>std::quoted(name))){complete=false;break;}collections[hash]=name;}
            else if(type=='P'){std::string hash;int vol,a,l;if(!(f>>std::quoted(hash)>>vol>>a>>l)){complete=false;break;}if(vol>=0&&vol<=100&&(a==0||a==1)&&(l==0||l==1))profiles[hash]={vol,bool(a),bool(l)};}
            else if(type=='T'){std::string hash;uint64_t seconds;if(!(f>>std::quoted(hash)>>seconds)){complete=false;break;}playSeconds[hash]=seconds;}
            else if(type=='E'||type=='R'||(gameBoy&&type=='I')){GameEntry e;if(!(f>>std::quoted(e.path)>>std::quoted(e.title)>>std::quoted(e.hash)>>std::quoted(e.format)>>e.mapper>>e.submapper>>e.bytes>>e.stamp)){complete=false;break;}if(music||gameBoy){std::string rest;std::getline(f,rest);std::istringstream line(rest);if(music)line>>std::quoted(e.artist)>>e.tracks;else line>>std::quoted(e.member);}(type=='E'?entries:type=='I'?imported:recent).push_back(std::move(e));}
            else {complete=false;break;}
        }
        bool migrated=false;
        if(gameBoy&&imported.empty())for(const auto& e:recent)if(validHash(e.hash)&&isGameBoy(e)&&std::none_of(imported.begin(),imported.end(),[&](const auto& v){return sameGame(v,e);})){imported.push_back(e);migrated=true;}
        mergeImported();if((repairHistory()||migrated)&&complete&&f.eof()&&!f.bad())save();
    }
    bool save()const{
        std::ofstream f(store()+".tmp",std::ios::trunc);if(!f)return false;
        f<<"CIPHERNES_LIBRARY_1\n";
        for(const auto& r:roots)f<<"D "<<std::quoted(r)<<'\n';
        for(const auto& h:favourites)f<<"F "<<std::quoted(h)<<'\n';
        for(const auto& c:collections)f<<"C "<<std::quoted(c.first)<<' '<<std::quoted(c.second)<<'\n';
        for(const auto& p:profiles)f<<"P "<<std::quoted(p.first)<<' '<<p.second.volume<<' '<<p.second.aspect<<' '<<p.second.linear<<'\n';
        for(const auto& t:playSeconds)f<<"T "<<std::quoted(t.first)<<' '<<t.second<<'\n';
        auto write=[&](char kind,const GameEntry& e){f<<kind<<' '<<std::quoted(e.path)<<' '<<std::quoted(e.title)<<' '<<std::quoted(e.hash)<<' '<<std::quoted(e.format)<<' '<<e.mapper<<' '<<e.submapper<<' '<<e.bytes<<' '<<e.stamp;if(music)f<<' '<<std::quoted(e.artist)<<' '<<e.tracks;else if(gameBoy)f<<' '<<std::quoted(e.member);f<<'\n';};
        for(const auto& e:entries)write('E',e);for(const auto& e:recent)write('R',e);if(gameBoy)for(const auto& e:imported)write('I',e);
        f.close();return bool(f)&&std::rename((store()+".tmp").c_str(),store().c_str())==0;
    }
    void mergeImported(){
        if(!gameBoy)return;
        std::unordered_map<std::string,size_t> byHash;byHash.reserve(entries.size()+imported.size());
        for(size_t i=0;i<entries.size();++i)if(validHash(entries[i].hash))byHash.emplace(folded(entries[i].hash),i);
        for(const auto& e:imported){
            if(!validHash(e.hash))continue;
            auto key=folded(e.hash);auto it=byHash.find(key);
            if(it==byHash.end()){if(entries.size()>=limit)continue;byHash.emplace(std::move(key),entries.size());entries.push_back(e);}
            else if(!usable(entries[it->second].path)&&usable(e.path))entries[it->second]=e;
        }
        std::stable_sort(entries.begin(),entries.end(),[](const auto& a,const auto& b){return folded(a.title)<folded(b.title);});
    }
    bool rememberImported(GameEntry e){
        if(!gameBoy||!validHash(e.hash)||!isGameBoy(e)||e.path.empty())return false;
        auto previous=imported,oldEntries=entries;
        auto it=std::find_if(imported.begin(),imported.end(),[&](const auto& prior){return sameGame(prior,e);});
        if(it==imported.end()){if(imported.size()>=limit)return false;imported.push_back(e);}else *it=e;
        mergeImported();
        if(save())return true;
        imported.swap(previous);entries.swap(oldEntries);return false;
    }
    void launched(GameEntry e){
        if(e.path.empty()&&!validHash(e.hash))return;
        if(!validHash(e.hash))for(const auto& prior:recent)if(validHash(prior.hash)&&sameGame(prior,e)){e.hash=prior.hash;break;}
        for(const auto& old:recent)if(sameGame(old,e)&&!usable(e.path)&&usable(old.path))e.path=old.path;
        recent.erase(std::remove_if(recent.begin(),recent.end(),[&](auto& r){return sameGame(r,e);}),recent.end());
        recent.insert(recent.begin(),std::move(e));if(recent.size()>30)recent.resize(30);save();
    }
    bool addRoot(const fs::path& p){
        std::error_code ec;auto canonical=fs::weakly_canonical(p,ec);
        if(ec||!fs::is_directory(canonical,ec))return false;
        auto s=canonical.string();for(const auto& root:roots)if(within(canonical,fs::path(root))||within(fs::path(root),canonical))return false;
        roots.push_back(s);if(save())return true;roots.pop_back();return false;
    }
    bool removeRoot(size_t i){if(scanning()||i>=roots.size())return false;auto removed=roots[i];auto old=entries;roots.erase(roots.begin()+i);
        entries.erase(std::remove_if(entries.begin(),entries.end(),[&](const auto& e){if(!within(fs::path(e.path),fs::path(removed)))return false;return std::none_of(roots.begin(),roots.end(),[&](const auto& r){return within(fs::path(e.path),fs::path(r));});}),entries.end());
        mergeImported();if(save())return true;roots.insert(roots.begin()+i,removed);entries.swap(old);return false;}
    bool start(bool recursive=true){
        if(busy||ready)return false;
        if(worker.joinable())worker.join();
        cancel=false;examined=0;busy=true;
        try{worker=std::thread([this,dirs=roots,old=entries,recursive]{
            std::unordered_map<std::string,GameEntry> cache;for(const auto& e:old)cache.emplace(e.path,e);
            std::vector<GameEntry> result;std::unordered_set<std::string> seen;
            try{
                for(auto& dir:dirs){
                    std::error_code ec;fs::recursive_directory_iterator it(dir,fs::directory_options::skip_permission_denied,ec),end;
                    if(ec||!fs::is_directory(dir,ec)){for(auto& item:old)if(result.size()<limit&&within(fs::path(item.path),fs::path(dir))&&(gameBoy&&gameBoyArchive(item.path)?seen.insert(item.path+"#"+item.hash).second:seen.insert(item.path).second))result.push_back(item);continue;}
                    while(!cancel&&it!=end&&result.size()<limit){
                        if(!recursive||it.depth()>32)it.disable_recursion_pending();
                        auto p=it->path();
                        if(it->is_regular_file(ec)&&!it->is_symlink(ec)&&(gameBoy?(gameBoyPath(p)||gameBoyArchive(p)):supportedPath(p))&&seen.insert(p.string()).second){
                            ++examined;auto existing=cache.find(p.string());auto sz=fs::file_size(p,ec);
                            if(gameBoy&&gameBoyArchive(p)){for(auto& e:inspectGameBoyArchive(p)){if(result.size()>=limit)break;result.push_back(std::move(e));}}
                            else if(!ec){auto stamp=fs::last_write_time(p,ec).time_since_epoch().count();
                                if(!ec&&existing!=cache.end()&&existing->second.bytes==sz&&existing->second.stamp==stamp&&(existing->second.format.rfind("GB:",0)==0)==gameBoy&&(existing->second.format=="NSF")==music&&(!music||existing->second.tracks>0))result.push_back(existing->second);
                                else {auto e=gameBoy?inspectGameBoy(p):inspectGame(p,music,!music);if(!e.hash.empty()&&(e.format=="NSF")==music&&(e.format.rfind("GB:",0)==0)==gameBoy)result.push_back(std::move(e));}}
                        }
                        ec.clear();it.increment(ec);if(ec)break;
                    }
                    if(cancel||result.size()>=limit)break;
                }
                std::sort(result.begin(),result.end(),[](auto& a,auto& b){return folded(a.title)<folded(b.title);});
                if(!cancel){std::lock_guard<std::mutex> lock(mutex);pending=std::move(result);ready=true;}
            }catch(...){/* preserve existing cache on resource or filesystem failure */}
            busy=false;
        });}catch(...){busy=false;return false;}
        return true;
    }
    bool poll(){
        if(!ready)return false;
        if(cancel){std::lock_guard<std::mutex> lock(mutex);pending.clear();ready=false;return false;}
        {std::lock_guard<std::mutex> lock(mutex);entries.swap(pending);pending.clear();ready=false;}
        if(worker.joinable())worker.join();mergeImported();save();return true;
    }
};
}
