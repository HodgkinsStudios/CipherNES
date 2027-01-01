#include "../CipherNES_Ubuntu/ui/GameLibrary.h"
#include <iostream>
#include <chrono>
int main(int argc,char** argv){
    if(argc!=2)return 2;
    using namespace desktop;
    fs::path fixtures=argv[1];auto raw=inspectGameBoy(fixtures/"raw.gb");
    auto list=inspectGameBoyArchive(fixtures/"multi.zip");
    unsigned total=0;auto ck=[&](bool ok,const char* text){std::cout<<(ok?"PASS ":"FAIL ")<<text<<'\n';if(!ok)std::exit(1);++total;};
    ck(!raw.hash.empty()&&list.size()==2,"Valid original synthetic GB entries");
    auto zipped=*std::find_if(list.begin(),list.end(),[&](const auto& e){return e.hash!=raw.hash;});
    // Write CP004-style R/E records without any I records and prove migration.
    {
        GameLibrary old(LibraryMediaKind::GameBoy);
        old.entries={zipped};old.recent={raw};old.favourites.insert(raw.hash);old.collections[raw.hash]="Private GB";old.playSeconds[raw.hash]=41;
        ck(old.save(),"CP004-style persisted index without imported records");
    }
    GameLibrary gb(LibraryMediaKind::GameBoy);gb.load();
    ck(gb.recent.size()==1&&gb.imported.size()==1&&gb.entries.size()==2&&gb.favourites.count(raw.hash)&&gb.collections[raw.hash]=="Private GB"&&gb.playSeconds[raw.hash]==41,"Existing history migrated to imports with metadata intact");
    ck(gb.rememberImported(zipped)&&gb.imported.size()==2,"Explicit archive member pinned by exact content");
    ck(gb.start(),"No-folder scan allowed");
    while(gb.scanning())std::this_thread::sleep_for(std::chrono::milliseconds(5));
    ck(gb.poll()&&gb.entries.size()==2&&gb.imported.size()==2,"Empty scan preserves imported raw and archive identities");
    GameLibrary restored(LibraryMediaKind::GameBoy);restored.load();
    ck(restored.entries.size()==2&&restored.imported.size()==2&&restored.recent.size()==1,"Reloads imports independently of recent history");
    ck(std::any_of(restored.entries.begin(),restored.entries.end(),[&](const auto& e){return e.hash==zipped.hash&&e.member==zipped.member;}),"Archive member identity preserved");
    restored.recent.clear();ck(restored.save(),"Clear history without deleting imported entries");
    GameLibrary after(LibraryMediaKind::GameBoy);after.load();
    ck(after.recent.empty()&&after.entries.size()==2&&after.imported.size()==2,"Imported games survive history clear");
    GameLibrary nes;nes.load();ck(nes.entries.empty()&&nes.imported.empty()&&!fs::exists("GameLibrary.v1"),"NES index unaffected");
    ck(after.addRoot(fixtures)&&after.start(),"Scan GB directory");
    while(after.scanning())std::this_thread::sleep_for(std::chrono::milliseconds(5));
    ck(after.poll()&&after.entries.size()==4&&after.imported.size()==2,"Combined scanned and opened library contains exact members");
    ck(after.removeRoot(0)&&after.entries.size()==2,"Remove root preserves explicit imports");
    ck(fs::exists(fixtures/"raw.gb")&&fs::exists(fixtures/"multi.zip"),"Original files unchanged");
    std::cout<<"GB WORKSPACE IMPORTS "<<total<<"/"<<total<<" PASS\n";
}
