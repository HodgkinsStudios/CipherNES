#pragma once
// Exact decoded-image SHA-256 ownership. Source files are never moved or edited.
namespace desktop {
enum MediaKind { Box, Cartridge, Title, Screenshot };
inline const char* mediaName(MediaKind k){static const char* names[]={"Game box","Cartridge","Title screen","Screenshot"};return names[k];}
inline bool validMediaKey(const std::string& key){return validArtworkHash(key)||(key.rfind("gb:",0)==0&&validArtworkHash(key.substr(3)));}
inline std::filesystem::path mediaDir(const std::string& hash){
    if(validArtworkHash(hash))return std::filesystem::path("Artwork")/hash;
    if(validMediaKey(hash))return std::filesystem::path("GBArtwork")/hash.substr(3);
    return {};
}
inline std::filesystem::path singleMedia(const std::string& hash,MediaKind k){
    auto d=mediaDir(hash);if(d.empty()||k==Screenshot)return {};
    static const char* names[]={"box.img","cartridge.img","title.img"};
    return d/names[k];
}
inline bool safeMediaPath(std::filesystem::path p){
    std::error_code ec;while(!p.empty()){if(std::filesystem::is_symlink(p,ec))return false;ec.clear();auto parent=p.parent_path();if(parent==p)break;p=parent;}return true;
}
inline bool regularMedia(const std::filesystem::path& p){
    std::error_code ec;return !p.empty()&&safeMediaPath(p)&&std::filesystem::is_regular_file(p,ec);
}
inline std::vector<std::string> mediaFiles(const std::string& hash,MediaKind k){
    if(!validMediaKey(hash))return {};
    if(k!=Screenshot){auto p=singleMedia(hash,k);if(regularMedia(p))return {p.string()};
        if(k==Box&&regularMedia(artworkPath(hash)))return {artworkPath(hash)};return {};}
    auto d=mediaDir(hash)/"screenshots";std::error_code ec;std::vector<std::string> list;
    for(std::filesystem::directory_iterator it(d,ec),end;!ec&&it!=end;it.increment(ec)){
        auto p=it->path();if(p.extension()==".img"&&validArtworkHash(p.stem().string())&&regularMedia(p))list.push_back(p.string());}
    std::sort(list.begin(),list.end());std::vector<std::string> ordered;
    std::ifstream order(d/"order.txt");std::string line;
    while(std::getline(order,line)){if(!validArtworkHash(line))continue;auto p=(d/(line+".img")).string();auto it=std::find(list.begin(),list.end(),p);if(it!=list.end()){ordered.push_back(*it);list.erase(it);}}
    ordered.insert(ordered.end(),list.begin(),list.end());return ordered;
}
inline bool atomicMediaWrite(const std::filesystem::path& p,const std::vector<unsigned char>& bytes){
    std::error_code ec;if(!safeMediaPath(p))return false;
    std::filesystem::create_directories(p.parent_path(),ec);if(ec)return false;
    std::string pattern=(p.parent_path()/".media-XXXXXX").string();std::vector<char> name(pattern.begin(),pattern.end());name.push_back(0);
    int fd=mkstemp(name.data());if(fd<0)return false;size_t at=0;bool ok=true;
    while(at<bytes.size()){auto n=::write(fd,bytes.data()+at,bytes.size()-at);if(n<0&&errno==EINTR)continue;if(n<=0){ok=false;break;}at+=size_t(n);}
    if(::close(fd))ok=false;if(ok)ok=std::rename(name.data(),p.c_str())==0;if(!ok)std::remove(name.data());return ok;
}
inline bool saveMediaOrder(const std::string& hash,const std::vector<std::string>& files){
    if(!validMediaKey(hash))return false;std::string order;
    for(auto& f:files){auto stem=std::filesystem::path(f).stem().string();if(validArtworkHash(stem))order+=stem+"\n";}
    return atomicMediaWrite(mediaDir(hash)/"screenshots"/"order.txt",std::vector<unsigned char>(order.begin(),order.end()));
}
inline bool putMedia(const std::string& hash,MediaKind k,const std::vector<unsigned char>& bytes,bool overwrite){
    if(!validMediaKey(hash)||bytes.empty()||bytes.size()>32ull*1024*1024)return false;
    auto previous=mediaFiles(hash,k);
    if(k!=Screenshot){if(!previous.empty()&&!overwrite)return false;auto ok=atomicMediaWrite(singleMedia(hash,k),bytes);if(ok&&k==Box&&regularMedia(artworkPath(hash)))std::remove(artworkPath(hash).c_str());return ok;}
    const auto digest=ciphernes_image::sha256(bytes.data(),bytes.size());auto p=mediaDir(hash)/"screenshots"/(digest+".img");
    if(regularMedia(p))return true; // identical image bytes, no duplicate
    if(!atomicMediaWrite(p,bytes))return false;previous.push_back(p.string());saveMediaOrder(hash,previous);return true;
}
inline bool removeMedia(const std::string& hash,MediaKind k,int index){
    auto list=mediaFiles(hash,k);if(index<0||index>=int(list.size()))return false;
    std::error_code ec;if(!std::filesystem::remove(list[index],ec))return false;
    if(k==Box&&regularMedia(artworkPath(hash)))std::filesystem::remove(artworkPath(hash),ec);
    if(k==Screenshot){list.erase(list.begin()+index);saveMediaOrder(hash,list);}return true;
}
}
