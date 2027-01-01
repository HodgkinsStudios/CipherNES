// Run in a temporary private runtime using the generated fixture directory.
#include "tas_studio.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace tas;
static unsigned checks=0;
static void check(bool x,const std::string& s){if(!x)throw std::runtime_error(s);++checks;std::cout<<"PASS "<<s<<"\n";}
static bool same(const SavedBoundary& a,const SavedBoundary& b){return a.state==b.state&&a.image==b.image;}
static SavedBoundary cold(const Bytes& r,const MovieDocument& d,size_t n){TasSession s;check(s.open(r,d)&&s.seek(n),"independent cold boundary "+std::to_string(n));return s.bridge().capture();}
int main(int argc,char** argv){try{
 if(argc!=2)return 2;auto fixtures=std::filesystem::absolute(argv[1]);std::string e;Bytes rom;check(loadImage((fixtures/"movie.nes").string(),rom,e),"private synthetic pad-poll image");
 check(std::filesystem::current_path()!=fixtures,"isolated runtime");
 for(const char* name:{"movie.fm2","binary.FM2","movie.bk2","stored.BK2","pal.fm2","pal.bk2","none.fm2"}){
  MovieDocument d;check(loadMovie((fixtures/name).string(),d,e),"load "+std::string(name));
  if(d.origin.region<0)d.origin.region=0;TasSession s;check(s.open(rom,d),"start "+std::string(name)+" "+s.error);
  const size_t n=s.doc().branch().track.size();std::vector<SavedBoundary> golden{s.bridge().capture()};
  for(size_t i=0;i<n;++i){check(s.step()&&s.cursor==i+1,"advance exactly once");golden.push_back(s.bridge().capture());}
  check(!s.step()&&s.cursor==n&&s.mode==Mode::Finished,"EOF preserves project and cursor");
  for(size_t i=n+1;i-->0;){check(s.seek(i)&&same(s.bridge().capture(),golden[i]),"restore real state and displayed pixels "+std::to_string(i));}
  check(s.seek(n)&&same(s.bridge().capture(),golden[n]),"replay from origin");
  check(!s.edit(0,1,{{0,0,0}}),"read-only import protected");check(s.verifyToCursor(rom)&&s.verifiedBoundary()==n,"verified source endpoint");
  check(s.takeover("Alternate"),"explicit takeover");
  check(s.edit(n/2,0,{})&&s.verifiedBoundary()==0,"editing before the sole verified endpoint cannot invent an intermediate check");
  for(size_t i:{size_t(0),n/2,n-1}){check(s.edit(i,1,{{128,0,uint8_t(i%3)}}),"replace boundary");check(s.seek(n),"reach edited end");check(same(s.bridge().capture(),cold(rom,s.doc(),n)),"branch equals cold replay");}
  check(s.branch(0)&&s.seek(n)&&same(s.bridge().capture(),golden[n]),"original branch future untouched");
  check(s.verifiedBoundary()==n,"original qualification retained across private branch edit");check(!s.edit(0,1,{{0,0}}),"original remains locked after branch switch");check(s.branch(1),"return alternate");
  check(s.marker(n,"end")&&s.undo()&&!s.doc().branch().markers.count(n)&&s.undo(true)&&s.doc().branch().markers.count(n),"undo/redo marker transaction");
  check(s.edit(n,0,{{0,0}})&&s.edit(n,1,{})&&s.seek(n),"append/delete final row");
  check(saveMovie("project.cntas",s.doc(),false,e)&&saveMovie("export.cnmovie",s.doc(),true,e),"save native and flattened");
  MovieDocument project,flat;check(loadMovie("project.cntas",project,e)&&project.branches.size()==2&&project.branch().markers.count(n),"reopen branches and markers");
  check(loadMovie("export.cnmovie",flat,e)&&flat.branches.size()==1&&flat.readOnly&&flat.branch().markers.empty(),"flat replay excludes editor history");
  check(same(cold(rom,project,n),cold(rom,flat,n)),"project and export replay equivalence");
  auto mismatched=rom;mismatched.back()^=1;auto before=s.bridge().capture();check(!s.open(mismatched,flat)&&same(before,s.bridge().capture()),"preflight failure preserves active machine");
  check(!saveMovie("missing-directory/project.cntas",s.doc(),false,e)&&s.dirty,"failed save retains unsaved take");
 }
 MovieDocument d;d.origin.region=2;d.origin.romSha=hash(rom);Rows rows;for(unsigned i=0;i<340;++i)rows.push_back({uint8_t(i),uint8_t(i*37),uint8_t(i==37?2:0)});d.branch().track.replace(0,0,rows);
 TasSession s;check(s.open(rom,d)&&s.seek(330),"Dendy long replay");auto end=s.bridge().capture();check(s.seek(125)&&s.seek(330)&&same(end,s.bridge().capture()),"sparse seek matches Dendy cold replay");
 check(s.cacheBytes()<=32u<<20&&s.historyBytes()<=64u<<20,"hot state and undo memory limits");
 check(s.seek(127),"native state origin capture");auto state=s.bridge().capture();MovieDocument from;from.origin=d.origin;from.origin.initialState=state.state;from.origin.initialImage=state.image;
 from.branch().track.replace(0,0,d.branch().track.slice(127,330));check(same(cold(rom,from,203),end),"native state-start exact continuation");
 check(!exportCi("bad.ci",from,e),"lossy state-start CI rejected");
 check(saveMovie("good.cntas",from,false,e)&&saveMovie("good.cntas",d,false,e),"atomic overwrite");
 MovieDocument backup;check(loadMovie("good.cntas.bak",backup,e)&&!backup.origin.initialState.empty(),"last good revision readable");
 Bytes corrupt;check(readFile("good.cntas",corrupt,MaxNativeBytes,e),"read canonical file");corrupt.back()^=1;check(atomicWrite("corrupt.cntas",corrupt,e),"write corrupt synthetic case");
 auto malformed=d;malformed.origin.foreignChecksum=std::string(1025,'a');check(!saveMovie("good.cntas",malformed,false,e),"oversized foreign metadata cannot replace a saved project");
 auto before=d.origin.romSha;check(!loadMovie("corrupt.cntas",d,e)&&d.origin.romSha==before,"CRC rejection nonmutating");
 auto sentinel=Bytes(8192,0xa5);std::filesystem::create_directories("Saves");check(atomicWrite("Saves/Movie.SAV",sentinel,e),"ordinary battery sentinel");
 auto battery=rom;battery[6]|=2;MovieDocument seed;seed.origin.romSha=hash(battery);seed.origin.initialBattery.assign(8192,0x63);seed.branch().track.replace(0,0,{{255,0,2},{0,0,1}});
 {TasSession t;check(t.open(battery,seed)&&t.seek(2)&&t.seek(0),"seeded battery reset, seek and shutdown");Bytes current(8192);check(ciphernes_movie_battery(t.bridge().core(),current.data(),8192,0)&&current==seed.origin.initialBattery,"battery origin isolated exact bytes");}
 Bytes now;check(readFile("Saves/Movie.SAV",now,8192,e)&&now==sentinel,"normal battery file byte-identical");
 // First prove the sentinel is the ordinary host path for this exact virtual
 // cartridge; then let the emulated CPU actually dirty its private SRAM.
 auto writes=battery;const uint8_t program[]={0xa9,0x47,0x8d,0x00,0x60,0x4c,0x05,0x80};
 std::copy(std::begin(program),std::end(program),writes.begin()+16);
 auto host=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>(ciphernes_create(),ciphernes_destroy);
 check(host&&ciphernes_load_rom_image(host.get(),writes.data(),writes.size(),"Movie.nes"),"ordinary battery cartridge loads by identical save identity");
 Bytes ordinary(8192);check(ciphernes_movie_battery(host.get(),ordinary.data(),ordinary.size(),0)&&ordinary==sentinel,"ordinary cartridge actually reads the sentinel file");host.reset();
 MovieDocument privateSave;privateSave.origin.initialBattery=Bytes(8192,0x63);privateSave.branch().track.replace(0,0,{{0,0,0},{0,0,2}});
 {TasSession writer;check(writer.open(writes,privateSave)&&writer.seek(2),"private battery writer executes and hard resets");Bytes image(8192);
 check(ciphernes_movie_battery(writer.bridge().core(),image.data(),image.size(),0)&&image[0]==0x47&&image[1]==0x63,"actual CPU writes private battery byte without replacing seed");
 check(writer.seek(0)&&ciphernes_movie_battery(writer.bridge().core(),image.data(),image.size(),0)&&image[0]==0x63,"rewind restores the private seed");}
 check(readFile("Saves/Movie.SAV",now,8192,e)&&now==sentinel,"actual normal file untouched after private write, power, seek and destruction");
 for(int id:{0,1,2,3,4}){auto cart=rom;cart[6]=uint8_t(id<<4);if(id==4||id==2){cart.insert(cart.begin()+16,rom.begin()+16,rom.begin()+16+16384);cart[4]=2;}MovieDocument m;m.branch().track.replace(0,0,{{},{}});TasSession t;check(t.open(cart,m)&&t.seek(2),"ordinary mapper "+std::to_string(id));}
 std::cout<<"TAS STUDIO SESSION "<<checks<<" checks PASS\n";return 0;
 }catch(const std::exception& ex){std::cerr<<"FAIL after "<<checks<<": "<<ex.what()<<"\n";return 1;}
}

