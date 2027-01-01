#include "tas_studio.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <filesystem>
#include <limits>
namespace tas {
namespace fs=std::filesystem;
namespace {
constexpr size_t stride=1800, diskBudget=64u<<20;
void append32(Bytes& b,uint32_t n){for(int i=0;i<4;++i)b.push_back(uint8_t(n>>(i*8)));}
uint32_t read32(const uint8_t* p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
bool cacheName(const fs::path& p){
 auto s=p.filename().string();return s.size()==72&&s.substr(64)==".cncache"&&s.substr(0,64).find_first_not_of("0123456789abcdef")==std::string::npos;
}
}
bool TasSession::setDiskCache(const std::string& dir){
 diskDirectory.clear();prefixes.clear();if(dir.empty())return true;if(mode==Mode::Closed){error="Open a movie before enabling disk checkpoints.";return false;}
 std::error_code e;fs::create_directories(dir,e);if(e||!fs::is_directory(fs::symlink_status(dir,e))){error="Sparse cache directory unavailable.";return false;}
 diskDirectory=dir;return true;
}
std::string TasSession::diskKey(size_t boundary){
 if(prefixes.empty()){
  const auto& o=movie.origin;Bytes key(o.romSha.begin(),o.romSha.end());auto digest=[&](const Bytes& v){auto s=hash(v);key.insert(key.end(),s.begin(),s.end());};
  append32(key,CIPHERNES_STATE_VERSION);append32(key,CIPHERNES_API_VERSION);append32(key,1);append32(key,o.region);append32(key,o.connected);append32(key,o.ramProfile+1);append32(key,o.boundary==tas_movie::FrameBoundary::Vblank);
  digest(o.initialState);digest(o.initialBattery);prefixes[0]=hash(key);
 }
 size_t at=std::prev(prefixes.upper_bound(boundary))->first;
 for(;at<boundary;at+=stride){auto prior=prefixes.at(at);Bytes next(prior.begin(),prior.end());append32(next,uint32_t(at+stride));
  for(size_t i=at;i<at+stride;++i){auto r=movie.branch().track.at(i);next.insert(next.end(),{r.port1,r.port2,r.commands});}prefixes[at+stride]=hash(next);}
 return prefixes.at(boundary);
}
void TasSession::saveSparse(){
 if(diskDirectory.empty()||!cursor||cursor%stride)return;
 auto key=diskKey(cursor);fs::path dir=diskDirectory,dest=dir/(key+".cncache");std::error_code ec;if(fs::exists(dest,ec))return;
 auto shot=machine.capture();if(shot.state.empty()||shot.image.size()!=256*240||shot.state.size()>16u<<20)return;
 Bytes content;content.reserve(88+shot.state.size()+shot.image.size()*4);
 const std::string magic="CNCACHE1";content.insert(content.end(),magic.begin(),magic.end());content.insert(content.end(),key.begin(),key.end());append32(content,uint32_t(cursor));append32(content,uint32_t(shot.state.size()));
 content.insert(content.end(),shot.state.begin(),shot.state.end());for(auto x:shot.image)append32(content,x);
 auto sum=hash(content);content.insert(content.end(),sum.begin(),sum.end());
 struct Entry{fs::file_time_type modified;fs::path path;uintmax_t size;};std::vector<Entry> owned;uintmax_t used=0;
 for(fs::directory_iterator i(dir,fs::directory_options::skip_permission_denied,ec),end;i!=end&&!ec;i.increment(ec)){
  if(!cacheName(i->path())||!fs::is_regular_file(i->symlink_status(ec)))continue;auto n=i->file_size(ec);if(ec)break;used+=n;owned.push_back({i->last_write_time(ec),i->path(),n});if(owned.size()>4096)return;
 }
 if(ec)return;std::sort(owned.begin(),owned.end(),[](auto& a,auto& b){return a.modified<b.modified;});
 for(auto& x:owned){if(used+content.size()<=diskBudget)break;if(fs::remove(x.path,ec))used-=x.size;if(ec)return;}
 std::string ignored;if(used+content.size()<=diskBudget)atomicWrite(dest.string(),content,ignored);
}
bool TasSession::loadSparse(size_t target,size_t floor){
 if(diskDirectory.empty()||target<stride)return false;
 for(size_t n=target/stride*stride;n>floor&&n>=stride;n-=stride){
  auto key=diskKey(n);auto p=fs::path(diskDirectory)/(key+".cncache");std::error_code ec;if(!fs::is_regular_file(fs::symlink_status(p,ec)))continue;
  Bytes b;std::string ignored;if(!readFile(p.string(),b,20u<<20,ignored)||b.size()<80+64+256*240*4||std::memcmp(b.data(),"CNCACHE1",8)||std::memcmp(b.data()+8,key.data(),64)||read32(b.data()+72)!=n)continue;
  size_t len=read32(b.data()+76);if(!len||len>16u<<20||80+len+256u*240*4+64!=b.size())continue;
  std::string check(b.end()-64,b.end());b.resize(b.size()-64);if(hash(b)!=check)continue;
  SavedBoundary s;s.state.assign(b.begin()+80,b.begin()+80+len);s.image.resize(256*240);for(size_t j=0;j<s.image.size();++j)s.image[j]=read32(b.data()+80+len+j*4);
  auto before=machine.capture();if(machine.restore(s)){cursor=n;insertState(n,std::move(s));return true;}
  if(!machine.restore(before)){mode=Mode::Faulted;error="Cache restore failed. Reopen the project.";return false;}
 }
 return false;
}
}

