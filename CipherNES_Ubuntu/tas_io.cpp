#include "tas_studio.h"
#include "zip_rom_loader.h"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <fcntl.h>
#include <unistd.h>
namespace tas {
namespace fs=std::filesystem;
namespace {
struct Bad:std::runtime_error{using std::runtime_error::runtime_error;};
void require(bool b,const char* s){if(!b)throw Bad(s);}
void u32(Bytes& b,uint32_t x){for(int i=0;i<4;++i)b.push_back(uint8_t(x>>(8*i)));}
void field(Bytes& b,const Bytes& v){u32(b,uint32_t(v.size()));b.insert(b.end(),v.begin(),v.end());}
void str(Bytes& b,const std::string& s){u32(b,uint32_t(s.size()));b.insert(b.end(),s.begin(),s.end());}
uint32_t crc(const uint8_t* p,size_t n){uint32_t c=~0u;for(size_t i=0;i<n;++i){c^=p[i];for(int j=0;j<8;++j)c=(c>>1)^(0xedb88320u&uint32_t(-int(c&1u)));}return ~c;}
void chunk(Bytes& b,unsigned id,const Bytes& v){require(b.size()+12+v.size()<=MaxNativeBytes,"Project exceeds storage budget.");u32(b,id);u32(b,uint32_t(v.size()));u32(b,crc(v.data(),v.size()));b.insert(b.end(),v.begin(),v.end());}
struct Reader {
    const uint8_t* p;size_t n;
    const uint8_t* take(size_t k){require(k<=n,"Truncated movie data.");const auto* s=p;p+=k;n-=k;return s;}
    uint32_t num(){const auto* q=take(4);return uint32_t(q[0])|(uint32_t(q[1])<<8)|(uint32_t(q[2])<<16)|(uint32_t(q[3])<<24);}
    Bytes blob(size_t max){auto k=num();require(k<=max,"Oversized field.");auto q=take(k);return Bytes(q,q+k);}
    std::string string(size_t max){auto v=blob(max);require(std::find(v.begin(),v.end(),0)==v.end(),"NUL in movie text.");return {v.begin(),v.end()};}
};
std::string ext(const std::string& path){auto x=fs::path(path).extension().string();for(auto& c:x)c=char(std::tolower((unsigned char)c));return x;}
bool hexsha(const std::string& s){return s.size()==64&&s.find_first_not_of("0123456789abcdef")==std::string::npos;}
void native(const Bytes& b,MovieDocument& d){
    Reader r{b.data(),b.size()};auto m=r.take(8);bool flat=!memcmp(m,"CNMOV001",8);
    require(flat||!memcmp(m,"CNTAS001",8),"Unknown native container.");
    require(r.num()==1,"Unsupported container version.");std::set<unsigned> seen;d.branches.clear();
    bool rows=false;size_t total=0;
    while(r.n){
        auto id=r.num(),length=r.num(),sum=r.num();auto q=r.take(length);Reader c{q,length};require(crc(q,length)==sum,"Movie chunk checksum mismatch.");
        require(seen.insert(id).second,"Duplicate chunk.");
        if(id==1){
            require(c.num()==1&&c.num()==CIPHERNES_API_VERSION&&c.num()==CIPHERNES_STATE_VERSION,"Unsupported movie/core compatibility.");
            auto& o=d.origin;o.romSha=c.string(64);require(hexsha(o.romSha),"Invalid ROM SHA-256.");o.romName=c.string(4096);o.source=c.string(40);o.sourceSha=c.string(64);
            require(o.sourceSha.empty()||hexsha(o.sourceSha),"Invalid source SHA-256.");auto region=c.num(),pads=c.num(),ram=c.num(),policy=c.num(),lead=c.num(),flags=c.num();
            require(region<=2&&pads<=3&&ram<=2&&policy<=1&&lead<=1&&flags<=3,"Unsupported execution policy.");
            o.region=int(region);o.connected=int(pads);o.ramProfile=int(ram)-1;o.boundary=policy?tas_movie::FrameBoundary::Vblank:tas_movie::FrameBoundary::Render;o.lead=int(lead);o.unknownStart=flags&1;o.unknownSync=flags&2;
            o.initialState=c.blob(16u<<20);o.initialBattery=c.blob(8u<<20);
            require(o.initialState.empty()||o.initialBattery.empty(),"Conflicting origin payloads.");
            uint32_t size=c.num();require(size==0||(!o.initialState.empty()&&!flat&&size==256u*240),"Invalid origin presentation.");
            o.initialImage.resize(size);for(auto& pixel:o.initialImage)pixel=c.num();
        }else if(id==2){
            auto count=c.num();d.selected=c.num();require(count&&count<=MaxBranches&&d.selected<count&&(!flat||count==1),"Invalid branch directory.");
            for(unsigned i=0;i<count;++i){
                Branch k;auto lock=c.num();require(lock<=1,"Invalid branch protection.");k.locked=lock;k.name=c.string(256);auto n=c.num();total+=n;require(n<=MaxRows&&total<=MaxRows&&uint64_t(n)*3<=c.n,"Invalid timeline size.");
                Rows inputs;inputs.reserve(n);for(unsigned z=0;z<n;++z){q=c.take(3);require(q[2]<=3,"Unsupported machine event.");inputs.emplace_back(q[0],q[1],q[2]);}
                k.track.replace(0,0,inputs);auto marks=c.num();require(marks<=100000&&(!flat||!marks),"Too many markers.");
                for(unsigned z=0;z<marks;++z){auto pos=c.num();require(pos<=n,"Marker past end.");auto s=c.string(256);require(k.markers.emplace(pos,std::move(s)).second,"Duplicate marker.");}
                d.branches.push_back(std::move(k));
            }rows=true;
        }else if(id==0x80000004){d.origin.foreignChecksum=c.string(1024);d.origin.sourceCore=c.string(256);
        }else if(id==0x80000003){
            d.author=c.string(4096);d.notes=c.string(65536);const uint64_t lo=c.num(),hi=c.num();d.rerecords=lo+(hi<<32);
        }else{require(id&0x80000000u,"Unknown required movie feature.");continue;}
        require(!c.n,"Unexpected trailing field data.");
    }
    require(seen.count(1)&&rows,"Missing required chunk.");
    for(auto& br:d.branches)for(size_t i=0;i<br.track.size();++i){auto v=br.track.at(i);require(((d.origin.connected&1)||!v.port1)&&((d.origin.connected&2)||!v.port2),"Input present on a disconnected port.");}
    d.readOnly=flat;
}
Bytes encode(const MovieDocument& d,bool flat){
    require(d.selected<d.branches.size()&&hexsha(d.origin.romSha),"Bind project to its cartridge before saving.");
    Bytes b,m,t,e;std::string magic=flat?"CNMOV001":"CNTAS001";b.insert(b.end(),magic.begin(),magic.end());u32(b,1);
    auto& o=d.origin;u32(m,1);u32(m,CIPHERNES_API_VERSION);u32(m,CIPHERNES_STATE_VERSION);auto text=[](const std::string& value,size_t max){return value.size()<=max&&value.find(char(0))==std::string::npos;};
    require(d.branches.size()<=MaxBranches && text(o.romName,4096)&&text(o.source,40)&&(o.sourceSha.empty()||hexsha(o.sourceSha))&&text(o.foreignChecksum,1024)&&text(o.sourceCore,256)&&text(d.author,4096)&&text(d.notes,65536),"Unrepresentable native metadata.");
    require(o.region>=0&&o.region<=2&&o.connected>=0&&o.connected<=3&&o.ramProfile>=-1&&o.ramProfile<=1&&(o.lead==0||o.lead==1)&&o.initialState.size()<=(16u<<20)&&o.initialBattery.size()<=(8u<<20)&&(o.initialState.empty()||o.initialBattery.empty())&&(o.initialImage.empty()||(!o.initialState.empty()&&o.initialImage.size()==256u*240)),"Unrepresentable native origin.");
    str(m,o.romSha);str(m,o.romName);str(m,o.source);str(m,o.sourceSha);
    u32(m,o.region);u32(m,o.connected);u32(m,o.ramProfile+1);u32(m,o.boundary==tas_movie::FrameBoundary::Vblank);u32(m,o.lead);u32(m,o.unknownStart|(o.unknownSync<<1));field(m,o.initialState);field(m,o.initialBattery);
    u32(m,flat?0:uint32_t(o.initialImage.size()));if(!flat)for(auto p:o.initialImage)u32(m,p);chunk(b,1,m);
    u32(t,flat?1:d.branches.size());u32(t,flat?0:d.selected);
    size_t total=0;for(size_t i=0;i<d.branches.size();++i){
        if(flat&&i!=d.selected)continue;auto& k=d.branches[i];total+=k.track.size();require(total<=MaxRows,"Project exceeds total logical row budget.");
        require(text(k.name,256)&&k.markers.size()<=100000,"Unrepresentable branch metadata.");
        for(const auto& mark:k.markers)require(mark.first<=k.track.size()&&text(mark.second,256),"Unrepresentable marker.");
        u32(t,flat?1:k.locked);str(t,flat?"Replay":k.name);u32(t,k.track.size());for(size_t z=0;z<k.track.size();++z){auto row=k.track.at(z);require(row.commands<=3&&((o.connected&1)||!row.port1)&&((o.connected&2)||!row.port2),"Unrepresentable input on this topology.");t.insert(t.end(),{row.port1,row.port2,row.commands});}
        u32(t,flat?0:k.markers.size());if(!flat)for(auto& mark:k.markers){u32(t,mark.first);str(t,mark.second);}
    }chunk(b,2,t);
    if(!flat){str(e,d.author);str(e,d.notes);u32(e,uint32_t(d.rerecords));u32(e,uint32_t(d.rerecords>>32));chunk(b,0x80000003,e);}
    if(!flat&&(!o.foreignChecksum.empty()||!o.sourceCore.empty())){Bytes provenance;str(provenance,o.foreignChecksum);str(provenance,o.sourceCore);chunk(b,0x80000004,provenance);}
    return b;
}
}
bool readFile(const std::string& path,Bytes& out,size_t limit,std::string& error){
    std::ifstream f(path,std::ios::binary|std::ios::ate);auto n=f.tellg();
    if(!f||n<0||uint64_t(n)>limit){error="File unreadable or over size limit: "+fs::path(path).filename().string();return false;}
    Bytes b(static_cast<size_t>(n));f.seekg(0);if(n&&!f.read((char*)b.data(),n)){error="Incomplete file read.";return false;}out.swap(b);return true;
}
bool loadImage(const std::string& path,Bytes& out,std::string& e){
    if(ext(path)!=".zip")return readFile(path,out,64u<<20,e);ZipRomLoadResult z;if(!loadNesRomFromZip(path,z,e,false,true))return false;out.swap(z.romData);return true;
}
bool loadMovie(const std::string& p,MovieDocument& out,std::string& e){
    try{MovieDocument d;Bytes b;if(!readFile(p,b,MaxNativeBytes,e))return false;
        auto suffix=ext(p);if(suffix==".fm2"||suffix==".bk2"){
            tas_movie::Movie m;if(!tas_movie::load(p,m,e))return false;d.origin.region=m.region;d.origin.foreignChecksum=m.foreignChecksum;d.origin.sourceCore=m.sourceCore;
            d.origin.boundary=m.boundary;d.origin.connected=m.connected;d.origin.unknownSync=m.unknownSync;d.origin.romName=m.romName;d.origin.source=suffix==".fm2"?"FM2":"BK2";d.origin.sourceSha=hash(b);d.origin.lead=suffix==".fm2";d.readOnly=true;d.branch().locked=true;d.branch().track.replace(0,0,m.frames);
        }else if(b.size()>=8&&!memcmp(b.data(),"PIXELCI1",8)){
            Reader r{b.data()+8,b.size()-8};require(r.num()==1,"Unsupported CI version.");auto header=r.num(),n=r.num(),hi=r.num(),len=r.num(),stride=r.num();
            require(!hi&&n<=MaxRows&&len<=4096&&header==32ull+len&&stride==2&&r.n==len+2ull*n,"Invalid CI sizes.");auto name=r.take(len);
            d.origin.romName=std::string((const char*)name,len);d.origin.source="CI";d.origin.sourceSha=hash(b);d.origin.unknownStart=true;d.origin.region=-1;Rows v;v.reserve(n);
            for(size_t i=0;i<n;++i){auto row=r.take(2);v.emplace_back(row[0],row[1]);}d.branch().track.replace(0,0,v);d.branch().locked=true;d.readOnly=true;
        }else native(b,d);out=std::move(d);e.clear();return true;
    }catch(const std::exception& ex){e=ex.what();return false;}
}
bool atomicWrite(const std::string& path,const Bytes& b,std::string& e){
    fs::path dst(path),dir=dst.parent_path();if(dir.empty())dir=".";std::error_code ec;
    std::string pattern=(dir/("."+dst.filename().string()+".tmpXXXXXX")).string();
    std::vector<char> tmp(pattern.begin(),pattern.end());tmp.push_back(0);int fd=mkstemp(tmp.data());
    if(fd<0){e="Cannot create temporary file.";return false;}
    bool ok=true;size_t at=0;while(at<b.size()){auto n=::write(fd,b.data()+at,b.size()-at);if(n<0&&errno==EINTR)continue;if(n<=0){ok=false;break;}at+=size_t(n);}
    if(::fsync(fd))ok=false;if(::close(fd))ok=false;
    // Same-directory hard link snapshots the previous inode before the atomic publish.
    std::string back=path+".bak",stage=std::string(tmp.data())+".bak";
    if(ok&&fs::exists(dst,ec)){if(!fs::is_regular_file(fs::symlink_status(dst,ec))||::link(path.c_str(),stage.c_str())||::rename(stage.c_str(),back.c_str()))ok=false;::unlink(stage.c_str());}
    if(ok&&::rename(tmp.data(),path.c_str())==0){int d=::open(dir.c_str(),O_RDONLY|O_DIRECTORY);if(d>=0){ok=::fsync(d)==0;::close(d);}else ok=false;}
    else ok=false;
    ::unlink(tmp.data());if(!ok)e="Atomic publish failed; keep the unsaved take and retry.";return ok;
}
bool saveMovie(const std::string& p,const MovieDocument& d,bool flat,std::string& e){try{return atomicWrite(p,encode(d,flat),e);}catch(const std::exception& ex){e=ex.what();return false;}}
bool exportCi(const std::string& p,const MovieDocument& d,std::string& e){
    auto& o=d.origin;auto& t=d.branch().track;if(o.boundary!=tas_movie::FrameBoundary::Render||!o.initialState.empty()||!o.initialBattery.empty()||o.connected!=3){e="CI cannot represent this origin, wiring or boundary.";return false;}
    Bytes b{'P','I','X','E','L','C','I','1'};u32(b,1);u32(b,32+o.romName.size());u32(b,t.size());u32(b,0);u32(b,o.romName.size());u32(b,2);b.insert(b.end(),o.romName.begin(),o.romName.end());
    for(size_t i=0;i<t.size();++i){auto r=t.at(i);if(r.commands){e="Legacy CI cannot encode reset/power events.";return false;}b.push_back(r.port1);b.push_back(r.port2);}return atomicWrite(p,b,e);
}
}

