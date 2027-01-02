#pragma once
#include "tas_movie.h"
#include "ciphernes_core.h"
#include <map>
#include <vector>
#include <string>
#include <utility>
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
struct Track {
    Rows rows;
    size_t size() const {return rows.size();}
    const TasInputFrame& at(size_t n) const {return rows.at(n);}
};
struct Branch {bool locked=false; std::string name="Main"; Track track; std::map<size_t,std::string> markers;};
struct MovieDocument {
    Origin origin; std::vector<Branch> branches{Branch{}}; size_t selected=0;
    std::string author,notes; uint64_t rerecords=0;
    bool readOnly=false;
    const Branch& branch() const {return branches.at(selected);}
    Branch& branch() {return branches.at(selected);}
};
uint64_t runRow(CIPHERNES_Handle*,const TasInputFrame&,tas_movie::FrameBoundary);
bool prepareCore(CIPHERNES_Handle*,const Bytes&,const Origin&,std::string&);
bool readFile(const std::string&,Bytes&,size_t,std::string&);
bool loadImage(const std::string&,Bytes&,std::string&);
bool loadMovie(const std::string&,MovieDocument&,std::string&);
bool saveMovie(const std::string&,const MovieDocument&,bool,std::string&);
bool atomicWrite(const std::string&,const Bytes&,std::string&);
std::string hash(const Bytes&);
}
