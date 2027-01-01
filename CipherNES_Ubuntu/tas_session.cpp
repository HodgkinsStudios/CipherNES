#include "tas_studio.h"
#include "image_identity.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace tas {
namespace {
bool fail(std::string& e,const char* why){e=why;return false;}
size_t bytes(const SavedBoundary& s){return s.state.size()+s.image.size()*sizeof(uint32_t);}
}
std::string hash(const Bytes& b){return ciphernes_image::sha256(b.data(),b.size());}
Rows Track::slice(size_t first,size_t last)const{
    if(first>last||last>count)throw std::out_of_range("timeline slice");
    Rows out;out.reserve(last-first);
    for(size_t i=first;i<last;++i)out.push_back(at(i));
    return out;
}
void Track::replace(size_t p,size_t remove,const Rows& v){
    if(p>count||remove>count-p||v.size()>MaxRows-(count-remove))throw std::out_of_range("timeline edit");
    if(remove==v.size()){
        for(size_t i=0;i<v.size();++i){auto& c=chunks[(p+i)/ChunkRows];if(!c.unique())c=std::make_shared<Chunk>(*c);(*c)[(p+i)%ChunkRows]=v[i];}
        return;
    }
    // Retain shared complete prefixes; rebuild only the affected suffix.
    Rows tail=slice(p+remove,count);const size_t prefix=p%ChunkRows;
    chunks.resize((p+ChunkRows-1)/ChunkRows);
    if(prefix){auto& c=chunks.back();if(!c.unique())c=std::make_shared<Chunk>(*c);c->resize(prefix);}
    count=p;
    auto append=[&](const Rows& rows){for(const auto row:rows){
        if(count%ChunkRows==0){chunks.push_back(std::make_shared<Chunk>());chunks.back()->reserve(ChunkRows);}
        chunks.back()->push_back(row);++count;
    }};
    append(v);append(tail);
}
void Track::storage(std::map<const void*,size_t>& out)const{
    for(auto& c:chunks)out.emplace(c.get(),sizeof(*c)+c->capacity()*sizeof(TasInputFrame));
}
size_t TimelineStore::bytes()const{
    size_t sum=0;std::map<const void*,size_t> chunks;
    for(const auto* log:{&back,&forward})for(const auto& entry:*log)for(const auto& b:entry.branches){
        sum+=sizeof(b)+b.name.capacity()+((b.track.size()+1023)/1024)*sizeof(void*)*2;
        b.track.storage(chunks);for(const auto& m:b.markers)sum+=64+m.second.capacity();
    }
    for(auto c:chunks)sum+=c.second;return sum;
}
void TimelineStore::trim(){
    while(back.size()+forward.size()>64){if(!back.empty())back.pop_front();else forward.pop_front();}
    // Small active takes cannot exceed the byte budget; avoid walking the
    // entire edit log on every live input in that common path.
    uint64_t upper=0;for(auto* l:{&back,&forward})for(auto& x:*l)for(auto& b:x.branches)
        upper+=(b.track.size()+1024u)*4u+(b.markers.size()+1u)*384u+sizeof(Branch);
    if(upper>(64u<<20))while((!back.empty()||!forward.empty())&&bytes()>64u<<20){if(!back.empty())back.pop_front();else forward.pop_front();}
}
void TimelineStore::remember(const MovieDocument& d,size_t k){
    back.push_back({d.branches,d.selected,k});forward.clear();trim();
}
bool TimelineStore::travel(const MovieDocument& d,bool redo,Change& out){
    auto& from=redo?forward:back;auto& to=redo?back:forward;if(from.empty())return false;
    out=std::move(from.back());from.pop_back();to.push_back({d.branches,d.selected,out.k});trim();return true;
}
uint64_t runRow(CIPHERNES_Handle* h,const TasInputFrame& r,tas_movie::FrameBoundary b){
    if(!h||(r.commands&~3u))return 0;
    if(r.commands&2)ciphernes_reset_hard(h);else if(r.commands&1)ciphernes_reset_soft(h);
    return b==tas_movie::FrameBoundary::Vblank ? ciphernes_run_vblank_frame_with_input(h,r.port1,r.port2)
                                               : ciphernes_run_frame_with_input(h,r.port1,r.port2);
}
bool TasCoreBridge::start(const Bytes& rom,const Origin& o,std::string& e){
    if(rom.size()>64u<<20||rom.size()<16||o.region<0||o.region>2||o.connected<0||o.connected>3||
       (!o.romSha.empty()&&hash(rom)!=o.romSha))return fail(e,"Cartridge image hash, region or pad layout does not match the movie.");
    if(!o.initialState.empty()&&!o.initialBattery.empty())return fail(e,"Conflicting native origins.");
    decltype(h) next(ciphernes_create(),ciphernes_destroy);
    if(!next||!ciphernes_set_timing_region(next.get(),o.region)||!ciphernes_set_power_on_ram_profile(next.get(),o.ramProfile)||
       !ciphernes_movie_load_private_seeded(next.get(),rom.data(),uint32_t(rom.size()),o.initialBattery.data(),uint32_t(o.initialBattery.size())))
        return fail(e,"Not an eligible strict Legacy-clock ordinary home cartridge.");
    for(int p=0;p<2;++p)if(!ciphernes_set_standard_pad_connected(next.get(),p,(o.connected>>p)&1))
        return fail(e,"This controller topology is unsupported.");
    if(!o.initialState.empty()){
        if(!ciphernes_load_state(next.get(),o.initialState.data(),uint32_t(o.initialState.size())))return fail(e,"Incompatible native origin state.");
        if(ciphernes_get_timing_region(next.get())!=o.region)return fail(e,"State-start region mismatch.");
        for(int p=0;p<2;++p)if(ciphernes_get_standard_pad_connected(next.get(),p)!=((o.connected>>p)&1))return fail(e,"State-start wiring mismatch.");
    }
    h=std::move(next);restoredImage=o.initialImage;return true;
}
const uint32_t* TasCoreBridge::pixels()const{
    return restoredImage.empty()?ciphernes_get_framebuffer(h.get()):restoredImage.data();
}
bool TasCoreBridge::step(const TasInputFrame& r,tas_movie::FrameBoundary b,Observation& o){
    uint64_t before=ciphernes_movie_poll_count(h.get());o.ticks=runRow(h.get(),r,b);
    if(!o.ticks)return false;
    o.polls=ciphernes_movie_poll_count(h.get())-before;restoredImage.clear();
    std::array<int16_t,2048> sink{};
    pcm.clear();int n;while((n=ciphernes_take_audio_samples_i16(h.get(),sink.data(),int(sink.size())))>0)pcm.insert(pcm.end(),sink.begin(),sink.begin()+n);
    return true;
}
SavedBoundary TasCoreBridge::capture()const{
    SavedBoundary s;if(!h)return s;
    s.state.resize(ciphernes_get_state_size(h.get()));
    size_t n=ciphernes_save_state_transient(h.get(),s.state.data(),uint32_t(s.state.size()));
    s.state.resize(n);if(n){auto p=pixels();if(p)s.image.assign(p,p+256*240);}
    return s;
}
bool TasCoreBridge::restore(const SavedBoundary& s){
    if(s.state.empty()||!ciphernes_load_state(h.get(),s.state.data(),uint32_t(s.state.size())))return false;
    restoredImage=s.image;return true;
}
void TasSession::trimHot(){
    auto usage=[&](){size_t total=0;std::map<const void*,size_t> seen;
        auto add=[&](const HotMap& t){for(auto& x:t)if(seen.emplace(x.second.get(),1).second)total+=bytes(*x.second);};
        add(states);for(auto& x:shelves)add(x.second);return total;};
    stateBytes=usage();
    while(stateBytes>32u<<20){
        if(!shelves.empty()){auto x=shelves.begin();if(x->second.size()>1)x->second.erase(std::next(x->second.begin()));else shelves.erase(x);}
        else if(states.size()>1)states.erase(std::next(states.begin()));else break;
        stateBytes=usage();
    }
}
void TasSession::insertState(size_t at,SavedBoundary&& s){
    if(s.state.empty()||bytes(s)>(32u<<20)||states.count(at))return;
    states.emplace(at,std::make_shared<SavedBoundary>(std::move(s)));trimHot();
}
bool TasSession::open(const Bytes& rom,MovieDocument d){
    TasCoreBridge next;
    if(d.branches.empty()||d.selected>=d.branches.size()||!next.start(rom,d.origin,error))return false;
    auto origin=next.capture();if(origin.state.empty()||bytes(origin)>32u<<20)return fail(error,"Origin cannot fit the session state budget.");
    if(d.origin.romSha.empty())d.origin.romSha=hash(rom);
    movie=std::move(d);machine=std::move(next);neighbors.clear();states.clear();shelves.clear();verified.clear();verificationMessage.clear();prefixes.clear();diskDirectory.clear();stateBytes=0;insertState(0,std::move(origin));
    history.clear();cursor=selection=0;observation={};dirty=false;mode=Mode::Paused;error.clear();return true;
}
bool TasSession::step(){
    if(mode==Mode::Closed||mode==Mode::Faulted)return false;
    if(cursor>=movie.branch().track.size()){mode=Mode::Finished;return false;}
    if(!machine.step(movie.branch().track.at(cursor),movie.origin.boundary,observation)){
        mode=Mode::Faulted;return fail(error,"The core did not finish this movie interval.");}
    ++cursor;
    if(cursor%120==0){insertState(cursor,machine.capture());saveSparse();}
    if(cursor==movie.branch().track.size())mode=Mode::Finished;
    return true;
}
// Keep a small window of immediate predecessors for editing. Linear playback does
// not capture a full snapshot per frame. Neighborhood and periodic states share
// the same 32 MiB budget. A branch, history jump or edit drops this disposable window.
void TasSession::clearNeighbors(){
    for(auto k:neighbors)states.erase(k);
    neighbors.clear();trimHot();
}
void TasSession::rememberNeighbor(){
    if(!cursor||cursor%120==0||states.count(cursor))return;
    if(neighbors.size()>=8){states.erase(neighbors.front());neighbors.pop_front();}
    insertState(cursor,machine.capture());if(states.count(cursor))neighbors.push_back(cursor);
}
bool TasSession::singleStep(){
    if(mode==Mode::Closed||mode==Mode::Faulted||cursor>=movie.branch().track.size())return false;
    rememberNeighbor();return step();
}
bool TasSession::editActiveCopy(){
    if(mode==Mode::Closed||mode==Mode::Faulted)return false;
    Branch active=movie.branch();active.name="Main";active.locked=false;active.markers.clear();
    movie.branches={std::move(active)};movie.selected=0;movie.readOnly=false;
    history.clear();shelves.clear();verified.clear();verificationMessage.clear();trimHot();
    dirty=true;return true;
}
bool TasSession::seek(size_t n){
    if(mode==Mode::Closed||n>movie.branch().track.size())return fail(error,"Seek past end of movie.");
    const bool backwards=n<cursor;
    auto i=std::prev(states.upper_bound(n));size_t best=i->first;
    if(cursor<=n&&mode!=Mode::Faulted)best=std::max(best,cursor);
    if(!loadSparse(n,best)&&(cursor!=best||mode==Mode::Faulted)){
        if(!machine.restore(*i->second))return fail(error,"Cached state did not restore.");cursor=i->first;
    }
    mode=Mode::Seeking;while(cursor<n){if(backwards && n-cursor<=8)rememberNeighbor();if(!step())return false;}
    mode=cursor==movie.branch().track.size()?Mode::Finished:Mode::Paused;return true;
}
void TasSession::remember(size_t k){
    history.remember(movie,k);dirty=true;
}
void TasSession::invalidate(size_t k){
    if(!neighbors.empty())clearNeighbors();
    prefixes.erase(prefixes.upper_bound(k),prefixes.end());
    states.erase(states.upper_bound(k),states.end());trimHot();
    auto& endpoints=verified[movie.selected];endpoints.erase(endpoints.upper_bound(k),endpoints.end());verificationMessage.clear();
    if(cursor>k)seek(k);
}
bool TasSession::edit(size_t k,size_t rm,const Rows& rows){
    const size_t old=movie.branch().track.size();
    if(movie.readOnly||movie.branch().locked||k>old||rm>old-k||rows.size()>MaxRows-(old-rm))return fail(error,"Read-only or invalid edit.");
    for(auto r:rows)if(r.commands>3||(!(movie.origin.connected&1)&&r.port1)||(!(movie.origin.connected&2)&&r.port2))return fail(error,"Invalid event or disconnected port.");
    if(k<old){++movie.rerecords;}
    remember(k);invalidate(k);auto& b=movie.branch();b.track.replace(k,rm,rows);
    if(rm!=rows.size()){std::map<size_t,std::string> moved;for(const auto& m:b.markers){
        if(m.first<=k)moved[m.first]=m.second;else if(m.first>=k+rm)moved[m.first-rm+rows.size()]=m.second;}b.markers=std::move(moved);}
    selection=std::min(selection,b.track.size());mode=Mode::Paused;return true;
}
bool TasSession::takeover(std::string name){
    if(name.empty()||name.size()>256||movie.branches.size()>=MaxBranches)return fail(error,"Invalid branch name or branch budget exceeded.");
    const bool locked=movie.readOnly;remember(cursor);const size_t old=movie.selected;const auto oldVerified=verified[old];clearNeighbors();shelves[old]=states;if(locked)movie.branch().locked=true;auto copy=movie.branch();copy.locked=false;movie.branches.push_back(std::move(copy));movie.selected=movie.branches.size()-1;movie.branch().name=std::move(name);movie.readOnly=false;
    verified[movie.selected]=oldVerified;if(locked)history.clear();return true;
}
bool TasSession::branch(size_t i){
    if(i>=movie.branches.size())return false;
    size_t n=std::min(cursor,movie.branches[i].track.size());
    if(i==movie.selected)return true;
    clearNeighbors();shelves[movie.selected]=states;auto other=shelves.find(i);
    if(other!=shelves.end()){states=std::move(other->second);shelves.erase(other);}
    else states.erase(std::next(states.begin()),states.end());
    prefixes.clear();verificationMessage.clear();movie.selected=i;trimHot();
    if(!machine.restore(*states.begin()->second))return fail(error,"Failed to restore branch origin.");
    cursor=0;selection=std::min(selection,movie.branch().track.size());return seek(n);
}
bool TasSession::marker(size_t pos,std::string name){
    if(movie.readOnly||movie.branch().locked||pos>movie.branch().track.size()||name.size()>256)return false;
    remember(pos);if(name.empty())movie.branch().markers.erase(pos);else movie.branch().markers[pos]=std::move(name);return true;
}
bool TasSession::undo(bool redo){
    TimelineStore::Change s;
    if(movie.readOnly||!history.travel(movie,redo,s))return false;
    shelves.clear();verified.clear();invalidate(0);movie.branches=std::move(s.branches);movie.selected=s.selected;dirty=true;
    selection=std::min(selection,movie.branch().track.size());return seek(std::min(s.k,movie.branch().track.size()));
}
bool TasSession::record(const TasInputFrame& row){const size_t n=cursor;if(!edit(n,n<movie.branch().track.size(),Rows{row}))return false;return step();}
bool TasSession::verifyToCursor(const Bytes& rom){
    const auto target=cursor;const auto observed=machine.capture();
    TasSession witness;if(!witness.open(rom,movie)||!witness.seek(target)){verificationMessage="Verification could not replay the branch.";return false;}
    auto reference=witness.bridge().capture();
    if(observed.state!=reference.state||observed.image!=reference.image){
        verificationMessage="Mismatch at boundary "+std::to_string(target)+(observed.state!=reference.state?" (state)":" (video)");
        return false;
    }
    verified[movie.selected].insert(target);
    verificationMessage="Matched cold replay at boundary "+std::to_string(target);
    return true;
}
bool TasSession::setMetadata(std::string a,std::string n){if(movie.readOnly||a.size()>4096||n.size()>65536)return false;movie.author=std::move(a);movie.notes=std::move(n);dirty=true;return true;}
}

