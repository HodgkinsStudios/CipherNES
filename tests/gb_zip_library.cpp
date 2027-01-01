#include "../CipherNES_Ubuntu/ui/GameLibrary.h"
#include <iostream>
#include <chrono>
int main(int argc,char** argv){
 if(argc!=2)return 2;
 using namespace desktop;fs::path root=argv[1];unsigned n=0;
 auto check=[&](bool yes,const char* what){std::cout<<(yes?"PASS ":"FAIL ")<<what<<'\n';if(!yes)std::exit(1);++n;};
 auto a=inspectGameBoy(root/"raw.gb");std::string error;std::vector<ZipGbMember> members;
 check(!a.hash.empty()&&a.format=="GB: DMG candidate","Raw header qualified");
 check(listGbRomMembers((root/"multi.zip").string(),members,error)&&members.size()==2,"Stored+DEFLATE valid, duplicate SHA deduped, invalid/unsupported excluded");
 auto second=std::find_if(members.begin(),members.end(),[&](auto& m){return m.hash!=a.hash;});check(second!=members.end(),"Distinct decoded identities");
 auto other=second->hash;ZipRomLoadResult r;
 check(loadGbRomMember((root/"multi.zip").string(),other,r,error)&&ciphernes_image::sha256(r.romData.data(),r.romData.size())==other,"Exact selected payload");
 check(!loadGbRomMember((root/"multi.zip").string(),std::string(64,'0'),r,error)&&r.romData.empty(),"Changed member identity rejected");
 for(auto* name:{"onlybad.zip","corrupt.zip","mismatch.zip","too-many.zip"})check(!listGbRomMembers((root/name).string(),members,error)&&members.empty(),name);
 check(listGbRomMembers((root/"single.zip").string(),members,error)&&members.size()==1&&members[0].hash==a.hash,"Single member identity");
 GameLibrary gb(LibraryMediaKind::GameBoy),nes;
 check(gb.addRoot(root)&&gb.start(),"GB scan start");
 while(gb.scanning())std::this_thread::sleep_for(std::chrono::milliseconds(10));
 check(gb.poll()&&gb.entries.size()==4&&nes.entries.empty(),"GB scan publishes each member separately");
 auto found=std::find_if(gb.entries.begin(),gb.entries.end(),[&](auto& e){return e.hash==other;});
 check(found!=gb.entries.end()&&!found->member.empty()&&found->path==(root/"multi.zip").string(),"Member source identity");
 auto chosen=*found;gb.favourites.insert(chosen.hash);gb.launched(chosen);gb.launched(a);
 GameLibrary fresh(LibraryMediaKind::GameBoy);fresh.load();
 check(fresh.entries.size()==4&&fresh.recent.size()==2&&fresh.favourites.count(other)&&fresh.recent[1].member==chosen.member,"Member list/history persistence");
 check(!fs::exists("GameLibrary.v1")&&mediaKey(chosen)=="gb:"+other&&mediaKey(a)!=""+a.hash,"NES library unaffected, GB artwork namespace");
 check(fresh.start(),"GB rescan");while(fresh.scanning())std::this_thread::sleep_for(std::chrono::milliseconds(10));check(fresh.poll()&&fresh.entries.size()==4,"Archive rescan retains all members");
 std::cout<<"GB ZIP/index "<<n<<"/"<<n<<" PASS\n";return 0;
}
