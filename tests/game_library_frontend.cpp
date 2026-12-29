#include "../CipherNES_Ubuntu/ui/GameLibrary.h"
#include <iostream>
#include <chrono>
int main(int argc,char** argv){
    if(argc!=3)return 2;
    using namespace desktop;GameLibrary library;int count=0;
    auto check=[&](bool value,const char* label){std::cout<<(value?"PASS ":"FAIL ")<<label<<'\n';if(!value)std::exit(1);++count;};
    auto raw=inspectGame(argv[1]),zip=inspectGame(argv[2]);
    check(!raw.hash.empty()&&raw.hash==zip.hash,"raw and ZIP payload SHA-256 match");
    check(raw.mapper==0&&raw.format=="iNES","header metadata");
    check(library.addRoot(fs::path(argv[1]).parent_path()),"add root");
    check(library.start(),"start worker");
    for(int i=0;i<500&&library.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(library.poll()&&library.entries.size()>=2,"scan and publish index");
    library.favourites.insert(raw.hash);library.collections[raw.hash]="Test collection";library.playSeconds[raw.hash]=123;library.profiles[raw.hash]={65,true,true};library.launched(raw);
    GameLibrary restored;restored.load();
    check(restored.roots==library.roots&&restored.recent.size()==1,"cache and recent persisted");
    check(restored.favourites.count(raw.hash)==1,"identity favourites persisted");
    check(restored.collections[raw.hash]=="Test collection"&&restored.playSeconds[raw.hash]==123,"collection and play duration persisted");
    check(restored.profiles[raw.hash].volume==65&&restored.profiles[raw.hash].aspect&&restored.profiles[raw.hash].linear,"presentation profile persisted");
    check(std::string(compatibilityStatus("9412179f9902ffcbcab3d4b6366352f20330441e0caa1c405210c0c702b01b77"))=="Startup passed","historical report exact hash lookup");
    check(std::string(compatibilityStatus(std::string(64,'0')))=="Not tested / unknown","unlisted hash remains unknown");
    check(std::string(compatibilityStatus("bd3b2a78b0181ff753ce9035f9e0964b2d98971e6f0500d15a48bb9170e60b95"))=="Load failure","v0.4.1 LOAD_FAIL exact identity");
    check(std::string(compatibilityStatus("3334ab0d426032da704b69408e337806258d638e7663935a808a5fb95810066f"))=="Not tested / unknown","v0.4.1 UNVERIFIED exact identity");
    check(std::string(compatibilityStatus("ffd2c28639c9c9ec9e5be75fa8a016a1a037e86f1743f5d657e69ee30638e2ec"))=="Hardware incompatible","v0.4.1 HARDWARE_INCOMPATIBLE exact identity");
    restored.launched(zip);check(restored.recent.size()==1&&restored.recent[0].path==zip.path,"Raw/ZIP replay is one recent entry");
    auto missing=raw;missing.path="missing-copy.nes";
    restored.recent={missing,zip,raw};check(restored.save(),"Write legacy duplicate history fixture");
    GameLibrary migrated;migrated.load();
    check(migrated.recent.size()==1&&migrated.recent.front().path==zip.path,"Migration chooses newest valid path for same SHA");
    check(migrated.favourites.count(raw.hash)&&migrated.collections[raw.hash]=="Test collection"&&migrated.playSeconds[raw.hash]==123&&migrated.profiles.count(raw.hash),"Migration preserves all other metadata");
    GameLibrary persisted;persisted.load();check(persisted.recent.size()==1,"Migration persisted atomically");
    GameEntry unknown=raw;unknown.hash.clear();unknown.path=fs::absolute(argv[1]).string();restored.launched(unknown);restored.launched(raw);
    check(restored.recent.size()==1,"Known hash and normalized path supersede unknown record");
    restored.recent.clear();restored.launched(raw);restored.launched(unknown);
    check(restored.recent.size()==1,"Canonical path fallback for missing identity");
    auto altered=raw;altered.hash=std::string(64,'1');restored.launched(altered);restored.launched(raw);
    check(restored.recent.size()==2,"Different reliable hashes remain separate even at same path");
    fs::create_directories(fs::path(argv[1]).parent_path()/"nested");
    fs::copy_file(argv[1],fs::path(argv[1]).parent_path()/"nested"/"copy.nes",fs::copy_options::overwrite_existing);
    check(!restored.addRoot(fs::path(argv[1]).parent_path())&&!restored.addRoot(fs::path(argv[1]).parent_path()/"nested"),"Reject duplicate and overlapping roots");
    check(restored.start(false),"Non-recursive scan");
    for(int i=0;i<500&&restored.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(restored.poll()&&restored.entries.size()==library.entries.size(),"Non-recursive scan excludes nested file");
    check(restored.start(true),"Recursive scan");
    for(int i=0;i<500&&restored.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(restored.poll()&&restored.entries.size()==library.entries.size()+1,"Recursive scan includes nested file");
    check(restored.start(true),"Start cancellable rescan");restored.cancelScan();
    for(int i=0;i<500&&restored.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(!restored.poll()&&restored.entries.size()==library.entries.size()+1,"Cancelled scan retains previous index");
    fs::remove(fs::path(argv[1]).parent_path()/"nested"/"copy.nes");fs::remove(fs::path(argv[1]).parent_path()/"nested");
    check(restored.start(),"cached rescan");
    for(int i=0;i<500&&restored.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(restored.poll()&&restored.entries.size()==library.entries.size(),"cached rescan result");
    check(restored.removeRoot(0)&&restored.start(),"remove root and rescan");
    for(int i=0;i<500&&restored.scanning();++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(restored.poll()&&restored.entries.empty()&&fs::exists(argv[1]),"root removal never deletes source files");
    std::cout<<"LIBRARY "<<count<<"/"<<count<<" PASS\n";
}
