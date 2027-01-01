#pragma once
#include "tas_movie.h"
#include "ciphernes_core.h"
#include <array>
#include <deque>
#include <map>
#include <set>
#include <memory>
#include <vector>
#include <string>

namespace tas {
using Bytes=std::vector<uint8_t>;
using Rows=std::vector<TasInputFrame>;
constexpr size_t MaxRows=10000000, MaxBranches=64, MaxNativeBytes=128u<<20;
struct Origin {
    std::string romSha,romName,source="Native",sourceSha, foreignChecksum, sourceCore;
    int region=0, ramProfile=-1, connected=3, lead=0;
    tas_movie::FrameBoundary boundary=tas_movie::FrameBoundary::Render;
    bool unknownStart=false,unknownSync=false;
    Bytes initialState, initialBattery;
    std::vector<uint32_t> initialImage;
};
class Track {
    static constexpr size_t ChunkRows=1024;
    using Chunk=std::vector<TasInputFrame>;
    std::vector<std::shared_ptr<Chunk>> chunks;
    size_t count=0;
public:
    size_t size() const {return count;}
    TasInputFrame at(size_t n) const {return chunks.at(n/ChunkRows)->at(n%ChunkRows);}
    Rows slice(size_t first,size_t last) const;
    void storage(std::map<const void*,size_t>&)const;
    void replace(size_t pos,size_t remove,const Rows& rows);
};
struct Branch {bool locked=false; std::string name="Main"; Track track; std::map<size_t,std::string> markers;};
struct MovieDocument {
    Origin origin; std::vector<Branch> branches{Branch{}}; size_t selected=0;
    std::string author,notes; uint64_t rerecords=0;
    bool readOnly=false;
    const Branch& branch() const {return branches.at(selected);}
    Branch& branch() {return branches.at(selected);}
};
// Journal owns immutable before-images of editor transactions. Input chunks are
// shared across branch/history copies; count unique allocations, not logical rows.
class TimelineStore {
public:
    struct Change {std::vector<Branch> branches;size_t selected;size_t k;};
    void remember(const MovieDocument&,size_t k);
    bool travel(const MovieDocument&,bool redo,Change&);
    void clear(){back.clear();forward.clear();}
    size_t bytes()const;
private:
    std::deque<Change> back,forward;
    void trim();
};
struct SavedBoundary {Bytes state; std::vector<uint32_t> image;};
struct Observation {uint64_t ticks=0,polls=0;};
uint64_t runRow(CIPHERNES_Handle*,const TasInputFrame&,tas_movie::FrameBoundary);
class TasCoreBridge {
    std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)> h{nullptr,ciphernes_destroy};
    std::vector<uint32_t> restoredImage; std::vector<int16_t> pcm;
public:
    bool start(const Bytes&,const Origin&,std::string&);
    bool step(const TasInputFrame&,tas_movie::FrameBoundary,Observation&);
    SavedBoundary capture() const;
    bool restore(const SavedBoundary&);
    const uint32_t* pixels() const;
    const std::vector<int16_t>& audio() const{return pcm;}
    CIPHERNES_Handle* core() const {return h.get();}
};
enum class Mode {Closed,Paused,Playing,Recording,Seeking,Verifying,Finished,Faulted};
class TasSession {
    TasCoreBridge machine;
    MovieDocument movie;
    TimelineStore history;
    using HotMap=std::map<size_t,std::shared_ptr<SavedBoundary>>;
    HotMap states;std::map<size_t,HotMap> shelves;
    std::map<size_t,std::set<size_t>> verified;std::string verificationMessage;
    void trimHot();
    size_t stateBytes=0;
    std::string diskDirectory;std::map<size_t,std::string> prefixes;
    std::string diskKey(size_t);void saveSparse();bool loadSparse(size_t,size_t);
    void remember(size_t k);
    void invalidate(size_t k);
    void insertState(size_t at,SavedBoundary&&);
    std::deque<size_t> neighbors;
    void rememberNeighbor(); void clearNeighbors();
public:
    bool setDiskCache(const std::string&);
    size_t verifiedBoundary()const {auto i=verified.find(movie.selected);return i==verified.end()||i->second.empty()?0:*i->second.rbegin();}
    bool verifyToCursor(const Bytes& rom);
    const std::string& verification()const{return verificationMessage;}
    size_t historyBytes() const{return history.bytes();}
    Mode mode=Mode::Closed;size_t cursor=0, selection=0; bool dirty=false;
    Observation observation; std::string error;
    bool open(const Bytes&,MovieDocument);
    bool step();bool singleStep();bool seek(size_t);bool editActiveCopy();bool edit(size_t,size_t,const Rows&);
    bool takeover(std::string);bool branch(size_t);bool marker(size_t,std::string);
    bool undo(bool redo=false);bool record(const TasInputFrame&);
    bool setMetadata(std::string,std::string);
    const MovieDocument& doc() const{return movie;}
    const TasCoreBridge& bridge() const{return machine;}
    size_t cacheBytes()const{return stateBytes;}
};
bool readFile(const std::string&,Bytes&,size_t limit,std::string&);
bool loadImage(const std::string&,Bytes&,std::string&);
bool loadMovie(const std::string&,MovieDocument&,std::string&);
bool saveMovie(const std::string&,const MovieDocument&,bool flat,std::string&);
bool exportCi(const std::string&,const MovieDocument&,std::string&);
bool atomicWrite(const std::string&,const Bytes&,std::string&);
std::string hash(const Bytes&);
int commandLine(int argc,char** argv);
}

