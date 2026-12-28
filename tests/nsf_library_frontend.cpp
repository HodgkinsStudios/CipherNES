#include "../CipherNES_Ubuntu/ui/GameLibrary.h"
#include <iostream>
using namespace desktop;
int main(int argc,char** argv){
    if(argc!=3)return 2;int n=0;
    auto check=[&](bool ok,const char* label){std::cout<<(ok?"PASS ":"FAIL ")<<label<<"\n";if(!ok)std::exit(1);++n;};
    auto raw=inspectGame(argv[1],true),game=inspectGame(argv[2],false,true),music=inspectGame(argv[2],true);
    check(raw.format=="NSF"&&raw.tracks>1&&!raw.title.empty(),"NSF metadata parsed");
    check(music.hash==raw.hash&&music.tracks==raw.tracks,"Mixed ZIP NSF exact payload identity");
    check(game.format=="iNES"&&game.hash!=music.hash,"Mixed ZIP game exact payload selection");
    GameLibrary games,nsfs(true);
    check(games.addRoot(fs::path(argv[1]).parent_path())&&nsfs.addRoot(fs::path(argv[1]).parent_path()),"Independent roots accept same mixed directory");
    check(games.start()&&nsfs.start(),"Both independent background scanners start");
    for(int i=0;i<500&&(games.scanning()||nsfs.scanning());++i)std::this_thread::sleep_for(std::chrono::milliseconds(10));
    check(games.poll()&&nsfs.poll(),"Both scan results published");
    check(std::none_of(games.entries.begin(),games.entries.end(),[](auto&e){return e.format=="NSF";})&&std::all_of(nsfs.entries.begin(),nsfs.entries.end(),[](auto&e){return e.format=="NSF"&&e.tracks>0;}),"Strict library type separation");
    nsfs.favourites.insert(raw.hash);nsfs.launched(raw);nsfs.launched(music);check(nsfs.recent.size()==1&&games.recent.empty(),"Music aliases deduplicated; separate recent lists");
    GameLibrary reloaded(true),gameReloaded;reloaded.load();gameReloaded.load();
    check(reloaded.recent.size()==1&&reloaded.recent.front().tracks==raw.tracks&&reloaded.recent.front().artist==raw.artist,"NSF cached metadata and history persisted");
    check(reloaded.favourites.count(raw.hash)&&!gameReloaded.favourites.count(raw.hash),"NSF favourites independent");
    check(reloaded.removeRoot(0)&&!gameReloaded.roots.empty()&&fs::exists(argv[1]),"Remove NSF root leaves game roots and original files intact");
    std::cout<<"NSF LIBRARY "<<n<<"/"<<n<<" PASS\n";
}
