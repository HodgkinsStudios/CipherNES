#pragma once
// Shared GUI/headless artwork importer. Optional runtime decoders, no core dependency.
// All archive paths are treated as lookup keys, never extracted to a user path.
#include <map>
#include <set>
#include <thread>
#include <chrono>
#include <sys/stat.h>
namespace desktop {
namespace artwork_pack {
using Bytes=std::vector<unsigned char>;
constexpr uint64_t maxEntry=32ull*1024*1024,maxTotal=256ull*1024*1024,maxMap=2ull*1024*1024;
struct Result {bool ok=false;size_t imported=0,skipped=0;std::string report;};
struct Library{void* h;explicit Library(const char* so):h(dlopen(so,RTLD_NOW|RTLD_LOCAL)){}~Library(){if(h)dlclose(h);}template<class T>T sym(const char* n){return reinterpret_cast<T>(h?dlsym(h,n):nullptr);}};
inline bool safeName(const std::string& p){
    if(p.empty()||p.size()>512||p.front()=='/'||p.find('\\')!=std::string::npos||p.find(':')!=std::string::npos)return false;
    for(unsigned char c:p)if(c<32||c==127)return false;
    size_t a=0;while(a<p.size()){size_t b=p.find('/',a);if(b==std::string::npos)b=p.size();auto part=p.substr(a,b-a);if(part.empty()||part=="."||part=="..")return false;a=b+1;}return true;
}
inline bool readZip(const std::string& path,std::map<std::string,Bytes>& files,std::string& error,std::atomic<bool>* cancel=nullptr){
    std::error_code ec;auto len=std::filesystem::file_size(path,ec);
    if(ec||len<22||len>maxTotal){error="ZIP missing or exceeds 256 MiB";return false;}
    Library lib("libarchive.so.13");
    auto create=lib.sym<void*(*)()>("archive_read_new");
    auto support=lib.sym<int(*)(void*)>("archive_read_support_format_zip");
    auto open=lib.sym<int(*)(void*,const char*,size_t)>("archive_read_open_filename");
    auto next=lib.sym<int(*)(void*,void**)>("archive_read_next_header");
    auto read=lib.sym<ssize_t(*)(void*,void*,size_t)>("archive_read_data");
    auto close=lib.sym<int(*)(void*)>("archive_read_free");
    auto name=lib.sym<const char*(*)(void*)>("archive_entry_pathname");
    auto type=lib.sym<unsigned(*)(void*)>("archive_entry_filetype");
    auto size=lib.sym<int64_t(*)(void*)>("archive_entry_size");
    auto link=lib.sym<const char*(*)(void*)>("archive_entry_hardlink");
    auto encrypted=lib.sym<int(*)(void*)>("archive_entry_is_encrypted");
    if(!create||!support||!open||!next||!read||!close||!name||!type||!size||!link||!encrypted){error="libarchive runtime required";return false;}
    void* a=create();if(!a){error="Archive allocation failed";return false;}struct Guard{void* a;int(*f)(void*);~Guard(){f(a);}} guard{a,close};
    if(support(a)!=0||open(a,path.c_str(),65536)!=0){error="Cannot open ZIP";return false;}
    std::set<std::string> seen;uint64_t total=0;void* e=nullptr;int rc;
    while((rc=next(a,&e))==0){
        if(cancel&&*cancel){error="Cancelled before any artwork writes";return false;}
        const char* raw=name(e);std::string n=raw?raw:"";unsigned kind=type(e);if(kind==S_IFDIR&&!n.empty()&&n.back()=='/')n.pop_back();
        if(!safeName(n)||!seen.insert(folded(n)).second||seen.size()>10000||link(e)||encrypted(e)>0||(kind!=S_IFREG&&kind!=S_IFDIR)){error="Unsafe, duplicate, linked or encrypted ZIP member: "+n;return false;}
        if(kind==S_IFDIR)continue;
        int64_t length=size(e);uint64_t limit=n=="Map.xml"?maxMap:maxEntry;
        if(length<0||uint64_t(length)>limit||uint64_t(length)>maxTotal-total){error="Archive expansion limit exceeded: "+n;return false;}
        Bytes bytes(size_t(length),0);size_t pos=0;while(pos<bytes.size()){if(cancel&&*cancel){error="Cancelled before any artwork writes";return false;}auto count=read(a,bytes.data()+pos,std::min<size_t>(65536,bytes.size()-pos));if(count<=0){error="Truncated or damaged ZIP member: "+n;return false;}pos+=size_t(count);}
        unsigned char extra;if(read(a,&extra,1)!=0){error="Invalid member length or CRC: "+n;return false;}
        total+=bytes.size();files.emplace(n,std::move(bytes));
    }
    if(rc!=1){error="Malformed ZIP archive";return false;}
    if(!files.count("Map.xml")){error="ZIP must contain root Map.xml";return false;}return true;
}
struct Image {std::string hash,path,digest;MediaKind kind;int order=0;};
inline bool parseMap(const Bytes& bytes,std::vector<Image>& images,std::string& error){
    if(bytes.empty()||bytes.size()>maxMap||std::find(bytes.begin(),bytes.end(),0)!=bytes.end()){error="Map.xml must be UTF-8 text";return false;}
    std::string xml(bytes.begin(),bytes.end());if(xml.find("<!DOCTYPE")!=std::string::npos||xml.find("<!ENTITY")!=std::string::npos){error="DTD/entities forbidden";return false;}
    Library lib("libxml2.so.2");
    auto reader=lib.sym<void*(*)(const char*,int,const char*,const char*,int)>("xmlReaderForMemory");
    auto step=lib.sym<int(*)(void*)>("xmlTextReaderRead");
    auto type=lib.sym<int(*)(void*)>("xmlTextReaderNodeType");
    auto depth=lib.sym<int(*)(void*)>("xmlTextReaderDepth");
    auto name=lib.sym<const unsigned char*(*)(void*)>("xmlTextReaderConstName");
    auto empty=lib.sym<int(*)(void*)>("xmlTextReaderIsEmptyElement");
    auto first=lib.sym<int(*)(void*)>("xmlTextReaderMoveToFirstAttribute");
    auto next=lib.sym<int(*)(void*)>("xmlTextReaderMoveToNextAttribute");
    auto value=lib.sym<const unsigned char*(*)(void*)>("xmlTextReaderConstValue");
    auto toElement=lib.sym<int(*)(void*)>("xmlTextReaderMoveToElement");
    auto free=lib.sym<void(*)(void*)>("xmlFreeTextReader");
    if(!reader||!step||!type||!depth||!name||!empty||!first||!next||!value||!toElement||!free){error="libxml2 runtime required";return false;}
    // NONET, NOERROR, NOWARNING; never request entity expansion or DTD loading.
    void* r=reader(xml.data(),int(xml.size()),nullptr,"UTF-8",2048|32|64);if(!r){error="Invalid Map.xml";return false;}
    struct Guard{void* r;void(*f)(void*);~Guard(){f(r);}} guard{r,free};
    std::string hash, parent;bool root=false,games=false,metadata=false,title=false;size_t gameImages=0;std::set<std::string> metadataFields;int rc=0;std::set<std::string> hashes,singles,orders;std::vector<std::string> stack;
    auto str=[](const unsigned char* p){return p?std::string(reinterpret_cast<const char*>(p)):std::string();};
    auto fail=[&](const std::string& why){error="Map.xml: "+why;return false;};
    while((rc=step(r))==1){
        int t=type(r),d=depth(r);if(d>6)return fail("nesting too deep");
        if(t==10||t==5||t==16)return fail("DTD or entity forbidden");
        if(t==15){if(!stack.empty()){if(stack.back()=="Game"&&gameImages==0)return fail("Game requires at least one image");stack.pop_back();}continue;}
        if(t==3||t==4||t==13||t==14){auto text=str(value(r));if(!stack.empty()&&(stack.back()=="Title"||stack.back()=="Name"||stack.back()=="Author"||stack.back()=="Description"))continue;if(text.find_first_not_of(" \r\n\t")!=std::string::npos)return fail("unexpected text");continue;}
        if(t!=1)continue;
        auto n=str(name(r));bool isEmpty=empty(r);std::map<std::string,std::string> attrs;
        for(int ok=first(r);ok==1;ok=next(r)){auto k=str(name(r));if(!attrs.emplace(k,str(value(r))).second)return fail("duplicate attribute");}toElement(r);
        parent=stack.empty()?"":stack.back();
        auto allowed=[&](std::initializer_list<const char*> keys){for(auto& a:attrs)if(std::none_of(keys.begin(),keys.end(),[&](const char* k){return a.first==k;}))return false;return true;};
        if(n=="CipherArtworkPack"&&d==0&&!root){root=true;if(!allowed({"version","system","hashAlgorithm"})||attrs["version"]!="1.0"||attrs["system"]!="NES"||attrs["hashAlgorithm"]!="SHA-256")return fail("unsupported version, system or hash algorithm");}
        else if(n=="Metadata"&&parent=="CipherArtworkPack"&&!metadata&&!games&&attrs.empty()){metadata=true;}
        else if((n=="Name"||n=="Author"||n=="Description")&&parent=="Metadata"&&attrs.empty()&&metadataFields.insert(n).second){}
        else if(n=="Games"&&parent=="CipherArtworkPack"&&!games&&attrs.empty()){games=true;}
        else if(n=="Game"&&parent=="Games"&&allowed({"hash"})){hash=folded(attrs["hash"]);if(!validArtworkHash(hash)||!hashes.insert(hash).second||isEmpty)return fail("invalid or duplicate ROM hash or empty Game");gameImages=0;title=false;}
        else if(n=="Title"&&parent=="Game"&&!title&&gameImages==0&&attrs.empty()){title=true;}
        else if(n=="Image"&&parent=="Game"&&allowed({"type","path","order","sha256"})){
            Image i;i.hash=hash;i.path=attrs["path"];bool hasDigest=attrs.count("sha256");i.digest=folded(attrs["sha256"]);auto kind=attrs["type"];
            if(kind=="GameBox")i.kind=Box;else if(kind=="Cartridge")i.kind=Cartridge;else if(kind=="TitleScreen")i.kind=Title;else if(kind=="Screenshot")i.kind=Screenshot;else return fail("unknown image type");
            if(!safeName(i.path)||i.path=="Map.xml"||(hasDigest&&!validArtworkHash(i.digest)))return fail("invalid image path or checksum");
            if(i.kind!=Screenshot){if(attrs.count("order")||!singles.insert(hash+kind).second)return fail("duplicate singleton or invalid order");}
            else if(attrs.count("order")){auto v=attrs["order"];if(v.empty()||v.size()>6||v.find_first_not_of("0123456789")!=std::string::npos||(i.order=std::atoi(v.c_str()))<=0||!orders.insert(hash+":"+std::to_string(i.order)).second)return fail("invalid screenshot order");}
            if(images.size()>=10000)return fail("too many images");images.push_back(std::move(i));++gameImages;
        }else return fail("unexpected element or attribute: "+n);
        if(!isEmpty)stack.push_back(n);
    }
    if(rc!=0||!root||!games||images.empty())return fail("invalid or empty manifest");
    return true;
}
// Reuse the same decoder and bounds as interactive artwork, without an SDL
// window, renderer or audio device. The sink simply verifies decoded pixels.
struct DecodeSink{
    SDL_Texture* CreateTexture(SDL_Renderer*,Uint32,int,int,int){return reinterpret_cast<SDL_Texture*>(uintptr_t(1));}
    int UpdateTexture(SDL_Texture*,const SDL_Rect*,const void*,int){return 0;}
    void DestroyTexture(SDL_Texture*){}
};
inline Result run(const std::string& path,bool dry,bool replace,std::atomic<bool>* cancel=nullptr,std::atomic<int>* progress=nullptr,std::atomic<int>* decision=nullptr,std::atomic<int>* conflicts=nullptr){
    Result result;std::map<std::string,Bytes> files;std::vector<Image> images;std::string error;
    auto fail=[&](std::string msg){result.report+="ERROR: "+msg+"\n";return result;};
    if(!readZip(path,files,error,cancel)||!parseMap(files.at("Map.xml"),images,error))return fail(error);
    char temp[]="/tmp/cipher-artwork-XXXXXX";if(!mkdtemp(temp))return fail("Unable to create private staging directory");
    struct Cleanup{std::string path;~Cleanup(){std::error_code ec;std::filesystem::remove_all(path,ec);}} cleanup{temp};
    DecodeSink decoder;std::set<std::string> validated;size_t inspected=0;
    for(auto& i:images){
        if(cancel&&*cancel)return fail("Cancelled before any artwork writes");if(progress)*progress=int(70*inspected++/images.size());
        auto it=files.find(i.path);if(it==files.end())return fail("Missing image: "+i.path);
        const auto& bytes=it->second;if(bytes.empty())return fail("Empty image: "+i.path);
        auto digest=ciphernes_image::sha256(bytes.data(),bytes.size());if(!i.digest.empty()&&i.digest!=digest)return fail("Image SHA-256 mismatch: "+i.path);
        if(validated.insert(i.path).second){std::string file=std::string(temp)+"/image";std::ofstream f(file,std::ios::binary|std::ios::trunc);f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());f.close();if(!f||!decodeArt(decoder,nullptr,file,64).texture)return fail("Invalid or unsupported PNG/JPEG/WebP image: "+i.path);}
        auto target=i.kind==Screenshot?mediaDir(i.hash)/"screenshots"/(digest+".img"):singleMedia(i.hash,i.kind);
        if(!safeMediaPath(target))return fail("Unsafe artwork destination");
    }
    std::stable_sort(images.begin(),images.end(),[](const Image& a,const Image& b){if(a.hash!=b.hash)return a.hash<b.hash;if(a.kind!=b.kind)return a.kind<b.kind;return (a.order?a.order:INT_MAX)<(b.order?b.order:INT_MAX);});
    // Keep the validated bytes in memory during confirmation. Only the exact
    // singleton conflicts observed during validation can be replaced.
    std::set<std::pair<std::string,MediaKind>> approved;
    if(decision&&conflicts&&!dry){
        for(const auto& i:images)if(i.kind!=Screenshot&&!mediaFiles(i.hash,i.kind).empty()) approved.emplace(i.hash,i.kind);
        if(!approved.empty()){
            if(progress)*progress=70;
            *conflicts=int(approved.size());
            while(!decision->load()&&!(cancel&&*cancel))std::this_thread::sleep_for(std::chrono::milliseconds(25));
            if(cancel&&*cancel)return fail("Cancelled before any artwork writes");
            replace=decision->load()==2;*conflicts=0;
        }
    }
    size_t applied=0;for(auto& i:images){
        if(cancel&&*cancel)return fail("Cancelled; earlier reported imports retained");if(progress)*progress=70+int(30*applied++/images.size());
        auto& bytes=files.at(i.path);auto digest=ciphernes_image::sha256(bytes.data(),bytes.size());bool exists=i.kind==Screenshot?regularMedia(mediaDir(i.hash)/"screenshots"/(digest+".img")):!mediaFiles(i.hash,i.kind).empty();
        const bool mayReplace=replace&&(!decision||approved.count({i.hash,i.kind}));
        if(exists&&(i.kind==Screenshot||!mayReplace)){++result.skipped;result.report+="SKIP "+i.hash+" "+mediaName(i.kind)+" "+i.path+"\n";continue;}
        if(!dry&&!putMedia(i.hash,i.kind,bytes,mayReplace))return fail("Write failed (earlier reported imports retained): "+i.path);
        ++result.imported;result.report+=(dry?"WOULD IMPORT ":"IMPORTED ")+i.hash+" "+mediaName(i.kind)+" "+i.path+"\n";
    }
    if(progress)*progress=100;result.ok=true;result.report+="Summary: "+std::to_string(result.imported)+(dry?" would import, ":" imported, ")+std::to_string(result.skipped)+" skipped\n";return result;
}
}
}
