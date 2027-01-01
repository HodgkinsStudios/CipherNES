#include "tas_studio.h"
#include "state_io.h"
#include "image_identity.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <charconv>
namespace tas {
namespace {
std::string policy(const Origin& o){return o.boundary==tas_movie::FrameBoundary::Vblank?"FM2 CPU-aligned vblank":"renderer frame";}
void describe(const MovieDocument& d){auto& o=d.origin;std::cout<<"Format: "<<o.source<<"\nCartridge: "<<o.romName<<"\nExact image SHA-256: "<<(o.romSha.empty()?"not supplied":o.romSha)<<"\nSource SHA-256: "<<o.sourceSha
 <<"\nPolicy: "<<policy(o)<<"\nRegion: "<<(o.region<0?"host selection":o.region==0?"NTSC":o.region==1?"PAL":"Dendy")<<"\nStandard-pad mask: "<<o.connected
 <<"\nOrigin: "<<(o.unknownStart?"legacy origin unknown / unverified":o.initialState.empty()?"fresh power-on":"native state")<<"\nBattery: "<<(o.initialBattery.empty()?"isolated cartridge initialization":"isolated recorded seed")
 <<"\nRows: "<<d.branch().track.size()<<" executed; "<<d.branch().track.size()+o.lead<<" source\nBranches: "<<d.branches.size()<<"\n";
 if(!o.foreignChecksum.empty())std::cout<<"Foreign checksum (unverified byte domain): "<<o.foreignChecksum<<"\n";
 if(!o.sourceCore.empty())std::cout<<"Originating core/version: "<<o.sourceCore<<"\n";
 if(o.unknownSync)std::cout<<"BK2 sync settings may contain unknown fields. Foreign-core sync is not established.\n";}
bool ramSlice(const Bytes& snapshot,const uint8_t*& p){
    using namespace ciphernes_state;p=snapshot.data();auto end=p+snapshot.size();uint32_t magic,version;uint8_t region;bool turbo;uint64_t until;std::string diagnostic;
    return read_u32(p,end,magic)&&read_u32(p,end,version)&&read_u8(p,end,region)&&read_bool(p,end,turbo)&&read_u64(p,end,until)&&read_string(p,end,diagnostic)&&end-p>=2048;
}
}
int commandLine(int argc,char** argv){
    if(argc<2)return -1;std::string op=argv[1];bool inspect=op=="--tas-inspect",verify=op=="--tas-verify",replay=op=="--tas-replay",convert=op=="--tas-convert";
    if(!inspect&&!verify&&!replay&&!convert)return -1;
    if(argc<(inspect?3:(verify||convert)?5:4)){std::cerr<<"--tas-inspect MOVIE | --tas-replay ROM MOVIE [--trace=FILE|--ram-trace=FILE] [--zero-ram] | --tas-verify ROM MOVIE TRACE | --tas-convert ROM MOVIE OUT.cntas\n";return 2;}
    std::string e;auto err=[&](const std::string& why){std::cerr<<"TAS: "<<why<<"\n";return 2;};
    MovieDocument d;if(!loadMovie(argv[inspect?2:3],d,e))return err(e);if(inspect){describe(d);return 0;}
    std::string tracePath,ramPath,cacheDir;int choice=-1;bool zero=false;
    for(int i=(replay?4:5);i<argc;++i){std::string a=argv[i];if(a=="--zero-ram")zero=true;else if(a.rfind("--cache-dir=",0)==0)cacheDir=a.substr(12);else if(a.rfind("--trace=",0)==0)tracePath=a.substr(8);else if(a.rfind("--ram-trace=",0)==0)ramPath=a.substr(12);else if(a=="--region=pal")choice=1;else if(a=="--region=dendy")choice=2;else if(a=="--region=ntsc")choice=0;else return err("Unknown or ineligible option: "+a);}
    if(choice>=0&&d.origin.region>=0&&choice!=d.origin.region)return err("Movie region differs.");
    if(zero&&!d.origin.romSha.empty()&&d.origin.ramProfile!=0)return err("Cannot override a bound native origin.");
    if(zero)d.origin.ramProfile=0;if(d.origin.region<0)d.origin.region=choice<0?0:choice;
    auto alias=[](const std::string& a,const std::string& b){std::error_code ec;if(std::filesystem::equivalent(a,b,ec))return true;return std::filesystem::absolute(a).lexically_normal()==std::filesystem::absolute(b).lexically_normal();};
    for(const auto& out:{tracePath,ramPath,convert?std::string(argv[4]):std::string()})if(!out.empty()&&(alias(out,argv[2])||alias(out,argv[3])||(verify&&alias(out,argv[4]))))return err("Output would replace an input.");
    if(!tracePath.empty()&&!ramPath.empty()&&alias(tracePath,ramPath))return err("Choose distinct trace files.");
    if(convert&&std::filesystem::path(argv[4]).extension()!=".cntas")return err("Conversion requires a new .cntas project path.");
    Bytes rom;if(!loadImage(argv[2],rom,e))return err(e);TasSession session;if(!session.open(rom,std::move(d)))return err(session.error);
    if(!cacheDir.empty()&&!session.setDiskCache(cacheDir))return err(session.error);
    if(convert){if(!saveMovie(argv[4],session.doc(),false,e))return err(e);describe(session.doc());return 0;}
    describe(session.doc());std::ofstream traces,ram;std::ifstream reference;
    if(!tracePath.empty()){traces.open(tracePath,std::ios::trunc);if(!traces)return err("Cannot write verification trace.");}
    if(!ramPath.empty()){ram.open(ramPath,std::ios::binary|std::ios::trunc);if(!ram)return err("Cannot create RAM trace.");}
    if(verify){reference.open(argv[4]);if(!reference)return err("Cannot read comparison trace.");}
    const auto& movie=session.doc();const auto& track=movie.branch().track;uint64_t ticks=0,polls=0;
    while(session.cursor<track.size()){
        const auto input=track.at(session.cursor);if(!session.step())return err(session.error);ticks+=session.observation.ticks;polls+=session.observation.polls;
        if(!ramPath.empty()||!tracePath.empty()||verify){
            auto shot=session.bridge().capture();const uint8_t* memory=nullptr;if(!ramSlice(shot.state,memory))return err("Unknown state layout.");
            if(!ramPath.empty()){ram.write((const char*)memory,2048);if(!ram)return err("RAM trace write failed.");}
            if(!tracePath.empty()||verify){std::ostringstream row;row<<session.cursor<<" "<<unsigned(input.port1)<<" "<<unsigned(input.port2)<<" "<<unsigned(input.commands)<<" "<<session.observation.ticks<<" "<<session.observation.polls<<" "<<ciphernes_image::sha256(memory,2048)<<" "<<hash(shot.state)<<" "<<ciphernes_image::sha256((const uint8_t*)shot.image.data(),shot.image.size()*4);
                if(verify){std::string prior;if(!std::getline(reference,prior)||prior!=row.str()){
                    const char* fields[]={"boundary","P1","P2","event","ticks","controller reads","RAM","state","RGB"};std::istringstream was(prior),now(row.str());
                    for(auto f:fields){std::string a,b;was>>a;now>>b;if(a!=b)return err("First divergence at boundary "+std::to_string(session.cursor)+" in "+f+"; expected "+a+", observed "+b);}
                    return err("Malformed reference record at "+std::to_string(session.cursor));}}
                if(!tracePath.empty()&&!(traces<<row.str()<<"\n"))return err("Trace write failed.");}
        }
    }
    if(verify){std::string extra;if(std::getline(reference,extra))return err("Reference extends beyond this movie.");}
    std::cout<<"Completed "<<session.cursor<<" rows; ticks="<<ticks<<" controller reads="<<polls<<"; final state SHA-256 "<<hash(session.bridge().capture().state)<<(verify?" (trace matched)":"")<<"\n";return 0;
}
}

